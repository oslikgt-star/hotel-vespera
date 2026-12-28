# Arquitetura — HOTEL VÉSPERA (C++17 + SDL2)

Este documento descreve a implementação real da branch `android-native` na v0.2.0 Alpha.

## 1. Visão geral

- **Um único binário de jogo** (`src/main.cpp` → `hotel::Game`) roda no desktop (executável
  `hotel_vespera`, para autotest/capturas) e no Android (biblioteca `libmain.so` exportando
  `SDL_main`, carregada por `HotelActivity` via `SDLActivity`).
- **Sem engine:** apenas C++17 padrão + SDL2 núcleo (`SDL.h`, `SDL_main.h`). Nada de
  Unreal, SDL_image, SDL_mixer, SDL_ttf ou FreeType.
- **Resolução lógica fixa 1280×720** (`kLogicalWidth`/`kLogicalHeight`), escalada e
  letterboxed por `SDL_RenderSetLogicalSize` para qualquer tela.
- **Assets lidos por caminho relativo** (`backgrounds/title.bmp` etc.). No Android,
  `SDL_RWFromFile` resolve direto do `assets/` do APK; no desktop, `setAssetDirectory()`
  prefixa o diretório (`HOTEL_SOURCE_ASSETS_DIR` em build, `--assets=<dir>` na linha de comando).
- **Estado em memória** no objeto `Game`; **persistência** apenas em `SaveSystem`
  (`savegame.dat`).

## 2. Estrutura de arquivos

```text
include/hotel/ + src/
  Common.hpp                  constantes (1280×720, panorama 1920×720, pan 0..640), Color, Rect, UTF-8
  main.cpp                    ponto de entrada (SDL_main); no Android apenas repassa ao Game
  Game.hpp/.cpp               telas, entrada, UI imediata, modais, animação, keepAwake, autotest, ciclo de vida
  DocumentReader.hpp/.cpp     base reutilizável de leitura de documentos (papel, paginação, botões/descarto/teclado)
  Graphics.hpp/.cpp           renderer SDL2, primitivas, texturas BMP, Font bitmap, vinheta/grão, captura BMP
  SaveSystem.hpp/.cpp         save em texto versionado, escrita atômica, validação/sanitize/retrocompatibilidade
  AudioManager.hpp/.cpp       mixer por software no callback de áudio, WAV via SDL_LoadWAV_RW
  Player.hpp/.cpp             pan do panorama: arrasto/toque, inércia, teclado, botões; sensibilidade 40..200%
  NightManager.hpp/.cpp       relógio 00:00→06:00 e noite 1..7 (contrato; loop jogável ainda desligado)
  PowerSystem.hpp/.cpp        fonte única de energia (HUD; drenagem lenta de teste)
  LuciditySystem.hpp/.cpp     fonte única de lucidez (estável em 100% na v0.2.0)
  CameraSystem.hpp/.cpp       banco de 6 câmeras (monitor offline na v0.2.0)
  EnemyTypes.hpp              CharacterInfo (identidade usada na tela Sobre) e EnemyContext
  Elias/Helena/Artur/Guest    4 antagonistas: identidade, enum de estados, update() inativo
  EnemyManager.hpp/.cpp       dono dos 4 antagonistas; desligado na v0.2.0
```

## 3. Fluxo de telas e modais

```text
                 ┌──────────────┐
                 │    Título    │◄──────────────┐
                 └──┬───┬───┬───┘               │
        Iniciar     │   │   │      Sobre        │
        Plantão     │   │   └──────────────┐    │
             │      │   │ Configurações    ▼    │
             │      │   └──────────────┐  Sobre │
             │      │                  ▼        │
             │      │            Configurações  │
             ▼      ▼                           │
     ┌───────────────────────┐  Menu → salvar    │
     │ Escritório + modal    │──────────────────┘
     │ (Telefone/Livro/      │
     │  Monitor/Menu)        │
     └───────────────────────┘
```

- `Screen { Title, Office, Settings, About }`, `Modal { None, Phone, GuestBook, Monitor, Pause }`.
- Enquanto um modal está aberto, apenas botões `modal.*` são hit-testados; os demais são
  desenhados, mas inertes. As hitboxes usam as retas finais (`kReaderPanel`, painéis fixos),
  sem seguir a escala/deslocamento da animação, para não bloquear cliques nem autotest.
