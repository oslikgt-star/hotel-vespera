# Histórico de desenvolvimento — HOTEL VÉSPERA

Linha do tempo do que foi realmente feito no projeto, com separação clara entre **verificado** e **pendente de execução em Unreal Engine**. Datas no formato `DD/MM/AAAA` (horário do ambiente de desenvolvimento). O projeto ainda **não teve nenhuma versão lançada** e **nenhum APK gerado**.

## Resumo do estado atual (28/12/2026)

- **Fase 1 (Preparação):** código C++ completo para o escopo proposto, auditado estaticamente (duas revisões independentes com parecer favorável e verificação contra o código-fonte da engine). **Não compilado, não executado em PIE, sem APK.**
- **Configuração Android:** escrita no projeto (packaging settings, SDK mínimo/alvo, ABI, orientação, dados no APK) e controles de toque/gamepad configurados. **Não compilada nem testada em aparelho.**
- **Documentação:** README profissional em pt-BR, política de licença, governança, história, personagens, sistemas, guia Android, auditoria e notas preparadas da Release.
- **Identidade visual e arte conceitual:** logo, banner, social preview e três ilustrações conceituais originais (rotuladas).
- **GitHub:** repositório público `oslikgt-star/hotel-vespera`, com commits incrementais na branch `main`. **Sem Release e sem tag** por decisão registrada (só publicar Release com APK real).
- **Fase 2:** não iniciada, conforme a ordem obrigatória.

## Linha do tempo

### Antes desta rodada — entrega da Fase 1

- Projeto `HOTEL_VESPERA` criado em C++ para Unreal Engine 5.4.4, com:
  - `HotelVespera.uproject`, targets `HotelVespera` e `HotelVesperaEditor` (`BuildSettingsVersion.V5`, `Unreal5_4`);
  - módulo `HotelVespera` (`Core`, `CoreUObject`, `Engine`, `InputCore`);
  - `UHotelGameInstance`, `AHotelGameMode`, `AHotelPlayerCharacter`, `UHotelInteractionComponent` + `IHotelInteractable`, `AHotelReceptionPlaceholder`, `AHotelWelcomeNoteActor`;
  - configurações `DefaultEngine.ini`, `DefaultGame.ini`, `DefaultInput.ini`;
  - documentação inicial (`README.md`, `docs/ARQUITETURA.md`, `docs/FASE_1.md`).
- Entregue como `HOTEL_VESPERA_Fase1.zip` e aceito como base da Fase 1.

### Rodada de auditoria anterior

- Correções aplicadas antes da entrega:
  - `GetInteractionText()` / `_Implementation` sem `const`, com chamadas ajustadas para `Execute_*`;
  - bounds do bilhete em Z=10 / extent Z=10 (Z 110..130, acima do tampo);
  - `UHotelGameInstance` com clamp 1..7 e `AdvanceNight` parando na Noite 7;
  - `PlayerStartTag = "HotelVesperaStart"`;
  - `InitGame` lendo a GameInstance via `UWorld` com checagem de nulo;
  - `DefaultInput.ini` com captura/bloqueio de mouse, smoothing desligado e `AxisConfig` de MouseX/MouseY.
- Auditorias independentes: Revisor 4 (Grok) e Revisor 6 (Mistral Vibe) deram **APPROVED**; o parecer do Revisor (flint) repetia três alegações de bloqueio que foram refutadas contra o código-fonte da engine (detalhes em [`AUDITORIA_FASE_1.md`](AUDITORIA_FASE_1.md)).
- Script de verificação estática próprio: **71/71 verificações OK**.
- Verificações na fonte oficial da engine: `AGameModeBase::ChoosePlayerStart(AController*)` e `FindPlayerStart_Implementation`, `UInputSettings` (`config=Input`), `FRotator::Vector()` com Z = sen(Pitch), `UWorld::GetGameInstance<T>()`, `ULocalLightComponent::SetIntensityUnits`, `UInputComponent::BindTouch` e joysticks virtuais (`SVirtualJoystick`).
- Requisitos Android da UE 5.4.4 extraídos da documentação oficial da Epic.

### 27/12/2026 — rodada atual: auditoria, Android, documentação e GitHub

1. **Auditoria estática final da Fase 1** (somente leitura): 71/71 verificações, parecer favorável do Revisor 6, tratamento das incertezas contra a fonte da engine, relatório consolidado em `docs/AUDITORIA_FASE_1.md`.
2. **Definições com o titular:**
   - licença **proprietária** (todos os direitos reservados);
   - **não criar Release nem tag** enquanto não existir APK real e validado.
