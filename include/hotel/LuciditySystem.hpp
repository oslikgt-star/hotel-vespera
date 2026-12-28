#pragma once

#include "hotel/Common.hpp"

#include <string>

namespace hotel {

// Tracks the protagonist's lucidity (0..100). v0.1.0 Alpha keeps it stable:
// disturbances, illusions and visual/audio effects are scheduled for
// v0.5.0 Alpha. Other systems query this class instead of storing a copy.
class LuciditySystem {
 public:
  void reset();
  void update(float dt);
  void addDisturbance(float amount);
  float lucidityPercent() const { return lucidity_; }
  int lucidityRounded() const;
  bool unstable() const { return lucidity_ < 50.0f; }
  void setBaseDrainPerSecond(float value) { baseDrainPerSecond_ = std::max(0.0f, value); }
  std::string hudLabel() const;

 private:
  float lucidity_ = 100.0f;
  float baseDrainPerSecond_ = 0.0f;
};

}  // namespace hotel
