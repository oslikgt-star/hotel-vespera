#pragma once

#include "hotel/EnemyTypes.hpp"

#include <string>

namespace hotel {

// O HÓSPEDE - the guest in the old suit. Canon: tries to convince the player
// to abandon the reception; illusions must be distinguishable from real
// apparitions. Identity, state enum and update signature only in v0.1.0
// Alpha; AI/illusions arrive from v0.4.0 to v0.5.0.
class Guest {
 public:
  enum class State { Dormant, Illusion, Knocking, Apparition, Persuading, Retreating };

  Guest();
  const CharacterInfo& info() const { return info_; }
  State state() const { return state_; }
  bool active() const { return active_; }
  bool illusionActive() const { return state_ == State::Illusion; }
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
