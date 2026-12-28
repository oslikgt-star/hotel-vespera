#pragma once

#include "hotel/EnemyTypes.hpp"

#include <string>

namespace hotel {

// ELIAS - recepcionista. Canon: associated with the front-desk bell and
// suffers interference when stared at. v0.1.0 Alpha ships identity, a state
// enum and the update signature only; the AI is inactive until v0.4.0 Alpha.
class Elias {
 public:
  enum class State { Dormant, BellRinging, Watching, Interference, Retreating };

  Elias();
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
