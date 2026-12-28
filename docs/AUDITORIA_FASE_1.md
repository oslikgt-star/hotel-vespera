# Auditoria da Fase 1 — HOTEL VÉSPERA

**Escopo:** projeto `HOTEL_VESPERA` (UE 5.4.4, C++ puro), Fase 1 — Preparação.
**Data desta rodada:** 27/12/2026.
**Natureza:** auditoria **estática** (leitura de código, configuração, documentação e verificação contra o código-fonte público da Unreal Engine e a documentação oficial da Epic para 5.4.4). **Não houve** compilação, execução do UHT, PIE, empacotamento Android ou teste em dispositivo, porque o ambiente desta auditoria é Linux/Android sem Unreal Engine 5.4.4, Visual Studio 2022 ou a toolchain Android da engine.

---

## 1. Veredito

**APROVADA na auditoria estática, com validação dinâmica pendente.**

- Nenhum bloqueador de compilação foi confirmado no código, nas configurações ou na documentação após as correções.
- Dois revisores independentes deram parecer **APPROVED** (Revisor 4, em rodada anterior; Revisor 6, nesta rodada). O outro parecer divergente (Revisor) continha 3 alegações de bloqueio que foram checadas contra o código-fonte real da engine e não se confirmaram (detalhadas na seção 4).
- A **Fase 2 não foi iniciada**. O que foi adicionado além do código da Fase 1 é adaptação de plataforma Android (configuração + toque), documentação, identidade visual e arte conceitual — tudo dentro do escopo de entregar a Fase 1 em Android.
- **A Fase 1 só pode ser considerada “fechada” depois** de compilar no Windows/UE 5.4.4, rodar o checklist de PIE e gerar/testar o APK real (seção 6).

---

## 2. Método e evidências usadas

1. **Leitura integral** de todos os arquivos de `Source/`, `Config/` e `HotelVespera.uproject`, confrontando com `README.md`, `docs/ARQUITETURA.md` e `docs/FASE_1.md`.
2. **Script de verificação estática** em Python (71 verificações): JSON do `.uproject`, presença de `GENERATED_BODY`/`.generated.h` como último include, pureza ASCII de `Source/`, assinatura dos overrides, ausência de `const` em `GetInteractionText`, chaves/parênteses, configs, binds de input, coerência docs × código, existência das pastas de `Content/` e ausência de `.uasset`/`.umap`. Resultado: **71/71 OK, 0 erros**, tanto na pasta principal quanto no ZIP extraído.
3. **Revisão independente nesta rodada** (somente leitura, sem editar):
   - Revisor 6 (OpenCode · Mistral Vibe): **APPROVED**, com 4 pontos marcados como incertos para validar em PIE/compilação (todos analisados na seção 5).
   - Revisor 4 (OpenCode · Grok): não conseguiu responder nesta rodada por limite de uso do provedor; o parecer **APPROVED** dele na rodada anterior continua sendo referência.
   - Revisor (OpenCode · flint): manteve as 3 alegações de bloqueio já refutadas na rodada anterior (seção 4).
4. **Verificação contra o código-fonte público da Unreal Engine** (`github.com/UnrealEngine/UnrealEngine`, branch `release`): assinaturas e comportamento de `AGameModeBase::ChoosePlayerStart`/`FindPlayerStart_Implementation`, `UInputSettings` (`config=Input`), `UWorld::GetGameInstance<T>()`, `ULightComponent::SetLightColor`, `ULightComponent::SetIntensityUnits`/`ELightUnits`, `FRotator::Vector()`, `FInputTouchHandlerSignature`/`UInputComponent::BindTouch`, `SVirtualJoystick` (joysticks virtuais e `OnTouchStarted`) e `AndroidRuntimeSettings.h`. O branch público hoje está à frente da 5.4.4 (5.9 em desenvolvimento); por isso, tudo o que é específico de versão (toolchain, API levels, settings Android) foi conferido na **documentação oficial da Epic para a versão 5.4**.
5. **Documentação oficial da Epic (versão 5.4):** “Android Development Requirements” — UE 5.4.4; Android Studio Flamingo 2022.2.1 Patch 2 (24/05/2023); SDK 34 (recomendado e mínimo); NDK r25b; build-tools 34.0.0; OpenJDK 17.0.6; Android 8+, CPU Arm 64 bits; OpenGL ES 3.2 ou Vulkan 1.1; GPUs Mali/Adreno/PowerVR/Xclipse listadas; aviso de que a Google Play exige API 35 desde 31/08/2025 (UE 5.7+).

