#pragma once

#include "hotel/EnemyTypes.hpp"

#include <string>

namespace hotel {

// ARTUR - the small guest / child. Canon: associated with the elevator and
// the 13th floor; the player can reset the elevator panel. Identity, state
// enum and update signature only in v0.1.0 Alpha; AI and elevator integration
// are planned for v0.4.0+.
class Artur {
 public:
  enum class State { Dormant, ElevatorCalling, PanelGlitching, Peeking, Retreating };

  Artur();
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
