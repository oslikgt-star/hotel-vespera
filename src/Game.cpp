#include "hotel/Game.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <utility>
#include <sys/stat.h>
#ifdef HOTEL_ANDROID_APP
#include <SDL_system.h>
#include <jni.h>
#endif

namespace hotel {

namespace {

Color withAlpha(const Color& c, int a) { return rgba(c.r, c.g, c.b, static_cast<Uint8>(clampi(a, 0, 255))); }

Rect sliderTrackRect(const Rect& row) {
  return Rect{row.x + 320.0f, row.y + row.h * 0.5f - 4.0f, row.w - 430.0f, 8.0f};
}

int sliderMin(const std::string& id) { return id == "settings.drag" ? 40 : 0; }
int sliderMax(const std::string& id) { return id == "settings.drag" ? 200 : 100; }

float sliderFraction(const std::string& id, int value) {
  const float lo = static_cast<float>(sliderMin(id));
  const float hi = static_cast<float>(sliderMax(id));
  return clampf((static_cast<float>(value) - lo) / std::max(1.0f, hi - lo), 0.0f, 1.0f);
}

int sliderValueFromFraction(const std::string& id, float t) {
  const int lo = sliderMin(id);
  const int hi = sliderMax(id);
  return clampi(lo + static_cast<int>(std::lround(clampf(t, 0.0f, 1.0f) * static_cast<float>(hi - lo))), lo, hi);
}

// All text below is reused verbatim from v0.1.0's modals: no new narrative facts.
std::vector<DocumentPage> guestBookPages() {
  return {
      {"REGISTRO DA RECEPÇÃO · 1998", "Livro de Hóspedes",
       "Você abre o livro de hóspedes. As páginas estão em branco — sem nome, data ou assinatura. Só o cheiro de tinta "
       "fresca.",
       "“Bem-vindo de volta, senhor. Seu quarto continua reservado.”", "Bilhete de boas-vindas", true},
      {"REGISTRO DA RECEPÇÃO · PÁGINA 2", "Folha em branco",
       "As páginas estão em branco — sem nome, data ou assinatura. Só o cheiro de tinta fresca.",
       "(Prévia da v0.2.0 Alpha — o livro de hóspedes será usado para registrar hóspedes e pistas nas próximas versões.)",
       "", false},
  };
}

std::vector<DocumentPage> phoneHistoryPages() {
  const std::string line1 =
      "O telefone de disco permanece mudo. Ainda assim, o fone está fora do gancho — e você juraria ter ouvido alguém "
      "respirar do outro lado da linha.";
  const std::string line2 = "A linha apenas estala. Do outro lado, silêncio — até que algo respira.";
  const std::string note = "(Prévia da v0.2.0 Alpha — ligações e eventos do telefone entram na v0.5.0.)";
  return {
      {"LINHA INTERNA · RECEPÇÃO", "Telefone", line1, line2, "Registro da linha", false},
      {"HISTÓRICO DA LINHA · 1", "Fone fora do gancho", line2, note, "", false},
      {"HISTÓRICO DA LINHA · 2", "Do outro lado", "A linha apenas estala. Do outro lado, silêncio — até que algo respira.",
       line1, "Registro da linha", false},
      {"HISTÓRICO DA LINHA · 3", "Linha muda",
       "O telefone de disco permanece mudo. Ainda assim, o fone está fora do gancho — e você juraria ter ouvido alguém "
       "respirar do outro lado da linha.",
       note, "", false},
  };
}

}  // namespace

const Rect Game::kReaderPanel{224.0f, 104.0f, 832.0f, 508.0f};

Game::~Game() { shutdown(); }

// ===========================================================================
// Lifecycle
// ===========================================================================

bool Game::fullscreenEffective() const {
#ifdef HOTEL_ANDROID_APP
  return true;
#else
  return settings_.fullscreen;
#endif
}

bool Game::init(const std::string& assetsDir, const std::string& saveDir) {
  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
  SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
  SDL_SetHint(SDL_HINT_ANDROID_TRAP_BACK_BUTTON, "1");
  SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");

  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
    SDL_Log("HOTEL: falha ao iniciar SDL video: %s", SDL_GetError());
    return false;
  }
  if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
    SDL_Log("HOTEL: subsistema de audio indisponivel: %s", SDL_GetError());
  }

#ifdef HOTEL_DESKTOP_APP
  if (!assetsDir.empty()) {
    setAssetDirectory(assetsDir);
  } else {
    setAssetDirectory(HOTEL_SOURCE_ASSETS_DIR);
  }
#else
  (void)assetsDir;
#endif

  Uint32 flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI;
#ifdef HOTEL_ANDROID_APP
  flags = SDL_WINDOW_FULLSCREEN;
#endif
  window_ = SDL_CreateWindow("HOTEL VESPERA", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, kLogicalWidth, kLogicalHeight, flags);
  if (!window_) {
    SDL_Log("HOTEL: falha ao criar janela: %s", SDL_GetError());
    return false;
  }
#ifndef HOTEL_ANDROID_APP
  SDL_SetWindowMinimumSize(window_, 640, 360);
#endif

  if (!gfx_.init(window_)) return false;

  save_.init(saveDir);
  save_.load();
  settings_ = save_.data().settings;
  settings_.sanitize();

  audio_.init();
  audio_.loadAll();
  applySettings(true);
  player_.setDragSensitivity(settings_.drag / 100.0f);
  reader_.setPages(guestBookPages());
  applyKeepAwake();

  const bool serifOk = fontSerif_.load("fonts/NotoSerif-Bold.bmp", "fonts/NotoSerif-Bold.fnt", "serif");
  const bool bodyOk = fontBody_.load("fonts/OpenSans-Regular.bmp", "fonts/OpenSans-Regular.fnt", "body");
  const bool semiOk = fontSemi_.load("fonts/OpenSans-SemiBold.bmp", "fonts/OpenSans-SemiBold.fnt", "semi");
  if (!serifOk || !bodyOk || !semiOk) {
    SDL_Log("HOTEL: uma ou mais fontes bitmap nao foram carregadas; a interface pode ficar incompleta");
  }

  titleBg_ = gfx_.loadBmpTexture("backgrounds/title.bmp");
  officeBg_ = gfx_.loadBmpTexture("backgrounds/office_reception.bmp");
  titleBgMissing_ = titleBg_ == nullptr;
  officeBgMissing_ = officeBg_ == nullptr;

  const CharacterInfo* profiles[4] = {&enemies_.elias().info(), &enemies_.helena().info(), &enemies_.artur().info(),
                                      &enemies_.guest().info()};
  for (int i = 0; i < 4; i++) {
    portraits_[i] = gfx_.loadBmpTexture(profiles[i]->assetPath);
  }

  hotspots_ = {
      {"hotspot.phone", "Telefone", Rect{690.0f, 462.0f, 140.0f, 100.0f}},
      {"hotspot.book", "Livro de hóspedes", Rect{942.0f, 488.0f, 176.0f, 80.0f}},
      {"hotspot.monitor", "Monitor", Rect{1192.0f, 410.0f, 190.0f, 154.0f}},
  };

  night_.reset();
  night_.startNight(1);
  night_.setRunning(false);
  enemies_.setEnabled(false);
  player_.reset(kDefaultPan);

  screen_ = Screen::Title;
  modal_ = Modal::None;
  fade_ = 0.35f;
  audio_.playAmbience("amb_title");
  rebuildButtons();
  SDL_Log("HOTEL: inicializado (assets=%s, versao=%s, renderer=%s)", assetDirectory().c_str(), HOTEL_VERSION,
          gfx_.rendererName().c_str());
  return true;
}

void Game::shutdown() {
  applyKeepAwake(true);  // release screensaver/flag before SDL_Quit
  if (screen_ == Screen::Office) {
    save_.data().officePan = player_.pan();
    settings_ = save_.data().settings;
    save_.save();
  } else if (saveDirty_) {
    save_.data().settings = settings_;
    save_.save();
  }
  audio_.shutdown();
  for (SDL_Texture*& tex : portraits_) {
    if (tex) SDL_DestroyTexture(tex);
    tex = nullptr;
  }
  if (titleBg_) SDL_DestroyTexture(titleBg_);
  if (officeBg_) SDL_DestroyTexture(officeBg_);
  titleBg_ = nullptr;
  officeBg_ = nullptr;
  // Font line caches own SDL textures tied to the renderer: release them
  // before the renderer is destroyed (the Font destructors would otherwise
  // touch dangling textures after SDL_Quit).
  fontSerif_.clearCache();
  fontBody_.clearCache();
  fontSemi_.clearCache();
  gfx_.shutdown();
  if (window_) SDL_DestroyWindow(window_);
  window_ = nullptr;
  if (SDL_WasInit(SDL_INIT_AUDIO)) SDL_QuitSubSystem(SDL_INIT_AUDIO);
  if (SDL_WasInit(SDL_INIT_VIDEO)) SDL_Quit();
}

bool Game::postFxVignetteEnabled() const {
  // "Baixo" takes precedence and switches both effects off regardless of the
  // independent vignette/grain toggles.
  return settings_.quality > 0 && settings_.vignette != 0;
}

bool Game::postFxGrainEnabled() const { return settings_.quality > 0 && settings_.grain != 0; }

void Game::applySettings(bool force) {
  settings_.sanitize();
  audio_.setVolumes(settings_.master, settings_.ambience, settings_.sfx);
  appliedQuality_ = settings_.quality;
  player_.setDragSensitivity(settings_.drag / 100.0f);
  applyKeepAwake();
#ifndef HOTEL_ANDROID_APP
  if (window_ && (force || appliedFullscreen_ != settings_.fullscreen)) {
    appliedFullscreen_ = settings_.fullscreen;
    if (SDL_SetWindowFullscreen(window_, appliedFullscreen_ ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0) != 0) {
      SDL_Log("HOTEL: falha ao alternar tela cheia: %s", SDL_GetError());
    }
  }
#else
  (void)force;
  appliedFullscreen_ = true;
#endif
}

void Game::applyKeepAwake(bool forceOff) {
  const bool desired = !forceOff && settings_.keepAwake != 0 && screen_ == Screen::Office;
  if (desired == keepAwakeActive_) return;
  keepAwakeActive_ = desired;
#ifdef HOTEL_ANDROID_APP
  JNIEnv* env = static_cast<JNIEnv*>(SDL_AndroidGetJNIEnv());
  if (!env) {
    SDL_Log("HOTEL: JNI indisponivel para keepAwake");
    return;
  }
  jobject activity = static_cast<jobject>(SDL_AndroidGetActivity());
  if (!activity) {
    SDL_Log("HOTEL: atividade Android indisponivel para keepAwake");
    return;
  }
  jclass cls = env->GetObjectClass(activity);
  if (!cls) {
    SDL_Log("HOTEL: falha ao obter classe de HotelActivity: %s", SDL_GetError());
    env->ExceptionClear();
    env->DeleteLocalRef(activity);
    return;
  }
  jmethodID mid = env->GetMethodID(cls, "setVesperaKeepScreenOn", "(Z)V");
  if (!mid) {
    SDL_Log("HOTEL: metodo setVesperaKeepScreenOn ausente");
    env->ExceptionClear();
  } else {
    env->CallVoidMethod(activity, mid, desired ? JNI_TRUE : JNI_FALSE);
    if (env->ExceptionCheck()) {
      SDL_Log("HOTEL: excecao JNI ao aplicar FLAG_KEEP_SCREEN_ON");
      env->ExceptionClear();
    }
  }
  env->DeleteLocalRef(cls);
  env->DeleteLocalRef(activity);
#else
  if (desired) {
    SDL_DisableScreenSaver();
  } else {
    SDL_EnableScreenSaver();
  }
#endif
}

float Game::modalEase() const {
  const float t = clampf(modalAnim_, 0.0f, 1.0f);
  return 1.0f - std::pow(1.0f - t, 3.0f);  // easeOutCubic
}

Rect Game::modalTransformRect(const Rect& r) const {
  const float e = modalEase();
  const float scale = 0.965f + 0.035f * e;
  const float dy = (1.0f - e) * 18.0f;
  const float cx = kLogicalWidth * 0.5f;
  const float cy = kLogicalHeight * 0.5f;
  return Rect{cx + (r.x - cx) * scale, cy + (r.y - cy) * scale + dy, r.w * scale, r.h * scale};
}

Color Game::modalFade(const Color& c) const {
  const float a = modalEase();
  return rgba(c.r, c.g, c.b, static_cast<Uint8>(std::lround(c.a * a)));
}

void Game::persist() {
  if (screen_ == Screen::Office) save_.data().officePan = player_.pan();
  save_.data().settings = settings_;
  if (save_.save()) {
    saveDirty_ = false;
    saveDirtyTimer_ = 0.0f;
  }
}

void Game::markSaveDirty() {
  saveDirty_ = true;
  saveDirtyTimer_ = 0.0f;
}

