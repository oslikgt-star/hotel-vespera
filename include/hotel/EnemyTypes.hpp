#pragma once

#include "hotel/Common.hpp"

#include <string>

namespace hotel {

// Static identity of a character. The same data feeds the "Sobre" dossiers,
// the future camera/event systems and the documentation, avoiding drift
// between canon and code.
struct CharacterInfo {
  std::string id;
  std::string name;
  std::string role;
  std::string cue;
  std::string shortLine;
  std::string summary;
  std::string assetPath;
};

// Read-only snapshot passed to enemy state machines each frame. v0.1.0 Alpha
// only defines the contract; the AI update loop is off until v0.4.0 Alpha.
struct EnemyContext {
  float dt = 0.0f;
  int night = 1;
  float powerPercent = 100.0f;
  float lucidityPercent = 100.0f;
  bool monitorOpen = false;
  bool camerasWatched = false;
  bool phoneBusy = false;
  float playerPan = 320.0f;
};

}  // namespace hotel
