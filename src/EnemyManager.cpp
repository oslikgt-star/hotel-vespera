#include "hotel/EnemyManager.hpp"

namespace hotel {

EnemyManager::EnemyManager() { resetAll(); }

void EnemyManager::setEnabled(bool enabled) {
  enabled_ = enabled;
  elias_.setActive(enabled);
  helena_.setActive(enabled);
  artur_.setActive(enabled);
  guest_.setActive(enabled);
  if (!enabled) resetAll();
}

void EnemyManager::resetAll() {
  elias_.reset();
  helena_.reset();
  artur_.reset();
  guest_.reset();
}

void EnemyManager::update(const EnemyContext& ctx) {
  // v0.1.0 Alpha: the AI loop stays off. The hooks exist so v0.4.0 can turn
  // the characters on without restructuring the game loop.
  if (!enabled_) return;
  elias_.update(ctx);
  helena_.update(ctx);
  artur_.update(ctx);
  guest_.update(ctx);
}

float EnemyManager::threatLevel() const {
  return std::max(std::max(elias_.presence(), helena_.presence()), std::max(artur_.presence(), guest_.presence()));
}

}  // namespace hotel
