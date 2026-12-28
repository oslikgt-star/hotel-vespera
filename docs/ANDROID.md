# Android — Guia real de compilação, instalação e teste

> **Estado atual: APK NÃO GERADO.** Nenhuma etapa deste guia foi executada ainda, porque o ambiente onde o repositório foi montado é Linux/Android **sem Unreal Engine 5.4.4, sem Visual Studio 2022 e sem a toolchain Android da engine**. O que existe é a configuração completa no projeto e um roteiro verificável para gerar, assinar, instalar e testar o APK num PC com Windows. Nada aqui deve ser lido como “já compilado” ou “já testado”.

## 1. O que já está configurado no projeto

| Item | Valor | Arquivo |
|---|---|---|
| Package name | `com.hotelvespera.game` | `Config/DefaultEngine.ini` → `[/Script/AndroidRuntimeSettings.AndroidRuntimeSettings]` |
| Nome exibido | `Hotel Vespera` (ASCII; o ícone/identidade visual final ainda será definido) | idem |
| `StoreVersion` | `1` | idem |
| `MinSDKVersion` | `26` (Android 8.0) | idem |
| `TargetSDKVersion` | `34` (Android 14) | idem |
| Orientação | `SensorLandscape` (paisagem nos dois sentidos) | idem |
| Tela cheia | `bFullScreen=True` | idem |
| ABI | `bBuildForArm64=True` (arm64-v8a) | idem |
| Dados no APK | `bPackageDataInsideApk=True` (sem OBB separado) | idem |
| App Bundle | `bEnableBundle=False` (gera APK direto) | idem |
| Empacotamento | `BuildConfiguration=PPBC_Development`, `ForDistribution=False` | `Config/DefaultGame.ini` → `[/Script/UnrealEd.ProjectPackagingSettings]` |
| Mapa cozido | `+MapsToCook=(FilePath="/Engine/Maps/Entry")` | idem |
| Toque | `DefaultTouchInterface=/Engine/MobileResources/HUD/DefaultVirtualJoysticks.DefaultVirtualJoysticks`, `bAlwaysShowTouchInterface=False` | `Config/DefaultInput.ini` → `[/Script/Engine.InputSettings]` |
| Gamepad/toque | `Gamepad_LeftX/Y` → `MoveRight/MoveForward`; `Gamepad_RightX/Y` → `Turn/LookUp`; `Gamepad_FaceButton_Bottom` → `Interact` e `Jump`; dead zones 0,2 e sensibilidade 2,5 nos eixos de câmera | idem |
| Gesto de toque | Toque curto (≤ 60 px de deslocamento) em `Touch1` chama `Interact`; prompt no Android: `Toque para interagir: <texto>` | `Source/HotelVespera/Player/HotelPlayerCharacter.*`, `HotelInteractionComponent.cpp` |

Os campos de configuração foram conferidos no header `AndroidRuntimeSettings.h` e `ProjectPackagingSettings.h` da engine; `SensorLandscape` é um valor válido de `EAndroidScreenOrientation`. **Ainda assim, só o UBT/empacotamento real confirma que a chave `[/Script/AndroidRuntimeSettings.AndroidRuntimeSettings]` é lida corretamente pela versão 5.4.4 instalada** — confira em Project Settings → Platforms → Android depois de abrir o editor.

## 2. Toolchain oficial da UE 5.4.4 (documentação Epic)

Fonte: “Android Development Requirements” (versão 5.4 da documentação) e “Android SDK Setup” da Epic.