3. **Configuração Android no projeto:**
   - `Config/DefaultEngine.ini`: seção `[/Script/AndroidRuntimeSettings.AndroidRuntimeSettings]` com `PackageName=com.hotelvespera.game`, `ApplicationDisplayName=Hotel Vespera`, `StoreVersion=1`, `MinSDKVersion=26`, `TargetSDKVersion=34`, `Orientation=SensorLandscape`, `bFullScreen=True`, `bPackageDataInsideApk=True`, `bBuildForArm64=True`, `bEnableBundle=False`;
   - `Config/DefaultGame.ini`: `ProjectID`, `ProjectName`, `Description`, `ProjectVersion=0.1.0`, seção `[/Script/UnrealEd.ProjectPackagingSettings]` com `BuildConfiguration=PPBC_Development`, `ForDistribution=False`, `+MapsToCook=(FilePath="/Engine/Maps/Entry")`;
   - `Config/DefaultInput.ini`: joysticks virtuais do motor (`DefaultTouchInterface`), mapeamentos de gamepad para mover/olhar/interagir/pular, `AxisConfig` para os eixos do gamepad;
   - **toque para interagir:** `BindTouch` em `AHotelPlayerCharacter` (toque curto em `Touch1`, até 60 px de deslocamento, chama `OnInteractPressed`) e prompt `Toque para interagir: <texto>` no Android.
4. **Git:** repositório inicializado em `HOTEL_VESPERA` (branch `main`) com commits incrementais temáticos:
   - `Initial project structure`
   - `Add core game mode and game instance`
   - `Implement first person controls`
   - `Fix interaction interface`
   - `Add reception environment`
   - `Add Android configuration and touch input`
   - (seguintes) documentação e governança; identidade visual e arte conceitual.
5. **Identidade visual e arte conceitual:** tentativa de geração por IA indisponível (credencial inválida nos modelos testados); imagens originais desenhadas com Python + Pillow em `tools/art/generate_art.py` e salvas em `docs/images/`.
6. **Documentação:** criados/atualizados README profissional, CHANGELOG, ROADMAP, CONTRIBUTING, LICENSE, SECURITY, CODE_OF_CONDUCT, `.gitignore`, `docs/ANDROID.md`, `docs/HISTORIA.md`, `docs/PERSONAGENS.md`, `docs/SISTEMAS.md`, `docs/CAPTURAS_DE_TELA.md`, `docs/IMAGENS_CONCEITUAIS.md`, `docs/AUDITORIA_FASE_1.md`, `docs/releases/v0.1.0-alpha.md`, além de ajustes em `docs/ARQUITETURA.md` e `docs/FASE_1.md`.
7. **Publicação no GitHub:** repositório público `oslikgt-star/hotel-vespera` criado com a descrição oficial, código, documentação, configurações e imagens; About/topics configurados; **sem Release, sem tag e sem APK**.

### 28/12/2026 — fechamento da entrega

- Conferência final do repositório: verificação estática repetida, conferência de que nenhum arquivo proibido (binários, segredos, `.apk`) entrou no Git, links da documentação e push final.

## O que ainda não aconteceu (pendências reais)

| Pendência | Por que está pendente | Onde destrava |
|---|---|---|
| Compilar o projeto (UHT/UBT/MSVC) | Ambiente sem Unreal Engine 5.4.4 e Visual Studio 2022 | Windows + UE 5.4.4 ([`ANDROID.md`](ANDROID.md), seção 3.2) |
| Rodar o checklist de PIE | Depende da compilação | Windows + UE 5.4.4 |
| Gerar o APK real | Depende da toolchain Android da UE (SDK 34, NDK r25b, build-tools 34.0.0, JDK 17) | Windows + Android Studio ([`ANDROID.md`](ANDROID.md), seção 3.3) |
| Testar o APK em aparelho | Não há APK nem aparelho conectado | Aparelho Android 8+ arm64 ([`ANDROID.md`](ANDROID.md), seção 3.5) |
| Capturas de tela e GIFs reais | Dependem de build executado | Após PIE/APK ([`CAPTURAS_DE_TELA.md`](CAPTURAS_DE_TELA.md)) |
| Publicar a Release `v0.1.0 Alpha` com APK e SHA-256 | Decisão: só com APK real validado | Após o teste do APK |
| Fases 2 a 6 | Ordem obrigatória: Fase 1 precisa ser validada antes | `ROADMAP.md` |

## Registro de decisões

| Data | Decisão | Motivo |
|---|---|---|
| Rodada anterior | Manter UE 5.4.4 como base da Fase 1 | Compatível com o projeto original e com o escopo; atualização só com decisão registrada |
| 27/12/2026 | Não publicar APK fictício | Honestidade: sem engine/NDK não há como gerar o binário real |
| 27/12/2026 | Arte conceitual feita por script original e rotulada | IA de imagem indisponível por credencial; evita imagens de terceiros e evita apresentar arte como captura |
| 27/12/2026 | Licença proprietária | Escolha do titular |
| 27/12/2026 | Sem Release e sem tag até existir APK real | Evitar Release “Latest” sem build funcional |
| 27/12/2026 | Manter a Fase 2 bloqueada | Ordem obrigatória de fases |