**Limite do método:** UHT, compilador MSVC/clang, linker, carregamento de `/Engine/BasicShapes` e execução em aparelho **não** foram exercitados. Auditoria estática reduz risco, mas não substitui build real.

---

## 3. Checklist de auditoria (resultado)

### 3.1 Estrutura e build

| Item | Resultado | Evidência |
|---|---|---|
| `.uproject` é JSON válido, módulo `HotelVespera` Runtime | ✅ | `HotelVespera.uproject`; parser Python |
| `EngineAssociation` “5.4”; targets com `BuildSettingsVersion.V5` e `EngineIncludeOrderVersion.Unreal5_4` | ✅ | `HotelVespera.Target.cs`, `HotelVesperaEditor.Target.cs`; padrão observado em projetos UE 5.4 reais |
| `HotelVespera.Build.cs` com `Core`, `CoreUObject`, `Engine`, `InputCore`; `PCHUsage = UseExplicitOrSharedPCHs` | ✅ | Includes usados (CoreMinimal, UObject, Engine, InputCore, Slate não usado diretamente) cobertos |
| Módulo com `IMPLEMENT_PRIMARY_GAME_MODULE` e categoria de log `LogHotelVespera` | ✅ | `HotelVespera.h/.cpp` |
| Headers refletidos: `GENERATED_BODY` + `.generated.h` como último include | ✅ | 6 headers com `GENERATED_BODY` conferidos |
| `Source/` 100% ASCII | ✅ | Scan byte a byte: 0 arquivos não-ASCII |
| Sem `#include` de módulo ausente (ex.: `Kismet/GameplayStatics.h` não é usado; não precisa de `Engine` extra) | ✅ | Lista de includes revisada |
| Sem `.uasset`/`.umap` (Fase 1 usa só conteúdo do motor) | ✅ | Nenhum binário em `Content/`; apenas `.gitkeep` |
| `Content/` com as 8 pastas reservadas | ✅ | Criadas com `.gitkeep` (o Git não versiona diretórios vazios) |

### 3.2 Interface de interação (ponto central pedido)

**Pergunta:** `UINTERFACE` + `IHotelInteractable` com `GENERATED_BODY()`, `UFUNCTION(BlueprintNativeEvent)` e chamadas `IHotelInteractable::Execute_*` é o padrão correto do UHT na UE 5.4.4?

**Resposta: SIM.** Evidências:

- O padrão Unreal para interfaces é: `UINTERFACE(...) class UMinhaInterface : public UInterface { GENERATED_BODY() };` seguido de `class IMinhaInterface { GENERATED_BODY() public: UFUNCTION(BlueprintNativeEvent) ...; };`. O UHT gera, no `.generated.h`, os thunks estáticos `IMinhaInterface::Execute_Funcao(UObject* O, ...)` e a validação de implementação; atores implementam `public IMinhaInterface` e sobrescrevem `Funcao_Implementation(...)`.
- Verificado em projetos públicos UE5 reais via busca de código (`gh search code`), por exemplo interfaces de plugins com `UINTERFACE(MinimalAPI, BlueprintType, Blueprintable)` + `UFUNCTION(BlueprintNativeEvent)`.
- O código do projeto segue exatamente esse padrão:
  - `Player/HotelInteractable.h:9-13` — `UINTERFACE(MinimalAPI, BlueprintType) class UHotelInteractable : public UInterface { GENERATED_BODY() };`
  - `Player/HotelInteractable.h:19-29` — `class HOTELVESPERA_API IHotelInteractable { GENERATED_BODY() ... UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Hotel|Interaction") void Interact(AHotelPlayerCharacter* Interactor); ... FText GetInteractionText(); };`
  - `World/HotelWelcomeNoteActor.h:20,33-34` — `class AHotelWelcomeNoteActor : public AActor, public IHotelInteractable` com `Interact_Implementation(AHotelPlayerCharacter* Interactor) override` e `GetInteractionText_Implementation() override`.
  - `Player/HotelInteractionComponent.cpp:72,77,89,91,100,144,159,161` — `Implements<UHotelInteractable>()` e `IHotelInteractable::Execute_Interact(...)` / `Execute_GetInteractionText(...)`.
