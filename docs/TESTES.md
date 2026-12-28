# Testes e validação — v0.1.0 Alpha

Este documento registra **somente o que foi executado**. Onde algo não foi testado, está dito
explicitamente.

## 1. Autotest embutido (`--autotest=<dir>`)

O jogo percorre sozinho o fluxo principal usando eventos de ponteiro reais
(`pointerDown`/`pointerMove`/`pointerUp` sintéticos e `autoClick`), sem atalhos internos para
os botões. Uso:

```bash
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy ./build/desktop/hotel_vespera \
  --autotest=/tmp/hotel-autotest --save-dir=/tmp/hotel-autotest/save
```

- Cria a pasta de saída se não existir.
- Grava uma captura BMP em cada etapa-chave (12 no total).
- Ao final imprime `HOTEL: AUTOTEST OK (12 capturas)` e retorna código 0.

### Checagens (28)

| # | Verificação | O que prova |
|---|---|---|
| 1 | tela-titulo inicial | Tela de título renderiza com botões e assets carregados |
| 2 | tela de configurações aberta | Navegação título → configurações |
| 3–5 | slider volume geral, slider volume ambiente, valores dos sliders aplicados | Arrasto de sliders e ligação com `Settings`/`AudioManager` |
| 6–9 | botão qualidade baixo, qualidade baixo aplicada, botão qualidade alto, qualidade alto aplicada | Alternância de qualidade e efeito no pós-processamento |
| 10–11 | botão restaurar padrões, padrões restaurados | Reset de configurações |
| 12 | título após configurações | Volta ao título sem toast preso |
| 13–14 | tela sobre aberta, título após sobre | Navegação para Sobre e retorno |
| 15 | escritório aberto | Iniciar Plantão entra no escritório |
| 16 | save criado ao iniciar plantão | `savegame.dat` existe após iniciar |
| 17–18 | panorama arrastado até a direita; panorama centralizado pelo botão | Pan por arrasto (alvo ≥ 635 px) e botão `<` (volta a 320 px) |
| 19–20 | modal telefone aberto, modal telefone fechado | Hotspot Telefone e botão Fechar |
| 21 | modal livro aberto | Hotspot Livro de Hóspedes |
| 22 | modal monitor aberto | Hotspot Monitor |
| 23–24 | menu do plantão aberto, menu do plantão fechado | Menu e “Continuar no escritório” |
| 25–26 | retorno ao título pelo menu; progresso salvo | “Salvar e voltar ao título” grava `hasProgress=1` |
| 27 | continuar reabre o escritório | Botão Continuar habilitado após salvar e reabrindo o escritório |
| 28 | autotest finaliza no título | Fluxo termina de volta na tela de título |

### Resultado da última execução (2026-12-28)

- Build desktop: **16/16 alvos** OK (`build=0`).
- Autotest: **exit 0**, `AUTOTEST OK (12 capturas)`, 28 verificações aprovadas, 12 BMPs e
  `savegame.dat` gerados em `/tmp/opencode/autotest`.
- Save conferido manualmente:

  ```text
  HOTEL_VESPERA_SAVE 1
  master=80
  ambience=70
  sfx=80
  quality=1
  fullscreen=0
  hasProgress=1
  currentNight=1
  shiftsStarted=1
  officePan=320
  lastSaved=2026-12-28 01:46:27
  END
  ```

- Capturas convertidas de BMP para PNG com Pillow (o jogo grava BMP via SDL;
  `docs/images/capturas/*.png` são a conversão fiel sem edição) e inspecionadas visualmente.
  Problemas encontrados e corrigidos durante a inspeção:
  - texto escuro/invisível sobre botões dourados (corrigido com blend BLEND + alfa);
  - atlas de fonte corrompido pelo tile 8×8 (corrigido no gerador);
  - crash no encerramento por ordem de destruição de texturas (corrigido em `Game::shutdown`);
  - textos vazando dos cartões da tela Sobre (encurtados e cartões redimensionados);
  - toast de configurações atravessando telas (limpo na navegação).

## 2. Build nativo Android (ARM64)

