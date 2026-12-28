# Android — build, validação e instalação

## 1. O que é gerado

- `libSDL2.so` (SONAME `libSDL2.so`) — SDL 2.32.10 compilada do código-fonte oficial em
  `third_party/SDL2` com `-Wl,-soname,libSDL2.so`. Depende apenas de bibliotecas do sistema
  Android (`libm`, `libdl`, `liblog`, `libandroid`, `libGLESv1_CM`, `libGLESv2`,
  `libOpenSLES`, `libc`).
- `libmain.so` (SONAME `libmain.so`) — o jogo C++ (`HOTEL_ANDROID_APP`), exporta `SDL_main` e
  depende de `libSDL2.so`, `libm`, `libdl`, `libc`. Linkado com `-static-libstdc++` para não
  exigir `libc++_shared.so`.
- `assets/` — cópia de `assets/` (backgrounds, characters, fonts, audio, images) empacotada
  dentro do APK e lida pelo SDL via `SDL_RWFromFile("backgrounds/title.bmp", "rb")`.
- APK com `AndroidManifest.xml` próprio: `com.hotelvespera.game`, `HotelActivity` (estende
  `SDLActivity`), paisagem (`sensorLandscape`), `Theme.NoTitleBar.Fullscreen`, sem permissões,
  `extractNativeLibs=true` (as `.so` precisam existir como arquivos para o `dlopen` funcionar
  com `DT_NEEDED libSDL2.so`).

## 2. Pré-requisitos (versões testadas)

| Ferramenta | Versão testada |
|---|---|
| Android NDK | r30 (r26+ deve funcionar) |
| CMake | ≥ 3.18, gerador Ninja |
| JDK | 17 (`/usr/lib/jvm/java-17-openjdk`) |
| Gradle | 8.14.4 |
| Android Gradle Plugin | 8.11.1 |
| Android SDK | plataforma 35, build-tools 37.0.0 |
| SDL2 | 2.32.10 (via `scripts/fetch-sdl2.sh`) |

## 3. Passo a passo

```bash
# na raiz do repositório (branch android-native)
bash scripts/fetch-sdl2.sh

export ANDROID_NDK_HOME=/caminho/para/android-ndk-r30
bash scripts/build-native-android.sh --out "$PWD/build/android-native" --jobs 4 \
  --build-dir "$PWD/build/android-arm64" [--clean]
# saída esperada: "Native build staged at .../build/android-native"
#   build/android-native/jniLibs/arm64-v8a/libSDL2.so  (~1,7 MB)
#   build/android-native/jniLibs/arm64-v8a/libmain.so  (~4,5 MB)
#   build/android-native/assets/...

cd android
export JAVA_HOME=/usr/lib/jvm/java-17-openjdk
export ANDROID_HOME=/caminho/para/android-sdk ANDROID_SDK_ROOT=$ANDROID_HOME
export PATH="$JAVA_HOME/bin:$PATH"
gradle --no-daemon :app:assembleDebug
# APK: android/app/build/outputs/apk/debug/app-debug.apk
```

O `app/build.gradle` lê o stage de `../build/android-native` (`jniLibs` e `assets`) e a task
`verifyNativeStage` falha com mensagem clara se o script nativo ainda não foi executado.

### Opções do `scripts/build-native-android.sh`

- `--out <dir>` (obrigatório): diretório do stage.
- `--build-dir <dir>`: diretório de build CMake (padrão `build/android-arm64`).
- `--clean`: apaga o build dir antes de configurar.
- `--jobs N`: paralelismo (use 2–4 em aparelhos com pouca RAM; compilar SDL2 + jogo ocupa
  bastante memória).
- Também imprime as dependências dinâmicas de `libmain.so` e `libSDL2.so` com `readelf`.

### Observações específicas de ambiente

- **Alpine/musl (como o usado para gerar o primeiro APK):**
  - Os binários do NDK e do SDK são ELF bionic e não executam no host; por isso
    `cmake/android-toolchain.cmake` detecta que o clang do NDK não roda e cai para o clang do
    host com `--target=aarch64-linux-android26 --sysroot=<NDK>/.../sysroot`, usando um shim em
    `<build>/host-clang-shim` (`libclang_rt.builtins.a`, `libunwind.a`, `libssp_nonshared.a`
    stub). Em hosts Linux x86_64 comuns, o clang do NDK é usado direto.
  - O `aapt2` baixado pelo AGP é um binário glibc e não roda em musl; `android/gradle.properties`
    traz `android.aapt2FromMavenOverride=/usr/bin/aapt2` (aapt2 do sistema, build-tools
    37.0.0). **Em uma máquina glibc comum, comente essa linha** para o AGP usar o aapt2 oficial.
  - `java` padrão pode ser o 21 com problema de execução de página de memória; exportar
    `JAVA_HOME=/usr/lib/jvm/java-17-openjdk` e `PATH="$JAVA_HOME/bin:$PATH"` resolve.
  - O Ninja emite `ninja: bad depfile: '<byte>' is not a valid target character` quando o
    caminho do projeto contém acentos; é ruído do depfile, o build conclui normalmente.