- **Animação de modais:** `modalAnim_` sobe de 0 a 1 em `kModalAnimSeconds = 0.18f` com
  `easeOutCubic` (`modalEase`); `modalTransformRect` aplica escala 0,965→1 e deslocamento
  vertical 18→0 px, e `modalFade` escala o alfa. No fechamento, `closingModal_`/
  `closingModalAnim_` mantêm o painel anterior visível enquanto ele desaparece. A animação
  nunca condiciona a entrada.
- A UI é **imediata**: `rebuildButtons()` recria a lista de botões a cada `render()`, então
  rótulos e estados (ex.: “Continuar” habilitado, sliders, qualidade selecionada, páginas
  disponíveis no leitor) sempre refletem o estado atual. Os ids estáveis (`title.start`,
  `settings.drag`, `modal.reader.next`, `office.menu`, `modal.close`, …) também são usados pelo
  autotest.

## 4. Entrada e toque

- Mouse: eventos `SDL_MOUSEMOTION`/`SDL_MOUSEBUTTONDOWN/UP` convertidos de janela para
  espaço lógico com `SDL_RenderWindowToLogical` (que no SDL2 retorna `void` e escreve por
  ponteiro).
- Toque: eventos `SDL_FINGERDOWN/MOTION/UP` chegam com coordenadas normalizadas 0..1, são
  multiplicados pelo tamanho da janela e passam pela mesma conversão lógica.
- `SDL_HINT_TOUCH_MOUSE_EVENTS=0` evita cliques duplicados por emulação de mouse.
- Regras (`pointerDown`/`pointerMove`/`pointerUp`):
  - `pressedButtonId_` e o som de feedback (`ui_press.wav` no toque, `ui_click` no mouse) são
    aplicados já no **pointer-down**; a ação do botão só dispara no **pointer-up** dentro do
    mesmo botão. Hover (mouse) e pressed produzem realce/borda/deslocamento leve.
  - Sliders ajustam em down/move/up; `settings.drag` usa `sliderFraction` (40..200%) em vez de
    uma fração 0..100 fixa.
  - Arrastar sobre a cena (fora de botões/hotspots) faz pan do panorama, multiplicado pela
    sensibilidade configurada (`Player::setDragSensitivity`).
  - Arrastar horizontalmente (≥60 px) dentro de `kReaderPanel` vira a página do
    `DocumentReader`.
  - Hover só é aplicado para mouse; no toque, a dica contextual é limpa ao soltar.
- Teclado: `A`/`D`/setas movem o pan; com o leitor aberto, setas/PageUp/PageDown/Espaço/Home/End
  navegam páginas antes de `Esc` fechar o modal; `Esc`/`AC_BACK` aciona `handleBack()`; `F11`
  alterna tela cheia no desktop; `Enter`/`Espaço` acionam o botão focado não é implementado
  (não há foco por teclado).
- Android: `SDL_HINT_ANDROID_TRAP_BACK_BUTTON=1` transforma o botão voltar em evento de teclado
  (`SDL_SCANCODE_AC_BACK`) tratado por `handleBack()`.
- **Dica contextual (`drawOfficeHints`):** nome do hotspot + “toque para abrir” quando há
  hover, “Arraste para explorar” durante arrasto/pan, e texto padrão nos demais casos.

## 5. Renderização e texto

- `Graphics` encapsula `SDL_Renderer` (acelerado por GPU quando disponível; `SDL_CreateRenderer`
  com fallback automático para software).
- Primitivas: `fillRect`, `drawRect`, `drawLine`, `drawPanel` (preenchimento + contorno +
  sombra sutil), `drawTexture`, `drawVignette`, `drawGrain` (ruído procedural com
  `SDL_RenderFillRect` em offsets pseudoaleatórios), captura BMP.
- `Game::drawPostFx` aplica vinheta e granulação somente quando permitido: `Baixo` desliga
  ambas; caso contrário, cada toggle (`settings.vignette`, `settings.grain`) decide
  independentemente.
- `Game::drawOfficePolish` adiciona brilho quente do abajur (pano x=892, y=528), poeira sutil
  e realce de hotspots, usando apenas primitivas SDL2 (sem nova arte externa).
- **Fontes bitmap:** `Font` carrega `*.fnt` (BMFont texto: `id`, `x`, `y`, `w`, `h`, `xoffset`,
  `yoffset`, `xadvance` por glifo, `lineHeight`, `base`) e o atlas `*.bmp`. Cada texto é
  rasterizado em uma `SDL_Texture` RGBA32 em cache (chave = texto + escala + cor + sombra),
  com tinta branca e alfa de cobertura; a cor entra por `SDL_SetTextureColorMod`/`AlphaMod` e
  o blend é `SDL_BLENDMODE_BLEND`. A sombra é uma segunda passada deslocada (+2, +2).