| Ferramenta | Versão exigida para 5.4.4 | Observação |
|---|---|---|
| Unreal Engine | **5.4.4** | Epic Games Launcher, com suporte a C++ e “Android” instalado |
| Sistema para compilar | Windows 10/11 64 bits | Plataforma usada neste guia |
| Visual Studio | **Visual Studio 2022** | Workloads “Desenvolvimento para desktop com C++” e “Desenvolvimento de jogos com C++” (MSVC v143 + Windows SDK) |
| Android Studio | **Flamingo 2022.2.1 Patch 2** (24/05/2023) | É a versão citada pela Epic para 5.4.4 |
| Android SDK | **34** (recomendado e mínimo para compilar) | SDK Platform 34 |
| NDK | **r25b** (25.1.8937393) | Instale pelo SDK Manager: NDK (Side by side) → 25.1.8937393 |
| Build-tools | **34.0.0** | SDK Manager → SDK Build-Tools 34 |
| CMake | 3.22.1 | Componente usado pelo build Android da engine |
| Java (runtime) | **OpenJDK 17.0.6** | Definido em `JAVA_HOME` (a engine e o Gradle usam esse JDK) |
| Aparelho | Android 8+ (API 26+), CPU Arm 64 bits | GPU compatível: Mali T8xx/G68/G71/G72/G76/G77/G78/G7xx, Adreno 5xx/6xx/7xx, PowerVR GM9xxx, Xclipse 9xx; OpenGL ES 3.2 ou Vulkan 1.1 (Android 10+) |
| AGDE | v23.1.82+ | Só necessário para depurar em Visual Studio com o plugin AGDE |

### ⚠️ Google Play x UE 5.4.4

A documentação oficial atual avisa que, desde **31/08/2025**, a Google Play exige que apps novos e atualizações tenham como alvo o **Android 15 (API 35)**; segundo a Epic, isso requer **UE 5.7 ou superior**. A build feita com UE 5.4.4 tem alvo 34 e serve para **instalar diretamente no aparelho (sideload) e testar**, não para publicar na Play Store como está. Uma atualização de engine só será feita com decisão registrada e teste de regressão (ver `ROADMAP.md`, v0.9.0 Beta / v1.0.0).

## 3. Passo a passo no Windows

### 3.1 Preparar o ambiente uma vez

1. **Unreal Engine 5.4.4:** instale pelo Epic Games Launcher (Library → Engine Versions → 5.4.4). Em Options, marque o suporte a Android e instale também o Editor com símbolos de depuração se quiser depurar C++.
2. **Visual Studio 2022:** instale com os workloads “Game development with C++” e “Desktop development with C++”.
3. **Android Studio Flamingo 2022.2.1 Patch 2:** instale e abra o SDK Manager. Em **SDK Platforms**, marque `Android 14.0 (API 34)`; em **SDK Tools**, marque `Android SDK Build-Tools 34-rc`/`34.0.0`, `NDK (Side by side) 25.1.8937393`, `CMake 3.22.1`, `Android SDK Command-line Tools (latest)` e `Android SDK Platform-Tools` (para o `adb`).
4. **JDK 17.0.6:** instale o OpenJDK 17 (ex.: Temurin 17.0.6 ou o JDK embutido no Android Studio Flamingo, que é JDK 17) e aponte `JAVA_HOME` para a pasta raiz do JDK (a que contém `bin\java.exe`).
5. **Variáveis de ambiente** (Configurações do Sistema → Variáveis de Ambiente):
   ```bat
   setx ANDROID_HOME "C:\Users\SEU_USUARIO\AppData\Local\Android\Sdk"
   setx ANDROID_SDK_ROOT "%ANDROID_HOME%"
   setx JAVA_HOME "C:\Program Files\Eclipse Adoptium\jdk-17.0.6+10"
   setx NDKROOT "%ANDROID_HOME%\ndk\25.1.8937393"
   ```
   Ajuste os caminhos conforme a sua instalação. Feche e reabra o terminal depois do `setx`.