void Game::showToast(const std::string& text, float seconds) {
  toastText_ = text;
  toastTimer_ = seconds;
}

// ===========================================================================
// Navigation and actions
// ===========================================================================

void Game::goTitle() {
  toastTimer_ = 0.0f;
  toastText_.clear();
  screen_ = Screen::Title;
  modal_ = Modal::None;
  pointerDown_ = false;
  panningScene_ = false;
  pressedButtonId_.clear();
  activeSliderId_.clear();
  hoveredId_.clear();
  readerDrag_ = false;
  closingModal_ = Modal::None;
  closingModalAnim_ = 0.0f;
  applyKeepAwake();
  fade_ = 0.35f;
  audio_.playAmbience("amb_title");
  rebuildButtons();
}

void Game::goSettings() {
  toastTimer_ = 0.0f;
  toastText_.clear();
  screen_ = Screen::Settings;
  modal_ = Modal::None;
  hoveredId_.clear();
  pressedButtonId_.clear();
  activeSliderId_.clear();
  fade_ = 0.25f;
  rebuildButtons();
}

void Game::goAbout() {
  toastTimer_ = 0.0f;
  toastText_.clear();
  screen_ = Screen::About;
  modal_ = Modal::None;
  hoveredId_.clear();
  pressedButtonId_.clear();
  activeSliderId_.clear();
  fade_ = 0.25f;
  rebuildButtons();
}

void Game::enterOffice(bool resume) {
  toastTimer_ = 0.0f;
  toastText_.clear();
  if (resume) {
    if (!(save_.hasSaveOnDisk() && save_.data().hasProgress)) return;
    player_.reset(save_.data().officePan);
    night_.startNight(save_.data().currentNight);
  } else {
    save_.data().hasProgress = true;
    save_.data().currentNight = 1;
    save_.data().shiftsStarted++;
    save_.data().officePan = kDefaultPan;
    player_.reset(kDefaultPan);
    night_.startNight(1);
    screen_ = Screen::Office;  // so persist() captures the initial office state
    save_.data().officePan = player_.pan();
    persist();
  }
  night_.setRunning(false);  // v0.1: the full 00h-06h loop is not enabled yet
  power_.reset();
  lucidity_.reset();
  enemies_.resetAll();
  screen_ = Screen::Office;
  modal_ = Modal::None;
  pointerDown_ = false;
  panningScene_ = false;
  pressedButtonId_.clear();
  activeSliderId_.clear();
  hoveredId_.clear();
  readerDrag_ = false;
  closingModal_ = Modal::None;
  closingModalAnim_ = 0.0f;
  applyKeepAwake();
  fade_ = 0.4f;
  audio_.playAmbience("amb_office");
  rebuildButtons();
}

// Called when the graphics device was recreated (for example Android
// backgrounding the app and losing the EGL context): every GPU texture owned
// by the game is rebuilt. The SDL_Texture objects themselves are still valid
// handles (SDL keeps them in the renderer list), so destroying and reloading
// them here is safe.
void Game::reloadGraphicsResources() {
  SDL_Log("HOTEL: dispositivo grafico recriado; recarregando texturas");
  fontSerif_.clearCache();
  fontBody_.clearCache();
  fontSemi_.clearCache();
  auto reload = [this](SDL_Texture*& tex, const char* path) {
    if (tex) SDL_DestroyTexture(tex);
    tex = nullptr;
    tex = gfx_.loadBmpTexture(path);
  };
  reload(titleBg_, "backgrounds/title.bmp");
  reload(officeBg_, "backgrounds/office_reception.bmp");
  titleBgMissing_ = titleBg_ == nullptr;
  officeBgMissing_ = officeBg_ == nullptr;
  const CharacterInfo* profiles[4] = {&enemies_.elias().info(), &enemies_.helena().info(), &enemies_.artur().info(),
                                      &enemies_.guest().info()};
  for (int i = 0; i < 4; i++) {
    reload(portraits_[static_cast<size_t>(i)], profiles[i]->assetPath.c_str());
  }
}

void Game::openModal(Modal modal) {
  toastTimer_ = 0.0f;
  toastText_.clear();
  if (screen_ != Screen::Office || modal_ != Modal::None) return;
  if (modal == Modal::Phone) reader_.setPages(phoneHistoryPages());
  else if (modal == Modal::GuestBook) reader_.setPages(guestBookPages());
  if (modal == Modal::Phone || modal == Modal::GuestBook) reader_.reset();
  modal_ = modal;
  modalAnim_ = 0.0f;
  closingModal_ = Modal::None;
  closingModalAnim_ = 0.0f;
  pressedButtonId_.clear();
  activeSliderId_.clear();
  pointerDown_ = false;
  panningScene_ = false;
  readerDrag_ = false;
  hoveredId_.clear();
  rebuildButtons();
}

void Game::closeModal() {
  closingModal_ = modal_;
  closingModalAnim_ = 1.0f;
  modal_ = Modal::None;
  modalAnim_ = 1.0f;
  pressedButtonId_.clear();
  activeSliderId_.clear();
  readerDrag_ = false;
  hoveredId_.clear();
  rebuildButtons();
}

void Game::onButtonClicked(const std::string& id) {
  auto buttonExists = [&](const std::string& bid) { return findButton(bid) != nullptr; };
  (void)buttonExists;

  if (id == "title.start") {
    enterOffice(false);
  } else if (id == "title.continue") {
    if (save_.hasSaveOnDisk() && save_.data().hasProgress) enterOffice(true);
  } else if (id == "title.settings") {
    goSettings();
  } else if (id == "title.about") {
    goAbout();
  } else if (id == "settings.back") {
    persist();
    goTitle();
  } else if (id == "settings.defaults") {
    settings_.reset();
    applySettings(false);
    persist();
    showToast("Configurações restauradas para o padrão.");
    rebuildButtons();
  } else if (id == "settings.quality.low") {
    settings_.quality = 0;
    applySettings(false);
    persist();
    rebuildButtons();
    showToast("Qualidade gráfica: Baixo.");
  } else if (id == "settings.quality.high") {
    settings_.quality = 1;
    applySettings(false);
    persist();
    rebuildButtons();
    showToast("Qualidade gráfica: Alto.");
  } else if (id == "settings.vignette" || id == "settings.grain" || id == "settings.keepAwake") {
    if (id == "settings.vignette") settings_.vignette = settings_.vignette ? 0 : 1;
    else if (id == "settings.grain") settings_.grain = settings_.grain ? 0 : 1;
    else settings_.keepAwake = settings_.keepAwake ? 0 : 1;
    applySettings(false);
    persist();
    rebuildButtons();
    if (settings_.quality == 0 && id != "settings.keepAwake") {
      showToast("Qualidade “Baixo” mantém vinheta e granulação desligadas.");
    }
  } else if (id == "settings.fullscreen") {
#ifndef HOTEL_ANDROID_APP
    settings_.fullscreen = !settings_.fullscreen;
    applySettings(false);
    persist();
    rebuildButtons();
#else
    showToast("No Android a tela cheia é sempre mantida pelo sistema.");
#endif
  } else if (id == "about.back") {
    goTitle();
  } else if (id == "office.menu") {
    openModal(Modal::Pause);
  } else if (id == "office.pan.left") {
    player_.nudge(-320.0f);
  } else if (id == "office.pan.right") {
    player_.nudge(320.0f);
  } else if (id == "hotspot.phone") {
    openModal(Modal::Phone);
    audio_.playSound("phone_ring", 0.8f);
  } else if (id == "hotspot.book") {
    openModal(Modal::GuestBook);
    audio_.playSound("paper_open", 0.85f);
  } else if (id == "hotspot.monitor") {
    openModal(Modal::Monitor);
    audio_.playSound("monitor_on", 0.7f);
    audio_.playSound("static_burst", 0.35f);
  } else if (id == "modal.reader.prev" || id == "modal.reader.next") {
    const bool changed = (id == "modal.reader.next") ? reader_.next() : reader_.prev();
    if (changed) {
      audio_.playSound("paper_open", 0.65f);
      rebuildButtons();
    }
  } else if (id == "modal.close") {
    closeModal();
    audio_.playSound("ui_back", 0.7f);
  } else if (id == "modal.pause.continue") {
    closeModal();
    audio_.playSound("ui_back", 0.7f);
  } else if (id == "modal.pause.exit") {
    save_.data().officePan = player_.pan();
    persist();
    closeModal();
    goTitle();
  } else {
    SDL_Log("HOTEL: botao sem acao: %s", id.c_str());
  }
}

void Game::handleBack() {
  if (modal_ != Modal::None) {
    if (modal_ == Modal::Pause) {
      save_.data().officePan = player_.pan();
    }
    closeModal();
    audio_.playSound("ui_back", 0.7f);
  } else if (screen_ == Screen::Office) {
    openModal(Modal::Pause);
  } else if (screen_ == Screen::Settings) {
    persist();
    goTitle();
  } else if (screen_ == Screen::About) {
    goTitle();
  } else {
    running_ = false;
  }
}

// ===========================================================================
// Input
// ===========================================================================

bool Game::toLogical(float windowX, float windowY, float& logicalX, float& logicalY) const {
  if (!gfx_.renderer()) return false;
  // SDL2: SDL_RenderWindowToLogical returns void and always writes both outputs.
  SDL_RenderWindowToLogical(gfx_.renderer(), static_cast<int>(std::lround(windowX)), static_cast<int>(std::lround(windowY)),
                            &logicalX, &logicalY);
  return true;
}

void Game::handleEvent(const SDL_Event& e) {
  switch (e.type) {
    case SDL_QUIT:
      running_ = false;
      break;
    case SDL_APP_WILLENTERBACKGROUND:
      if (screen_ == Screen::Office) {
        save_.data().officePan = player_.pan();
        persist();
      }
      break;
    case SDL_APP_DIDENTERFOREGROUND:
      applyKeepAwake();
      break;
    case SDL_RENDER_DEVICE_RESET:
    case SDL_RENDER_TARGETS_RESET:
      reloadGraphicsResources();
      break;
    case SDL_KEYDOWN: {
      const SDL_Keycode key = e.key.keysym.sym;
      if ((modal_ == Modal::Phone || modal_ == Modal::GuestBook) && reader_.handleKey(key)) {
        audio_.playSound("paper_open", 0.6f);
        break;
      }
      if (key == SDLK_ESCAPE || key == SDLK_AC_BACK) {
        handleBack();
      } else if (key == SDLK_F11) {
#ifndef HOTEL_ANDROID_APP
        if (screen_ == Screen::Settings) {
          settings_.fullscreen = !settings_.fullscreen;
          applySettings(false);
          persist();
          rebuildButtons();
        } else if (screen_ != Screen::Office) {
          settings_.fullscreen = !settings_.fullscreen;
          applySettings(false);
          persist();
        }
#endif
      }
      break;
    }
    case SDL_MOUSEMOTION: {
      if (e.motion.which == SDL_TOUCH_MOUSEID) break;
      float lx = 0.0f, ly = 0.0f;
      toLogical(static_cast<float>(e.motion.x), static_cast<float>(e.motion.y), lx, ly);
      if (!pointerDown_) pointerFromTouch_ = false;
      pointerMove(lx, ly);
      break;
    }
    case SDL_MOUSEBUTTONDOWN: {
      if (e.button.button != SDL_BUTTON_LEFT) break;
      if (e.button.which == SDL_TOUCH_MOUSEID) break;
      float lx = 0.0f, ly = 0.0f;
      toLogical(static_cast<float>(e.button.x), static_cast<float>(e.button.y), lx, ly);
      pointerDown(lx, ly, false);
      break;
    }
    case SDL_MOUSEBUTTONUP: {
      if (e.button.button != SDL_BUTTON_LEFT) break;
      if (e.button.which == SDL_TOUCH_MOUSEID) break;
      float lx = 0.0f, ly = 0.0f;
      toLogical(static_cast<float>(e.button.x), static_cast<float>(e.button.y), lx, ly);
      pointerUp(lx, ly);
      break;
    }
    case SDL_MOUSEWHEEL: {
      if (screen_ == Screen::Office && modal_ == Modal::None) {
        player_.nudge(static_cast<float>(e.wheel.y) * 140.0f);
      }
      break;
    }
    case SDL_FINGERDOWN:
    case SDL_FINGERMOTION:
    case SDL_FINGERUP: {
      int ww = kLogicalWidth, wh = kLogicalHeight;
      SDL_GetWindowSize(window_, &ww, &wh);
      float lx = 0.0f, ly = 0.0f;
      toLogical(e.tfinger.x * static_cast<float>(ww), e.tfinger.y * static_cast<float>(wh), lx, ly);
      if (e.type == SDL_FINGERDOWN) pointerDown(lx, ly, true);
      else if (e.type == SDL_FINGERMOTION) pointerMove(lx, ly);
      else pointerUp(lx, ly);
      break;
    }
    default:
      break;
  }
}

