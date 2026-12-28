#pragma once

#include "hotel/Common.hpp"

#include <string>

namespace hotel {

// Authoritative night clock (00:00 -> 06:00) and night index (1..7, where 7
// is the secret "QUARTO 013" night). v0.1.0 Alpha creates the state and can
// advance it in isolation, but the playable night loop is not enabled yet;
// the office HUD shows the starting clock with the "turno de teste" tag.
// The full 00h-06h loop, win/lose flow and night progression arrive in
// v0.3.0 / v0.7.0 as planned in the roadmap.
class NightManager {
 public:
  void reset();
  void startNight(int night);
  void update(float dt);
  void setSecondsPerGameMinute(float seconds);

  int currentNight() const { return night_; }
  float elapsedSeconds() const { return elapsed_; }
  int gameMinutes() const;
  int hour() const;
  int minute() const;
  std::string clockString() const;
  std::string nightLabel() const;
  bool shiftComplete() const { return elapsed_ >= kShiftGameMinutes * secondsPerGameMinute_; }
  bool running() const { return running_; }
  void setRunning(bool running) { running_ = running; }

  static constexpr int kShiftGameMinutes = 6 * 60;

 private:
  int night_ = 1;
  float elapsed_ = 0.0f;
  float secondsPerGameMinute_ = 2.0f;
  bool running_ = false;
};

}  // namespace hotel
