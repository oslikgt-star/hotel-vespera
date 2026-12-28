#pragma once

#include "hotel/Common.hpp"

#include <SDL.h>

#include <array>
#include <cstdint>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace hotel {

// Small software mixer built directly on SDL2's audio device API.
// Only SDL2 core is required: WAV files are decoded with SDL_LoadWAV_RW,
// converted to the device format and mixed in the audio callback.
class AudioManager {
 public:
  AudioManager() = default;
  ~AudioManager();
  AudioManager(const AudioManager&) = delete;
  AudioManager& operator=(const AudioManager&) = delete;

  bool init();
  void shutdown();
  void loadAll();
  void setVolumes(int master, int ambience, int sfx);

  void playSound(const std::string& name, float volume = 1.0f);
  void playAmbience(const std::string& name);
  void stopAmbience();
  void update(float dt);

  bool available() const { return device_ != 0; }
  bool hasClip(const std::string& name) const { return clips_.find(name) != clips_.end(); }
  const std::string& currentAmbience() const { return currentAmbience_; }
  int loadedClipCount() const { return static_cast<int>(clips_.size()); }

 private:
  struct Clip {
    SDL_AudioSpec spec{};
    std::vector<uint8_t> pcm;
  };
  struct Voice {
    const Clip* clip = nullptr;
    size_t position = 0;  // in samples
    bool loop = false;
    bool active = false;
    float gain = 1.0f;
    float fade = 1.0f;
    float fadeTarget = 1.0f;
  };

  bool loadClip(const std::string& name, const std::string& relativePath);
  static void SDLCALL sdlAudioCallback(void* userdata, Uint8* stream, int len);
  void mix(int16_t* out, int frames);

  std::unordered_map<std::string, Clip> clips_;
  std::vector<Voice> oneShots_;
  Voice ambienceVoice_;
  std::string currentAmbience_;

  SDL_AudioDeviceID device_ = 0;
  SDL_AudioSpec have_{};
  int master_ = 80;
  int ambience_ = 70;
  int sfx_ = 80;
  mutable std::mutex mutex_;
};

}  // namespace hotel
