# Changelog — HOTEL VÉSPERA

Todas as mudanças relevantes do projeto são registradas aqui. O formato segue a ideia de [Keep a Changelog](https://keepachangelog.com/pt-BR/1.1.0/) e o projeto usa versionamento semântico com sufixos `Alpha`/`Beta`.

> **Regra de honestidade:** só entra nesta lista o que foi de fato escrito, gerado ou verificado. Itens que dependem de compilação/execução em Unreal Engine ficam marcados como **não verificados** até que alguém os execute. Nenhuma versão foi lançada e nenhum APK foi gerado até o momento.

## [Não lançado] — v0.1.0 Alpha (Fase 1 — Preparação) — **em preparação**

**Data de lançamento:** a definir (pendente de compilação, geração do APK real e validação).
**APK:** não gerado. **Release no GitHub:** não criada. **Tag:** não criada.

### Added

- **Projeto Unreal Engine 5.4.4 C++** (`HotelVespera.uproject`, `HotelVespera.Target.cs`, `HotelVesperaEditor.Target.cs`, módulo `HotelVespera` com dependências `Core`, `CoreUObject`, `Engine`, `InputCore`; `BuildSettingsVersion.V5` e `EngineIncludeOrderVersion.Unreal5_4`).
- **`UHotelGameInstance`** (`Core/HotelGameInstance`): estado de sessão em memória com a noite atual limitada a 1..7; `SetCurrentNight` com clamp e log; `AdvanceNight` para no teto (Noite 7) sem desbloqueio narrativo; `ResetSession` volta a 1.
- **`AHotelGameMode`** (`Core/HotelGameMode`): define `DefaultPawnClass = AHotelPlayerCharacter`; valida a GameInstance via `UWorld` com checagem de nulo; garante a recepção provisória no `InitGame`/`StartPlay`; cria `APlayerStart` próprio com tag `HotelVesperaStart` em `(-320, 0, 100)` e rotação `(0, 0, 0)`; `ChoosePlayerStart_Implementation(AController*)` retorna esse start (com fallback para `Super`).
- **`AHotelPlayerCharacter`** (`Player/HotelPlayerCharacter`): personagem em primeira pessoa (cápsula 42×96 cm, câmera na altura dos olhos, `bUsePawnControlRotation`, cápsula/CharacterMovement), movimento WASD, mouse look, pulo, interação em `E`.
- **`IHotelInteractable` / `UHotelInteractable`** (`Player/HotelInteractable`): interface `UINTERFACE` + classe `I` com `GENERATED_BODY()` e funções `BlueprintNativeEvent` `Interact(AHotelPlayerCharacter*)` e `GetInteractionText()` (sem `const`), chamadas via `Execute_Interact` / `Execute_GetInteractionText` gerados pelo UHT.
- **`UHotelInteractionComponent`** (`Player/HotelInteractionComponent`): line trace por `ECC_Visibility` a partir da câmera a cada 0,1 s (timer; sem Tick por frame), alcance padrão 300 cm, alvo atual, prompt na tela e `TryInteract()`.
- **Recepção provisória em C++** (`AHotelReceptionPlaceholder`): sala fechada de 18 m × 12 m × 4 m (piso, 4 paredes, teto, vigas, pilastras, porta simbólica, balcão com painéis, prateleiras/livros, sino, tapete), toda construída com `/Engine/BasicShapes/Cube` e `Cylinder` (fallback para Cube), com colisão e construção idempotente (`EnsureBuilt`).
- **Iluminação da recepção:** 4 luzes em lúmens — `PointLightLobbyCenter` (1800 lm, com sombra), `PointLightCounterFill` (1400 lm, com sombra), `SpotLightWelcomeNote` (2600 lm, com sombra, apontando para baixo sobre o balcão/bilhete) e `PointLightEntrance` (900 lm, sem sombra).
- **`AHotelWelcomeNoteActor`** (`World/HotelWelcomeNoteActor`): bilhete interativo com geometria provisória (base escura, papel, linhas de caligrafia, selo de lacre), `UBoxComponent` só para trace de visibilidade (centro Z=10, extent Z=10 → Z=110..130, acima do tampo em Z=110), prompt “Ler bilhete” e mensagem *“Bem-vindo de volta, senhor. Seu quarto continua reservado.”* exibida na tela (log de debug) e no log com a noite atual.
- **Configuração base:** `DefaultEngine.ini` (mapa `/Engine/Maps/Entry`, GameMode e GameInstance padrão), `DefaultGame.ini`, `DefaultInput.ini` (input clássico, captura/lock de mouse, sem smoothing, eixos MouseX/MouseY com sensibilidade 0,07 e dead zone 0; `LookUp` com escala −1 no mouse).
- **Configuração Android (nova nesta entrega):**
  - `[/Script/AndroidRuntimeSettings.AndroidRuntimeSettings]` em `DefaultEngine.ini`: `PackageName=com.hotelvespera.game`, `ApplicationDisplayName=Hotel Vespera`, `StoreVersion=1`, `MinSDKVersion=26`, `TargetSDKVersion=34`, `Orientation=SensorLandscape`, `bFullScreen=True`, `bPackageDataInsideApk=True`, `bBuildForArm64=True`, `bEnableBundle=False`.
  - `[/Script/UnrealEd.ProjectPackagingSettings]` em `DefaultGame.ini`: `BuildConfiguration=PPBC_Development`, `ForDistribution=False`, `+MapsToCook=(FilePath="/Engine/Maps/Entry")`; `ProjectID` do projeto definido.
  - Joysticks virtuais do motor (`DefaultTouchInterface=/Engine/MobileResources/HUD/DefaultVirtualJoysticks.DefaultVirtualJoysticks`), `bAlwaysShowTouchInterface=False`.
- **Controles de toque/gamepad (novos nesta entrega):** mapeamentos `Gamepad_LeftX/LeftY` → `MoveRight`/`MoveForward`, `Gamepad_RightX/RightY` → `Turn`/`LookUp`, `Gamepad_FaceButton_Bottom` → `Interact` e `Jump`; em `AHotelPlayerCharacter`, `BindTouch` + toque curto (até 60 px de deslocamento) fora das áreas dos joysticks chama a interação; no Android o prompt mostra `Toque para interagir: <texto>`.
- **Documentação:** `README.md` profissional em pt-BR, `CHANGELOG.md`, `ROADMAP.md`, `CONTRIBUTING.md`, `LICENSE` (proprietária), `SECURITY.md`, `CODE_OF_CONDUCT.md`, `.gitignore`; pasta `docs/` com `ARQUITETURA.md`, `FASE_1.md`, `AUDITORIA_FASE_1.md`, `ANDROID.md`, `HISTORIA.md`, `PERSONAGENS.md`, `SISTEMAS.md`, `CAPTURAS_DE_TELA.md`, `IMAGENS_CONCEITUAIS.md`, `HISTORICO_DE_DESENVOLVIMENTO.md` e `releases/v0.1.0-alpha.md`.
- **Identidade visual e arte conceitual originais** (geradas por `tools/art/generate_art.py`, sem imagens de terceiros): `docs/images/logo.png`, `docs/images/banner.png`, `docs/images/social_preview.png`; ilustrações conceituais rotuladas em `docs/images/conceituais/`: recepção, bilhete e personagens planejados.
- **Estrutura de `Content/`:** pastas `Maps`, `Characters`, `Environments`, `Audio`, `Materials`, `Textures`, `Animations`, `UI` com `.gitkeep` (nenhum `.uasset`/`.umap`).

### Changed

- `README.md` reescrito como página principal profissional do repositório, com os 20 itens solicitados, status honesto, links de documentação e avisos sobre APK/capturas pendentes.
- `docs/ARQUITETURA.md` e `docs/FASE_1.md` atualizados para refletir o código real (coordenadas do `PlayerStart`, iluminação em lúmens, ausência de `TransitionMap`, estado do tick, configuração Android e toque).
- `InHotelGameMode::ChoosePlayerStart_Implementation` passou a criar o `PlayerStart` por tag (`HotelVesperaStart`); a GameInstance passou a ser lida via `UWorld::GetGameInstance<UHotelGameInstance>()` com checagem de `World` nulo.
- Estrutura de documentação e governança do repositório (licença proprietária escolhida pelo titular; Release e tag **não** criadas até existir APK real).

### Fixed

Correções aplicadas durante a auditoria da Fase 1 (ver [`docs/AUDITORIA_FASE_1.md`](docs/AUDITORIA_FASE_1.md)):

- `GetInteractionText()` e `GetInteractionText_Implementation()` removido o `const` (mantido sem `const` por padrão e para evitar atrito com o UHT); chamadas ajustadas para `Execute_*`.
- `InteractionBounds` do bilhete: `RelativeLocation Z=10` e `BoxExtent Z=10` (Z=110..130), sem atravessar o tampo do balcão em Z=110.
- `UHotelGameInstance`: clamp 1..7, `AdvanceNight` não passa da Noite 7 e registra que o desbloqueio da Noite 7 será na Fase 5, `ResetSession` volta a 1.
- `AHotelGameMode`: `PlayerStartTag = FName(TEXT("HotelVesperaStart"))` explícito; `InitGame` lê a GameInstance com checagem de `World`.
- `DefaultInput.ini`: captura/bloqueio de mouse, smoothing desligado e `AxisConfig` de MouseX/MouseY; `LookUp` do mouse com escala −1 mantido (padrão do template UE).
- `Source/` normalizado para ASCII puro (comentários sem acentos); `.generated.h` confirmado como último include em todos os headers refletidos.
- `docs/ARQUITETURA.md`: `PlayerStart` documentado em `(-320, 0, 100)` / rotação `(0, 0, 0)`; esclarecido que o tick próprio dos atores é desligado, mas o `CharacterMovementComponent` continua tickando; `InitGame` descrito via `World`.
- `docs/FASE_1.md`: removida menção a `TransitionMap`/`ServerDefaultMap` que não existem no `DefaultEngine.ini`.

### Known issues / pendências (não verificado em engine)

- **Não compilado e não testado**: nenhum UHT/UBT/Visual Studio/PIE foi executado; a validação de compilação e runtime é o próximo passo obrigatório (Windows + UE 5.4.4).
- **APK Android não gerado**: exige toolchain da UE 5.4.4 (Android Studio Flamingo 2022.2.1 Patch 2, SDK 34, NDK r25b, build-tools 34.0.0, JDK 17). Ver `docs/ANDROID.md`.
- **Sem capturas de tela reais, GIFs ou vídeos**: só existem ilustrações conceituais rotuladas.
- **Sem Release, sem tag e sem APK**: a Release `v0.1.0 Alpha` está apenas documentada como notas preparadas.
- **Toque não testado em aparelho**: a lógica depende de os toques fora das áreas dos joysticks chegarem ao `InputComponent` (comportamento verificado no código-fonte do `SVirtualJoystick`, mas não em dispositivo).
- **Prompt na tela via `AddOnScreenDebugMessage`**: suficiente para Development/PIE, mas mensagens de debug podem não aparecer em builds Shipping; a UI definitiva (UMG) virá nas fases de interface.
- **Cores dos materiais**: a paleta tenta aplicar o parâmetro `Color` no `/Engine/BasicShapes/BasicShapeMaterial` via `UMaterialInstanceDynamic`; se o material do motor não expuser esse parâmetro, as superfícies ficam na cor padrão e o clima depende da iluminação.
- **Exposição/iluminação**: a sala usa `/Engine/Maps/Entry` sem `PostProcessVolume`; pode ser necessário ajustar lúmens/exposição após o primeiro PIE.
- **Desempenho Android**: a recepção usa 3 luzes dinâmicas com sombra; pode ser pesado em aparelhos modestos. Ainda não medido (`stat fps`/`stat gpu`).
- **Target SDK 34**: a build com UE 5.4.4 não atende à exigência atual da Google Play (API 35, UE 5.7+); serve para sideload. Atualização de engine será avaliada e registrada antes de acontecer.
- **Noite 7**: apenas teto numérico 1..7; não há relógio, loop de noite, objetivos, desbloqueio, save/load, menus, inimigos, câmeras, energia, lucidez, telefone, elevador ou áudio de jogo.

### Not released / not built

- Nenhuma versão foi publicada. Não há APK, AAB, Release, tag, checksum de APK, captura de tela real ou GIF de gameplay.
- Itens acima descritos como “configurados” ou “escritos” **não** significam “compilados” ou “testados”.

---

## Versões planejadas (nenhuma publicada)

| Versão | Nome | Estado |
|---|---|---|
| v0.1.0 Alpha | Estrutura inicial funcional | Em preparação (esta entrada) |
| v0.2.0 Alpha | Movimentação e interações | Planejada |
| v0.3.0 Alpha | Câmeras e energia | Planejada |
| v0.4.0 Alpha | Primeiro antagonista | Planejada |
| v0.5.0 Alpha | Lucidez | Planejada |
| v0.6.0 Alpha | História e gravações | Planejada |
| v0.7.0 Beta | Noites e progressão | Planejada |
| v0.8.0 Beta | Segredos e finais | Planejada |
| v0.9.0 Beta | Otimização Android | Planejada |
| v1.0.0 | Lançamento | Planejada |

Detalhes de cada versão em [`ROADMAP.md`](ROADMAP.md).
