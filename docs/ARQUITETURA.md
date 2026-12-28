# Arquitetura Técnica Definitiva — HOTEL VÉSPERA

> Documento alinhado ao código real da Fase 1 e ao plano oficial das 6 fases. **Sem compilação/teste neste ambiente Linux (sem UE instalado).** Auditoria estática em [`AUDITORIA_FASE_1.md`](AUDITORIA_FASE_1.md); guia Android em [`ANDROID.md`](ANDROID.md); estado da fase em [`FASE_1.md`](FASE_1.md).

## 1. Visão geral
HOTEL VÉSPERA é um jogo de terror psicológico em primeira pessoa (UE 5.4.4, C++, Windows), ambientado em 1998 no Hotel Véspera (inaugurado em 1924 por Augusto Valença; fechado oficialmente em 1979 por "problemas estruturais"). A premissa: o Projeto Véspera (central subterrânea) registrava hábitos/comportamentos/preferências de hóspedes para atendimento automatizado/personalizado; obsessão de Augusto por preservar memórias e padrões; equipamentos continuam funcionando; sobrenatural **ambíguo**.

A arquitetura separa **lógica (C++)** de **apresentação/assets (Blueprints/conteúdo)** — Blueprints só para apresentação quando houver assets, nunca como fonte de verdade de regra de jogo.

## 2. Fases oficiais (fonte de verdade do escopo)
1. **Fase 1 — Preparação**: projeto UE5, estruturas/pastas, input, movimento, interação, iluminação básica.
2. **Fase 2 — Mecânicas Básicas**: interação, câmeras, relógio, energia, interface/HUD, portão de manutenção, telefone; base do painel do elevador.
3. **Fase 3 — IA**: `AHotelEnemyBase` + Elias, Helena, Artur, Hóspede + dificuldade + integração do elevador/13º andar com Artur.
4. **Fase 4 — Terror Psicológico**: lucidez, ilusões com pistas, interferências, eventos controlados, áudio dinâmico.
5. **Fase 5 — História**: gravações, livro de hóspedes, documentos, segredos, eventos narrativos, 7 noites, 5 finais, botão 13, ligação de 1979, arquivo subterrâneo.
6. **Fase 6 — Finalização**: menus, save/load, configurações, áudio, animações, assets definitivos, iluminação, otimização, QA, build Windows.

## 3. Módulo e pastas
- Módulo runtime único: **`HotelVespera`** (`Core`, `CoreUObject`, `Engine`, `InputCore`).
- Subpastas de código (atuais/planejadas): `Core/` (existe), `Player/` (existe), `World/` (existe), `Systems/` (planejado), `Enemies/` (planejado), `UI/` (planejado), `Save/` (planejado), `Data/` (planejado). **Não criar classes vazias**; só criar quando a fase exigir.
- `Content/` organizado por domínio: `Maps, Characters, Environments, Audio, Materials, Textures, Animations, UI` (vazios na Fase 1; sem `.uasset/.umap`).

