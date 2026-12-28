#include "hotel/NightManager.hpp"

#include <cmath>
#include <cstdio>

namespace hotel {

void NightManager::reset() {
  night_ = 1;
  elapsed_ = 0.0f;
  running_ = false;
  secondsPerGameMinute_ = 2.0f;
}

void NightManager::startNight(int night) {
  night_ = clampi(night, 1, 7);
  elapsed_ = 0.0f;
  running_ = true;
}

void NightManager::update(float dt) {
  if (!running_ || dt <= 0.0f) return;
  elapsed_ += dt;
  const float shiftLength = static_cast<float>(kShiftGameMinutes) * secondsPerGameMinute_;
  if (elapsed_ >= shiftLength) {
    elapsed_ = shiftLength;
    running_ = false;
  }
}

void NightManager::setSecondsPerGameMinute(float seconds) {
  secondsPerGameMinute_ = std::max(0.01f, seconds);
}

int NightManager::gameMinutes() const {
  const float raw = elapsed_ / std::max(0.01f, secondsPerGameMinute_);
  return clampi(static_cast<int>(std::floor(raw)), 0, kShiftGameMinutes);
}

int NightManager::hour() const { return gameMinutes() / 60; }

int NightManager::minute() const { return gameMinutes() % 60; }

std::string NightManager::clockString() const {
  char buffer[16];
  std::snprintf(buffer, sizeof(buffer), "%02d:%02d", hour(), minute());
  return buffer;
}

std::string NightManager::nightLabel() const {
  char buffer[32];
  std::snprintf(buffer, sizeof(buffer), "NOITE %02d", night_);
  return buffer;
}

}  // namespace hotel
