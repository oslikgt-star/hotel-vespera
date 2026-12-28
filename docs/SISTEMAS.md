# Sistemas — HOTEL VÉSPERA

Este documento separa o que **existe no código** (Fase 1) do que é **planejado** para as fases seguintes, seguindo a bíblia e o `ROADMAP.md`. Nada da coluna “planejado” deve ser tratado como implementado.

## 1. Implementado (Fase 1 — verificado por leitura de código e auditoria estática)

| Sistema | Onde | O que faz | Limites conhecidos |
|---|---|---|---|
| Sessão / noite atual | `Core/HotelGameInstance` | Guarda `CurrentNight` em memória, com clamp 1..7; `AdvanceNight` para no teto 7; `ResetSession` volta a 1 | Não persiste (sem save); não há relógio nem loop de noite |
| Modo de jogo | `Core/HotelGameMode` | Define o pawn (`AHotelPlayerCharacter`), garante a recepção e cria `APlayerStart` com tag `HotelVesperaStart` em `(-320, 0, 100)` | — |
| Personagem primeira pessoa | `Player/HotelPlayerCharacter` | Cápsula 42 × 96 cm, câmera na altura dos olhos, andar, olhar, pular, interagir, toque curto (≤ 60 px) para interagir | Sensibilidade de câmera ainda fixa; sem animação/modelo |
| Interação | `Player/HotelInteractable` + `Player/HotelInteractionComponent` | Interface `IHotelInteractable` (`BlueprintNativeEvent` + `Execute_*`); trace por `ECC_Visibility` a cada 0,1 s, alcance 300 cm; prompt em tela; `TryInteract()` | Prompt via mensagem de debug (pode não aparecer em Shipping); sem feedback sonoro/visual no alvo |
| Recepção provisória | `World/HotelReceptionPlaceholder` | Sala fechada 18 × 12 × 4 m, piso/paredes/teto, vigas, pilastras, porta simbólica, balcão, prateleiras/livros, sino, tapete; 4 luzes em lúmens; formas do motor (`/Engine/BasicShapes`) | Cores dependem do `BasicShapeMaterial` expor `Color`; iluminação/exposição a validar em PIE; 3 luzes com sombra podem pesar em celular |
| Bilhete de boas-vindas | `World/HotelWelcomeNoteActor` | Ator interativo; mostra *“Bem-vindo de volta, senhor. Seu quarto continua reservado.”* + noite atual (tela e log) | Mensagem via `AddOnScreenDebugMessage`; só o bilhete é interativo |
| Entrada | `Config/DefaultInput.ini` + código | WASD + mouse + Espaço + E; gamepad; joysticks virtuais do motor; toque curto interage | No Android, joysticks virtuais e toque ainda **não testados em aparelho** |

Detalhes técnicos completos: [`ARQUITETURA.md`](ARQUITETURA.md). Auditoria: [`AUDITORIA_FASE_1.md`](AUDITORIA_FASE_1.md).

## 2. Planejado — Fase 2 (Mecânicas Básicas)

| Sistema | Classe/componente previsto | Responsabilidade |
|---|---|---|
| Relógio e estado da noite | `HotelNightManager` | Fonte autoritativa do horário 00h–06h e do estado da noite; emite eventos para os demais sistemas |
| Energia | `HotelPowerComponent` | Fonte única de energia; consumo por equipamento; outros sistemas pedem via API (sem disputa) |
| Câmeras de segurança | `HotelCameraManager` (+ `CameraWidget`) | Câmeras com interferência; lê energia do `HotelPowerComponent`; não decide progressão |
| HUD / interface | `HotelHUD` (UMG leve) | Lê estado por delegates; legível em celular; substitui prompts de debug |
| Portão de manutenção | componente/ator interativo | Ligado ao corredor de serviço (Helena) |
| Telefone | `HotelPhoneSystem` | Mensagens por noite/momento, dirigidas pelo `HotelNightManager` |
| Elevador (base) | `HotelElevatorSystem` | Base do painel do elevador; integração com Artur/13º andar na Fase 3 |
| Câmeras/controles móveis | Ajustes de input/UI | Sensibilidade, áreas seguras/notch, resposta dos joysticks |