int Game::buttonIndexAt(float x, float y) const {
  for (int i = static_cast<int>(buttons_.size()) - 1; i >= 0; i--) {
    const UIButton& b = buttons_[static_cast<size_t>(i)];
    if (screen_ == Screen::Office && modal_ != Modal::None && b.id.rfind("modal.", 0) != 0) continue;
    if (b.rect.contains(x, y)) return i;
  }
  return -1;
}

Game::UIButton* Game::findButton(const std::string& id) {
  for (auto& b : buttons_) {
    if (b.id == id) return &b;
  }
  return nullptr;
}

void Game::setSliderFromX(const std::string& id, float x) {
  UIButton* b = findButton(id);
  if (!b) return;
  const Rect track = sliderTrackRect(b->rect);
  const float t = clampf((x - track.x) / std::max(1.0f, track.w), 0.0f, 1.0f);
  const int value = sliderValueFromFraction(id, t);
  if (id == "settings.master") settings_.master = value;
  else if (id == "settings.ambience") settings_.ambience = value;
  else if (id == "settings.sfx") settings_.sfx = value;
  else if (id == "settings.drag") settings_.drag = value;
  applySettings(false);
  b->value = value;
  markSaveDirty();
}

void Game::pointerDown(float x, float y, bool fromTouch) {
  pointerDown_ = true;
  pointerFromTouch_ = fromTouch;
  downX_ = lastX_ = x;
  downY_ = lastY_ = y;
  dragDistance_ = 0.0f;
  panningScene_ = false;
  readerDrag_ = false;
  readerDragDx_ = 0.0f;

  const int idx = buttonIndexAt(x, y);
  if (idx >= 0) {
    UIButton& b = buttons_[static_cast<size_t>(idx)];
    hoveredId_ = b.id;
    if (!b.enabled) {
      pressedButtonId_.clear();
      return;
    }
    pressedButtonId_ = b.id;
    if (b.kind == ButtonKind::Slider) {
      activeSliderId_ = b.id;
      setSliderFromX(b.id, x);
      audio_.playSound(fromTouch ? "ui_press" : "ui_click", 0.55f);
    } else {
      // Pressed state + feedback sound already on pointer-down; the action
      // itself only fires on pointer-up inside the same button.
      const char* clip = (b.kind == ButtonKind::Arrow || b.kind == ButtonKind::Ghost) ? "ui_back" :
                         (fromTouch ? "ui_press" : "ui_click");
      audio_.playSound(clip, b.kind == ButtonKind::Hotspot ? 0.8f : 0.7f);
    }
    return;
  }
  if (screen_ == Screen::Office && modal_ != Modal::None) {
    // Horizontal drag flips pages in a document reader (guest book / phone).
    if ((modal_ == Modal::Phone || modal_ == Modal::GuestBook) && kReaderPanel.contains(x, y)) {
      readerDrag_ = true;
      readerDownX_ = x;
      readerDownY_ = y;
      pressedButtonId_.clear();
      hoveredId_.clear();
    }
    return;
  }
  if (screen_ == Screen::Office && modal_ == Modal::None) {
    panningScene_ = true;
    player_.beginDrag(x);
    hoveredId_.clear();
  }
}

void Game::pointerMove(float x, float y) {
  const float step = std::sqrt((x - lastX_) * (x - lastX_) + (y - lastY_) * (y - lastY_));
  lastX_ = x;
  lastY_ = y;

  if (!pointerDown_) {
    if (pointerFromTouch_) {
      hoveredId_.clear();
    } else {
      const int idx = buttonIndexAt(x, y);
      hoveredId_ = (idx >= 0 && buttons_[static_cast<size_t>(idx)].enabled) ? buttons_[static_cast<size_t>(idx)].id : std::string();
    }
    return;
  }

  if (!activeSliderId_.empty()) {
    setSliderFromX(activeSliderId_, x);
    return;
  }
  if (readerDrag_) {
    readerDragDx_ = x - readerDownX_;
    return;
  }
  if (panningScene_) {
    dragDistance_ += step;
    player_.dragTo(x);
    hoveredId_.clear();
    return;
  }
  if (!pressedButtonId_.empty()) {
    hoveredId_ = (buttonIndexAt(x, y) == buttonIndexAt(downX_, downY_)) ? pressedButtonId_ : std::string();
  }
}

void Game::pointerUp(float x, float y) {
  if (!pointerDown_) return;
  pointerDown_ = false;
  if (pointerFromTouch_) hoveredId_.clear();

  if (!activeSliderId_.empty()) {
    activeSliderId_.clear();
    pressedButtonId_.clear();
    panningScene_ = false;
    persist();
    return;
  }
  if (readerDrag_) {
    readerDrag_ = false;
    const bool mostlyHorizontal = std::fabs(readerDragDx_) > std::fabs(y - readerDownY_);
    if (mostlyHorizontal && std::fabs(readerDragDx_) >= 60.0f) {
      const bool changed = (readerDragDx_ < 0.0f) ? reader_.next() : reader_.prev();
      if (changed) audio_.playSound("paper_open", 0.65f);
      rebuildButtons();
    }
    readerDragDx_ = 0.0f;
    return;
  }
  if (panningScene_) {
    panningScene_ = false;
    player_.endDrag();
    pressedButtonId_.clear();
    return;
  }

  const std::string id = pressedButtonId_;
  pressedButtonId_.clear();
  if (id.empty()) return;
  int idx = buttonIndexAt(x, y);
  if (idx < 0) {
    // Touch slop: accept release slightly outside the pressed button.
    const UIButton* pressed = findButton(id);
    if (pressed && pressed->enabled) {
      const float slop = pointerFromTouch_ ? 18.0f : 6.0f;
      Rect expanded{pressed->rect.x - slop, pressed->rect.y - slop, pressed->rect.w + slop * 2.0f, pressed->rect.h + slop * 2.0f};
      if (expanded.contains(x, y)) idx = buttonIndexAt(pressed->rect.x + pressed->rect.w * 0.5f, pressed->rect.y + pressed->rect.h * 0.5f);
    }
  }
  if (idx < 0) return;
  UIButton& b = buttons_[static_cast<size_t>(idx)];
  if (b.id != id || !b.enabled) return;
  onButtonClicked(id);
}

// ===========================================================================
// UI construction
// ===========================================================================

void Game::addButton(const std::string& id, const std::string& label, const Rect& rect, ButtonKind kind, bool enabled,
                     bool active, int value) {
  UIButton b;
  b.id = id;
  b.label = label;
  b.rect = rect;
  b.kind = kind;
  b.enabled = enabled;
  b.active = active;
  b.value = value;
  buttons_.push_back(b);
}

void Game::rebuildButtons() {
  buttons_.clear();
  if (screen_ == Screen::Title) {
    addButton("title.start", "Iniciar Plantão", Rect{88.0f, 408.0f, 360.0f, 52.0f}, ButtonKind::Primary);
    const bool canContinue = save_.hasSaveOnDisk() && save_.data().hasProgress;
    addButton("title.continue", "Continuar", Rect{88.0f, 468.0f, 360.0f, 52.0f}, ButtonKind::Secondary, canContinue);
    addButton("title.settings", "Configurações", Rect{88.0f, 528.0f, 360.0f, 52.0f}, ButtonKind::Secondary);
    addButton("title.about", "Sobre", Rect{88.0f, 588.0f, 360.0f, 52.0f}, ButtonKind::Secondary);
  } else if (screen_ == Screen::Settings) {
    addButton("settings.master", "Volume geral", Rect{112.0f, 146.0f, 1056.0f, 46.0f}, ButtonKind::Slider, true, false,
              settings_.master);
    addButton("settings.ambience", "Volume ambiente", Rect{112.0f, 196.0f, 1056.0f, 46.0f}, ButtonKind::Slider, true, false,
              settings_.ambience);
    addButton("settings.sfx", "Volume efeitos", Rect{112.0f, 246.0f, 1056.0f, 46.0f}, ButtonKind::Slider, true, false,
              settings_.sfx);
    addButton("settings.drag", "Sensibilidade do arrasto", Rect{112.0f, 296.0f, 1056.0f, 46.0f}, ButtonKind::Slider, true,
              false, settings_.drag);
    addButton("settings.quality.low", "Baixo", Rect{836.0f, 360.0f, 154.0f, 42.0f}, ButtonKind::Choice, true,
              settings_.quality == 0);
    addButton("settings.quality.high", "Alto", Rect{1000.0f, 360.0f, 154.0f, 42.0f}, ButtonKind::Choice, true,
              settings_.quality == 1);
    addButton("settings.vignette", settings_.vignette ? "Ligada" : "Desligada", Rect{1000.0f, 418.0f, 154.0f, 42.0f},
              ButtonKind::Toggle, true, settings_.vignette != 0);
    addButton("settings.grain", settings_.grain ? "Ligada" : "Desligada", Rect{1000.0f, 464.0f, 154.0f, 42.0f},
              ButtonKind::Toggle, true, settings_.grain != 0);
    addButton("settings.keepAwake", settings_.keepAwake ? "Ligada" : "Desligada", Rect{1000.0f, 510.0f, 154.0f, 42.0f},
              ButtonKind::Toggle, true, settings_.keepAwake != 0);
#ifdef HOTEL_ANDROID_APP
    const bool fsEnabled = false;
#else
    const bool fsEnabled = true;
#endif
    const bool fs = fullscreenEffective();
    addButton("settings.fullscreen", fs ? "Ativada" : "Desativada", Rect{1000.0f, 556.0f, 154.0f, 42.0f},
              ButtonKind::Choice, fsEnabled, fs);
    addButton("settings.defaults", "Restaurar padrões", Rect{88.0f, 638.0f, 330.0f, 48.0f}, ButtonKind::Ghost);
    addButton("settings.back", "Voltar", Rect{948.0f, 638.0f, 244.0f, 48.0f}, ButtonKind::Primary);
  } else if (screen_ == Screen::About) {
    addButton("about.back", "Voltar", Rect{88.0f, 640.0f, 252.0f, 52.0f}, ButtonKind::Secondary);
  } else if (screen_ == Screen::Office) {
    // Base office controls are always built. Buttons that start with "modal."
    // are only hit-tested while a modal is open (see buttonIndexAt).
    addButton("office.menu", "Menu", Rect{1128.0f, 18.0f, 124.0f, 48.0f}, ButtonKind::Ghost);
    addButton("office.pan.left", "<", Rect{24.0f, 650.0f, 60.0f, 48.0f}, ButtonKind::Arrow);
    addButton("office.pan.right", ">", Rect{94.0f, 650.0f, 60.0f, 48.0f}, ButtonKind::Arrow);
    if (modal_ == Modal::None) {
      for (const auto& h : hotspots_) {
        const Rect r = hotspotScreenRect(h.panoRect);
        addButton(h.id, h.label, r, ButtonKind::Hotspot, r.x + r.w > 0.0f && r.x < kLogicalWidth);
      }
    } else if (modal_ == Modal::Phone || modal_ == Modal::GuestBook || modal_ == Modal::Monitor) {
      if (modal_ == Modal::Phone || modal_ == Modal::GuestBook) {
        addButton("modal.reader.prev", "< Anterior", Rect{250.0f, 628.0f, 190.0f, 46.0f}, ButtonKind::Arrow,
                  reader_.canPrev());
        addButton("modal.reader.next", "Próxima >", Rect{840.0f, 628.0f, 190.0f, 46.0f}, ButtonKind::Arrow,
                  reader_.canNext());
      }
      std::string label = "Fechar";
      if (modal_ == Modal::Phone) label = "Desligar";
      else if (modal_ == Modal::GuestBook) label = "Fechar livro";
      else if (modal_ == Modal::Monitor) label = "Desligar monitor";
      addButton("modal.close", label, Rect{470.0f, 628.0f, 340.0f, 46.0f}, ButtonKind::Primary);
    } else if (modal_ == Modal::Pause) {
      addButton("modal.pause.continue", "Continuar no escritório", Rect{390.0f, 386.0f, 500.0f, 50.0f}, ButtonKind::Primary);
      addButton("modal.pause.exit", "Salvar e voltar ao título", Rect{390.0f, 448.0f, 500.0f, 50.0f},
                ButtonKind::Secondary);
    }
  }
}

Rect Game::hotspotScreenRect(const Rect& panoRect) const {
  const float pan = player_.pan();
  return Rect{panoRect.x - pan, panoRect.y, panoRect.w, panoRect.h};
}

// ===========================================================================
// Text helpers
// ===========================================================================

void Game::drawText(Font& font, const std::string& text, float x, float y, float scale, const Color& color, TextAlign align,
                    float maxWidth, float lineGap, bool shadow) {
  if (!font.loaded()) return;
  if (shadow) font.draw(gfx_, text, x + 2.0f, y + 2.0f, scale, rgba(0, 0, 0, 170), align, maxWidth, lineGap);
  font.draw(gfx_, text, x, y, scale, color, align, maxWidth, lineGap);
}

