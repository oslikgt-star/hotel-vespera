#include "hotel/CameraSystem.hpp"

namespace hotel {

CameraSystem::CameraSystem() {
  feeds_ = {
      {"recepcao", "Recepção", "Térreo — balcão principal", false, false},
      {"corredor_servico", "Corredor de serviço", "Acesso à manutenção", false, false},
      {"elevador", "Elevador", "Hall dos hóspedes", false, false},
      {"lavanderia", "Lavanderia", "Subsolo — lavanderia", false, false},
      {"cozinha", "Cozinha", "Térreo — copa e cozinha", false, false},
      {"andar_13", "Andar 13", "Registro bloqueado", false, true},
  };
}

std::string CameraSystem::statusLine() const {
  if (!online_) return "Monitor offline · sistema de câmeras previsto para a v0.3.0";
  return "Monitor online";
}

}  // namespace hotel