- **`const`:** `GetInteractionText()` e `GetInteractionText_Implementation()` estão **sem `const`**. Isso está coerente entre declaração, override e chamadas. Não foi possível executar o UHT para confirmar se a versão 5.4.4 rejeitaria `const` nesse caso; a afirmação anterior na documentação de que “o UHT rejeita `const`” foi suavizada (ver seção 5) porque não há evidência coletada nesta auditoria. Para o padrão Unreal, `BlueprintNativeEvent` sem `const` é o formato mais comum e seguro.
- **Ponto de atenção (não bloqueador):** `UINTERFACE(MinimalAPI, BlueprintType)` não inclui `Blueprintable`. Isso não afeta a implementação em C++ (o bilhete) nem as chamadas `Execute_*`. Se no futuro se quiser permitir que Blueprints implementem a interface diretamente, será necessário adicionar `Blueprintable` à `UINTERFACE`; isso é uma decisão de design para a Fase 2+, registrada aqui para não ser esquecida. (O comentário do header fala em “implementação em Blueprints nas fases futuras”; hoje isso ainda não é possível só com os especificadores atuais.)

### 3.3 Overrides e APIs

| Item | Resultado | Evidência |
|---|---|---|
| `AHotelGameMode::ChoosePlayerStart_Implementation(AController* Player) override` | ✅ | Em `AGameModeBase`, `ChoosePlayerStart` é `UFUNCTION(BlueprintNativeEvent) AActor* ChoosePlayerStart(AController* Player);` — o override correto é `_Implementation(AController*)` retornando `AActor*`; a assinatura `ChoosePlayerStart(APlayer*)` alegada pelo Revisor não existe |
| `FindPlayerStart` chama `ChoosePlayerStart` mesmo sem `PlayerStart` no mapa | ✅ | `AGameModeBase::FindPlayerStart_Implementation` (Engine/Private/GameModeBase.cpp): após checar `IncomingName`/`ShouldSpawnAtStartSpot`, chama `ChoosePlayerStart(Player)`; se nulo, usa o WorldSettings como fallback. Logo, criar o `PlayerStart` dentro de `ChoosePlayerStart_Implementation` (como o projeto faz) é eficaz |
| `GlobalDefaultGameMode=/Script/HotelVespera.HotelGameMode` | ✅ | Formato `/Script/<Módulo>.<ClasseSemPrefixo>`; confirmado em projetos reais (ex.: `/Script/ThreeDaDi.XiuxianIdleGameMode`) e usado pela própria Epic |
| `GameInstanceClass=/Script/HotelVespera.HotelGameInstance` | ✅ | `GameMapsSettings::GameInstanceClass` (FSoftClassPath) em `/Script/EngineSettings.GameMapsSettings` |
| `AHotelPlayerCharacter::SetupPlayerInputComponent(UInputComponent*) override` | ✅ | Assinatura de `APawn`/`ACharacter` |
| `AHotelWelcomeNoteActor::Interact_Implementation` / `GetInteractionText_Implementation` | ✅ | Casam com os `BlueprintNativeEvent` da interface |
| `UWorld::GetGameInstance<UHotelGameInstance>()` | ✅ | Template existe em `Engine/World.h`; retorna `T*` |
| `AHotelGameMode::EnsurePlayerStart`: `NewStart->GetCapsuleComponent()` e `SetMobility` | ✅ | `APlayerStart` herda de `ANavigationObjectBase` (capsule component); `PlayerStartTag` é `FName` público |
| `ULightComponent::SetIntensityUnits(ELightUnits::Lumens)` / `ELightUnits` | ✅ | `LocalLightComponent.h` / `Engine/Scene.h`; enum com `Unitless, Candelas, Lumens, EV, Nits` |
| `SetLightColor(FLinearColor(LightColor))` | ✅ (com nota) | `SetLightColor(FLinearColor, bool bSRGB = true)` converte de sRGB para linear por padrão; como a cor vem de `FColor` (já sRGB), o resultado é o esperado |
| `FRotator(-85, 0, 0)` no `SpotLightWelcomeNote` aponta para **baixo** | ✅ | `FRotator::Vector()` = `(CP·CY, CP·SY, SP)`; com Pitch = −85°, Z = sen(−85°) < 0 → o vetor frontal aponta para baixo, atingindo o balcão/bilhete (não o teto) |
| `GEngine->AddOnScreenDebugMessage(uint64, float, FColor, FString, bool, FVector2D)` / `RemoveOnScreenDebugMessage(uint64)` | ✅ | API de `UEngine`; usado com chave fixa (`1001` bilhete, `2001` prompt) |
| `UBoxComponent`/`UStaticMeshComponent`: `SetBoxExtent`, `SetCollisionProfileName`, `SetCollisionEnabled`, `SetCollisionResponseToAllChannels/ToChannel`, `SetMobility`, `SetupAttachment`, `RegisterComponent` | ✅ | APIs padrão; `NewObject` + `RegisterComponent` em ator já em jogo é padrão |
| `LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"))` com checagem de nulo | ✅ | Caminho do asset do motor; falha loga erro crítico e não trava |
| `FMath::Clamp`, `FMath::Max`, `FVector::ToCompactString`, `FVector::DistSquared` | ✅ | Todas em `CoreMinimal` |
| Toque: `UInputComponent::BindTouch(IE_Pressed/IE_Released, this, &AHotelPlayerCharacter::OnTouchPressed/Released)` | ✅ (API) / ⚠️ (runtime não testado) | `FInputTouchHandlerSignature` é `void(ETouchIndex::Type, FVector)`; `InputCoreTypes.h` incluído no header |
| `#if PLATFORM_ANDROID` / `ETouchIndex::Touch1` | ✅ (API) | Macro de `Platform.h` (via `CoreMinimal`); namespace `ETouchIndex` em `InputCoreTypes.h` |