void Game::drawTextVC(Font& font, const std::string& text, float x, float centerY, float scale, const Color& color,
                      TextAlign align, bool shadow) {
  if (!font.loaded()) return;
  const float y = centerY - static_cast<float>(font.lineHeight()) * scale * 0.5f;
  drawText(font, text, x, y, scale, color, align, 0.0f, 4.0f, shadow);
}

void Game::drawParagraph(Font& font, const std::string& text, float x, float y, float scale, const Color& color,
                         float maxWidth, float lineGap, bool shadow) {
  drawText(font, text, x, y, scale, color, TextAlign::Left, maxWidth, lineGap, shadow);
}

float Game::paragraphHeight(Font& font, const std::string& text, float scale, float maxWidth, float lineGap) const {
  if (!font.loaded()) return 0.0f;
  return font.measureHeight(text, scale, maxWidth, lineGap);
}

// ===========================================================================
// Drawing: shared primitives
// ===========================================================================

void Game::drawPostFx(float vignette, float grain) {
  if (settings_.quality <= 0) return;  // "Baixo" tem precedência sobre os dois toggles
  if (postFxVignetteEnabled()) gfx_.drawVignette(vignette);
  if (postFxGrainEnabled() && grain > 0.0f) gfx_.drawGrain(grain, time_ * 18.0f, false);
}

void Game::drawButton(const UIButton& b) {
  if (b.kind == ButtonKind::Hotspot) {
    drawHotspot(b);
    return;
  }
  const bool inModal = b.id.rfind("modal.", 0) == 0 && modal_ != Modal::None;
  Rect r = inModal ? modalTransformRect(b.rect) : b.rect;
  const bool hovered = hoveredId_ == b.id;
  const bool pressed = pressedButtonId_ == b.id && pointerDown_;
  const bool sliderActive = activeSliderId_ == b.id;
  if (pressed && b.enabled && b.kind != ButtonKind::Slider) r = r.offset(1.5f, 2.5f);
  auto mc = [&](const Color& c) { return inModal ? modalFade(c) : c; };

  if (b.kind == ButtonKind::Slider) {
    const Rect track = sliderTrackRect(r);
    if (hovered || sliderActive) gfx_.fillRect(r, mc(rgba(255, 255, 255, 11)));
    if (pressed) gfx_.drawRect(r, mc(withAlpha(palette::GoldBright, 75)), 1.0f);
    const Color labelColor = b.enabled ? palette::Cream : palette::CreamDim;
    drawTextVC(fontSemi_, b.label, r.x + 18.0f, r.y + r.h * 0.5f, 0.44f, mc(labelColor), TextAlign::Left, false);
    gfx_.fillRect(track, mc(rgba(255, 255, 255, 34)));
    const float t = sliderFraction(b.id, b.value);
    gfx_.fillRect(Rect{track.x, track.y, track.w * t, track.h}, mc(palette::Gold));
    const float hx = track.x + track.w * t;
    const Color handle = sliderActive ? palette::GoldBright : (hovered ? palette::GoldBright : palette::Gold);
    const Rect handleRect{hx - 11.0f, track.y + track.h * 0.5f - 15.0f, 22.0f, 30.0f};
    gfx_.fillRect(handleRect.offset(2.0f, 3.0f), mc(rgba(0, 0, 0, 120)));
    gfx_.fillRect(handleRect, mc(handle));
    if (pressed || sliderActive) gfx_.drawRect(handleRect.inset(-2.0f), mc(withAlpha(palette::GoldBright, 160)), 1.5f);
    gfx_.drawRect(handleRect, mc(rgba(40, 24, 12, 180)), 1.0f);
    gfx_.fillRect(Rect{hx - 1.0f, handleRect.y + 6.0f, 2.0f, 18.0f}, mc(rgba(40, 24, 12, 130)));
    gfx_.fillRect(Rect{track.x, track.y - 9.0f, 1.0f, 26.0f}, mc(withAlpha(palette::Gold, 70)));
    gfx_.fillRect(Rect{track.x + track.w - 1.0f, track.y - 9.0f, 1.0f, 26.0f}, mc(withAlpha(palette::Gold, 70)));
    const std::string pct = std::to_string(b.value) + "%";
    drawTextVC(fontSemi_, pct, r.x + r.w - 18.0f, r.y + r.h * 0.5f, 0.42f, mc(palette::Gold), TextAlign::Right, false);
    return;
  }

  if (b.kind == ButtonKind::Primary) {
    Color fill = palette::Gold;
    Color text = palette::Ink;
    if (hovered) fill = palette::GoldBright;
    if (pressed) {
      fill = rgb(196, 148, 74);
      text = palette::Ink;
    }
    gfx_.fillRect(r.offset(3.0f, 4.0f), mc(rgba(0, 0, 0, 110)));
    if (!b.enabled) {
      gfx_.fillRect(r, mc(rgba(70, 62, 54, 200)));
      gfx_.drawRect(r, mc(rgba(140, 126, 108, 110)), 1.0f);
      drawTextVC(fontSemi_, b.label, r.x + r.w * 0.5f, r.y + r.h * 0.5f, 0.48f, mc(rgba(180, 170, 154, 140)),
                 TextAlign::Center);
      return;
    }
    gfx_.fillRect(r, mc(fill));
    gfx_.drawRect(r, mc(hovered ? palette::Cream : withAlpha(palette::GoldBright, 190)), hovered ? 2.0f : 1.0f);
    gfx_.fillRect(Rect{r.x + 3.0f, r.y + 3.0f, r.w - 6.0f, 2.0f}, mc(rgba(255, 245, 215, 90)));
    drawTextVC(fontSemi_, b.label, r.x + r.w * 0.5f, r.y + r.h * 0.5f, 0.48f, mc(text), TextAlign::Center);
    return;
  }

  if (b.kind == ButtonKind::Choice || b.kind == ButtonKind::Toggle) {
    Color fill = rgba(10, 8, 9, 225);
    Color border = withAlpha(palette::Gold, 110);
    Color text = palette::Cream;
    if (b.active) {
      fill = palette::Gold;
      border = palette::GoldBright;
      text = palette::Ink;
    }
    if (!b.enabled) {
      fill = b.active ? rgba(92, 72, 42, 230) : rgba(22, 18, 18, 150);
      border = withAlpha(palette::Gold, b.active ? 110 : 60);
      text = b.active ? rgba(244, 222, 176, 200) : rgba(168, 154, 132, 130);
    } else if (hovered && !b.active) {
      fill = rgba(54, 34, 24, 235);
      border = palette::GoldBright;
      text = palette::GoldBright;
    } else if (pressed) {
      fill = b.active ? palette::GoldBright : rgba(82, 54, 32, 240);
    }
    if (b.enabled || b.active) gfx_.fillRect(r.offset(2.0f, 3.0f), mc(rgba(0, 0, 0, 90)));
    gfx_.fillRect(r, mc(fill));
    if (hovered && b.enabled) gfx_.drawRect(r.inset(-2.0f), mc(withAlpha(palette::GoldBright, 120)), 1.0f);
    gfx_.drawRect(r, mc(border), 1.5f);
    if (b.kind == ButtonKind::Toggle) {
      // Small on/off pip on the left of the state word.
      const Rect pip{r.x + 14.0f, r.y + r.h * 0.5f - 6.0f, 12.0f, 12.0f};
      gfx_.fillRect(pip, mc(b.active ? palette::Cream : rgba(120, 106, 90, 160)));
      gfx_.drawRect(pip, mc(b.active ? palette::Ink : withAlpha(palette::Gold, 90)), 1.0f);
      drawTextVC(fontSemi_, b.label, r.x + r.w * 0.5f + 8.0f, r.y + r.h * 0.5f, 0.40f, mc(text), TextAlign::Center);
    } else {
      drawTextVC(fontSemi_, b.label, r.x + r.w * 0.5f, r.y + r.h * 0.5f, 0.44f, mc(text), TextAlign::Center);
    }
    return;
  }

  if (b.kind == ButtonKind::Ghost) {
    Color fill = rgba(8, 6, 7, 130);
    Color border = withAlpha(palette::Gold, 90);
    Color text = palette::CreamDim;
    if (!b.enabled) {
      border = rgba(140, 126, 108, 55);
      text = rgba(160, 148, 128, 100);
    } else if (hovered) {
      fill = rgba(48, 32, 22, 200);
      border = palette::GoldBright;
      text = palette::Cream;
    } else if (pressed) {
      fill = rgba(78, 52, 30, 215);
      text = palette::GoldBright;
    }
    gfx_.fillRect(r, mc(fill));
    gfx_.drawRect(r, mc(hovered ? palette::GoldBright : border), hovered ? 1.5f : 1.0f);
    drawTextVC(fontSemi_, b.label, r.x + r.w * 0.5f, r.y + r.h * 0.5f, 0.44f, mc(text), TextAlign::Center);
    return;
  }

  if (b.kind == ButtonKind::Arrow) {
    Color fill = rgba(9, 7, 8, 190);
    Color border = withAlpha(palette::Gold, 140);
    Color text = palette::Cream;
    if (hovered) {
      fill = rgba(58, 38, 22, 225);
      border = palette::GoldBright;
      text = palette::GoldBright;
    } else if (pressed) {
      fill = rgba(96, 64, 34, 235);
    }
    if (!b.enabled) {
      fill = rgba(9, 7, 8, 100);
      border = rgba(140, 126, 108, 60);
      text = rgba(160, 148, 128, 100);
    }
    gfx_.fillRect(r.offset(2.0f, 3.0f), mc(rgba(0, 0, 0, 100)));
    gfx_.fillRect(r, mc(fill));
    gfx_.drawRect(r, mc(border), 1.5f);
    drawTextVC(fontSemi_, b.label, r.x + r.w * 0.5f, r.y + r.h * 0.5f + 1.0f,
               b.label.size() <= 2 ? 0.72f : 0.40f, mc(text), TextAlign::Center);
    return;
  }

  // Secondary (default)
  Color fill = rgba(12, 9, 10, 215);
  Color border = withAlpha(palette::Gold, 135);
  Color text = palette::Cream;
  if (!b.enabled) {
    fill = rgba(18, 14, 15, 165);
    border = rgba(150, 134, 112, 70);
    text = rgba(168, 154, 132, 135);
  } else if (hovered) {
    fill = rgba(50, 32, 22, 235);
    border = palette::GoldBright;
    text = palette::GoldBright;
  } else if (pressed) {
    fill = rgba(84, 56, 32, 240);
    text = palette::GoldBright;
  }
  gfx_.fillRect(r.offset(3.0f, 4.0f), mc(rgba(0, 0, 0, 105)));
  gfx_.fillRect(r, mc(fill));
  gfx_.drawRect(r, mc(hovered ? palette::GoldBright : border), hovered ? 2.0f : 1.5f);
  gfx_.drawRect(r.inset(5.0f), mc(withAlpha(border, b.enabled ? 50 : 25)), 1.0f);
  drawTextVC(fontSemi_, b.label, r.x + r.w * 0.5f, r.y + r.h * 0.5f, 0.48f, mc(text), TextAlign::Center);
}

void Game::drawHotspot(const UIButton& b) {
  const Rect r = b.rect;
  const float phase = static_cast<float>(b.id.size()) * 0.7f;
  const float pulse = 0.5f + 0.5f * std::sin(time_ * 2.5f + phase);
  const bool hovered = hoveredId_ == b.id;
  const bool pressed = pressedButtonId_ == b.id && pointerDown_;
  const int alpha = b.enabled ? static_cast<int>(85 + pulse * 85 + (hovered ? 55 : 0) + (pressed ? 45 : 0)) : 55;
  const Color border = withAlpha(palette::GoldBright, alpha);
  const Rect hr = pressed ? r.offset(2.0f, 3.0f) : r;
  gfx_.fillRect(hr, rgba(244, 208, 138,
                         b.enabled ? 12 + static_cast<int>(pulse * 10) + (hovered ? 16 : 0) + (pressed ? 26 : 0) : 6));
  gfx_.drawRect(hr, border, (hovered || pressed) ? (pressed ? 3.0f : 2.5f) : 1.5f);
  gfx_.drawRect(r.inset(5.0f), withAlpha(palette::Gold, alpha / 3), 1.0f);
  // Corner brackets give the hotspots an old viewfinder feel.
  const float len = 16.0f;
  const Color corner = withAlpha(palette::GoldBright, std::min(255, alpha + 45));
  gfx_.fillRect(Rect{r.x - 2.0f, r.y - 2.0f, len, 3.0f}, corner);
  gfx_.fillRect(Rect{r.x - 2.0f, r.y - 2.0f, 3.0f, len}, corner);
  gfx_.fillRect(Rect{r.x + r.w - len + 2.0f, r.y - 2.0f, len, 3.0f}, corner);
  gfx_.fillRect(Rect{r.x + r.w - 1.0f, r.y - 2.0f, 3.0f, len}, corner);
  gfx_.fillRect(Rect{r.x - 2.0f, r.y + r.h - 1.0f, len, 3.0f}, corner);
  gfx_.fillRect(Rect{r.x - 2.0f, r.y + r.h - len + 2.0f, 3.0f, len}, corner);
  gfx_.fillRect(Rect{r.x + r.w - len + 2.0f, r.y + r.h - 1.0f, len, 3.0f}, corner);
  gfx_.fillRect(Rect{r.x + r.w - 1.0f, r.y + r.h - len + 2.0f, 3.0f, len}, corner);

  if (!b.enabled) return;
  const float scale = 0.36f;
  const float textW = fontSemi_.measureWidth(b.label, scale);
  const float chipW = textW + 28.0f;
  const float chipH = 31.0f;
  const float chipX = clampf(r.x + r.w * 0.5f - chipW * 0.5f, 10.0f, static_cast<float>(kLogicalWidth) - chipW - 10.0f);
  const float chipY = r.y + r.h + 5.0f;
  const Rect chip{chipX, chipY, chipW, chipH};
  gfx_.fillRect(chip.offset(2.0f, 3.0f), rgba(0, 0, 0, 90));
  gfx_.fillRect(chip, rgba(9, 7, 8, hovered ? 235 : 205));
  gfx_.drawRect(chip, hovered ? palette::GoldBright : withAlpha(palette::Gold, 120), 1.0f);
  drawTextVC(fontSemi_, b.label, chipX + chipW * 0.5f, chipY + chipH * 0.5f, scale,
             hovered ? palette::GoldBright : palette::Cream, TextAlign::Center, false);
}