6. **Conferir o que a engine espera:** abra `C:\Program Files\Epic Games\UE_5.4\Engine\Config\Android\Android_SDK.json` (se existir na sua instalação) e compare as versões. A Epic também distribui um script auxiliar `SetupAndroid.bat` (em versões recentes da engine ele fica em `Engine\Extras\Android\SetupAndroid.bat`; versões antigas usavam `Engine\Build\BatchFiles\Android\`). Ele recebe como argumentos as versões de plataforma, build-tools, CMake e NDK — para 5.4.4 os valores correspondentes são `android-34 34.0.0 3.22.1 25.1.8937393`. Se o script não existir ou falhar, instale os componentes manualmente pelo SDK Manager conforme o passo 3.
7. **Conferir no editor:** abra o projeto no UE 5.4.4 (duplo clique em `HotelVespera.uproject`; aceite compilar o módulo quando pedido). Em **Edit → Project Settings → Platforms → Android**, confirme se os campos mostram `com.hotelvespera.game`, `Hotel Vespera`, Min SDK 26, Target SDK 34, `SensorLandscape`, “Package data inside APK”, “Support arm64” e “Android developers license” etc. Se a seção Android não aparecer, instale o suporte a Android na engine.

> **Dica:** na primeira abertura no Windows, o editor gera `Binaries/`, `Intermediate/`, `Saved/` e arquivos `.sln` — todos ignorados pelo `.gitignore`. Nunca faça commit deles.

### 3.2 Compilar o editor (C++)

Pelo terminal (ou por **Build → Build Solution** no `HotelVespera.sln` gerado):

```bat
"C:\Program Files\Epic Games\UE_5.4\Engine\Build\BatchFiles\Build.bat" HotelVesperaEditor Win64 Development -Project="C:\Dev\HotelVespera\HotelVespera.uproject" -WaitMutex
```

Para gerar os arquivos de projeto Visual Studio manualmente (equivalente ao clique direito → Generate Visual Studio project files):

```bat
"C:\Program Files\Epic Games\UE_5.4\Engine\Build\BatchFiles\GenerateProjectFiles.bat" -project="C:\Dev\HotelVespera\HotelVespera.uproject" -game
```

Critério: termina com `Result: Succeeded` e `Binaries\Win64\UnrealEditor-HotelVespera.dll` gerada. Se houver erro, leia a primeira mensagem de erro do UHT/MSVC no Output Log (não a última linha de “Build failed”).

### 3.3 Gerar o APK Android (Development, primeiro teste)

O jeito mais direto de gerar um APK para sideload é o comando `BuildCookRun` do Unreal Automation Tool (`RunUAT.bat`), que compila o jogo, cozinha o conteúdo, empacota e arquiva o APK:

```bat
"C:\Program Files\Epic Games\UE_5.4\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun ^
  -project="C:\Dev\HotelVespera\HotelVespera.uproject" ^
  -noP4 ^
  -platform=Android ^
  -clientconfig=Development ^
  -cookflavor=ASTC ^
  -cook -build -stage -pak -package ^
  -archive -archivedirectory="C:\Builds\HotelVespera" ^
  -prereqs -nodebuginfo -utf8output -compile
```

Notas:

- `-cookflavor=ASTC` gera texturas no formato aceito pela maioria dos aparelhos modernos (a Fase 1 quase não usa texturas próprias, mas o cozimento do conteúdo do motor ainda roda).
- `-package` é o passo que monta o APK; `-archive` copia o resultado para `C:\Builds\HotelVespera`.
- O APK costuma ficar em `C:\Builds\HotelVespera\Android\ASTC\` (o nome exato varia com a versão, normalmente `HotelVespera-Development-arm64.apk` ou similar). Use o APK encontrado no fim do log do UAT.
- Alternativa pela interface: **Platforms → Android → Package Project** no editor, escolhendo uma pasta de saída. No diálogo, escolha o formato APK (não “Android App Bundle”, pois `bEnableBundle=False`).
- Se a etapa de cozimento reclamar de `/Engine/Maps/Entry` ou do toque virtual: confirme `+MapsToCook=(FilePath="/Engine/Maps/Entry")` em `DefaultGame.ini`; confira no log se o pacote `DefaultVirtualJoysticks` entrou no cozimento (procure `DefaultVirtualJoysticks` no `Cook` log). **Se os joysticks virtuais não aparecerem no aparelho**, verifique se `/Engine/MobileResources` foi cozido e, se necessário, adicione em `Config/DefaultGame.ini`:
  ```ini
  [/Script/UnrealEd.ProjectPackagingSettings]
  +DirectoriesToAlwaysCook=(Path="/Engine/MobileResources")
  ```
  e gere novamente. Isso ainda não foi testado em build real.

### 3.4 Assinatura (debug x distribuição)

- **Development (teste):** o pacote é assinado com a chave de debug gerada pela engine — serve para instalar via `adb` ou no aparelho, **não** para distribuir.
- **Release/distribuição (versões futuras):** crie um keystore próprio com `keytool` (fora do repositório):
  ```bat
  keytool -genkeypair -v -keystore hotelvespera-release.keystore -alias hotelvespera -keyalg RSA -keysize 2048 -validity 10000
  ```
  Configure em **Project Settings → Platforms → Android → Distribution Signing** (Key Store, Key Alias, Key Password, Store Password) apenas na máquina que gera o build. **Nunca** envie o `.keystore`, senhas ou `key.properties` ao Git (o `.gitignore` já bloqueia os padrões).
- Para gerar a build de distribuição, troque `-clientconfig=Development` por `-clientconfig=Shipping` e acrescente `-distribution`. A Release só deve ser publicada depois do teste completo do APK.

### 3.5 Instalar e testar no aparelho

1. No aparelho: **Configurações → Sobre o telefone → tocar 7x em “Número da versão”** e ativar **Opções do desenvolvedor → Depuração USB**. Conecte por cabo e autorize o PC.
2. Confirme que o aparelho aparece:
   ```bat
   adb devices
   ```
3. Instale (o `-r` reinstala sobre a versão anterior):
   ```bat
   adb install -r "C:\Builds\HotelVespera\Android\ASTC\HotelVespera-Development-arm64.apk"
   ```
   Alternativa sem PC: copie o APK para o aparelho e instale por um gerenciador de arquivos, permitindo “instalar apps desconhecidos” para a fonte escolhida.
4. Abra o app **Hotel Vespera** e registre os logs em caso de falha:
   ```bat
   adb logcat -s UE HotelVespera:V
   ```
5. Antes de publicar na Release, calcule o SHA-256 do APK (PowerShell):
   ```powershell
   Get-FileHash -Algorithm SHA256 "C:\Builds\HotelVespera\Android\ASTC\HotelVespera-Development-arm64.apk"
   ```

## 4. Checklist de aceite do APK (Fase 1)

Marque apenas o que foi visto no aparelho, anotando modelo, versão do Android e GPU:

- [ ] O APK instala sem erro (`adb install` retorna `Success`, ou instalação manual conclui).
- [ ] O app abre e permanece em **paisagem**, em tela cheia.
- [ ] O jogador nasce na recepção olhando para o balcão (mesma posição do PIE), sem cair do mapa.
- [ ] **Joystick virtual esquerdo** move para frente/trás e para os lados.
- [ ] **Joystick virtual direito** gira a câmera (yaw/pitch) sem inversão estranha.
- [ ] Um **toque curto fora dos joysticks**, olhando para o bilhete, mostra a mensagem *“Bem-vindo de volta, senhor. Seu quarto continua reservado.”*
- [ ] O prompt `Toque para interagir: Ler bilhete` aparece e some ao sair da mira; em telas pequenas o texto continua legível.
- [ ] A iluminação está visível e “de clima” (4 luzes; 3 com sombra); não há tela preta nem estouro de exposição.
- [ ] Colisão funciona: não dá para atravessar paredes nem o balcão; o pulo não joga o jogador para fora da sala.
- [ ] Desempenho aceitável no aparelho de teste (`stat fps` / `stat gpu` via `adb shell` ou observação direta); sem travamentos ou fechamentos.
- [ ] Ao sair e reabrir, o app volta a abrir normalmente (não há save ainda: a noite reinicia em 1).
- [ ] Logs sem erros críticos (`LogHotelVespera: Error`/`Fatal`).

## 5. Teste em emulador (opcional)

O emulador padrão do Android Studio é x86_64; a build foi configurada só para **arm64** (`bBuildForArm64=True`). Para testar em emulador seria preciso habilitar também `bBuildForX8664=True` e usar um emulador x86_64 com aceleração e OpenGL ES 3.x/Vulkan — o que aumenta o tamanho do APK. O caminho recomendado para a Fase 1 é **aparelho físico arm64**.

## 6. Problemas conhecidos e o que verificar primeiro

| Sintoma | Verificação |
|---|---|
| Prompt não aparece | O log mostra o trace? A câmera está a até 300 cm do bilhete e olhando para ele? |
| Toque não interage | Testar olhando para o bilhete e tocando **fora** dos joysticks; confirmar se o joystick virtual aparece; ver a nota sobre cozimento de `/Engine/MobileResources` na seção 3.3 |
| Joystick direito não gira a câmera | Conferir se os eixos `Gamepad_RightX/Y` estão mapeados em `Turn/LookUp` (o log de input ou o editor mostram os mapeamentos); ajustar sensibilidade 2,5 |
| Tela escura demais ou estourada | Ajustar lúmens/exposição após ver no aparelho (ver `CHANGELOG.md`, “Known issues”) |
| Formas sem cor (tudo cinza) | O `BasicShapeMaterial` do motor pode não expor o parâmetro `Color`; as cores tentam ser aplicadas via material dinâmico — ver `docs/ARQUITETURA.md` |
| Falha no `adb install` (`INSTALL_FAILED_...`) | Conferir Android 8+, arm64, desinstalar versão antiga com assinatura diferente (`adb uninstall com.hotelvespera.game`) e reinstalar |
| Build Android falha ao achar SDK/NDK/JDK | Revisar `ANDROID_HOME`, `JAVA_HOME`, `NDKROOT` e as versões exatas da seção 2 |

## 7. Depois do primeiro APK validado

1. Copiar o APK para `docs/releases/` **não** é o fluxo: o APK vai como **anexo da Release** `HOTEL VÉSPERA v0.1.0 Alpha`, fora do histórico Git.
2. Atualizar `CHANGELOG.md` (data, APK, SHA-256, problemas conhecidos reais do teste), `docs/FASE_1.md`, `docs/AUDITORIA_FASE_1.md` (seção de validação dinâmica) e `README.md` (status, link de download, requisitos medidos).
3. Adicionar capturas de tela reais e, se possível, um GIF curto em `docs/images/capturas/` com legenda de origem (aparelho, versão do Android, build).
4. Publicar a Release com tag `v0.1.0-alpha`, anexar `HOTEL_VESPERA_v0.1.0.apk` e o SHA-256 no corpo, e só então marcar como **Latest Release**.
5. Só depois disso planejar a Fase 2.

## 8. Por que o APK não foi gerado neste ambiente

- Este ambiente é **Linux (Alpine) aarch64**, sem Unreal Engine 5.4.4 instalada, sem Visual Studio/Windows SDK e sem Android SDK/NDK da UE; os binários Android presentes (`aapt`, `d8`, `apksigner`, `android.jar`) servem apenas para apps Java simples e **não** compilam um projeto Unreal C++.
- Sem a engine não há UHT, UBT, cozinheiro de conteúdo nem `RunUAT`, e sem o NDK r25b não há como produzir as bibliotecas nativas arm64 do jogo.
- Gerar um APK “de mentira” (vazio, assinado com debug, sem o jogo) seria enganoso e contraria a regra do projeto: **nenhum APK fictício é publicado**.

Por isso a decisão registrada foi **não criar Release nem tag** enquanto não existir APK real e validado. O passo a passo acima é o caminho real para produzi-lo.
