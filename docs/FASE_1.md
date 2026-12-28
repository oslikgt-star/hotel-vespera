# FASE 1 — Preparação (estado real)

> **NÃO COMPILADO / NÃO TESTADO** neste ambiente (Linux sem Unreal Engine 5.4.4, sem Visual Studio e sem a toolchain Android da engine). A auditoria estática foi aprovada; a validação dinâmica (compilação, PIE e APK) é o próximo passo obrigatório no Windows + UE 5.4.4. Ver [`AUDITORIA_FASE_1.md`](AUDITORIA_FASE_1.md) e [`ANDROID.md`](ANDROID.md).

## Objetivo da fase

Entregar um projeto UE 5.4.4 C++ abrível/compilável (a confirmar no Windows) com: movimento em primeira pessoa, interação por trace, recepção provisória montada em C++ (sem assets binários), bilhete interativo e estado mínimo de sessão — junto com a configuração de plataforma Android (build settings, controles de toque) e a documentação do projeto.

## Entregas implementadas (código/config real)

1. **Projeto/config**
   - `HotelVespera.uproject` (módulo `HotelVespera`, Type Runtime, `EngineAssociation` “5.4”).
   - `Config/DefaultEngine.ini`: `EditorStartupMap` e `GameDefaultMap` = `/Engine/Maps/Entry`; `GlobalDefaultGameMode=/Script/HotelVespera.HotelGameMode`; `GameInstanceClass=/Script/HotelVespera.HotelGameInstance`; seção `[/Script/AndroidRuntimeSettings.AndroidRuntimeSettings]` com `PackageName=com.hotelvespera.game`, `ApplicationDisplayName=Hotel Vespera`, `StoreVersion=1`, `MinSDKVersion=26`, `TargetSDKVersion=34`, `Orientation=SensorLandscape`, `bFullScreen=True`, `bPackageDataInsideApk=True`, `bBuildForArm64=True`, `bEnableBundle=False`.
   - `Config/DefaultGame.ini`: `ProjectID`, `ProjectName`, `Description`, `ProjectVersion=0.1.0`; seção `[/Script/UnrealEd.ProjectPackagingSettings]` com `BuildConfiguration=PPBC_Development`, `ForDistribution=False`, `+MapsToCook=(FilePath="/Engine/Maps/Entry")`.
   - `Config/DefaultInput.ini`: input clássico (`DefaultPlayerInputClass`/`DefaultInputComponentClass`), `bUseMouseForTouch=False`, `bCaptureMouseOnLaunch=True`, `bEnableMouseSmoothing=False`, capture/lock permanentes; `DefaultTouchInterface=/Engine/MobileResources/HUD/DefaultVirtualJoysticks.DefaultVirtualJoysticks` e `bAlwaysShowTouchInterface=False`; mappings de teclado/mouse (`W/A/S/D`, `MouseX/MouseY`, `SpaceBar`, `E`) e de gamepad (`Gamepad_LeftX/LeftY`, `Gamepad_RightX/RightY`, `Gamepad_FaceButton_Bottom`); AxisConfig de mouse (sensibilidade 0,07, dead zone 0) e de gamepad (dead zone 0,2; câmera com sensibilidade 2,5); `LookUp` do mouse com escala −1,0.
   - Targets: `Source/HotelVespera.Target.cs`, `Source/HotelVesperaEditor.Target.cs` (`BuildSettingsVersion.V5`, `Unreal5_4`).

2. **Módulo** `Source/HotelVespera/`
   - `HotelVespera.Build.cs` (`Core`, `CoreUObject`, `Engine`, `InputCore`).
   - `HotelVespera.h/.cpp` (categoria de log `LogHotelVespera`).

3. **Core**
   - `Core/HotelGameInstance.h/.cpp`: `UHotelGameInstance` com `CurrentNight` (1..7), `SetCurrentNight` (clamp + log), `AdvanceNight` (para no teto 7 e loga que o desbloqueio da Noite 7 fica para a Fase 5), `ResetSession` (=1). Estado só em memória.
   - `Core/HotelGameMode.h/.cpp`: `AHotelGameMode` (`DefaultPawn = AHotelPlayerCharacter`), `InitGame` valida a GameInstance via `UWorld` (com checagem de `World` nulo) e garante o ambiente, `StartPlay` garante o ambiente, `EnsureReceptionEnvironment` spawna `AHotelReceptionPlaceholder`, `EnsurePlayerStart` spawna `APlayerStart` (tag `HotelVesperaStart`) em `(-320, 0, 100)` com rotação `(0, 0, 0)`, `ChoosePlayerStart_Implementation(AController*)` retorna o start próprio.

