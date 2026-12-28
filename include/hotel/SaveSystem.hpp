#pragma once

#include "hotel/Common.hpp"

#include <string>

namespace hotel {

struct Settings {
  int master = 80;     // 0..100
  int ambience = 70;   // 0..100
  int sfx = 80;        // 0..100
  int quality = 1;     // 0 = Baixo, 1 = Alto
  bool fullscreen = false;
  int drag = 100;      // 40..200 (%) — multiplicador do arrasto no Player
  int vignette = 1;    // 0/1 — independente de grain; "Baixo" desliga ambos
  int grain = 1;       // 0/1 — independente de vignette; "Baixo" desliga ambos
  int keepAwake = 1;   // 0/1 — manter tela acesa apenas no escritório

  void reset() { *this = Settings{}; }
  void sanitize();
};

struct SaveData {
  Settings settings;
  bool hasProgress = false;
  int currentNight = 1;
  int shiftsStarted = 0;
  float officePan = 320.0f;
  std::string lastSaved;
};

// Stores settings and lightweight progression in a plain-text file
// ("savegame.dat"). On Android the file lives in the app's private data
// directory (SDL_GetPrefPath); on desktop it can be redirected with
// --save-dir for automated tests.
class SaveSystem {
 public:
  bool init(const std::string& directoryOverride = std::string());
  bool load();
  bool save();
  bool hasSaveOnDisk() const { return hasSaveOnDisk_; }
  const std::string& directory() const { return directory_; }
  const std::string& filePath() const { return filePath_; }

  SaveData& data() { return data_; }
  const SaveData& data() const { return data_; }

 private:
  SaveData data_;
  std::string directory_;
  std::string filePath_;
  bool hasSaveOnDisk_ = false;
};

}  // namespace hotel
