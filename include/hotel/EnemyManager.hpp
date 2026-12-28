#pragma once

#include "hotel/Artur.hpp"
#include "hotel/Elias.hpp"
#include "hotel/Guest.hpp"
#include "hotel/Helena.hpp"

#include <string>

namespace hotel {

// Owns the four antagonists and is the only place that ticks their state
// machines. In v0.1.0 Alpha the manager is intentionally disabled: it exposes
// character data (used by the "Sobre" screen) and the update contract for
// v0.4.0 Alpha, without spawning, hunting or harming the player.
class EnemyManager {
 public:
  EnemyManager();

  bool enabled() const { return enabled_; }
  void setEnabled(bool enabled);
  void resetAll();
  void update(const EnemyContext& ctx);

  Elias& elias() { return elias_; }
  const Elias& elias() const { return elias_; }
  Helena& helena() { return helena_; }
  const Helena& helena() const { return helena_; }
  Artur& artur() { return artur_; }
  const Artur& artur() const { return artur_; }
  Guest& guest() { return guest_; }
  const Guest& guest() const { return guest_; }

  // Highest presence value among active characters (0 in v0.1).
  float threatLevel() const;

 private:
  Elias elias_;
  Helena helena_;
  Artur artur_;
  Guest guest_;
  bool enabled_ = false;
};

}  // namespace hotel