void Game::drawRibbonHeader(const std::string& kicker, const std::string& title) {
  drawText(fontSemi_, kicker, 88.0f, 26.0f, 0.36f, palette::Gold, TextAlign::Left, 0.0f, 4.0f, true);
  drawText(fontSerif_, title, 86.0f, 46.0f, 0.9f, palette::Cream, TextAlign::Left, 0.0f, 4.0f, true);
}

// ===========================================================================
// Drawing: title
// ===========================================================================

void Game::drawTitle() {
  gfx_.clear(rgb(10, 7, 10));
  if (titleBg_) {
    gfx_.drawTexture(titleBg_, Rect{0.0f, 0.0f, static_cast<float>(kLogicalWidth), static_cast<float>(kLogicalHeight)});
  } else {
    gfx_.fillRect(Rect{0.0f, 0.0f, 1280.0f, 720.0f}, rgb(18, 10, 14));
    gfx_.fillRect(Rect{700.0f, 120.0f, 420.0f, 560.0f}, rgb(32, 20, 24));
    gfx_.fillRect(Rect{820.0f, 60.0f, 180.0f, 120.0f}, rgb(42, 26, 30));
  }
  // Soft darkening over the left column keeps the title legible on any art.
  for (int i = 0; i < 8; i++) {
    const float x = static_cast<float>(i) * 80.0f;
    gfx_.fillRect(Rect{x, 0.0f, 80.0f, 720.0f}, rgba(5, 4, 6, 80 - i * 9));
  }
  const float grain = 0.030f + 0.008f * (0.5f + 0.5f * std::sin(time_ * 2.3f));
  drawPostFx(0.58f, grain);

  drawText(fontSemi_, "UM JOGO DE TERROR PSICOLÓGICO", 88.0f, 44.0f, 0.36f, palette::Gold, TextAlign::Left, 0.0f, 4.0f, true);
  drawText(fontSerif_, "HOTEL", 84.0f, 66.0f, 1.55f, palette::Cream, TextAlign::Left, 0.0f, 4.0f, true);
  drawText(fontSerif_, "VÉSPERA", 84.0f, 152.0f, 1.55f, palette::GoldBright, TextAlign::Left, 0.0f, 4.0f, true);
  gfx_.fillRect(Rect{88.0f, 280.0f, 132.0f, 3.0f}, palette::Gold);
  gfx_.fillRect(Rect{230.0f, 281.0f, 86.0f, 1.0f}, withAlpha(palette::Gold, 150));
  drawParagraph(fontBody_, "Toda noite tem um preço.\nSobreviva até as 06:00.", 88.0f, 298.0f, 0.55f, palette::CreamDim, 460.0f, 4.0f, true);

  // Decorative 3D wireframe (small rotating diamond) — subtle depth cue.
  {
    const float cx = 1020.0f;
    const float cy = 250.0f;
    const float s = 62.0f;
    const float a = time_ * 0.75f;
    const float b = time_ * 0.42f;
    struct V3 { float x,y,z; };
    const V3 pts[6] = {{0,-1.2f,0},{1,0,0},{0,0,1},{-1,0,0},{0,0,-1},{0,1.2f,0}};
    float px[6], py[6], pz[6];
    for (int i=0;i<6;i++) {
      float x=pts[i].x, y=pts[i].y, z=pts[i].z;
      float x1 = x*std::cos(a) - z*std::sin(a);
      float z1 = x*std::sin(a) + z*std::cos(a);
      float y1 = y*std::cos(b) - z1*std::sin(b);
      float z2 = y*std::sin(b) + z1*std::cos(b);
      const float p = 2.8f / (3.2f + z2);
      px[i]=cx + x1*s*p; py[i]=cy + y1*s*p; pz[i]=z2;
    }
    const int edges[12][2]={{0,1},{0,2},{0,3},{0,4},{5,1},{5,2},{5,3},{5,4},{1,2},{2,3},{3,4},{4,1}};
    for (auto &e : edges) {
      const float depth = (pz[e[0]] + pz[e[1]]) * 0.5f;
      const int alpha = static_cast<int>(clampf(95.0f + (depth + 1.0f) * 55.0f, 50.0f, 200.0f));
      gfx_.drawLine(px[e[0]], py[e[0]], px[e[1]], py[e[1]], withAlpha(palette::GoldBright, alpha), 1.5f);
    }
    for (int i=0;i<6;i++) {
      const int alpha = static_cast<int>(clampf(120.0f + (pz[i] + 1.0f) * 60.0f, 70.0f, 255.0f));
      gfx_.fillRect(Rect{px[i]-2.0f, py[i]-2.0f, 4.0f, 4.0f}, withAlpha(palette::Cream, alpha));
    }
    drawText(fontSemi_, "QUARTO 013", cx, cy + 96.0f, 0.30f, withAlpha(palette::Gold, 150), TextAlign::Center, 0.0f, 4.0f, true);
  }

  for (const auto& b : buttons_) drawButton(b);

  drawText(fontSemi_, "v0.2.0 Alpha · C++17 + SDL2 · Android", 88.0f, 662.0f, 0.34f, palette::CreamDim, TextAlign::Left, 0.0f, 4.0f, true);
  drawText(fontBody_, "1924 — 1979 — 1998", 1192.0f, 668.0f, 0.36f, withAlpha(palette::Cream, 190), TextAlign::Right, 0.0f, 4.0f, true);
}

// ===========================================================================
// Drawing: settings
// ===========================================================================

void Game::drawSettings() {
  gfx_.clear(rgb(11, 8, 10));
  gfx_.fillRect(Rect{0.0f, 0.0f, 1280.0f, 130.0f}, rgba(52, 25, 31, 120));
  gfx_.fillRect(Rect{0.0f, 0.0f, 10.0f, 720.0f}, rgba(92, 22, 34, 120));
  gfx_.fillRect(Rect{10.0f, 0.0f, 2.0f, 720.0f}, withAlpha(palette::Gold, 90));
  drawPostFx(0.45f, 0.022f);

  drawRibbonHeader("AJUSTES DE ÁUDIO, VÍDEO E PLANTÃO", "Configurações");
  gfx_.drawPanel(Rect{88.0f, 132.0f, 1104.0f, 494.0f}, rgba(18, 12, 14, 238), withAlpha(palette::Gold, 120));

  gfx_.fillRect(Rect{112.0f, 348.0f, 1056.0f, 1.0f}, withAlpha(palette::Gold, 55));
  auto row = [&](float centerY, const char* label, const char* note) {
    drawTextVC(fontSemi_, label, 130.0f, centerY, 0.44f, palette::Cream, TextAlign::Left, false);
    drawTextVC(fontBody_, note, 466.0f, centerY, 0.36f, palette::CreamDim, TextAlign::Left, false);
  };
  row(381.0f, "Qualidade gráfica", "Vinheta e granulação de filme");
  row(439.0f, "Vinheta", "Efeito independente da granulação");
  row(485.0f, "Granulação", "Textura de filme sutil");
  row(531.0f, "Manter tela acesa no plantão", "Somente no escritório");
#ifdef HOTEL_ANDROID_APP
  row(577.0f, "Tela cheia", "Sempre ativa no Android");
#else
  row(577.0f, "Tela cheia", "Modo imersivo da janela");
#endif
  drawParagraph(fontBody_,
                "“Baixo” desliga vinheta e granulação. As alterações são aplicadas na hora e salvas em savegame.dat.",
                130.0f, 596.0f, 0.36f, palette::CreamDim, 1000.0f, 2.0f);

  for (const auto& b : buttons_) drawButton(b);
  drawText(fontSemi_, "HOTEL VÉSPERA · v0.2.0 Alpha · configurações locais", 640.0f, 694.0f, 0.32f, palette::CreamDim,
           TextAlign::Center, 0.0f, 4.0f, false);
}

// ===========================================================================
// Drawing: about
// ===========================================================================

void Game::drawAbout() {
  gfx_.clear(rgb(11, 8, 10));
  gfx_.fillRect(Rect{0.0f, 0.0f, 1280.0f, 130.0f}, rgba(52, 25, 31, 120));
  gfx_.fillRect(Rect{0.0f, 0.0f, 10.0f, 720.0f}, rgba(92, 22, 34, 120));
  gfx_.fillRect(Rect{10.0f, 0.0f, 2.0f, 720.0f}, withAlpha(palette::Gold, 90));
  drawPostFx(0.45f, 0.022f);

  drawRibbonHeader("HISTÓRIA · PERSONAGENS · CRÉDITOS", "Sobre o Hotel Véspera");
  drawText(fontSemi_, "v0.2.0 Alpha", 1192.0f, 92.0f, 0.4f, palette::Gold, TextAlign::Right, 0.0f, 4.0f, true);

  // Left: canon summary + honest scope of this version.
  const Rect leftPanel{88.0f, 148.0f, 596.0f, 472.0f};
  gfx_.drawPanel(leftPanel, rgba(18, 12, 14, 238), withAlpha(palette::Gold, 120));
  const float tx = 112.0f;
  const float tw = 548.0f;
  float ty = 166.0f;
  const float bodyScale = 0.40f;
  const float gap = 3.0f;

  const std::string canon1 =
      "Inaugurado em 1924 por Augusto Valença, o Hotel Véspera fechou as portas em 1979. Em 1998, você assume a "
      "recepção durante a noite. O relógio avança de 00:00 até 06:00 — e algo nos corredores ainda mantém o hotel "
      "funcionando.";
  drawParagraph(fontBody_, canon1, tx, ty, bodyScale, palette::Cream, tw, gap);
  ty += paragraphHeight(fontBody_, canon1, bodyScale, tw, gap) + 10.0f;

  const std::string canon2 =
      "O Projeto Véspera, a central subterrânea que registrava hábitos e conversas dos hóspedes, é o centro do "
      "mistério. Sobreviva a sete noites e descubra cinco finais possíveis.";
  drawParagraph(fontBody_, canon2, tx, ty, bodyScale, palette::Cream, tw, gap);
  ty += paragraphHeight(fontBody_, canon2, bodyScale, tw, gap) + 12.0f;

  gfx_.fillRect(Rect{tx, ty, tw, 1.0f}, withAlpha(palette::Gold, 60));
  ty += 8.0f;
  drawText(fontSemi_, "NESTA VERSÃO (v0.2.0 ALPHA)", tx, ty, 0.34f, palette::Gold, TextAlign::Left, 0.0f, 4.0f);
  ty += 28.0f;
  const std::string scope =
      "Feedback visual e sonoro, dicas contextuais, leitor de documentos (Livro de Hóspedes e telefone), "
      "sensibilidade do arrasto e tela acesa no plantão. Câmeras e ciclo da noite na v0.3.0+.";
  drawParagraph(fontBody_, scope, tx, ty, bodyScale, palette::Cream, tw, gap);
  ty += paragraphHeight(fontBody_, scope, bodyScale, tw, gap) + 8.0f;

  const std::string cred =
      "Tecnologia: C++17 + SDL2, sem Unreal Engine. Fontes bitmap: Noto Serif e Open Sans (SIL OFL 1.1).";
  drawParagraph(fontBody_, cred, tx, ty, 0.37f, palette::CreamDim, tw, gap);

  // Right: four character dossiers, filled from EnemyManager profiles.
  const CharacterInfo* profiles[4] = {&enemies_.elias().info(), &enemies_.helena().info(), &enemies_.artur().info(),
                                      &enemies_.guest().info()};
  const float cardW = 242.0f;
  const float cardH = 228.0f;
  const float xs[2] = {704.0f, 950.0f};
  const float ys[2] = {148.0f, 392.0f};
  for (int i = 0; i < 4; i++) {
    const float cx = xs[i % 2];
    const float cy = ys[i / 2];
    const Rect card{cx, cy, cardW, cardH};
    gfx_.drawPanel(card, rgba(20, 13, 15, 228), withAlpha(palette::Gold, 85));
    const Rect portraitDst{cx + 10.0f, cy + 10.0f, 222.0f, 120.0f};
    if (portraits_[static_cast<size_t>(i)]) {
      gfx_.drawTexture(portraits_[static_cast<size_t>(i)], portraitDst);
    } else {
      gfx_.fillRect(portraitDst, rgb(36, 22, 24));
      gfx_.fillRect(Rect{portraitDst.x + 79.0f, portraitDst.y + 28.0f, 64.0f, 64.0f}, rgba(212, 169, 95, 90));
    }
    gfx_.drawRect(portraitDst, withAlpha(palette::Gold, 95), 1.0f);
    drawText(fontSemi_, profiles[i]->name, cx + 12.0f, cy + 126.0f, 0.43f, palette::Cream, TextAlign::Left, 0.0f, 4.0f);
    drawText(fontSemi_, profiles[i]->role, cx + 12.0f, cy + 150.0f, 0.32f, palette::Gold, TextAlign::Left, 0.0f, 4.0f);
    drawParagraph(fontBody_, profiles[i]->shortLine, cx + 12.0f, cy + 169.0f, 0.31f, palette::CreamDim, 218.0f, 1.0f);
  }

  for (const auto& b : buttons_) drawButton(b);
  drawText(fontSemi_, "C++17 + SDL2 · arm64-v8a · Android 8.0+", 1192.0f, 654.0f, 0.36f, palette::Gold, TextAlign::Right, 0.0f, 4.0f);
}