### 3.4 Configurações

| Item | Resultado | Evidência |
|---|---|---|
| `DefaultEngine.ini`: `[/Script/EngineSettings.GameMapsSettings]` com `EditorStartupMap`, `GameDefaultMap`, `GlobalDefaultGameMode`, `GameInstanceClass` | ✅ | Sem `TransitionMap`/`ServerDefaultMap` (correto: não existem) |
| Seção Android em `DefaultEngine.ini` | ✅ | `UAndroidRuntimeSettings` é `UCLASS(config=Engine, defaultconfig)`; campos `PackageName`, `ApplicationDisplayName`, `StoreVersion`, `MinSDKVersion`, `TargetSDKVersion`, `Orientation`, `bFullScreen`, `bPackageDataInsideApk`, `bBuildForArm64`, `bEnableBundle` existem no header; `Orientation=SensorLandscape` é valor válido do enum `EAndroidScreenOrientation` |
| `DefaultGame.ini`: `[/Script/UnrealEd.ProjectPackagingSettings]` com `BuildConfiguration=PPBC_Development`, `ForDistribution=False`, `+MapsToCook=(FilePath="/Engine/Maps/Entry")` | ✅ | Enum `PPBC_Development` e array `MapsToCook` confirmados no header de `ProjectPackagingSettings` e em projetos reais |
| `DefaultInput.ini`: seção `[/Script/Engine.InputSettings]` | ✅ | `UInputSettings` é `UCLASS(config=Input, defaultconfig)` → o arquivo correto é `DefaultInput.ini` (preocupação do Revisor 6 descartada) |
| Action/AxisMappings e AxisConfig | ✅ | Formato do editor UE (`+ActionMappings=`, `+AxisMappings=`, `+AxisConfig=`); `LookUp` com MouseY em −1.0 é o padrão do template em primeira pessoa com `AddControllerPitchInput` |
| `DefaultTouchInterface=/Engine/MobileResources/HUD/DefaultVirtualJoysticks.DefaultVirtualJoysticks` + `bAlwaysShowTouchInterface=False` | ✅ (config) | Caminho do asset padrão do motor, igual ao `BaseInput.ini`; `SVirtualJoystick` lê `bAlwaysShowTouchInterface` da seção `/Script/Engine.InputSettings` |
| Mapeamentos de gamepad para os joysticks virtuais | ✅ (lógica) | `SVirtualJoystick` emite eixos analógicos (`LeftAnalogX/LeftAnalogY`/`RightAnalogX/RightAnalogY` = `Gamepad_LeftX...`) quando o controle do `UTouchInterface` não define `MainInputKey/AltInputKey`; os mapeamentos ligam esses eixos a `MoveRight/MoveForward/Turn/LookUp` |

### 3.5 Lógica de runtime (leitura estática)

