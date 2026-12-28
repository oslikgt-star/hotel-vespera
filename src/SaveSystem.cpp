#include "hotel/SaveSystem.hpp"

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <sstream>
#include <sys/stat.h>
#include <sys/types.h>

namespace hotel {

namespace {

constexpr const char* kMagic = "HOTEL_VESPERA_SAVE";
constexpr int kVersion = 1;

bool makeDirectories(const std::string& path) {
  if (path.empty()) return false;
  std::string current;
  size_t i = 0;
  if (path[0] == '/') {
    current = "/";
    i = 1;
  }
  while (i <= path.size()) {
    size_t slash = path.find('/', i);
    const std::string part = path.substr(i, slash == std::string::npos ? std::string::npos : slash - i);
    if (!part.empty()) {
      if (!current.empty() && current.back() != '/') current += '/';
      current += part;
      if (mkdir(current.c_str(), 0700) != 0 && errno != EEXIST) {
        return false;
      }
    }
    if (slash == std::string::npos) break;
    i = slash + 1;
  }
  return true;
}

bool parseBool(const std::string& v) { return v == "1" || v == "true"; }

std::string nowString() {
  std::time_t t = std::time(nullptr);
  std::tm tm{};
#if defined(_WIN32)
  localtime_s(&tm, &t);
#else
  localtime_r(&t, &tm);
#endif
  char buffer[32];
  std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &tm);
  return buffer;
}

}  // namespace

void Settings::sanitize() {
  master = clampi(master, 0, 100);
  ambience = clampi(ambience, 0, 100);
  sfx = clampi(sfx, 0, 100);
  quality = clampi(quality, 0, 1);
  drag = clampi(drag, 40, 200);
  vignette = clampi(vignette, 0, 1);
  grain = clampi(grain, 0, 1);
  keepAwake = clampi(keepAwake, 0, 1);
}

bool SaveSystem::init(const std::string& directoryOverride) {
  directory_.clear();
  if (!directoryOverride.empty()) {
    directory_ = directoryOverride;
    makeDirectories(directory_);
    if (!directory_.empty() && directory_.back() != '/') directory_ += '/';
  } else {
    char* pref = SDL_GetPrefPath("HotelVespera", "HotelVespera");
    if (pref) {
      directory_ = pref;
      SDL_free(pref);
    }
  }
  if (directory_.empty()) {
    // Last resort: current working directory.
    directory_ = "./";
  }
  filePath_ = directory_ + "savegame.dat";
  struct stat st{};
  hasSaveOnDisk_ = (stat(filePath_.c_str(), &st) == 0 && st.st_size > 0);
  SDL_Log("HOTEL: save em %s", filePath_.c_str());
  return true;
}

bool SaveSystem::load() {
  data_ = SaveData{};
  hasSaveOnDisk_ = false;
  std::ifstream in(filePath_);
  if (!in) return false;

  std::string line;
  if (!std::getline(in, line)) return false;
  std::istringstream header(line);
  std::string magic;
  int version = 0;
  header >> magic >> version;
  if (magic != kMagic || version != kVersion) {
    SDL_Log("HOTEL: save incompativel ou corrompido (cabecalho invalido)");
    return false;
  }

  bool sawEnd = false;
  while (std::getline(in, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line == "END") {
      sawEnd = true;
      break;
    }
    const size_t eq = line.find('=');
    if (eq == std::string::npos) continue;
    const std::string key = line.substr(0, eq);
    const std::string value = line.substr(eq + 1);
    if (key == "master") data_.settings.master = std::atoi(value.c_str());
    else if (key == "ambience") data_.settings.ambience = std::atoi(value.c_str());
    else if (key == "sfx") data_.settings.sfx = std::atoi(value.c_str());
    else if (key == "quality") data_.settings.quality = std::atoi(value.c_str());
    else if (key == "fullscreen") data_.settings.fullscreen = parseBool(value);
    // Chaves novas da v0.2.0: saves da v0.1 não as trazem e mantêm os padrões.
    else if (key == "dragSensitivity") data_.settings.drag = std::atoi(value.c_str());
    else if (key == "vignette") data_.settings.vignette = std::atoi(value.c_str());
    else if (key == "grain") data_.settings.grain = std::atoi(value.c_str());
    else if (key == "keepAwake") data_.settings.keepAwake = std::atoi(value.c_str());
    else if (key == "hasProgress") data_.hasProgress = parseBool(value);
    else if (key == "currentNight") data_.currentNight = std::atoi(value.c_str());
    else if (key == "shiftsStarted") data_.shiftsStarted = std::atoi(value.c_str());
    else if (key == "officePan") data_.officePan = static_cast<float>(std::atof(value.c_str()));
    else if (key == "lastSaved") data_.lastSaved = value;
  }
  if (!sawEnd) {
    SDL_Log("HOTEL: save truncado; usando somente os campos validos");
  }
  data_.settings.sanitize();
  data_.currentNight = clampi(data_.currentNight, 1, 7);
  data_.shiftsStarted = std::max(0, data_.shiftsStarted);
  data_.officePan = clampf(data_.officePan, 0.0f, kMaxPan);
  hasSaveOnDisk_ = true;
  return true;
}

bool SaveSystem::save() {
  data_.settings.sanitize();
  data_.currentNight = clampi(data_.currentNight, 1, 7);
  data_.shiftsStarted = std::max(0, data_.shiftsStarted);
  data_.officePan = clampf(data_.officePan, 0.0f, kMaxPan);
  data_.lastSaved = nowString();

  const std::string tempPath = filePath_ + ".tmp";
  {
    std::ofstream out(tempPath, std::ios::out | std::ios::trunc);
    if (!out) {
      SDL_Log("HOTEL: nao foi possivel gravar %s", tempPath.c_str());
      return false;
    }
    out << kMagic << ' ' << kVersion << '\n';
    out << "master=" << data_.settings.master << '\n';
    out << "ambience=" << data_.settings.ambience << '\n';
    out << "sfx=" << data_.settings.sfx << '\n';
    out << "quality=" << data_.settings.quality << '\n';
    out << "fullscreen=" << (data_.settings.fullscreen ? 1 : 0) << '\n';
    out << "dragSensitivity=" << data_.settings.drag << '\n';
    out << "vignette=" << data_.settings.vignette << '\n';
    out << "grain=" << data_.settings.grain << '\n';
    out << "keepAwake=" << data_.settings.keepAwake << '\n';
    out << "hasProgress=" << (data_.hasProgress ? 1 : 0) << '\n';
    out << "currentNight=" << data_.currentNight << '\n';
    out << "shiftsStarted=" << data_.shiftsStarted << '\n';
    out << "officePan=" << data_.officePan << '\n';
    out << "lastSaved=" << data_.lastSaved << '\n';
    out << "END\n";
    out.flush();
    out.close();
    if (!out) return false;
  }
  if (std::rename(tempPath.c_str(), filePath_.c_str()) != 0) {
    // Some Android storage layers dislike rename over an existing file.
    std::remove(filePath_.c_str());
    if (std::rename(tempPath.c_str(), filePath_.c_str()) != 0) {
      std::remove(tempPath.c_str());
      SDL_Log("HOTEL: falha ao substituir %s: %s", filePath_.c_str(), std::strerror(errno));
      return false;
    }
  }
  hasSaveOnDisk_ = true;
  return true;
}

}  // namespace hotel