// ===========================================================================
// Drawing: office
// ===========================================================================

void Game::drawOfficeHud() {
  gfx_.fillRect(Rect{0.0f, 0.0f, 1280.0f, 84.0f}, rgba(9, 7, 8, 218));
  gfx_.fillRect(Rect{0.0f, 82.0f, 1280.0f, 2.0f}, withAlpha(palette::Gold, 105));

  drawText(fontSemi_, "HOTEL VÉSPERA", 28.0f, 11.0f, 0.44f, palette::Gold, TextAlign::Left, 0.0f, 4.0f, true);
  drawText(fontBody_, "Escritório provisório · v0.2.0 Alpha", 28.0f, 42.0f, 0.36f, palette::CreamDim, TextAlign::Left, 0.0f, 4.0f);

  drawText(fontSerif_, night_.clockString(), 560.0f, 3.0f, 0.6f, palette::Cream, TextAlign::Center, 0.0f, 4.0f, true);
  drawText(fontSemi_, night_.nightLabel() + " · TURNO DE TESTE", 560.0f, 58.0f, 0.27f, palette::Gold, TextAlign::Center, 0.0f, 4.0f);

  const int energy = power_.energyRounded();
  const Color energyColor = energy > 50 ? palette::Green : (energy > 20 ? palette::Amber : palette::Red);
  gfx_.fillRect(Rect{768.0f, 31.0f, 9.0f, 9.0f}, energyColor);
  drawTextVC(fontSemi_, power_.hudLabel(), 786.0f, 35.0f, 0.38f, palette::Cream, TextAlign::Left, false);

  const int luc = lucidity_.lucidityRounded();
  const Color lucColor = luc >= 75 ? palette::Green : (luc >= 40 ? palette::Amber : palette::Red);
  gfx_.fillRect(Rect{950.0f, 31.0f, 9.0f, 9.0f}, lucColor);
  drawTextVC(fontSemi_, lucidity_.hudLabel(), 968.0f, 35.0f, 0.38f, palette::Cream, TextAlign::Left, false);
}

void Game::drawOfficeHints() {
  std::string hint = "Arraste para explorar · Toque nos objetos para interagir";
  Color hintColor = withAlpha(palette::Cream, 205);
  if (panningScene_ || player_.dragging()) {
    hint = "Arraste para explorar";
    hintColor = palette::GoldBright;
  } else {
    for (const auto& h : hotspots_) {
      if (hoveredId_ == h.id) {
        hint = h.label + " · toque para abrir";
        hintColor = palette::GoldBright;
        break;
      }
    }
  }
  const float scale = 0.35f;
  const float tw = fontSemi_.measureWidth(hint, scale);
  const float chipW = tw + 36.0f;
  const Rect chip{640.0f - chipW * 0.5f, 664.0f, chipW, 36.0f};
  gfx_.fillRect(chip, rgba(8, 6, 7, 195));
  gfx_.drawRect(chip, withAlpha(palette::Gold, 95), 1.0f);
  drawTextVC(fontSemi_, hint, 640.0f, 682.0f, scale, hintColor, TextAlign::Center);

  // Small panorama position indicator, bottom right.
  const float trackX = 1004.0f;
  const float trackW = 250.0f;
  gfx_.fillRect(Rect{trackX, 685.0f, trackW, 4.0f}, rgba(255, 255, 255, 42));
  const float t = clampf(player_.pan() / kMaxPan, 0.0f, 1.0f);
  const float knobW = 52.0f;
  const float knobX = trackX + t * (trackW - knobW);
  gfx_.fillRect(Rect{knobX, 680.0f, knobW, 14.0f}, withAlpha(palette::Gold, 215));
  gfx_.drawRect(Rect{knobX, 680.0f, knobW, 14.0f}, rgba(30, 18, 10, 150), 1.0f);
  gfx_.fillRect(Rect{trackX + trackW * 0.5f - 1.0f, 690.0f, 2.0f, 7.0f}, withAlpha(palette::Gold, 150));
}

void Game::drawOfficePolish() {
  // Discreet warm glow around the banker's desk lamp (pano x=892, y=528),
  // plus a few slow dust motes. Pure SDL2 primitives; no new artwork.
  const float lampX = 892.0f - player_.pan();
  const float lampY = 528.0f;
  if (lampX > -260.0f && lampX < kLogicalWidth + 260.0f) {
    const float flicker = 0.92f + 0.08f * std::sin(time_ * 5.7f) + 0.03f * std::sin(time_ * 13.3f);
    for (int i = 8; i >= 1; i--) {
      const float t = static_cast<float>(i) / 8.0f;
      const float rw = 66.0f + t * 210.0f;
      const float rh = 30.0f + t * 130.0f;
      const int a = static_cast<int>((13.0f - t * 10.0f) * flicker);
      gfx_.fillRect(Rect{lampX - rw, lampY + 26.0f - rh, rw * 2.0f, rh * 2.0f}, rgba(255, 206, 124, a));
    }
    gfx_.fillRect(Rect{lampX - 20.0f, lampY + 11.0f, 40.0f, 7.0f}, rgba(255, 232, 172, 70));
  }
  for (int i = 0; i < 16; i++) {
    const float seed = static_cast<float>(i) * 37.13f;
    const float bx = 120.0f + std::fmod(seed * 19.0f, 1040.0f);
    const float by = 130.0f + std::fmod(seed * 11.0f, 430.0f);
    const float x = bx + std::sin(time_ * (0.22f + (i % 4) * 0.06f) + seed) * 24.0f;
    const float y = by - std::fmod(time_ * (4.0f + (i % 3) * 2.0f) + seed * 3.0f, 140.0f) + 70.0f;
    const int a = static_cast<int>(18.0f + 18.0f * (0.5f + 0.5f * std::sin(time_ * 1.3f + seed)));
    gfx_.fillRect(Rect{x, y, 2.0f, 2.0f}, rgba(246, 220, 170, a));
  }
}

void Game::drawOffice() {
  gfx_.clear(palette::Ink);
  if (officeBg_) {
    gfx_.drawTexture(officeBg_, Rect{player_.pan(), 0.0f, static_cast<float>(kLogicalWidth), static_cast<float>(kLogicalHeight)},
                     Rect{0.0f, 0.0f, static_cast<float>(kLogicalWidth), static_cast<float>(kLogicalHeight)});
  } else {
    gfx_.fillRect(Rect{0.0f, 0.0f, 1280.0f, 720.0f}, rgb(28, 18, 20));
    gfx_.fillRect(Rect{0.0f, 500.0f, 1280.0f, 220.0f}, rgb(42, 26, 22));
    drawText(fontBody_, "office_reception.bmp não encontrado", 640.0f, 330.0f, 0.5f, palette::Cream, TextAlign::Center);
  }
  drawOfficePolish();
  const float grain = 0.026f + 0.007f * (0.5f + 0.5f * std::sin(time_ * 3.1f));
  drawPostFx(0.48f, grain);

  drawOfficeHud();
  if (modal_ == Modal::None) drawOfficeHints();

  for (const auto& b : buttons_) {
    if (b.id.rfind("modal.", 0) != 0) drawButton(b);
  }

  if (modal_ != Modal::None) {
    drawModal();
    for (const auto& b : buttons_) {
      if (b.id.rfind("modal.", 0) == 0) drawButton(b);
    }
  }
}

// ===========================================================================
// Drawing: modals
// ===========================================================================

void Game::drawModal() {
  const float savedAnim = modalAnim_;
  const Modal active = (closingModal_ != Modal::None && closingModalAnim_ > 0.001f) ? closingModal_ : modal_;
  const bool closing = active != modal_;
  if (closing) modalAnim_ = closingModalAnim_;
  const float ease = modalEase();
  gfx_.fillRect(Rect{0.0f, 0.0f, 1280.0f, 720.0f}, rgba(4, 3, 4, static_cast<Uint8>(std::lround(168.0f * ease))));
  switch (active) {
    case Modal::Phone:
    case Modal::GuestBook: drawReaderModal(); break;
    case Modal::Monitor: drawModalMonitor(); break;
    case Modal::Pause: drawModalPause(); break;
    default: break;
  }
  modalAnim_ = savedAnim;
}

void Game::drawReaderModal() {
  const float e = modalEase();
  const float scale = 0.965f + 0.035f * e;
  const Rect panel = modalTransformRect(kReaderPanel);
  // Subtle outer frame behind the sheet.
  gfx_.drawRect(panel.inset(-6.0f), modalFade(withAlpha(palette::Gold, 70)), 1.0f);
  reader_.draw(gfx_, fontSerif_, fontBody_, fontSemi_, panel, e, scale);
}

void Game::drawModalMonitor() {
  const Rect panel = modalTransformRect(Rect{260.0f, 116.0f, 760.0f, 492.0f});
  gfx_.drawPanel(panel, modalFade(rgba(18, 12, 14, 246)), modalFade(withAlpha(palette::Gold, 155)));
  const float e = modalEase();
  const float x = panel.x + 40.0f;
  const float w = panel.w - 80.0f;
  auto txt = [&](Font& font, const std::string& text, float y, float sc, const Color& c, float gap = 4.0f,
                 bool shadow = false) {
    drawText(font, text, x, y, sc * (0.97f + 0.03f * e), modalFade(c), TextAlign::Left, w, gap, shadow);
  };
  txt(fontSemi_, "SISTEMA DE SEGURANÇA · CENTRAL", panel.y + 26.0f, 0.36f, palette::Gold);
  txt(fontSerif_, "Monitor", panel.y + 46.0f, 0.82f, palette::Cream, 4.0f, true);
  gfx_.fillRect(Rect{x, panel.y + 126.0f, w, 1.0f}, modalFade(withAlpha(palette::Gold, 80)));

  drawParagraph(fontBody_,
                "A tela acende com estática por um instante e apaga. O sistema de câmeras ainda não está disponível "
                "nesta versão.",
                x, panel.y + 142.0f, 0.5f, modalFade(palette::Cream), w, 6.0f);

  const auto& feeds = cameras_.feeds();
  for (size_t i = 0; i < feeds.size(); i++) {
    const float col = static_cast<float>(i % 2);
    const float row = static_cast<float>(i / 2);
    const Rect rowRect{x + col * 348.0f, panel.y + 232.0f + row * 44.0f, 332.0f, 36.0f};
    gfx_.fillRect(rowRect, modalFade(rgba(255, 255, 255, 10)));
    gfx_.drawRect(rowRect, modalFade(withAlpha(palette::Gold, 60)), 1.0f);
    gfx_.fillRect(Rect{rowRect.x + 12.0f, rowRect.y + 14.0f, 8.0f, 8.0f},
                  modalFade(feeds[i].restricted ? withAlpha(palette::Gold, 150) : withAlpha(palette::Red, 190)));
    drawTextVC(fontSemi_, feeds[i].name, rowRect.x + 30.0f, rowRect.y + 18.0f, 0.38f, modalFade(palette::Cream),
               TextAlign::Left);
    drawTextVC(fontSemi_, "OFF", rowRect.x + rowRect.w - 12.0f, rowRect.y + 18.0f, 0.33f,
               modalFade(withAlpha(palette::Red, 190)), TextAlign::Right);
  }

  drawParagraph(fontBody_,
                "(Prévia da v0.2.0 Alpha — câmeras, interferência e consumo de energia entram na v0.3.0.)", x,
                panel.y + 372.0f, 0.38f, modalFade(palette::CreamDim), w, 3.0f);
}