- **Assinatura:** `assembleDebug` assina com a chave de depuração padrão do Android (esquema
  v2). É um APK instalável, adequado ao Alpha. Para um APK de distribuição, crie um keystore
  próprio **fora do repositório** e assine com `apksigner` ou configure `signingConfigs` local
  (nunca versione `.jks`/senhas — já cobertos pelo `.gitignore`).

## 4. Validação executada na v0.1.0-alpha

| Verificação | Resultado |
|---|---|
| `scripts/build-native-android.sh` (NDK r30, `--clean --jobs 2`) | exit 0; 279 alvos CMake; `libSDL2.so` e `libmain.so` ARM64 gerados e organizados com assets |
| `readelf -d libSDL2.so` | `SONAME libSDL2.so`; NEEDED `libm.so`, `libOpenSLES.so`, `libdl.so`, `liblog.so`, `libandroid.so`, `libGLESv1_CM.so`, `libGLESv2.so`, `libc.so`; **sem RPATH/RUNPATH** |
| `readelf -d libmain.so` | `SONAME libmain.so`; NEEDED `libSDL2.so`, `libm.so`, `libdl.so`, `libc.so`; **sem RPATH/RUNPATH** |
| `readelf -h` (ambas) | ELF64, AArch64, shared object |
| `nm -D libmain.so \| grep SDL_main` | símbolo `T SDL_main` exportado |
| `readelf -lW` das duas `.so` | segmentos `LOAD` alinhados em `0x4000` (16 KB, exigência Android 15+) |
| `gradle --no-daemon :app:assembleDebug` | `BUILD SUCCESSFUL`; APK debug gerado |
| `apksigner verify --verbose` | `Verifies`; APK Signature Scheme v2: true; 1 signer (Android Debug) |
| `aapt2 dump badging` | `package: com.hotelvespera.game`, versionCode 1, versionName `0.1.0-alpha`, minSdk 26, targetSdk 35, label `Hotel Véspera`, launchable-activity `com.hotelvespera.game.HotelActivity`, `uses-feature screen.landscape` |
| `aapt2 dump xmltree AndroidManifest.xml` | `extractNativeLibs=true`; `screenOrientation=6` (sensorLandscape) |
| `zipalign -c -v 4` | `Verification successful` |
| `unzip -l` | `lib/arm64-v8a/libSDL2.so`, `lib/arm64-v8a/libmain.so`, `classes.dex` e todos os assets presentes |
| Instalação + abertura no aparelho | **Instalado e aberto** (`com.hotelvespera.game` versionCode 1). Teste real (tela em segundo plano do Buddy, retrato 1080×2400 sem rotação): título renderizou; toque em “Iniciar Plantão” abriu o escritório com HUD (00:00, Noite 1, ENERGIA 100%, LUCIDEZ 100%), botões `<` `>`, “Menu” e hotspots “Telefone”, “Livro de hóspedes”, “Monitor”; toques nas coordenadas certas. Jogo apareceu letterboxed no topo (limitação da tela virtual). |

**Ainda não validado em aparelho (próxima verificação):** fluxo completo dos modais
(Livro/Monitor/Telefone/Menu), áudio real, segundo plano/retomada, rotação/recriação de contexto
EGL e desempenho. A tela em segundo plano foi encerrada antes desses testes.

## 5. Instalação manual

- **No aparelho:** transfira o APK (ex.: Downloads), toque nele e autorize “instalar de fontes
  desconhecidas” para o app usado. Requer Android 8.0+ ARM64.
- **Via PC:** `adb install -r hotel-vespera-v0.1.0-alpha.apk`.
- **Desinstalar:** Configurações → Apps → Hotel Véspera → Desinstalar. O save fica no
  armazenamento privado do app e é removido junto; para preservá-lo, não desinstale antes de
  atualizações futuras assinadas com a mesma chave.

## 6. Solução de problemas

| Sintoma | Causa provável | Ação |
|---|---|---|
| `libmain.so` não carrega / tela preta | `extractNativeLibs=false` ou libs comprimidas sem extração | Manter `extractNativeLibs=true` e `useLegacyPackaging=true` (já configurado) |
| `UnsatisfiedLinkError: dlopen failed ... libSDL2.so` | SONAME errado (`libSDL2.so.0`) ou ordem de carga | Conferir `readelf -d`; `HotelActivity.getLibraries()` retorna `{"SDL2", "main"}` |
| Tela preta após voltar do segundo plano | Contexto EGL recriado | Já tratado por `SDL_RENDER_DEVICE_RESET` → `reloadGraphicsResources()`; se persistir, abrir issue com aparelho/Android |
| `verifyNativeStage` falha no Gradle | Stage nativo não gerado | Rodar `scripts/build-native-android.sh --out build/android-native` antes |
| `aapt2: Exec format error` (fora de Alpine) | Override de aapt2 para musl ativo | Comentar `android.aapt2FromMavenOverride` em `android/gradle.properties` |
| Build nativo morto por falta de memória | SDL2 + jogo em paralelo | `--jobs 2` e `--clean` |
