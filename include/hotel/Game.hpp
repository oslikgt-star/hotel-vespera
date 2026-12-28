#pragma once

#include "hotel/AudioManager.hpp"
#include "hotel/CameraSystem.hpp"
#include "hotel/Common.hpp"
#include "hotel/DocumentReader.hpp"
#include "hotel/EnemyManager.hpp"
#include "hotel/Graphics.hpp"
#include "hotel/LuciditySystem.hpp"
#include "hotel/NightManager.hpp"
#include "hotel/Player.hpp"
#include "hotel/PowerSystem.hpp"
#include "hotel/SaveSystem.hpp"

#include <array>
#include <string>
#include <vector>

namespace hotel {

class Game {
 public:
  Game() = default;
  ~Game();
  Game(const Game&) = delete;
  Game& operator=(const Game&) = delete;

  // args: optional --assets=<dir>, --save-dir=<dir>, --autotest=<dir>.
  int run(const std::vector<std::string>& args);

 private:
  enum class Screen { Title, Office, Settings, About };
  enum class Modal { None, Phone, GuestBook, Monitor, Pause };
  enum class ButtonKind { Primary, Secondary, Ghost, Slider, Choice, Toggle, Hotspot, Arrow };

  struct UIButton {
    std::string id;
    std::string label;
    Rect rect;
    ButtonKind kind = ButtonKind::Secondary;
    bool enabled = true;
    bool active = false;
    int value = 0;
  };

  struct HotspotDef {
    std::string id;
    std::string label;
    Rect panoRect;
  };

  // --- lifecycle -----------------------------------------------------------
  bool init(const std::string& assetsDir, const std::string& saveDir);
  void shutdown();
  void handleEvent(const SDL_Event& e);
  void update(float dt);
  void render();
  void handleBack();
  void reloadGraphicsResources();

  // --- navigation and actions ---------------------------------------------
  void goTitle();
  void goSettings();
  void goAbout();
  void enterOffice(bool resume);
  void openModal(Modal modal);
  void closeModal();
  void onButtonClicked(const std::string& id);
  void applySettings(bool force);
  void applyKeepAwake(bool forceOff = false);
  bool postFxVignetteEnabled() const;
  bool postFxGrainEnabled() const;
  Rect modalTransformRect(const Rect& r) const;
  Color modalFade(const Color& c) const;
  float modalEase() const;
  void persist();
  void markSaveDirty();
  void showToast(const std::string& text, float seconds = 2.4f);
  bool fullscreenEffective() const;

  // --- pointer input (logical 1280x720 space) ------------------------------
  void pointerDown(float x, float y, bool fromTouch);
  void pointerMove(float x, float y);
  void pointerUp(float x, float y);
  bool toLogical(float windowX, float windowY, float& logicalX, float& logicalY) const;
  int buttonIndexAt(float x, float y) const;
  UIButton* findButton(const std::string& id);
  void setSliderFromX(const std::string& id, float x);
  Rect hotspotScreenRect(const Rect& panoRect) const;

  // --- UI construction and drawing ------------------------------------------
  void rebuildButtons();
  void addButton(const std::string& id, const std::string& label, const Rect& rect, ButtonKind kind, bool enabled = true,
                 bool active = false, int value = 0);

  void drawPostFx(float vignette, float grain);
  void drawTitle();
  void drawSettings();
  void drawAbout();
  void drawOffice();
  void drawOfficeHud();
  void drawOfficeHints();
  void drawOfficePolish();
  void drawHotspot(const UIButton& b);
  void drawModal();
  void drawReaderModal();
  void drawModalMonitor();
  void drawModalPause();
  void drawRibbonHeader(const std::string& kicker, const std::string& title);
  void drawButton(const UIButton& b);
  void drawToast();
  void drawText(Font& font, const std::string& text, float x, float y, float scale, const Color& color,
                TextAlign align = TextAlign::Left, float maxWidth = 0.0f, float lineGap = 4.0f, bool shadow = false);
  void drawTextVC(Font& font, const std::string& text, float x, float centerY, float scale, const Color& color,
                  TextAlign align = TextAlign::Left, bool shadow = false);
  void drawParagraph(Font& font, const std::string& text, float x, float y, float scale, const Color& color,
                     float maxWidth, float lineGap = 4.0f, bool shadow = false);
  float paragraphHeight(Font& font, const std::string& text, float scale, float maxWidth, float lineGap = 4.0f) const;

  // --- automated visual smoke test ------------------------------------------
  void runAutoTest();
  void autoSettle(int frames);
  void autoCapture(const std::string& name);
  bool autoClick(const std::string& id);
  bool autoDragSlider(const std::string& id, int targetPercent);
  bool autoDragScene(float x1, float y1, float x2, float y2, int steps = 12);
  bool autoDragReader(float dx);
  bool autoKey(SDL_Keycode key);
  void autoCheck(bool condition, const std::string& what);

  // --- state ---------------------------------------------------------------
  SDL_Window* window_ = nullptr;
  Graphics gfx_;
  AudioManager audio_;
  SaveSystem save_;
  Settings settings_;

  Screen screen_ = Screen::Title;
  Modal modal_ = Modal::None;
  std::vector<UIButton> buttons_;
  std::vector<HotspotDef> hotspots_;

  Font fontSerif_;
  Font fontBody_;
  Font fontSemi_;
  SDL_Texture* titleBg_ = nullptr;
  SDL_Texture* officeBg_ = nullptr;
  std::array<SDL_Texture*, 4> portraits_{nullptr, nullptr, nullptr, nullptr};
  bool titleBgMissing_ = false;
  bool officeBgMissing_ = false;

  Player player_;
  DocumentReader reader_;
  CameraSystem cameras_;
  PowerSystem power_;
  LuciditySystem lucidity_;
  NightManager night_;
  EnemyManager enemies_;

  bool appliedFullscreen_ = false;
  int appliedQuality_ = -1;
  bool keepAwakeActive_ = false;

  // Modal transition (~0.18 s easing; never blocks input).
  float modalAnim_ = 1.0f;
  float closingModalAnim_ = 0.0f;
  Modal closingModal_ = Modal::None;
  static constexpr float kModalAnimSeconds = 0.18f;
  static const Rect kReaderPanel;

  // Pointer state.
  bool pointerDown_ = false;
  bool pointerFromTouch_ = false;
  float downX_ = 0.0f;
  float downY_ = 0.0f;
  float lastX_ = 0.0f;
  float lastY_ = 0.0f;
  float dragDistance_ = 0.0f;
  bool panningScene_ = false;
  std::string pressedButtonId_;
  std::string activeSliderId_;
  std::string hoveredId_;
  bool readerDrag_ = false;
  float readerDownX_ = 0.0f;
  float readerDownY_ = 0.0f;
  float readerDragDx_ = 0.0f;

  // Runtime timers.
  bool running_ = true;
  float time_ = 0.0f;
  float fade_ = 0.0f;
  std::string toastText_;
  float toastTimer_ = 0.0f;
  bool saveDirty_ = false;
  float saveDirtyTimer_ = 0.0f;

  // Automated test.
  std::string autotestDir_;
  bool autoTestOk_ = true;
  int autoCaptureCount_ = 0;
};

}  // namespace hotel