| Item | Resultado | Observação |
|---|---|---|
| Ordem de spawn: `InitGame` → `EnsureReceptionEnvironment` (`SpawnActor` + `EnsureBuilt`) → `StartPlay` (idempotente) → `ChoosePlayerStart` → `EnsurePlayerStart` | ✅ | `EnsureBuilt` tem guarda `bIsBuilt`; `EnsureReceptionEnvironment` guarda `ReceptionActor` com `TWeakObjectPtr` |
| `EnsureBuilt` carrega Cube/Cylinder/BasicShapeMaterial com fallback e log; sem crash se faltar | ✅ | Cylinder cai para Cube; material nulo é tolerado |
| Registro de componentes dinâmicos | ✅ | `GeneratedComponents` (`UPROPERTY(Transient) TArray<TObjectPtr<USceneComponent>>`) mantém referências fortes |
| Colisão do bilhete e alcance | ✅ | Bounds em Z=110..130 (acima do tampo em Z=110); trace por `ECC_Visibility`, alcance 300 cm; piso do jogador em Z≈0 → câmera em ~160 cm; distância até o bilhete dentro do alcance |
| Colisão do jogador com balcão/parede | ✅ (esperado) | Balcão (`ReceptionCounterBase`, etc.) com colisão; bilhete não bloqueia movimento (`NoCollision_ProfileName` + QueryOnly em `ECC_Visibility`) |
| Prompt e leitura | ✅ | Prompt com chave 2001 e duração `0,1 × 2,5 = 0,25 s`, renovado a cada 0,1 s; removido ao sair da mira e no `EndPlay`; mensagem do bilhete com chave 1001 e duração 8 s |
| Timer e limpeza | ✅ | `EndPlay` limpa timer, mensagem e weak pointers |
| GameInstance: clamp 1..7, avanço com teto, reset | ✅ | `AdvanceNight` retorna sem avançar na Noite 7 e loga; `SetCurrentNight` faz clamp; `ResetSession` = 1 |
| Possível crash/null deref | ✅ nenhum encontrado | Checagens de `World`, `OwnerCharacter`, `Camera`, `GEngine`, `PlayerInputComponent`; `Interactor` checado no log do bilhete |
| Toque: toque curto fora das áreas dos joysticks chega ao `InputComponent` | ✅ (fonte do motor) / ⚠️ (aparelho) | `SVirtualJoystick::OnTouchStarted` retorna `FReply::Unhandled()` quando o toque não está em nenhum controle; o evento segue para o viewport/`PlayerController` → `BindTouch`. Comportamento em aparelho real ainda precisa ser confirmado |

### 3.6 Coerência documentação × código

Conferidos e alinhados após as correções desta rodada:

- Dimensões da sala (18 m × 12 m × 4 m = `RoomHalfLengthX 900`, `RoomHalfWidthY 600`, `RoomHeightZ 400`), 4 luzes em lúmens com os nomes e valores do código (1800/1400/2600/900 lm; 3 com sombra), `PlayerStart` em `(-320, 0, 100)` rotação `(0, 0, 0)` com tag `HotelVesperaStart`, bilhete em `(452, 0, 110)` yaw −8° (posição do spawn do bilhete no código), texto do bilhete, alcance 300 cm, timer 0,1 s.
- Removidas afirmações que não correspondiam ao código: pastas `Content/` que não existiam na cópia principal (agora existem com `.gitkeep`), `TransitionMap`/`ServerDefaultMap` inexistentes, “UHT rejeita `const`” (suavizado), e a descrição do `SpotLight` (que aponta para baixo, confirmado).
- `README.md` reescrito: status honesto, APK pendente, sem capturas reais, arte conceitual rotulada, licença proprietária.

---

## 4. Alegações de bloqueio não confirmadas (Revisor)

| Alegação | Verificação | Conclusão |
|---|---|---|
| “`ChoosePlayerStart_Implementation(AController*)` não é a virtual real; o correto seria `ChoosePlayerStart(APlayer*)` e `AController` nem está declarado” | Código-fonte da engine (`GameModeBase.h`): `UFUNCTION(BlueprintNativeEvent, Category=Game) ENGINE_API AActor* ChoosePlayerStart(AController* Player);`. Projetos UE5 reais: `virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;`. `AController` é declarado em `CoreMinimal.h`/`GameFramework/Controller.h` (forward em `GameModeBase.h`), e o header compila com o tipo completo disponível via includes da engine | **Refutada** |
| “`GlobalDefaultGameMode` deveria ter prefixo `A`: `/Script/HotelVespera.AHotelGameMode`” | Formato real usado pela Epic e por projetos públicos: `/Script/<Módulo>.<ClasseSemPrefixo>`; o mesmo vale para `GameInstanceClass` (sem `U`) | **Refutada** |
| “`GENERATED_BODY()`/`BlueprintNativeEvent` na classe `I` não são processados pelo UHT; `Execute_*` não existem” | É exatamente o padrão oficial de interfaces Unreal (`UINTERFACE` + classe `I` com `GENERATED_BODY` + `UFUNCTION(BlueprintNativeEvent)`); o UHT gera `Execute_*` estaticamente a partir da classe `I` | **Refutada** |