void Game::drawModalPause() {
  const Rect panel = modalTransformRect(Rect{350.0f, 152.0f, 580.0f, 420.0f});
  gfx_.drawPanel(panel, modalFade(rgba(18, 12, 14, 246)), modalFade(withAlpha(palette::Gold, 155)));
  const float x = panel.x + 40.0f;
  const float w = panel.w - 80.0f;
  drawText(fontSemi_, "TURNO EM ANDAMENTO", x, panel.y + 28.0f, 0.36f, modalFade(palette::Gold), TextAlign::Left, 0.0f, 4.0f);
  drawText(fontSerif_, "Menu do plantão", x - 2.0f, panel.y + 48.0f, 0.75f, modalFade(palette::Cream), TextAlign::Left,
           0.0f, 4.0f, true);
  gfx_.fillRect(Rect{x, panel.y + 124.0f, w, 1.0f}, modalFade(withAlpha(palette::Gold, 80)));
  drawParagraph(fontBody_,
                "O escritório é provisório nesta versão. Continue explorando ou salve e volte ao título.",
                x, panel.y + 140.0f, 0.48f, modalFade(palette::Cream), w, 5.0f);
  drawParagraph(fontBody_, "Seu progresso fica em savegame.dat.", x, panel.y + 362.0f, 0.36f,
                modalFade(palette::CreamDim), w, 3.0f);
}

void Game::drawToast() {
  if (toastTimer_ <= 0.0f || toastText_.empty()) return;
  const float alpha = clampf(toastTimer_ / 0.35f, 0.0f, 1.0f);
  const float scale = 0.4f;
  const float tw = fontSemi_.measureWidth(toastText_, scale);
  const float w = tw + 44.0f;
  const float y = (screen_ == Screen::Office) ? 98.0f : 20.0f;
  const Rect chip{640.0f - w * 0.5f, y, w, 40.0f};
  gfx_.fillRect(chip.offset(2.0f, 3.0f), rgba(0, 0, 0, static_cast<int>(110 * alpha)));
  gfx_.fillRect(chip, rgba(12, 9, 10, static_cast<int>(232 * alpha)));
  gfx_.drawRect(chip, withAlpha(palette::Gold, static_cast<int>(170 * alpha)), 1.0f);
  drawTextVC(fontSemi_, toastText_, 640.0f, y + 20.0f, scale, withAlpha(palette::Cream, static_cast<int>(255 * alpha)),
             TextAlign::Center);
}

// ===========================================================================
// Frame update / render loop
// ===========================================================================

void Game::update(float dt) {
  time_ += dt;
  if (fade_ > 0.0f) fade_ = std::max(0.0f, fade_ - dt);
  if (toastTimer_ > 0.0f) toastTimer_ = std::max(0.0f, toastTimer_ - dt);
  if (saveDirty_) {
    saveDirtyTimer_ += dt;
    if (saveDirtyTimer_ >= 0.35f) persist();
  }

  player_.update(dt);

  if (screen_ == Screen::Office) {
    // Smooth ~0.18 s modal transition (input is never gated by it).
    if (modalAnim_ < 1.0f) modalAnim_ = std::min(1.0f, modalAnim_ + dt / kModalAnimSeconds);
    if (closingModal_ != Modal::None) {
      closingModalAnim_ = std::max(0.0f, closingModalAnim_ - dt / kModalAnimSeconds);
      if (closingModalAnim_ <= 0.0f) closingModal_ = Modal::None;
    }
    if (modal_ == Modal::None) {
      const Uint8* keys = SDL_GetKeyboardState(nullptr);
      float dir = 0.0f;
      if (keys[SDL_SCANCODE_LEFT] || keys[SDL_SCANCODE_A]) dir -= 1.0f;
      if (keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D]) dir += 1.0f;
      if (dir != 0.0f) player_.nudge(dir * 640.0f * dt);
      // v0.1.0 Alpha: HUD indicators are alive, but the night/shift loop and
      // blackout consequences are not enabled yet.
      power_.update(dt);
      lucidity_.update(dt);
      EnemyContext ctx;
      ctx.dt = dt;
      ctx.night = night_.currentNight();
      ctx.powerPercent = power_.energyPercent();
      ctx.lucidityPercent = lucidity_.lucidityPercent();
      ctx.monitorOpen = modal_ == Modal::Monitor;
      ctx.camerasWatched = false;
      ctx.phoneBusy = modal_ == Modal::Phone;
      ctx.playerPan = player_.pan();
      enemies_.update(ctx);  // disabled inside EnemyManager in v0.1.0 Alpha
    }
  }
  audio_.update(dt);
}

void Game::render() {
  rebuildButtons();
  if (screen_ == Screen::Title) drawTitle();
  else if (screen_ == Screen::Settings) drawSettings();
  else if (screen_ == Screen::About) drawAbout();
  else drawOffice();

  drawToast();
  if (fade_ > 0.0f) {
    const int a = static_cast<int>(clampf(fade_ / 0.35f, 0.0f, 1.0f) * 255.0f);
    gfx_.fillRect(Rect{0.0f, 0.0f, static_cast<float>(kLogicalWidth), static_cast<float>(kLogicalHeight)}, rgba(4, 3, 5, a));
  }
}

// ===========================================================================
// Automated smoke test / screenshot capture
// ===========================================================================

void Game::autoCheck(bool condition, const std::string& what) {
  if (!condition) {
    autoTestOk_ = false;
    SDL_Log("HOTEL: AUTOTEST FALHA: %s", what.c_str());
  } else {
    SDL_Log("HOTEL: autotest ok: %s", what.c_str());
  }
}

void Game::autoSettle(int frames) {
  for (int i = 0; i < frames; i++) {
    update(1.0f / 60.0f);
    render();
    gfx_.present();
  }
}

void Game::autoCapture(const std::string& name) {
  rebuildButtons();
  render();
  const std::string path = autotestDir_ + "/" + name + ".bmp";
  if (gfx_.captureBmp(path)) {
    autoCaptureCount_++;
    SDL_Log("HOTEL: captura salva em %s", path.c_str());
  } else {
    autoTestOk_ = false;
    SDL_Log("HOTEL: falha ao capturar %s", path.c_str());
  }
  gfx_.present();
}

bool Game::autoClick(const std::string& id) {
  rebuildButtons();
  UIButton* b = findButton(id);
  if (!b) {
    autoCheck(false, "botao ausente: " + id);
    return false;
  }
  if (!b->enabled) {
    autoCheck(false, "botao desabilitado: " + id);
    return false;
  }
  const float cx = b->rect.x + b->rect.w * 0.5f;
  const float cy = b->rect.y + b->rect.h * 0.5f;
  pointerDown(cx, cy, true);
  pointerMove(cx, cy);
  pointerUp(cx, cy);
  rebuildButtons();
  return true;
}

bool Game::autoDragSlider(const std::string& id, int targetValue) {
  rebuildButtons();
  UIButton* b = findButton(id);
  if (!b) {
    autoCheck(false, "slider ausente: " + id);
    return false;
  }
  const Rect track = sliderTrackRect(b->rect);
  const float cy = b->rect.y + b->rect.h * 0.5f;
  const float x1 = track.x + track.w * sliderFraction(id, b->value);
  const float x2 = track.x + track.w * sliderFraction(id, targetValue);
  pointerDown(x1, cy, true);
  pointerMove((x1 + x2) * 0.5f, cy);
  pointerMove(x2, cy);
  pointerUp(x2, cy);
  rebuildButtons();
  UIButton* after = findButton(id);
  const int tol = std::max(2, (sliderMax(id) - sliderMin(id)) / 50);
  return after && std::abs(after->value - targetValue) <= tol;
}

bool Game::autoDragReader(float dx) {
  rebuildButtons();
  const float cx = kReaderPanel.x + kReaderPanel.w * 0.5f;
  const float cy = kReaderPanel.y + kReaderPanel.h * 0.5f;
  pointerDown(cx, cy, true);
  for (int i = 1; i <= 8; i++) {
    pointerMove(cx + dx * static_cast<float>(i) / 8.0f, cy);
  }
  pointerUp(cx + dx, cy);
  rebuildButtons();
  return true;
}

bool Game::autoKey(SDL_Keycode key) {
  SDL_Event e{};
  e.type = SDL_KEYDOWN;
  e.key.keysym.sym = key;
  e.key.state = SDL_PRESSED;
  handleEvent(e);
  return true;
}

bool Game::autoDragScene(float x1, float y1, float x2, float y2, int steps) {
  pointerDown(x1, y1, true);
  for (int i = 1; i <= steps; i++) {
    const float t = static_cast<float>(i) / static_cast<float>(steps);
    pointerMove(lerpf(x1, x2, t), lerpf(y1, y2, t));
  }
  pointerUp(x2, y2);
  rebuildButtons();
  return true;
}