## 4. O que existe na Fase 1 (real)
- **`UHotelGameInstance`** (`Core/HotelGameInstance`): estado mínimo de sessão. Noite atual em memória, clamp `[1..7]`. `AdvanceNight` para no teto (7) e loga que o desbloqueio da Noite 7 virá na Fase 5. `ResetSession` volta a 1. Sem save.
- **`AHotelGameMode`** (`Core/HotelGameMode`): `DefaultPawnClass = AHotelPlayerCharacter`; no `InitGame` valida GameInstance (acesso via World, com checagem de World nulo) e garante ambiente; `EnsureReceptionEnvironment` spawna `AHotelReceptionPlaceholder` (idempotente); `EnsurePlayerStart` spawna `APlayerStart` em `(-320, 0, 100)` rot `(0, 0, 0)` (valores reais de `DefaultPlayerStartLocation/Rotation`) com tag `HotelVesperaStart`; `ChoosePlayerStart_Implementation` retorna o start próprio. Robusto a falhas (loga e não trava).
- **`AHotelPlayerCharacter`** (`Player/HotelPlayerCharacter`): `ACharacter` FPS, cápsula, `UCameraComponent` (altura olho), `UHotelInteractionComponent`. Input clássico (Axis/Action) mapeado no `DefaultInput.ini`: MoveForward/MoveRight/Turn/LookUp, Jump, Interact(E), mais mapeamentos de gamepad. Em Android/mobile, `BindTouch` trata um toque curto em `Touch1` (até `TouchTapMaxDistance = 60` px de deslocamento) como interação; toques nas áreas dos joysticks virtuais são consumidos pelo `SVirtualJoystick` antes de chegar ao `InputComponent`.
- **`IHotelInteractable`** (`Player/HotelInteractable`): UINTERFACE `UHotelInteractable` + `IHotelInteractable` com `Interact(AHotelPlayerCharacter*)` e `GetInteractionText()` (BlueprintNativeEvent, sem `const`; o UHT não foi executado neste ambiente — o padrão sem `const` é o mais comum e seguro).
- **`UHotelInteractionComponent`** (`Player/HotelInteractionComponent`): timer 0,1 s (`SetTimer`), line trace por `ECC_Visibility` a partir da câmera, alcance configurável (300 cm), mantém alvo atual, mostra prompt `[E] ...` (no Android: `Toque para interagir: ...`), chama `Execute_Interact`/`Execute_GetInteractionText`. Sem Tick.
- **`AHotelReceptionPlaceholder`** (`World/HotelReceptionPlaceholder`): monta geometria/colisão/luzes com `UStaticMesh` básico Cube/Cylinder; materiais dinâmicos tentando parâmetro `Color` do `BasicShapeMaterial` (se não existir, cor padrão; atmosfera vem da iluminação). Spawna `AHotelWelcomeNoteActor`.
- **`AHotelWelcomeNoteActor`** (`World/HotelWelcomeNoteActor`): implementa `IHotelInteractable`; `Interact` mostra texto na tela (`AddOnScreenDebugMessage`) e registra log com noite atual. Caixa de interação posicionada acima do tampo (Z=10, extent Z=10) para não atravessar a mesa.

## 5. Sistemas planejados (NÃO implementados na Fase 1)
- `HotelNightManager` (Fase 2): relógio 00h–06h e estado da noite.
- `HotelPowerComponent` (Fase 2): consumo por equipamento.
- `HotelCameraManager` (Fase 2): câmeras + interferência.
- `HotelElevatorSystem` (Fase 2 base / Fase 3 integração Artur/13º andar).
- `HotelPhoneSystem` (Fase 2): mensagens por noite/momento.
- `HotelHUD`/`CameraWidget`/`MainMenuWidget` (Fases 2/6).
- `AHotelEnemyBase` + Elias, Helena, Artur, Hóspede (Fase 3).
- `HotelLucidityComponent` (Fase 4).
- `HotelGuestbookSystem` + dados narrativos (`HotelNightData` etc.) (Fase 5).
- `HotelSaveGame` (Fase 6).

## 6. Fluxo de comunicação (definitivo)
- **NightManager (autoritativo)**: relógio 00h–06h e estado da noite. Emite eventos; ninguém mais mantém relógio paralelo.
- **PowerComponent (autoritativo energia)**: consumo por equipamento; solicitações via API; **sem disputa por equipamento**.
- **CameraManager**: lê energia; reporta interferência; não decide progressão.
- **Inimigos** (base + 4): consultam NightManager/Power/Lucidez/ações do jogador; não duplicam estado global. Artur integra com Elevador/13º andar (Fase 3).
- **Lucidez**: afeta **apresentação e ilusões controladas com pistas**; nunca bloqueia injustamente o controle do jogador; não é fonte de verdade narrativa.
- **PhoneSystem**: mensagens por noite/momento, dirigidas pelo NightManager.
- **ElevatorSystem**: base Fase 2; integração Artur/13º andar Fase 3.
- **GuestbookSystem**: narrativa/registro.
- **UI/HUD**: lê estado por delegates/subsystems; sem lógica autoritativa.
- **SaveGame (Fase 6)**: serializa estado autoritativo via GameInstance/Managers; uma única fonte de verdade persistida.
- **GameMode**: nascimento/spawn/orquestração de mundo.