## 3. Planejado — Fase 3 (IA)

| Sistema | Classe prevista | Responsabilidade |
|---|---|---|
| Base de inimigos | `AHotelEnemyBase` | Percepção, estados (patrulha, suspeita, perseguição, busca, interação), regras de gameplay; consulta Noite/Energia/Lucidez/ações do jogador sem duplicar estado global |
| Elias | derivada de `AHotelEnemyBase` | Recepcionista; sino do balcão; interfere quando encarado |
| Helena | derivada de `AHotelEnemyBase` | Camareira; carrinho; corredor de serviço / portão de manutenção |
| Artur | derivada de `AHotelEnemyBase` | Criança; elevador; 13º andar; reiniciar painel |
| Hóspede | derivada de `AHotelEnemyBase` | Terno antigo; tenta convencer o jogador a abandonar a recepção; ilusões x aparições reais |
| Dificuldade | regras no inimigo/base | Ajuste por noite e por progresso, testado para ser justo e legível |

## 4. Planejado — Fase 4 (Terror Psicológico)

| Sistema | Classe prevista | Responsabilidade |
|---|---|---|
| Lucidez | `HotelLucidityComponent` | Estado de lucidez que afeta a **apresentação** e controla ilusões com pistas; não bloqueia injustamente o controle; não é fonte de verdade narrativa |
| Ilusões | eventos controlados | Sempre com pista de que podem ser ilusão; nunca roubam a progressão |
| Interferências | visual/sonora | Integradas a câmeras, entidades e lucidez |
| Áudio dinâmico | subsistema de áudio | Camadas e respostas a eventos; a implementação de áudio de jogo entra de verdade na Fase 6, com ganchos preparados antes |

## 5. Planejado — Fase 5 (História)

| Sistema | Classe prevista | Responsabilidade |
|---|---|---|
| Livro de hóspedes | `HotelGuestbookSystem` | Registro de hóspedes como fonte de pistas |
| Gravações, documentos e pistas | dados narrativos (`HotelNightData` etc.) | Textos e áudios das 6 noites; ligação de 1979; arquivo subterrâneo |
| Eventos narrativos | controlados pelo `HotelNightManager` | 6 noites + Noite 7 “QUARTO 013” desbloqueada após as 6 noites e os segredos |
| Segredos | botão do 13º andar etc. | Conectam o elevador (Artur) ao 13º andar e à Noite 7 |
| Finais | condições dos 5 finais | A Última Reserva, O Novo Gerente, Check-out, Quarto 013, O Primeiro Hóspede |

## 6. Planejado — Fase 6 (Finalização)

- Menus (`MainMenuWidget`), save/load (`HotelSaveGame`/`USaveGame`, incluindo noite atual, progresso, segredos e configurações), configurações (áudio, vídeo, controles, acessibilidade).
- Assets definitivos (personagens, ambientes, props, materiais, texturas), animações, iluminação final e áudio completo.
- Otimização Android (luzes/sombras, texturas, tempo de carregamento, memória, tamanho do APK), QA em dispositivos e build de distribuição.
- Avaliação registrada de atualização de engine/API alvo (target SDK 35+ exigido pela Google Play desde 31/08/2025) e decisão sobre publicação em loja.

## 7. Regras de arquitetura para qualquer sistema novo

- **Uma única fonte de verdade por estado:** relógio/noite = `HotelNightManager`; energia = `HotelPowerComponent`; save = `HotelSaveGame`.
- **Lógica em C++; apresentação em Blueprints/UMG** quando houver assets.
- **Sem `Tick` desnecessário:** preferir timers, eventos e delegates.
- **Nada de sistema vazio:** só criar classe quando a fase exigir e com teste.
- **Documentar o que foi testado:** cada sistema novo atualiza este arquivo, o `CHANGELOG.md` e o doc da fase.
