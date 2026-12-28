#pragma once

#include "hotel/EnemyTypes.hpp"

#include <string>

namespace hotel {

// HELENA - camareira. Canon: associated with the cleaning cart and the
// maintenance gate / service corridor. Identity, state enum and update
// signature only in v0.1.0 Alpha; AI inactive until v0.4.0+.
class Helena {
 public:
  enum class State { Dormant, CartMoving, CrossingServiceGate, Cleaning, Retreating };

  Helena();
  const CharacterInfo& info() const { return info_; }
  State state() const { return state_; }
  bool active() const { return active_; }
  float presence() const { return presence_; }

  void reset();
  void setActive(bool active) { active_ = active; }
  void update(const EnemyContext& ctx);
  std::string stateName() const;

 private:
  CharacterInfo info_;
  State state_ = State::Dormant;
  bool active_ = false;
  float timer_ = 0.0f;
  float presence_ = 0.0f;
};

}  // namespace hotel
