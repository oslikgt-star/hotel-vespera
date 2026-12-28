#pragma once

#include "hotel/Common.hpp"

#include <string>

namespace hotel {

// Single source of truth for the building's power level.
// v0.1.0 Alpha: the value is shown in the office HUD and drains slowly to
// prove the wiring; blackout consequences and camera/device drain arrive in
// v0.3.0 Alpha. No other system owns a second power counter.
class PowerSystem {
 public:
  void reset();
  void update(float dt);
  float energyPercent() const { return energy_; }
  int energyRounded() const;
  bool blackout() const { return energy_ <= 0.0f; }
  void setDrainPerSecond(float value) { drainPerSecond_ = std::max(0.0f, value); }
  float drainPerSecond() const { return drainPerSecond_; }
  std::string hudLabel() const;

 private:
  float energy_ = 100.0f;
  float drainPerSecond_ = 0.015f;  // placeholder drain, no gameplay effect in v0.1
};

}  // namespace hotel
