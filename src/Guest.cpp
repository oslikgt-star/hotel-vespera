#include "hotel/Guest.hpp"

namespace hotel {

Guest::Guest() {
  info_ = {
      "hospede",
      "O Hóspede",
      "Entidade especial",
      "Terno antigo · ilusões x aparições reais",
      "Terno antigo. Quer que você deixe a recepção.",
      "Homem de terno antigo. Tenta convencer o jogador a abandonar a recepção; a bíblia distingue ilusões de aparições reais. "
      "Planejado para as versões v0.4.0 e v0.5.0 Alpha.",
      "characters/hospede.bmp",
  };
}

void Guest::reset() {
  state_ = State::Dormant;
  timer_ = 0.0f;
  presence_ = 0.0f;
  active_ = false;
}

void Guest::update(const EnemyContext& ctx) {
  // Scaffolding only: inactive in v0.1.0 Alpha.
  if (!active_ || ctx.dt <= 0.0f) return;
  timer_ += ctx.dt;
  switch (state_) {
    case State::Dormant:
      presence_ = 0.0f;
      if (timer_ >= 15.0f) {
        state_ = State::Illusion;
        timer_ = 0.0f;
      }
      break;
    case State::Illusion:
      presence_ = 0.35f;
      if (timer_ >= 5.0f) {
        state_ = State::Knocking;
        timer_ = 0.0f;
      }
      break;
    case State::Knocking:
      presence_ = 0.55f;
      if (timer_ >= 4.0f) {
        state_ = State::Apparition;
        timer_ = 0.0f;
      }
      break;
    case State::Apparition:
      presence_ = 0.85f;
      if (timer_ >= 4.0f) {
        state_ = State::Persuading;
        timer_ = 0.0f;
      }
      break;
    case State::Persuading:
      presence_ = 1.0f;
      if (timer_ >= 8.0f) {
        state_ = State::Retreating;
        timer_ = 0.0f;
      }
      break;
    case State::Retreating:
      presence_ = 0.0f;
      if (timer_ >= 5.0f) {
        state_ = State::Dormant;
        timer_ = 0.0f;
      }
      break;
  }
}

std::string Guest::stateName() const {
  switch (state_) {
    case State::Dormant: return "Dormant";
    case State::Illusion: return "Illusion";
    case State::Knocking: return "Knocking";
    case State::Apparition: return "Apparition";
    case State::Persuading: return "Persuading";
    case State::Retreating: return "Retreating";
  }
  return "Dormant";
}

}  // namespace hotel