| Etapa | Resultado |
|---|---|
| `ANDROID_NDK_HOME=/root/android-tools/android-ndk-r30 bash scripts/build-native-android.sh --out "$PWD/build/android-native" --build-dir /tmp/opencode/build-android-arm64 --clean --jobs 4` | **exit 0**, 279 alvos, SDL2 2.32.10 + jogo compilados sem erros |
| `readelf -d libmain.so` | `NEEDED libSDL2.so, libm.so, libdl.so, libc.so`; `SONAME libmain.so` |
| `readelf -d libSDL2.so` | `NEEDED libm, libOpenSLES, libdl, liblog, libandroid, libGLESv1_CM, libGLESv2, libc`; `SONAME libSDL2.so` |
| `readelf -h libmain.so` | ELF64, AArch64 |
| `nm -D libmain.so` | `T SDL_main` presente |
| `readelf -lW` | `LOAD` alinhados em `0x4000` (16 KB) |
| Assets organizados | 14 MB em `build/android-native/assets` (backgrounds, characters, fonts, audio, images) |

## 3. APK (Gradle / Android)

| Etapa | Resultado |
|---|---|
| `gradle --no-daemon :app:assembleDebug` (Java 17, AGP 8.11.1, Gradle 8.14.4) | `BUILD SUCCESSFUL` (1 min 5 s na última execução incremental; 2 min 2 s na primeira) |
| Artefato | `android/app/build/outputs/apk/debug/app-debug.apk`, 8.657.891 bytes, SHA-256 `19bb2832d7548cbbe378bd0e3b5d8a978195d54b5e33d9c29a6ea36419b24434` |
| `apksigner verify --verbose --print-certs` | `Verifies`; v2: true; 1 signer `CN=Android Debug` (SHA-256 `8fd17283...1133d0`) |
| `aapt2 dump badging` | `com.hotelvespera.game`, versionCode 1, versionName `0.1.0-alpha`, minSdk 26, targetSdk 35, `HotelActivity` launchable, label `Hotel Véspera` |
| `aapt2 dump xmltree` | `extractNativeLibs=true`; `screenOrientation=6` |
| `zipalign -c -v 4` | `Verification successful` |
| `unzip -l` / `unzip -v` | `lib/arm64-v8a/libSDL2.so` (1.728.096 B) e `libmain.so` (4.741.528 B) comprimidas, `classes.dex`, 8 assets de áudio, 2 fundos, 4 retratos, 6 arquivos de fonte, 5 ícones `mipmap` |
| **Instalação no aparelho** | Instalado com sucesso (`com.hotelvespera.game`, versionCode 1, confirmação do usuário). |
| **Abertura/uso real no aparelho (teste parcial)** | Teste real pela tela em segundo plano do Buddy: tela de título renderizou corretamente; toque em “Iniciar Plantão” abriu o escritório com HUD (00:00, Noite 1, ENERGIA 100%, LUCIDEZ 100%), botões `<` `>`, “Menu” e hotspots “Telefone”, “Livro de hóspedes” e “Monitor”; toques entregues nas coordenadas certas. A tela em segundo plano é retrato (1080×2400) e não gira, então o jogo apareceu letterboxed pequeno no topo (limitação da tela virtual, não do aparelho em uso normal). |

### O que NÃO foi testado

- **Fluxo completo dos modais no aparelho** (Livro/Monitor/Telefone/Menu — abrir, ler, fechar e voltar).
- **Áudio no aparelho** (saída real, fones, volume do sistema).
- **Segundo plano / retorno / rotação / perda de contexto EGL** em aparelho real — o código
  existe (`WILLENTERBACKGROUND`, `RENDER_DEVICE_RESET`), mas não foi exercitado em hardware.
- **Desempenho** (FPS, tempo de carregamento, memória) em aparelho real.
- **Multi-touch e áreas de corte/notch** em telas reais.
- **Teste de corrupção de save** automatizado (o código tem validação e fallback; a leitura de
  um save válido foi exercitada no autotest).

Esses itens são a próxima prioridade de verificação em aparelho (v0.2.0): modais, áudio,
segundo plano/retomada, rotação e desempenho.
