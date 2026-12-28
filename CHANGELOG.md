# Changelog — HOTEL VÉSPERA

Todas as mudanças relevantes do projeto são registradas aqui. O formato segue a ideia de
[Keep a Changelog](https://keepachangelog.com/pt-BR/1.1.0/) e o projeto usa versionamento
semântico com sufixos `Alpha`/`Beta`.

> **Regra de honestidade:** só entra nesta lista o que foi de fato escrito, gerado, compilado
> ou verificado. Itens ainda não executados em aparelho ficam marcados como tal.

## [v0.1.0-alpha] — 2026-12-28 — Estrutura inicial nativa (C++17 + SDL2)

**Branch:** `android-native` (órfã; a versão Unreal permanece na `main`).
**APK:** `hotel-vespera-v0.1.0-alpha.apk` (arm64-v8a, Android 8.0+, 8,3 MB, assinado em debug
com esquema v2) — anexado à Release `v0.1.0-alpha`.

### Added

- **Nova implementação nativa em C++17 + SDL2 2.32.10**, sem nenhuma dependência de Unreal
  Engine, com estrutura `include/hotel/`, `src/`, `assets/`, `android/`, `cmake/`, `scripts/`,
  `tools/`, `docs/`.
- **Renderização 2D em SDL2 puro:** espaço lógico 1280×720 com letterbox
  (`SDL_HINT_RENDER_SCALE_QUALITY=1`), vinheta e granulação de filme procedurais (desligadas
  na qualidade “Baixo”), captura BMP, texturas BMP carregadas via `SDL_RWFromFile`/`SDL_LoadBMP_RW`
  (funciona com os assets dentro do APK no Android).
- **Fontes bitmap próprias** (`Font`): parser BMFont `.fnt` + atlas `.bmp`, tinta branca com
  canal alfa, sombra opcional, alinhamento esquerdo/centro/direita, quebra de linha por
  largura e cache de texturas; nenhuma dependência de SDL_ttf/FreeType.
- **Gerador de assets `tools/generate_assets.py`** (Pillow): 3 fontes bitmap (Noto Serif Bold
  72, Open Sans Regular 48, Open Sans SemiBold 48; 157 glifos cada), tela de título do prédio
  Art Déco (1280×720), escritório panorâmico 1920×720 (porta SAÍDA, relógio de pêndulo, quadro
  de chaves, quadro 1924, mesa com telefone/livro/luminária/CRT, arquivo, elevador “13”,
  janela), 4 retratos (512×320), logo (1200×300), 8 WAV (16-bit mono 22050 Hz: `amb_title`,
  `amb_office`, `ui_click`, `ui_back`, `phone_ring`, `paper_open`, `monitor_on`,
  `static_burst`) e 5 ícones Android `mipmap-*`; seleção por etapa com `--only fonts,audio,art,icons`.
- **Tela de título** com logo, prédio ao fundo, botões Iniciar Plantão, Continuar (habilitado
  quando há save), Configurações e Sobre.
- **Tela de Configurações** com sliders reais de volume geral/ambiente/efeitos, qualidade
  gráfica Baixo/Alto, tela cheia (desktop; no Android mostra o estado do modo imersivo),
  restaurar padrões e salvamento automático.
- **Tela Sobre** com resumo do cânone, escopo honesto da versão, dossiês dos quatro
  personagens (Elias, Helena, Artur, O Hóspede) com retratos e créditos de tecnologia/fontes.
- **Escritório provisório navegável:** panorama 1920×720 (arte provisória gerada por
  `tools/generate_assets.py`; ver `docs/images/capturas/05_escritorio_centro.png`,
  `06_escritorio_direita.png` e `08_livro_hospedes.png`) com pan por arrasto/toque, inércia ao soltar, botões `<`/`>` e
  teclado (`A`/`D`, setas), hotspots clicáveis para Telefone, Livro de Hóspedes e Monitor, e
  botão Menu.
- **Modais provisórios:** Telefone (linha muda/estática, prévia da v0.1.0), Livro de Hóspedes
  (páginas em branco + bilhete cânone “Bem-vindo de volta, senhor. Seu quarto continua
  reservado.”), Monitor (6 câmeras listadas como `OFF`), Menu do plantão (continuar no
  escritório ou salvar e voltar ao título).
- **HUD do escritório:** relógio 00:00, noite atual, energia (drena lentamente para provar a
  ligação do sistema; sem blecaute ainda), lucidez (estável em 100% nesta versão), rótulo
  “turno de teste” e chip de dica.
- **Sistemas como contratos de estado** (uma única fonte de verdade por estado, prontos para
  as próximas versões): `Player`, `PowerSystem`, `LuciditySystem`, `NightManager` (1..7, com
  Noite 7 = “QUARTO 013” apenas como limite numérico), `CameraSystem`, `EnemyManager`,
  `Elias`, `Helena`, `Artur`, `Guest` (enum de estados + identidade; IA desligada).
- **Salvamento real** (`SaveSystem`): `savegame.dat` em texto versionado com cabeçalho
  `HOTEL_VESPERA_SAVE 1` e terminador `END`, gravação atômica por arquivo temporário +
  `rename`, validação de faixa, fallback seguro para valores padrão em caso de corrupção,
  autosave com atraso de 0,35 s para sliders, e localização via `SDL_GetPrefPath` no Android.
- **Mixer de áudio próprio** (`AudioManager`): volumes independentes de geral/ambiente/efeitos,
  ambiência em loop com crossfade, sons pontuais, música/ambiente da tela de título e do
  escritório, sem SDL_mixer.
- **Build Android completo:** `cmake/android-toolchain.cmake`, `scripts/build-native-android.sh`,
  projeto Gradle em `android/` (AGP 8.11.1, Gradle 8.14.4, Java 17, compileSdk 35, buildTools
  37.0.0, minSdk 26, targetSdk 35, `abiFilters arm64-v8a`), `HotelActivity extends SDLActivity`
  carregando `libSDL2.so` e `libmain.so`, classes Java de `org.libsdl.app` da SDL 2.32.10,
  `AndroidManifest.xml` em paisagem (`sensorLandscape`), tela cheia, `extractNativeLibs=true`,
  `useLegacyPackaging=true`, ícones adaptados e `res/values/{strings,styles}.xml`.
- **Ciclo de vida Android:** `SDL_HINT_ANDROID_TRAP_BACK_BUTTON=1`, `SDL_HINT_ORIENTATIONS=
  "LandscapeLeft LandscapeRight"`, `SDL_HINT_TOUCH_MOUSE_EVENTS=0`, salvamento em
  `SDL_APP_WILLENTERBACKGROUND` e recarga de todas as texturas/fontes em
  `SDL_RENDER_DEVICE_RESET`/`SDL_RENDER_TARGETS_RESET`.
- **Autotest embutido** (`--autotest=<dir>`): percorre telas e interações via eventos de
  ponteiro reais, executa 28 verificações e grava 12 capturas + `savegame.dat`.
- **Documentação:** `README.md`, `CHANGELOG.md`, `ROADMAP.md`, `LICENSE`, `THIRD_PARTY.md`,
  `assets/fonts/README.md`, `docs/ARQUITETURA.md`, `docs/ANDROID.md`, `docs/TESTES.md`,
  `docs/CAPTURAS.md`, `docs/HISTORIA.md`, `docs/PERSONAGENS.md`, `docs/SISTEMAS.md`,
  `docs/MIGRACAO_UNREAL_SDL2.md`, `docs/RELEASES.md`, `docs/releases/v0.1.0-alpha.md`.
- **12 capturas reais** em `docs/images/capturas/` geradas pelo autotest, além de
  `docs/images/logo.png` e `docs/images/banner.png`.
- **Scripts auxiliares:** `scripts/fetch-sdl2.sh` (download verificado por SHA-256 da SDL
  2.32.10), `scripts/host-clang.sh`/`host-clang++.sh` (wrappers para host Alpine/musl).

### Changed

- **Migração de Unreal Engine 5.4.4 para C++17 + SDL2:** nova branch órfã `android-native`,
  sem misturar histórico ou arquivos da versão Unreal, que permanece na `main`.
- A licença proprietária foi adaptada para a edição nativa (sem cláusula da Unreal Engine;
  atribuições da SDL2 e das fontes em `THIRD_PARTY.md`).

### Fixed

- **Texto invisível sobre botões dourados:** o renderizador de fontes passou de blend aditivo
  para `SDL_BLENDMODE_BLEND` com textura branca + alfa de cobertura e `SDL_SetTextureColorMod`/
  `SDL_SetTextureAlphaMod`; sombra em segunda passada (+2, +2).
- **Atlas de fonte corrompido:** o gerador desenhava os glifos em um único tile fixo 8×8;
  corrigido para um tile do tamanho de cada glifo.
- **Crash no encerramento:** texturas de fonte eram destruídas depois de `SDL_Quit`; os caches
  são limpos em `Game::shutdown()` antes de `gfx_.shutdown()`.
- **Toast persistente entre telas:** `toastText_`/`toastTimer_` são limpos ao navegar entre
  título, configurações, sobre, escritório e modais.
- **Textos vazando dos cartões da tela Sobre:** dossiês encurtados e cartões redimensionados
  (242×228, retrato 222×120, linha curta em escala 0,31).
- **Compatibilidade do toolchain:** `cmake/android-toolchain.cmake` ganhou fallback para host
  Alpine/musl (clang do host + sysroot do NDK + shim de runtime com `libssp_nonshared.a` stub);
  o caminho padrão com clang do NDK continua sendo o primeiro.
- **Pasta de autotest:** `--autotest=<dir>` cria o diretório de capturas se não existir.

### Known limitations

- A abertura visual do APK no aparelho não foi inspecionada nesta sessão (pareamento de
  depuração sem fio indisponível no momento do teste); a instalação foi concluída com sucesso.
- APK assinado com chave de depuração (alpha); chave de distribuição própria antes de sair do Alpha.
- Ainda sem gameplay de noite, antagonistas ativos, câmeras funcionais ou história jogável.

---

## [Não lançado] — v0.2.0 Alpha (em planejamento)

Ver [`ROADMAP.md`](ROADMAP.md).
