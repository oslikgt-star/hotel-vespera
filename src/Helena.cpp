#include "hotel/Helena.hpp"

namespace hotel {

Helena::Helena() {
  info_ = {
      "helena",
      "Helena",
      "Camareira",
      "Carrinho de limpeza · portão de manutenção",
      "Carrinho de limpeza e corredor de serviço.",
      "Camareira do Hotel Véspera. Está ligada ao carrinho de limpeza e ao portão de manutenção / corredor de serviço. "
      "Planejada para a v0.4.0 Alpha como segundo antagonista.",
      "characters/helena.bmp",
  };
}

void Helena::reset() {
  state_ = State::Dormant;
  timer_ = 0.0f;
  presence_ = 0.0f;
  active_ = false;
}

void Helena::update(const EnemyContext& ctx) {
  // Scaffolding only: inactive in v0.1.0 Alpha.
  if (!active_ || ctx.dt <= 0.0f) return;
  timer_ += ctx.dt;
  switch (state_) {
    case State::Dormant:
      presence_ = 0.0f;
      if (timer_ >= 10.0f) {
        state_ = State::CartMoving;
        timer_ = 0.0f;
      }
      break;
    case State::CartMoving:
      presence_ = clampf(timer_ / 5.0f, 0.0f, 1.0f);
      if (timer_ >= 6.0f) {
        state_ = State::CrossingServiceGate;
        timer_ = 0.0f;
      }
      break;
    case State::CrossingServiceGate:
      presence_ = 0.7f;
      if (timer_ >= 6.0f) {
        state_ = State::Cleaning;
        timer_ = 0.0f;
      }
      break;
    case State::Cleaning:
      presence_ = 0.7f;
      if (timer_ >= 5.0f) {
        state_ = State::Retreating;
        timer_ = 0.0f;
      }
      break;
    case State::Retreating:
      presence_ = 0.0f;
      if (timer_ >= 4.0f) {
        state_ = State::Dormant;
        timer_ = 0.0f;
      }
      break;
  }
}

std::string Helena::stateName() const {
  switch (state_) {
    case State::Dormant: return "Dormant";
    case State::CartMoving: return "CartMoving";
    case State::CrossingServiceGate: return "CrossingServiceGate";
    case State::Cleaning: return "Cleaning";
    case State::Retreating: return "Retreating";
  }
  return "Dormant";
}

}  // namespace hotel