4. **Player**
   - `Player/HotelInteractable.h`: `UINTERFACE(MinimalAPI, BlueprintType)` + `IHotelInteractable` com `Interact(AHotelPlayerCharacter*)` e `GetInteractionText()` como `BlueprintNativeEvent` (sem `const`).
   - `Player/HotelInteractionComponent.h/.cpp`: timer de 0,1 s, line trace por `ECC_Visibility`, alcance padrão 300 cm, alvo atual, prompt `[E] <texto>` (no Android: `Toque para interagir: <texto>`), `TryInteract()` via `Execute_Interact`. Tick próprio desligado.
   - `Player/HotelPlayerCharacter.h/.cpp`: personagem em primeira pessoa (cápsula 42 × 96 cm, câmera na altura dos olhos, 360 cm/s, pulo 380 cm/s), sem malha visível; bindings de `Jump`, `Interact`, `MoveForward`, `MoveRight`, `Turn`, `LookUp`; `BindTouch` para toque curto (`Touch1`, até 60 px de deslocamento) chamar a interação.

5. **World**
   - `World/HotelReceptionPlaceholder.h/.cpp`: recepção de 18 m × 12 m × 4 m (piso, 4 paredes, teto, vigas, pilastras, porta simbólica, balcão, prateleiras/livros, sino, tapete) com Cube/Cylinder do motor, colisão, iluminação com 4 luzes em lúmens (3 `PointLight` + 1 `SpotLight`; 3 com sombra dinâmica, a da entrada sem sombra). Tenta aplicar `Color` no `BasicShapeMaterial` (fallback: cor padrão, atmosfera pela iluminação). Spawna o bilhete.
   - `World/HotelWelcomeNoteActor.h/.cpp`: bilhete *“Bem-vindo de volta, senhor. Seu quarto continua reservado.”*; implementa `IHotelInteractable`; mostra mensagem na tela (`AddOnScreenDebugMessage`) + log; bounds de interação acima do tampo (Z=10, extent Z=10 → Z=110..130).