- UTF-8 é decodificado para pontos de código (`decodeUtf8`); categorias de texto (título,
  corpo, botões) usam `fontSerif_`, `fontBody_` e `fontSemi_`.
- Captura: `Graphics::captureBmp()` lê os pixels do renderer (`SDL_RenderReadPixels`, RGBA32)
  e grava BMP de 24 bits — usado pelo autotest.

## 6. Áudio

- `AudioManager` abre um `SDL_AudioDeviceID` (`AUDIO_S16SYS`, 2 canais, 44100 Hz) e decodifica
  os WAVs no carregamento com `SDL_LoadWAV_RW` + `SDL_ConvertAudio` para o formato do aparelho.
- O callback mistura em software: 1 voz de ambiência em loop (com ganho suavizado por
  `update(dt)` para transições) e um conjunto fixo de vozes de efeitos pontuais (`kMaxOneShots`);
  volumes separados de geral, ambiente e efeitos (0..100).
- Se o áudio não inicializar (ex.: dispositivo ausente), o jogo continua silenciosamente e
  `hasClip()`/`loadedClipCount()` refletem o que carregou.
- Sons (9 WAV): `amb_title`, `amb_office`, `ui_click`, `ui_back`, `ui_press` (novo na v0.2.0,
  feedback no toque), `phone_ring`, `paper_open`, `monitor_on`, `static_burst`.

## 7. Save/load

- Arquivo `savegame.dat` (texto UTF-8) em `--save-dir=<dir>` ou, por padrão, `SDL_GetPrefPath
  ("HotelVespera", "HotelVespera")` (diretório privado do app no Android / dados do usuário no
  desktop).
- Formato (v0.2.0; as quatro chaves novas são opcionais na leitura para manter
  retrocompatibilidade com saves da v0.1.0):

  ```text
  HOTEL_VESPERA_SAVE 1
  master=80
  ambience=70
  sfx=80
  quality=1
  fullscreen=0
  dragSensitivity=100
  vignette=1
  grain=1
  keepAwake=1
  hasProgress=1
  currentNight=1
  shiftsStarted=1
  officePan=320
  lastSaved=2026-12-28 18:11:39
  END
  ```

- `sanitize()` aplica clamps a todas as chaves (volumes 0..100, `quality` 0..1,
  `dragSensitivity` 40..200, `vignette`/`grain`/`keepAwake` 0..1, `currentNight` 1..7,
  `officePan` 0..640). `HOTEL_VESPERA_SAVE 1` permanece inalterado.
- Escrita atômica: grava `savegame.dat.tmp`, faz `fflush`/`fclose` e `rename()` sobre o
  arquivo final. Leitura tolera campos ausentes, valores fora de faixa e arquivo corrompido
  (cai para os padrões e nunca derruba o jogo).
- Autosave: ações de UI marcam `saveDirty_` e gravam após 0,35 s (`sliders` não gravam a cada
  pixel). Saídas explícitas (menu “Salvar e voltar ao título”, `WILLENTERBACKGROUND` no
  Android) gravam imediatamente.

## 8. Sistemas de jogo (v0.2.0 Alpha)

| Sistema | Estado real | Onde |
|---|---|---|
| Relógio/noite | Estrutura e API (`reset/startNight/update/currentNight/clockLabel`); HUD mostra 00:00 e “turno de teste”; o tempo **não avança** o relógio no escritório | `NightManager` |
| Energia | Fonte única; HUD mostra percentual; drena lentamente (ligado em `Game::update`) para provar a fiação; sem blecaute nem consumo por aparelho | `PowerSystem` |
| Lucidez | Fonte única; 100% estável; sem ilusões/efeitos | `LuciditySystem` |
| Câmeras | 6 feeds (Recepção, Corredor de serviço, Elevador, Lavanderia, Cozinha, Andar 13); monitor offline | `CameraSystem` |
| Antagonistas | Identidade e enum de estados; `EnemyManager` desligado (não há spawn, dano ou perseguição) | `Elias`, `Helena`, `Artur`, `Guest`, `EnemyManager` |
| Jogador | Panorama com pan 0..640 px, inércia e sensibilidade do arrasto/inércia 40..200% | `Player` |
| Documentos | Leitor de papel reutilizável; Livro de Hóspedes (2 páginas) e histórico do telefone (4 páginas), somente com conteúdo da v0.1 | `DocumentReader`, `Game` |

