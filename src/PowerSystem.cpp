#include "hotel/PowerSystem.hpp"

#include <cmath>

namespace hotel {

void PowerSystem::reset() { energy_ = 100.0f; }

void PowerSystem::update(float dt) {
  if (dt <= 0.0f) return;
  energy_ = std::max(0.0f, energy_ - drainPerSecond_ * dt);
}

int PowerSystem::energyRounded() const { return clampi(static_cast<int>(std::lround(energy_)), 0, 100); }

std::string PowerSystem::hudLabel() const { return "ENERGIA " + std::to_string(energyRounded()) + "%"; }

}  // namespace hotel