void Game::runAutoTest() {
  autoTestOk_ = true;
  autoCaptureCount_ = 0;
  // The autotest folder is created if missing (single level is enough; the
  // save subfolders are created by SaveSystem).
  if (!autotestDir_.empty()) ::mkdir(autotestDir_.c_str(), 0755);
  SDL_Log("HOTEL: autotest iniciado em %s", autotestDir_.c_str());

  autoSettle(30);
  autoCheck(screen_ == Screen::Title && !buttons_.empty(), "tela-titulo inicial");
  autoCapture("01_titulo");

  autoClick("title.settings");
  autoSettle(24);
  autoCheck(screen_ == Screen::Settings, "tela de configuracoes aberta");
  autoCapture("02_configuracoes");
  autoCheck(autoDragSlider("settings.master", 50), "slider volume geral");
  autoCheck(autoDragSlider("settings.ambience", 30), "slider volume ambiente");
  autoCheck(settings_.master >= 48 && settings_.master <= 52 && settings_.ambience >= 28 && settings_.ambience <= 32,
            "valores dos sliders aplicados");
  autoCheck(autoDragSlider("settings.drag", 160), "slider sensibilidade do arrasto");
  autoCheck(std::fabs(player_.dragSensitivity() - 1.60f) < 0.02f, "sensibilidade aplicada ao Player");
  autoCheck(autoClick("settings.vignette") && settings_.vignette == 0, "toggle vinheta desligada");
  autoCheck(autoClick("settings.keepAwake") && settings_.keepAwake == 0, "toggle manter tela acesa desligado");
  autoCheck(!postFxVignetteEnabled() && postFxGrainEnabled(), "toggles de efeitos independentes");
  autoSettle(3);
  autoCapture("03_configuracoes_ajustado");
  autoSettle(12);
  autoCapture("13_configuracoes_completo");

  autoClick("settings.back");
  autoSettle(12);
  {
    SaveSystem disk;
    disk.init(autotestDir_ + "/save");
    autoCheck(disk.load(), "save persistido recarregado por instancia separada");
    const Settings& s = disk.data().settings;
    autoCheck(s.drag == 160 && s.vignette == 0 && s.grain == 1 && s.keepAwake == 0,
              "novas chaves persistidas em savegame.dat");
  }

  autoClick("title.settings");
  autoSettle(12);
  autoCheck(settings_.drag == 160 && settings_.vignette == 0 && settings_.grain == 1 && settings_.keepAwake == 0,
            "novas opcoes restauradas do disco");
  autoCheck(autoClick("settings.quality.low"), "botao qualidade baixo");
  autoCheck(settings_.quality == 0 && !postFxVignetteEnabled() && !postFxGrainEnabled(),
            "qualidade baixo desliga vinheta e granulação");
  autoCheck(autoClick("settings.quality.high"), "botao qualidade alto");
  autoCheck(settings_.quality == 1 && !postFxVignetteEnabled() && postFxGrainEnabled(),
            "qualidade alto respeita os toggles");
  autoCheck(autoClick("settings.defaults"), "botao restaurar padroes");
  autoSettle(12);
  autoCheck(settings_.master == 80 && settings_.ambience == 70 && settings_.sfx == 80 && settings_.quality == 1 &&
                settings_.drag == 100 && settings_.vignette == 1 && settings_.grain == 1 && settings_.keepAwake == 1,
            "padroes restaurados (incluindo campos novos)");
  autoClick("settings.back");
  autoSettle(28);
  autoCheck(screen_ == Screen::Title, "titulo apos configuracoes");

  autoClick("title.about");
  autoSettle(28);
  autoCheck(screen_ == Screen::About, "tela sobre aberta");
  autoCapture("04_sobre");
  autoClick("about.back");
  autoSettle(28);
  autoCheck(screen_ == Screen::Title, "titulo apos sobre");

  autoClick("title.start");
  autoSettle(34);
  autoCheck(screen_ == Screen::Office && modal_ == Modal::None, "escritorio aberto");
  autoCheck(save_.hasSaveOnDisk() && save_.data().hasProgress, "save criado ao iniciar plantao");
  autoCheck(keepAwakeActive_, "tela acesa ativa no escritorio");
  autoCapture("05_escritorio_centro");

  // Hover / pressed feedback: action must fire only on pointer-up inside the
  // same button, and pressed state must be visible while the pointer is down.
  rebuildButtons();
  UIButton* phoneBtn = findButton("hotspot.phone");
  autoCheck(phoneBtn != nullptr, "hotspot telefone visivel");
  if (phoneBtn) {
    const float cx = phoneBtn->rect.x + phoneBtn->rect.w * 0.5f;
    const float cy = phoneBtn->rect.y + phoneBtn->rect.h * 0.5f;
    pointerFromTouch_ = false;  // simula mouse, não toque
    pointerMove(cx, cy);
    autoCheck(hoveredId_ == "hotspot.phone", "hover do hotspot atualizado");
    pointerDown(cx, cy, false);
    autoCheck(pressedButtonId_ == "hotspot.phone" && modal_ == Modal::None, "pressed no pointer-down sem abrir modal");
    autoSettle(2);
    autoCapture("16_escritorio_feedback");
    pointerMove(cx + 220.0f, cy);
    pointerUp(cx + 220.0f, cy);
    autoCheck(modal_ == Modal::None, "pointer-up fora do botao nao aciona");
  }

  autoDragScene(400.0f, 300.0f, 760.0f, 300.0f, 12);
  autoSettle(36);
  autoCheck(player_.pan() >= 635.0f, "panorama arrastado ate a direita");
  autoCapture("06_escritorio_direita");
  autoClick("office.pan.left");
  autoSettle(50);
  autoCheck(std::fabs(player_.pan() - 320.0f) < 2.0f, "panorama centralizado pelo botao");

  // Sensitivity multiplier changes the actual pan for the same pointer delta.
  settings_.drag = 200;
  applySettings(false);
  player_.setPan(320.0f);
  autoDragScene(400.0f, 300.0f, 500.0f, 300.0f, 10);
  autoSettle(2);
  const float panFast = player_.pan();
  settings_.drag = 40;
  applySettings(false);
  player_.setPan(320.0f);
  autoDragScene(400.0f, 300.0f, 500.0f, 300.0f, 10);
  autoSettle(2);
  const float panSlow = player_.pan();
  autoCheck(panFast > 500.0f && panSlow < 390.0f && panFast > panSlow + 100.0f,
            "sensibilidade do arrasto altera o pan efetivo");
  settings_.drag = 100;
  applySettings(false);
  player_.reset(kDefaultPan);
  persist();

  autoClick("hotspot.phone");
  autoCheck(modal_ == Modal::Phone && modalAnim_ < 1.0f, "modal telefone aberto com animacao");
  autoSettle(16);
  autoCheck(modalAnim_ >= 0.999f, "animacao de abertura concluida");
  autoCapture("07_telefone");
  autoCheck(reader_.pageCount() == 4 && reader_.pageIndex() == 0, "historico do telefone com 4 entradas");
  autoCheck(findButton("modal.reader.prev") && !findButton("modal.reader.prev")->enabled,
            "botao anterior desabilitado na primeira pagina");
  autoClick("modal.reader.next");
  autoSettle(3);
  autoCheck(reader_.pageIndex() == 1, "historico do telefone: pagina 2 por botao");
  autoCapture("14_telefone_historico");
  autoDragReader(-110.0f);
  autoCheck(reader_.pageIndex() == 2, "historico do telefone: pagina 3 por arrasto");
  autoKey(SDLK_LEFT);
  autoCheck(reader_.pageIndex() == 1, "historico do telefone: teclado anterior");
  autoKey(SDLK_RIGHT);
  autoCheck(reader_.pageIndex() == 2, "historico do telefone: teclado proxima");
  autoKey(SDLK_ESCAPE);
  autoSettle(14);
  autoCheck(modal_ == Modal::None && closingModal_ == Modal::None, "Escape fecha modal e animacao conclui");

  autoClick("hotspot.book");
  autoSettle(16);
  autoCheck(modal_ == Modal::GuestBook, "modal livro aberto");
  autoCapture("08_livro_hospedes");
  autoCheck(reader_.pageCount() == 2 && reader_.pageIndex() == 0, "livro com duas paginas");
  autoClick("modal.reader.next");
  autoSettle(3);
  autoCheck(reader_.pageIndex() == 1 && !findButton("modal.reader.next")->enabled,
            "livro: ultima pagina e proximo desabilitado");
  autoCapture("15_livro_pagina");
  autoDragReader(110.0f);
  autoCheck(reader_.pageIndex() == 0, "livro: arrasto volta a primeira pagina");
  autoClick("modal.close");
  autoSettle(14);
  autoCheck(modal_ == Modal::None, "livro fechado pelo botao");

  autoClick("hotspot.monitor");
  autoSettle(14);
  autoCheck(modal_ == Modal::Monitor, "modal monitor aberto");
  autoCapture("09_monitor");
  autoClick("modal.close");
  autoSettle(14);

  autoClick("office.menu");
  autoSettle(14);
  autoCheck(modal_ == Modal::Pause, "menu do plantao aberto");
  autoCapture("10_menu_plantao");
  autoClick("modal.pause.continue");
  autoSettle(14);
  autoCheck(modal_ == Modal::None, "menu do plantao fechado");
  autoKey(SDLK_ESCAPE);
  autoCheck(modal_ == Modal::Pause, "Escape abre o menu do plantao");
  autoKey(SDLK_ESCAPE);
  autoCheck(modal_ == Modal::None, "Escape fecha o menu do plantao");

  settings_.keepAwake = 0;
  applySettings(false);
  autoCheck(!keepAwakeActive_, "desligar keepAwake libera a tela no escritorio");
  settings_.keepAwake = 1;
  applySettings(false);
  persist();
  autoCheck(keepAwakeActive_, "religar keepAwake reaplica no escritorio");

  autoClick("office.menu");
  autoSettle(3);
  autoClick("modal.pause.exit");
  autoSettle(34);
  autoCheck(screen_ == Screen::Title && modal_ == Modal::None, "retorno ao titulo pelo menu");
  autoCheck(!keepAwakeActive_, "keepAwake limpo fora do escritorio");
  autoCheck(save_.hasSaveOnDisk() && save_.data().hasProgress, "progresso salvo");
  autoCapture("11_titulo_continuar");

  autoClick("title.continue");
  autoSettle(34);
  autoCheck(screen_ == Screen::Office, "continuar reabre o escritorio");
  autoCheck(keepAwakeActive_, "keepAwake reaplicado ao reentrar no escritorio");
  autoCapture("12_continuar_escritorio");
  autoClick("office.menu");
  autoSettle(3);
  autoClick("modal.pause.exit");
  autoSettle(20);
  autoCheck(screen_ == Screen::Title, "autotest finaliza no titulo");

  // SaveSystem compatibility and sanitization probes in an isolated folder.
  const std::string probeDir = autotestDir_ + "/save-tests";
  ::mkdir(probeDir.c_str(), 0755);
  auto writeProbe = [&](const std::string& name, const std::string& content) {
    std::ofstream out(probeDir + "/" + name, std::ios::out | std::ios::trunc);
    out << content;
    return static_cast<bool>(out);
  };
  {
    SaveSystem probe;
    probe.init(probeDir);
    autoCheck(writeProbe("v01.dat",
                         "HOTEL_VESPERA_SAVE 1\n"
                         "master=55\nambience=40\nsfx=60\nquality=1\nfullscreen=0\n"
                         "hasProgress=1\ncurrentNight=2\nshiftsStarted=3\nofficePan=420\n"
                         "lastSaved=2026-12-28 00:00:00\nEND\n"),
              "fixture save v0.1 escrita");
    std::remove(probe.filePath().c_str());
    std::rename((probeDir + "/v01.dat").c_str(), probe.filePath().c_str());
    autoCheck(probe.load(), "save v0.1 sem chaves novas carrega");
    autoCheck(probe.data().settings.master == 55 && probe.data().settings.drag == 100 &&
                  probe.data().settings.vignette == 1 && probe.data().settings.grain == 1 &&
                  probe.data().settings.keepAwake == 1 && probe.data().hasProgress && probe.data().currentNight == 2,
              "retrocompatibilidade mantem padroes das novas chaves");

    autoCheck(writeProbe("bad.dat", "LIXO 99\nmaster=50\nEND\n"), "fixture corrompida escrita");
    std::remove(probe.filePath().c_str());
    std::rename((probeDir + "/bad.dat").c_str(), probe.filePath().c_str());
    autoCheck(!probe.load(), "save com cabecalho corrompido rejeitado");

    autoCheck(writeProbe("trunc.dat", "HOTEL_VESPERA_SAVE 1\nmaster=50\n"), "fixture truncada escrita");
    std::remove(probe.filePath().c_str());
    std::rename((probeDir + "/trunc.dat").c_str(), probe.filePath().c_str());
    autoCheck(probe.load(), "save truncado aceita campos validos");
    autoCheck(probe.data().settings.master == 50 && probe.data().settings.drag == 100, "save truncado usa padroes");

    autoCheck(writeProbe("range.dat",
                         "HOTEL_VESPERA_SAVE 1\n"
                         "master=-10\nsfx=250\nquality=9\ndragSensitivity=999\nvignette=7\ngrain=-3\n"
                         "keepAwake=5\ncurrentNight=99\nofficePan=-50\nEND\n"),
              "fixture fora de limite escrita");
    std::remove(probe.filePath().c_str());
    std::rename((probeDir + "/range.dat").c_str(), probe.filePath().c_str());
    autoCheck(probe.load(), "save fora de limite carrega e sanitiza");
    const Settings& s = probe.data().settings;
    autoCheck(s.master == 0 && s.sfx == 100 && s.quality == 1 && s.drag == 200 && s.vignette == 1 &&
                  s.grain == 0 && s.keepAwake == 1 && probe.data().currentNight == 7 &&
                  std::fabs(probe.data().officePan) < 0.01f,
              "clamps de sanitize aplicados a todas as chaves");
  }

  SDL_Log("HOTEL: AUTOTEST %s (%d capturas)", autoTestOk_ ? "OK" : "FALHOU", autoCaptureCount_);
}

// ===========================================================================
// Entry point
// ===========================================================================

int Game::run(const std::vector<std::string>& args) {
  std::string assetsDir;
  std::string saveDir;
  bool showHelp = false;
  bool showVersion = false;

  for (size_t i = 0; i < args.size(); i++) {
    const std::string& a = args[i];
    auto nextValue = [&](const std::string& prefix, std::string& out) -> bool {
      if (a == prefix && i + 1 < args.size()) {
        out = args[++i];
        return true;
      }
      if (a.rfind(prefix + "=", 0) == 0) {
        out = a.substr(prefix.size() + 1);
        return true;
      }
      return false;
    };
    if (nextValue("--assets", assetsDir)) continue;
    if (nextValue("--save-dir", saveDir)) continue;
    if (nextValue("--autotest", autotestDir_)) continue;
    if (a == "--help" || a == "-h") showHelp = true;
    else if (a == "--version") showVersion = true;
  }

  if (showVersion) {
    std::printf("HOTEL VESPERA %s (C++17 + SDL2)\n", HOTEL_VERSION);
    return 0;
  }
  if (showHelp) {
    std::printf(
        "HOTEL VESPERA %s\n"
        "Uso: hotel_vespera [--assets <dir>] [--save-dir <dir>] [--autotest <dir>]\n"
        "  --assets <dir>    pasta de assets no desktop (padrao: assets/ do projeto)\n"
        "  --save-dir <dir>  pasta alternativa para savegame.dat\n"
        "  --autotest <dir>  executa o teste automatizado e grava capturas BMP\n",
        HOTEL_VERSION);
    return 0;
  }

  if (!autotestDir_.empty() && saveDir.empty()) {
    saveDir = autotestDir_ + "/save";
  }

  if (!init(assetsDir, saveDir)) {
    shutdown();
    return 1;
  }

  if (!autotestDir_.empty()) {
    runAutoTest();
    if (screen_ == Screen::Office) {
      save_.data().officePan = player_.pan();
      persist();
    }
    shutdown();
    return autoTestOk_ ? 0 : 2;
  }

  running_ = true;
  Uint32 lastTicks = SDL_GetTicks();
  while (running_) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) handleEvent(e);
    const Uint32 now = SDL_GetTicks();
    const float dt = clampf(static_cast<float>(now - lastTicks) / 1000.0f, 0.0f, 0.05f);
    lastTicks = now;
    update(dt);
    render();
    gfx_.present();
    const Uint32 spent = SDL_GetTicks() - now;
    if (spent < 16) SDL_Delay(16 - spent);
  }
  if (screen_ == Screen::Office) persist();
  shutdown();
  return 0;
}

}  // namespace hotel
