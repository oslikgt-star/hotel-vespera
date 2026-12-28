#include "hotel/Elias.hpp"

namespace hotel {

Elias::Elias() {
  info_ = {
      "elias",
      "Elias",
      "Recepcionista",
      "Sino do balcão",
      "Sino do balcão. Falha quando encarado.",
      "Recepcionista do Hotel Véspera. Seu sinal é o sino do balcão; quando o jogador o encara, sua presença sofre interferência. "
      "Primeiro antagonista planejado para a v0.4.0 Alpha.",
      "characters/elias.bmp",
  };
}

void Elias::reset() {
  state_ = State::Dormant;
  timer_ = 0.0f;
  presence_ = 0.0f;
  active_ = false;
}

void Elias::update(const EnemyContext& ctx) {
  // Scaffolding only: EnemyManager keeps every character inactive in v0.1.
  if (!active_ || ctx.dt <= 0.0f) return;
  timer_ += ctx.dt;
  switch (state_) {
    case State::Dormant:
      presence_ = 0.0f;
      if (timer_ >= 8.0f) {
        state_ = State::BellRinging;
        timer_ = 0.0f;
      }
      break;
    case State::BellRinging:
      presence_ = clampf(timer_ / 3.0f, 0.0f, 1.0f);
      if (timer_ >= 4.0f) {
        state_ = State::Watching;
        timer_ = 0.0f;
      }
      break;
    case State::Watching:
      presence_ = 0.6f;
      if (timer_ >= 12.0f) {
        state_ = State::Interference;
        timer_ = 0.0f;
      }
      break;
    case State::Interference:
      presence_ = 1.0f - clampf(timer_ / 5.0f, 0.0f, 1.0f);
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

std::string Elias::stateName() const {
  switch (state_) {
    case State::Dormant: return "Dormant";
    case State::BellRinging: return "BellRinging";
    case State::Watching: return "Watching";
    case State::Interference: return "Interference";
    case State::Retreating: return "Retreating";
  }
  return "Dormant";
}

}  // namespace hotel
