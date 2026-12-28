#include "hotel/AudioManager.hpp"

#include "hotel/Graphics.hpp"

#include <algorithm>
#include <cstring>

namespace hotel {

namespace {
constexpr int kMaxOneShots = 12;
constexpr float kFadeSpeed = 0.06f;  // per audio callback block (~20 ms)
}  // namespace

AudioManager::~AudioManager() { shutdown(); }

bool AudioManager::init() {
  if (device_ != 0) return true;
  SDL_AudioSpec want{};
  want.freq = 44100;
  want.format = AUDIO_S16SYS;
  want.channels = 1;
  want.samples = 1024;
  want.callback = &AudioManager::sdlAudioCallback;
  want.userdata = this;

  SDL_AudioSpec have{};
  device_ = SDL_OpenAudioDevice(nullptr, 0, &want, &have, SDL_AUDIO_ALLOW_FREQUENCY_CHANGE | SDL_AUDIO_ALLOW_SAMPLES_CHANGE);
  if (device_ == 0) {
    SDL_Log("HOTEL: audio indisponivel (%s); o jogo continua em silencio", SDL_GetError());
    return false;
  }
  have_ = have;
  SDL_Log("HOTEL: audio aberto em %d Hz, formato 0x%X, %d canal(is), %d amostras", have_.freq, have_.format, have_.channels, have_.samples);
  oneShots_.assign(kMaxOneShots, Voice{});
  SDL_PauseAudioDevice(device_, 0);
  return true;
}

void AudioManager::shutdown() {
  if (device_ != 0) {
    SDL_CloseAudioDevice(device_);
    device_ = 0;
  }
  clips_.clear();
  oneShots_.clear();
  ambienceVoice_ = Voice{};
  currentAmbience_.clear();
}

void AudioManager::loadAll() {
  struct Entry {
    const char* name;
    const char* path;
  };
  const Entry entries[] = {
      {"amb_title", "audio/amb_title.wav"},       {"amb_office", "audio/amb_office.wav"},
      {"ui_click", "audio/ui_click.wav"},         {"ui_press", "audio/ui_press.wav"},
      {"ui_back", "audio/ui_back.wav"},
      {"paper_open", "audio/paper_open.wav"},     {"phone_ring", "audio/phone_ring.wav"},
      {"monitor_on", "audio/monitor_on.wav"},     {"static_burst", "audio/static_burst.wav"},
  };
  for (const Entry& e : entries) {
    loadClip(e.name, e.path);
  }
  SDL_Log("HOTEL: %d clipes de audio carregados", loadedClipCount());
}

bool AudioManager::loadClip(const std::string& name, const std::string& relativePath) {
  if (device_ == 0) return false;
  SDL_RWops* rw = openAsset(relativePath);
  if (!rw) {
    SDL_Log("HOTEL: WAV nao encontrado: %s", relativePath.c_str());
    return false;
  }
  SDL_AudioSpec spec{};
  Uint8* wav = nullptr;
  Uint32 wavLen = 0;
  if (!SDL_LoadWAV_RW(rw, 1, &spec, &wav, &wavLen)) {
    SDL_Log("HOTEL: falha ao decodificar WAV %s: %s", relativePath.c_str(), SDL_GetError());
    return false;
  }
  SDL_AudioCVT cvt{};
  const int cvtOk = SDL_BuildAudioCVT(&cvt, spec.format, spec.channels, spec.freq, have_.format, have_.channels, have_.freq);
  if (cvtOk < 0) {
    SDL_Log("HOTEL: nao foi possivel converter %s: %s", relativePath.c_str(), SDL_GetError());
    SDL_FreeWAV(wav);
    return false;
  }
  Clip clip;
  clip.spec = spec;
  if (cvtOk == 0) {
    clip.pcm.assign(wav, wav + wavLen);
  } else {
    cvt.len = static_cast<int>(wavLen);
    cvt.buf = static_cast<Uint8*>(SDL_malloc(static_cast<size_t>(cvt.len) * static_cast<size_t>(cvt.len_mult)));
    if (!cvt.buf) {
      SDL_FreeWAV(wav);
      return false;
    }
    std::memcpy(cvt.buf, wav, wavLen);
    if (SDL_ConvertAudio(&cvt) != 0) {
      SDL_Log("HOTEL: erro convertendo %s: %s", relativePath.c_str(), SDL_GetError());
      SDL_free(cvt.buf);
      SDL_FreeWAV(wav);
      return false;
    }
    clip.pcm.assign(cvt.buf, cvt.buf + cvt.len_cvt);
    SDL_free(cvt.buf);
  }
  SDL_FreeWAV(wav);
  clips_[name] = std::move(clip);
  return true;
}

void AudioManager::setVolumes(int master, int ambience, int sfx) {
  std::lock_guard<std::mutex> lock(mutex_);
  master_ = clampi(master, 0, 100);
  ambience_ = clampi(ambience, 0, 100);
  sfx_ = clampi(sfx, 0, 100);
}

void AudioManager::playSound(const std::string& name, float volume) {
  auto it = clips_.find(name);
  if (it == clips_.end() || it->second.pcm.empty() || device_ == 0) return;
  std::lock_guard<std::mutex> lock(mutex_);
  Voice* slot = nullptr;
  for (auto& v : oneShots_) {
    if (!v.active) {
      slot = &v;
      break;
    }
  }
  if (!slot) {
    slot = &oneShots_[0];
    for (auto& v : oneShots_) {
      if (v.position > slot->position) slot = &v;
    }
  }
  slot->clip = &it->second;
  slot->position = 0;
  slot->loop = false;
  slot->active = true;
  slot->gain = clampf(volume, 0.0f, 2.0f);
  slot->fade = 1.0f;
  slot->fadeTarget = 1.0f;
}

void AudioManager::playAmbience(const std::string& name) {
  if (currentAmbience_ == name && ambienceVoice_.active) return;
  auto it = clips_.find(name);
  if (it == clips_.end() || it->second.pcm.empty() || device_ == 0) return;
  std::lock_guard<std::mutex> lock(mutex_);
  ambienceVoice_.clip = &it->second;
  ambienceVoice_.position = 0;
  ambienceVoice_.loop = true;
  ambienceVoice_.active = true;
  ambienceVoice_.gain = 1.0f;
  ambienceVoice_.fade = 0.0f;
  ambienceVoice_.fadeTarget = 1.0f;
  currentAmbience_ = name;
}

void AudioManager::stopAmbience() {
  std::lock_guard<std::mutex> lock(mutex_);
  ambienceVoice_.fadeTarget = 0.0f;
}

void AudioManager::update(float dt) {
  (void)dt;
  if (device_ == 0) {
    if (!currentAmbience_.empty() && !ambienceVoice_.active) currentAmbience_.clear();
    return;
  }
  std::lock_guard<std::mutex> lock(mutex_);
  if (ambienceVoice_.active && ambienceVoice_.fadeTarget <= 0.0f && ambienceVoice_.fade <= 0.01f) {
    ambienceVoice_.active = false;
    ambienceVoice_.clip = nullptr;
    currentAmbience_.clear();
  }
}

void AudioManager::sdlAudioCallback(void* userdata, Uint8* stream, int len) {
  static_cast<AudioManager*>(userdata)->mix(reinterpret_cast<int16_t*>(stream), len / 2);
}

void AudioManager::mix(int16_t* out, int frames) {
  std::lock_guard<std::mutex> lock(mutex_);
  std::memset(out, 0, static_cast<size_t>(frames) * sizeof(int16_t));
  if (frames <= 0) return;

  const float masterGain = static_cast<float>(master_) / 100.0f;
  const float ambienceGain = masterGain * (static_cast<float>(ambience_) / 100.0f);
  const float sfxGain = masterGain * (static_cast<float>(sfx_) / 100.0f);

  for (int i = 0; i < frames; i++) {
    int32_t acc = 0;
    if (ambienceVoice_.active && ambienceVoice_.clip) {
      ambienceVoice_.fade += (ambienceVoice_.fadeTarget - ambienceVoice_.fade) * kFadeSpeed;
      const int16_t* pcm = reinterpret_cast<const int16_t*>(ambienceVoice_.clip->pcm.data());
      const size_t total = ambienceVoice_.clip->pcm.size() / sizeof(int16_t);
      if (total > 0) {
        acc += static_cast<int32_t>(pcm[ambienceVoice_.position] * ambienceGain * ambienceVoice_.gain * ambienceVoice_.fade);
        ambienceVoice_.position++;
        if (ambienceVoice_.position >= total) ambienceVoice_.position = ambienceVoice_.loop ? 0 : total - 1;
      }
    }
    for (auto& v : oneShots_) {
      if (!v.active || !v.clip) continue;
      const int16_t* pcm = reinterpret_cast<const int16_t*>(v.clip->pcm.data());
      const size_t total = v.clip->pcm.size() / sizeof(int16_t);
      if (total == 0) {
        v.active = false;
        continue;
      }
      acc += static_cast<int32_t>(pcm[v.position] * sfxGain * v.gain);
      v.position++;
      if (v.position >= total) {
        if (v.loop) {
          v.position = 0;
        } else {
          v.active = false;
          v.clip = nullptr;
        }
      }
    }
    out[i] = static_cast<int16_t>(std::max<int32_t>(-32768, std::min<int32_t>(32767, acc)));
  }
}

}  // namespace hotel
