#include "hotel/LuciditySystem.hpp"

#include <cmath>

namespace hotel {

void LuciditySystem::reset() { lucidity_ = 100.0f; }

void LuciditySystem::update(float dt) {
  if (dt <= 0.0f) return;
  lucidity_ = clampf(lucidity_ - baseDrainPerSecond_ * dt, 0.0f, 100.0f);
}

void LuciditySystem::addDisturbance(float amount) { lucidity_ = clampf(lucidity_ - std::max(0.0f, amount), 0.0f, 100.0f); }

int LuciditySystem::lucidityRounded() const { return clampi(static_cast<int>(std::lround(lucidity_)), 0, 100); }

std::string LuciditySystem::hudLabel() const { return "LUCIDEZ " + std::to_string(lucidityRounded()) + "%"; }

}  // namespace hotel