A regra de arquitetura é **uma única fonte de verdade por estado**; a UI lê os sistemas e
nunca mantém cópias paralelas de energia, lucidez ou relógio.

## 9. Ciclo de vida (desktop e Android)

- `main()` cria `Game`, trata `--assets=`, `--save-dir=`, `--autotest=` e executa o laço:
  `SDL_PollEvent` → `handleEvent` → `update(dt)` → `render()` → `present()`, com `dt`
  limitado (cap de quadro) para evitar saltos após pausas.
- `Game::shutdown()` é idempotente: limpa caches de fonte **antes** de destruir texturas e o
  renderer, libera `keepAwake` antes de `SDL_Quit`, depois janela e subsistemas SDL. O
  destrutor chama `shutdown()` novamente.
- No Android, `SDL_APP_WILLENTERBACKGROUND` salva o pan do escritório e persiste o save;
  `SDL_APP_DIDENTERFOREGROUND` reaplica `keepAwake`.
- `SDL_RENDER_DEVICE_RESET` / `SDL_RENDER_TARGETS_RESET` disparam
  `Game::reloadGraphicsResources()`: limpa caches das três fontes e recria de forma síncrona
  `titleBg_`, `officeBg_` e os 4 retratos, marcando os fundos ausentes se falharem. Assim o
  jogo sobrevive à perda do contexto EGL quando o app vai para segundo plano.
- **`keepAwake`:** `Game::applyKeepAwake(bool forceOff)` calcula
  `desired = !forceOff && settings_.keepAwake != 0 && screen_ == Screen::Office`. No desktop,
  alterna `SDL_DisableScreenSaver`/`SDL_EnableScreenSaver`; no Android, chama via JNI
  `HotelActivity.setVesperaKeepScreenOn(boolean)`, que manipula
  `WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON` em `runOnUiThread` com proteção contra
  `JNIEnv`/atividade nulos e exceções Java.

## 10. Build

- `CMakeLists.txt` tem dois caminhos:
  - **Desktop** (`HOTEL_DESKTOP_APP`): executável `hotel_vespera`, SDL2 via pkg-config ou
    `find_package(SDL2)`, define `HOTEL_SOURCE_ASSETS_DIR`.
  - **Android** (`HOTEL_ANDROID_BUILD`, definido por `cmake/android-toolchain.cmake`): compila
    `third_party/SDL2` como `SDL2` compartilhada com SONAME `libSDL2.so` e `main` como
    `libmain.so` linkada a `SDL2`, `log` e `android`; `HOTEL_BUILD_SDL2=OFF` permite linkar
    contra uma `libSDL2.so` pronta.
  - `project(HotelVespera VERSION 0.2.0 LANGUAGES C CXX)`; `HOTEL_SOURCES` inclui
    `src/DocumentReader.cpp`.
- `scripts/build-native-android.sh` chama o CMake com o toolchain, compila e organiza
  `build/android-native/jniLibs/arm64-v8a/{libSDL2.so,libmain.so}` + `build/android-native/assets/`
  (cópia de `assets/`).
- `android/app/build.gradle` consome esse stage (`jniLibs.srcDirs`, `assets.srcDirs`) e valida
  antes do build que `libmain.so`, `libSDL2.so` e os assets existem; `versionCode 2` e
  `versionName '0.2.0-alpha'`.
- `cmake/android-toolchain.cmake`: caminho padrão usa o clang do NDK; se o binário do NDK não
  for executável no host (ex.: Alpine/musl), usa o clang do host com `--target=aarch64-linux-android26`,
  `--sysroot` do NDK e um shim em `${CMAKE_BINARY_DIR}/host-clang-shim` com `libclang_rt.builtins.a`,
  `libunwind.a` e um `libssp_nonshared.a` mínimo.

## 11. Geração de assets

`tools/generate_assets.py` (Python 3 + Pillow) gera tudo de forma determinística:

- `--only fonts`: 3 fontes bitmap a partir de Noto Serif Bold 72 e Open Sans Regular/SemiBold 48,
  atlas 1024×512 e 1024×256, 157 glifos (ASCII + acentos do português).
- `--only art`: `title.bmp` (1280×720), `office_reception.bmp` (1920×720), 4 retratos
  512×320, `logo.bmp` 1200×300.
- `--only audio`: 9 WAV 16-bit mono 22050 Hz sintetizados (inclui `ui_press.wav`).
- `--only icons`: 5 `mipmap-*/ic_launcher.png` (48, 72, 96, 144, 192 px).
- Sem `--only`, gera todas as etapas. `--fonts-dir` permite apontar para os `.ttf` originais.