## 7. Restrições da Bíblia / Continuidade
- Ano 1998; Hotel Véspera inaugurado em 1924 por Augusto Valença; fechado 1979 (versão oficial: problemas estruturais).
- Projeto Véspera: central subterrânea registrando hábitos/conversas/comportamentos/preferências para atendimento automatizado/personalizado; obsessão por preservar memórias/padrões; equipamentos continuam funcionando.
- Sobrenatural ambíguo. Bilhete: "Bem-vindo de volta, senhor. Seu quarto continua reservado."
- Entidades: Elias (recepcionista, sino do balcão, interferência quando encarado), Helena (camareira, carrinho, portão de manutenção/corredor de serviço), Artur (criança, elevador, 13º andar, reiniciar painel), Hóspede (terno antigo, tenta convencer o jogador a abandonar a recepção, ilusões vs. aparições reais).
- 6 noites + Noite 7 secreta "QUARTO 013" (desbloqueada após 6 noites + segredos). 5 finais: A Última Reserva, O Novo Gerente, Check-out, Quarto 013, O Primeiro Hóspede. 13 ambientes.
- **Fase 1 implementa apenas**: recepção + bilhete + estado mínimo de noite (1..7, teto). **Noite 7 sem desbloqueio no código** (vem na Fase 5). Nenhum outro sistema narrativo/IA/lucidez/save implementado.

## 8. Decisões técnicas e riscos (Fase 1)
- `GetInteractionText()` é `BlueprintNativeEvent` **sem `const`** — padrão adotado para evitar atrito com o UHT; a alegação de que o UHT 5.4.4 “rejeita `const`” não foi confirmada por execução real e foi suavizada na documentação.
- `ChoosePlayerStart_Implementation(AController*) override` mantido como na base `AGameModeBase` (correto; conferido no código-fonte da engine: `FindPlayerStart_Implementation` chama `ChoosePlayerStart(Player)`). `GlobalDefaultGameMode` usa caminho `/Script/HotelVespera.HotelGameMode` (correto, sem prefixo `A`).
- `SpotLightWelcomeNote` usa `FRotator(-85, 0, 0)`: `FRotator::Vector()` tem Z = sen(Pitch), então o facho aponta para baixo, sobre o balcão/bilhete.
- Paleta por `UMaterialInstanceDynamic` com parâmetro `Color`: depende do `BasicShapeMaterial` expor esse parâmetro; fallback = cor padrão + iluminação (não quebra compilação).
- Input: `DefaultPlayerInputClass/DefaultInputComponentClass` clássicos; mouse capture/lock configurado; `LookUp` do mouse com escala −1,0; `UInputSettings` é `config=Input` → seção em `DefaultInput.ini`.
- Tick próprio dos atores de gameplay desligado (`bCanEverTick=false` onde aplicável); o movimento usa o tick do `CharacterMovementComponent`; a interação usa timer de 0,1 s.
- **Android:** `UAndroidRuntimeSettings` (`config=Engine`) → seção em `DefaultEngine.ini`; `UProjectPackagingSettings` → `DefaultGame.ini`; `SensorLandscape`, arm64, Min SDK 26, Target SDK 34, dados no APK. Nota de compatibilidade: desde 31/08/2025 a Google Play exige target SDK 35 (UE 5.7+); a build 5.4.4 é para sideload.
- **Risco de compilação residual**: ambiente sem UE para validar; variações de includes/headers entre instalações UE 5.4.4 são de baixo risco (código usa includes padrão), mas só o build real confirma. O mesmo vale para o toque em aparelho e para o cozimento de `/Engine/MobileResources` (joysticks virtuais).
