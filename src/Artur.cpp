#include "hotel/Artur.hpp"

namespace hotel {

Artur::Artur() {
  info_ = {
      "artur",
      "Artur",
      "Pequeno hóspede",
      "Elevador · 13º andar",
      "Elevador e 13º andar. Painel reiniciável.",
      "Criança ligada ao elevador e ao 13º andar. O jogador pode reiniciar o painel do elevador para conter sua aproximação. "
      "Planejado para a v0.4.0 Alpha, com integração ao futuro sistema do elevador.",
      "characters/artur.bmp",
  };
}

void Artur::reset() {
  state_ = State::Dormant;
  timer_ = 0.0f;
  presence_ = 0.0f;
  active_ = false;
}

void Artur::update(const EnemyContext& ctx) {
  // Scaffolding only: inactive in v0.1.0 Alpha.
  if (!active_ || ctx.dt <= 0.0f) return;
  timer_ += ctx.dt;
  switch (state_) {
    case State::Dormant:
      presence_ = 0.0f;
      if (timer_ >= 12.0f) {
        state_ = State::ElevatorCalling;
        timer_ = 0.0f;
      }
      break;
    case State::ElevatorCalling:
      presence_ = clampf(timer_ / 4.0f, 0.0f, 1.0f) * 0.6f;
      if (timer_ >= 5.0f) {
        state_ = State::PanelGlitching;
        timer_ = 0.0f;
      }
      break;
    case State::PanelGlitching:
      presence_ = 0.8f;
      if (timer_ >= 3.0f) {
        state_ = State::Peeking;
        timer_ = 0.0f;
      }
      break;
    case State::Peeking:
      presence_ = 1.0f;
      if (timer_ >= 4.0f) {
        state_ = State::Retreating;
        timer_ = 0.0f;
      }
      break;
    case State::Retreating:
      presence_ = 0.0f;
      if (timer_ >= 3.0f) {
        state_ = State::Dormant;
        timer_ = 0.0f;
      }
      break;
  }
}

std::string Artur::stateName() const {
  switch (state_) {
    case State::Dormant: return "Dormant";
    case State::ElevatorCalling: return "ElevatorCalling";
    case State::PanelGlitching: return "PanelGlitching";
    case State::Peeking: return "Peeking";
    case State::Retreating: return "Retreating";
  }
  return "Dormant";
}

}  // namespace hotel