## 5. Pontos incertos levantados pelo Revisor 6 e tratamento

| Ponto incerto | Análise | Ação |
|---|---|---|
| `SpotLightWelcomeNote` com `FRotator(-85, 0, 0)` apontaria para o teto | `FRotator::Vector()` na engine: Z = sin(Pitch); −85° → Z negativo → aponta para baixo | Nenhuma mudança; confirmado correto |
| `PlayerStart` criado só dentro de `ChoosePlayerStart_Implementation` poderia nunca ser usado | `FindPlayerStart_Implementation` sempre chama `ChoosePlayerStart(Player)` (salvo `IncomingName`/`StartSpot`); `EnsurePlayerStart` roda dentro do override | Nenhuma mudança; confirmado correto |
| `LookUp` com MouseY em −1.0 poderia inverter o eixo vertical | É o padrão do template em primeira pessoa da UE com `AddControllerPitchInput`; o sinal depende da convenção do eixo MouseY e o teste em PIE decide | Mantido; item do checklist (“mouse para cima deve olhar para cima”; se invertido, trocar o sinal) |
| Seção `[/Script/Engine.InputSettings]` poderia pertencer a `DefaultEngine.ini` | `UInputSettings` é `UCLASS(config=Input, defaultconfig)` → `DefaultInput.ini` é o arquivo correto | Nenhuma mudança; confirmado correto |
| `const` em `BlueprintNativeEvent`: afirmação de que o UHT rejeita é duvidosa | Não foi possível executar o UHT aqui; o código está sem `const` e coerente entre declaração/override/chamadas | Texto dos docs suavizado (não afirmar rejeição do UHT sem evidência) |
| `GetGameInstance<T>()` e `APlayerStart::GetCapsuleComponent()` existiriam? | Ambos existem (`World.h` template; `ANavigationObjectBase` tem capsule) | Nenhuma mudança |

---

## 6. Pendências obrigatórias de validação dinâmica (Windows + Android)

Estes itens **não** puderam ser verificados aqui e são o critério para fechar a Fase 1:

1. Gerar arquivos de projeto e compilar `HotelVesperaEditor Win64 Development` (VS 2022 + UE 5.4.4) sem erros; depois compilar o jogo para `Android Development` com a toolchain da seção 2.
2. Rodar em PIE (`/Engine/Maps/Entry`) e conferir: spawn dentro da recepção olhando para o balcão; log sem “falha critica ao carregar /Engine/BasicShapes/Cube.Cube”; colisão; iluminação/exposição; prompt `[E] Ler bilhete`; mensagem do bilhete; saída sem crash.
3. Gerar o APK real (Development), instalar em Android 8+ arm64 e validar: abertura, paisagem, joystick esquerdo (mover), joystick direito (olhar), toque para interagir com o bilhete, legibilidade do prompt, FPS/memória, ausência de crashes. Registrar dispositivo, versão do Android e resultados.
4. Publicar as capturas reais (e GIF, se possível) e então a Release `v0.1.0-alpha` com APK e SHA-256.

Os passos detalhados estão em [`ANDROID.md`](ANDROID.md) e no checklist do [`README.md`](../README.md) e de [`FASE_1.md`](FASE_1.md).

---

## 7. Mudanças feitas nesta rodada de auditoria

- **Android:** configuração em `DefaultEngine.ini` e `DefaultGame.ini`; mapeamentos de gamepad/joysticks virtuais e toque em `DefaultInput.ini`; toque curto para interagir e prompt específico do Android em `AHotelPlayerCharacter`/`UHotelInteractionComponent`.
- **Documentação:** README profissional, documentos de história, personagens, sistemas, capturas, imagens conceituais, histórico, Android, auditoria, governança e notas de release.
- **Arte:** identidade visual e ilustrações conceituais originais via script, rotuladas.
- **Licença:** proprietária (todos os direitos reservados), escolhida pelo titular.
- **Release/tag:** não criadas, por decisão do titular, até existir APK real.