6. **Content/**: pastas `Maps, Characters, Environments, Audio, Materials, Textures, Animations, UI` com `.gitkeep` (sem `.uasset`/`.umap`).

7. **Documentação, governança e identidade visual**: ver [`README.md`](../README.md) e [`HISTORICO_DE_DESENVOLVIMENTO.md`](HISTORICO_DE_DESENVOLVIMENTO.md).

## O que NÃO foi feito (propositalmente, fora da Fase 1)

- Nenhum sistema de Fase 2+: relógio 00h–06h, energia, câmeras de segurança, HUD definitivo, portão de manutenção, telefone, elevador funcional.
- Nenhuma IA/inimigo (Elias, Helena, Artur, Hóspede) — Fase 3.
- Nenhuma lucidez/ilusão/evento controlado/áudio dinâmico — Fase 4.
- Nenhuma narrativa além do bilhete: sem gravações, livro, documentos, segredos ou os 5 finais — Fase 5. **Noite 7 sem desbloqueio** (apenas teto 1..7 no código).
- Sem save/load, menus, configurações, assets definitivos, animações, otimização/QA/build — Fase 6.
- Sem capturas de tela reais, GIFs, APK, tag ou Release.

## Correções aplicadas na revisão da Fase 1

- `GetInteractionText()` / `_Implementation` sem `const` (padrão adotado para `BlueprintNativeEvent`; chamadas via `Execute_*` ajustadas). Não foi possível executar o UHT aqui para confirmar se a versão 5.4.4 rejeitaria `const`; a afirmação anterior de que “o UHT rejeita” foi suavizada.
- `InteractionBounds` do bilhete: `RelativeLocation Z=10`, `BoxExtent Z=10` (cobre Z=110..130, não atravessa o tampo em Z=110).
- `UHotelGameInstance`: clamp 1..7, teto na Noite 7 com log explícito, `ResetSession` = 1.
- `AHotelGameMode`: `PlayerStartTag = FName(TEXT("HotelVesperaStart"))` explícito; `InitGame` lê a GameInstance via `World`.
- `DefaultInput.ini`: mouse capture/lock/smoothing off + `AxisConfig` MouseX/MouseY (sensibilidade 0,07, dead zone 0); `LookUp` do mouse com escala −1,0 mantido.
- Docs reescritos para as fases oficiais, com árvore real, notas honestas sobre cores/tick, e remoção de menções a mapas de transição/servidor que não existem no `DefaultEngine.ini`.
- Pastas `Content/` criadas com `.gitkeep`.

## Adaptação Android adicionada (dentro da Fase 1, sem iniciar a Fase 2)

- Configuração de build Android e empacotamento (`DefaultEngine.ini`, `DefaultGame.ini`).
- Controles de toque: joysticks virtuais do motor + toque curto para interagir; mapeamentos de gamepad equivalentes.
- Guia completo, toolchain oficial da UE 5.4.4 e checklist do APK em [`ANDROID.md`](ANDROID.md).
- **Tudo isso ainda não foi compilado nem testado em aparelho.**

## Riscos / pendências de validação (confirmar no Windows)

- Compilação UE 5.4.4 (UHT/UBT/MSVC) — não validada aqui.
- `BasicShapeMaterial` pode não expor o parâmetro `Color` → formas na cor padrão (clima pela iluminação).
- Captura de mouse no PIE/standalone conforme config do editor; sinal de `LookUp` (mouse para cima deve olhar para cima).
- Colisão/trace do bilhete e prompt — confirmar leitura in-game.
- Iluminação/exposição da sala (4 luzes em lúmens, 3 com sombra) e desempenho no aparelho.
- Toque e joysticks virtuais no Android — ver checklist em `ANDROID.md`.

## Critério de aceite (manual, Windows/UE 5.4.4) — Fase 1 fechada quando tudo estiver marcado

### Build
- [ ] `HotelVesperaEditor Win64 Development` compila sem erros (Result: Succeeded).
- [ ] Jogo Android (Development, arm64, ASTC) compila e empacota sem erros.
- [ ] Nenhum erro crítico no log de abertura (ex.: falha ao carregar `/Engine/BasicShapes/Cube.Cube`).

### PIE (Windows, `/Engine/Maps/Entry`)
- [ ] O jogador nasce dentro da recepção, olhando para o balcão, sem cair do mapa.
- [ ] A recepção aparece montada: piso, paredes, teto, balcão, prateleiras, sino, tapete, porta simbólica.
- [ ] A iluminação está visível e coerente (sem tela preta ou estouro); sem z-fighting evidente.
- [ ] `W/A/S/D` move, mouse olha (para cima olha para cima), `Espaço` pula sem escapar da sala, colisão com paredes e balcão funciona.
- [ ] Olhando para o bilhete a até 300 cm aparece `[E] Ler bilhete`; saindo da mira, some.
- [ ] `E` no bilhete exibe *“Bem-vindo de volta, senhor. Seu quarto continua reservado.”* e registra no log com a noite atual.
- [ ] `AdvanceNight` não passa da Noite 7; `ResetSession` volta a 1.
- [ ] Sair do PIE não gera crash.

### Android (aparelho Android 8+ arm64)
- [ ] APK instalado com sucesso; app abre em paisagem e tela cheia.
- [ ] Joystick virtual esquerdo move; joystick virtual direito olha.
- [ ] Toque curto fora dos joysticks interage com o bilhete e mostra a mensagem.
- [ ] Prompt `Toque para interagir: Ler bilhete` legível; desempenho aceitável; sem crash.
- [ ] Checklist detalhado de [`ANDROID.md`](ANDROID.md), seção 4, preenchido.

### Publicação
- [ ] Capturas reais e (se possível) GIF adicionados em `docs/images/capturas/`.
- [ ] `CHANGELOG.md`, `README.md`, `docs/FASE_1.md` e `docs/AUDITORIA_FASE_1.md` atualizados com data, resultados reais e problemas conhecidos.
- [ ] Release `HOTEL VÉSPERA v0.1.0 Alpha` criada com `HOTEL_VESPERA_v0.1.0.apk` e SHA-256, e então marcada como Latest.
