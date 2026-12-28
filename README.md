<p align="center">
  <img src="docs/images/logo.png" alt="Logo do Hotel Véspera" width="220">
</p>

<h1 align="center">HOTEL VÉSPERA</h1>
<p align="center"><strong>Terror psicológico e sobrevivência · Edição nativa C++17 + SDL2 · Android</strong></p>
<p align="center">
  <a href="CHANGELOG.md"><img alt="Versão" src="https://img.shields.io/badge/vers%C3%A3o-v0.2.0%20Alpha-7a1f2b?style=for-the-badge"></a>
  <a href="https://isocpp.org/"><img alt="C++17" src="https://img.shields.io/badge/C%2B%2B-17-00599c?style=for-the-badge&logo=cplusplus&logoColor=white"></a>
  <a href="https://www.libsdl.org/"><img alt="SDL2" src="https://img.shields.io/badge/SDL-2.32.10-1e6b52?style=for-the-badge"></a>
  <a href="https://developer.android.com/ndk"><img alt="Android NDK" src="https://img.shields.io/badge/Android-NDK%20r30%20%C2%B7%20arm64--v8a-3ddc84?style=for-the-badge&logo=android&logoColor=white"></a>
  <a href="LICENSE"><img alt="Licença" src="https://img.shields.io/badge/licen%C3%A7a-propriet%C3%A1ria-555?style=for-the-badge"></a>
</p>

![Tela de título do Hotel Véspera — captura real do build nativo](docs/images/capturas/01_titulo.png)

> **Captura real** gerada pelo próprio jogo (build desktop com renderizador SDL2) durante o
> autotest da v0.2.0 Alpha. Não é arte conceitual.

---

## 📌 O que é esta branch (`android-native`)

Esta branch contém a **nova implementação nativa do HOTEL VÉSPERA em C++17 + SDL2**, com build
Android via **NDK + CMake + Gradle** gerando um **APK real e instalável**, **sem nenhuma
dependência de Unreal Engine**.

A versão anterior (projeto Unreal Engine 5.4.4, que nunca chegou a ser compilada) continua
**intacta na branch `main`**. As duas versões não compartilham histórico de código: esta branch
é órfã, para que nenhum arquivo ou configuração da Unreal se misture com a implementação nativa.

| Documento | Conteúdo |
|---|---|
| [`docs/MIGRACAO_UNREAL_SDL2.md`](docs/MIGRACAO_UNREAL_SDL2.md) | Por que e como a migração foi feita, o que foi preservado |
| [`docs/ARQUITETURA.md`](docs/ARQUITETURA.md) | Módulos C++, fluxo de telas, renderização, save, áudio |
| [`docs/ANDROID.md`](docs/ANDROID.md) | Como compilar o APK, instalar e o que foi validado |
| [`docs/TESTES.md`](docs/TESTES.md) | Autotest, checagens executadas e limitações reais |
| [`docs/CAPTURAS.md`](docs/CAPTURAS.md) | Todas as capturas reais e o que cada uma mostra |
| [`docs/HISTORIA.md`](docs/HISTORIA.md) · [`docs/PERSONAGENS.md`](docs/PERSONAGENS.md) · [`docs/SISTEMAS.md`](docs/SISTEMAS.md) | Cânone preservado e separação entre implementado × planejado |
| [`CHANGELOG.md`](CHANGELOG.md) · [`ROADMAP.md`](ROADMAP.md) · [`docs/RELEASES.md`](docs/RELEASES.md) | Histórico, próximas versões e política de Releases |
| [`THIRD_PARTY.md`](THIRD_PARTY.md) · [`LICENSE`](LICENSE) | Atribuições (SDL2, fontes) e licença proprietária |

---

## 🎯 Estado real da v0.2.0 Alpha

**Entregue e verificado nesta versão:**

- ✅ **Build nativo Android ARM64** (`libSDL2.so` 2.32.10 + `libmain.so`), compilado com NDK r30,
  CMake e Ninja, usando `scripts/build-native-android.sh`.
- ✅ **APK real assinado** (`com.hotelvespera.game`, versionCode 2, versionName `0.2.0-alpha`,
  minSdk 26 / Android 8.0+, targetSdk 35, arm64-v8a), verificado com `readelf`, `nm`,
  `apksigner`, `aapt2` e `zipalign`. **Sem push, tag ou Release no GitHub** — aguarda o teste em
  aparelho (política em [`docs/RELEASES.md`](docs/RELEASES.md)).
- ✅ **Build desktop Linux** (mesmo código C++ e SDL2) em diretório limpo com autotest automático:
  **17/17 alvos**, **70 verificações aprovadas** e **16 capturas reais**
  (`docs/images/capturas/`), incluindo persistência, sanitize de saves, leitor de documentos,
  feedback de ponteiro, animação e `keepAwake`.
- ✅ **Feedback de toque e mouse:** hover/pressed visíveis, som `ui_press.wav` no toque, pressed
  no pointer-down e ação apenas no pointer-up dentro do mesmo botão; dica contextual dinâmica e
  animação de modais ~0,18 s com `easeOutCubic`.
- ✅ **Polimento do escritório:** brilho quente do abajur, poeira sutil e realce de hotspots.
- ✅ **Base reutilizável `DocumentReader`:** Livro de Hóspedes (2 páginas, com o bilhete cânone
  “Bem-vindo de volta, senhor. Seu quarto continua reservado.”) e histórico do Telefone (4
  entradas reaproveitando só conteúdo da v0.1; ligações/eventos na v0.5.0), com botões,
  arrasto horizontal e teclado, sem fatos narrativos novos.
- ✅ **Configurações reais e persistidas:** volumes, **Sensibilidade do arrasto (40–200%)**,
  toggles independentes **Vinheta** e **Granulação** (“Baixo” desliga ambas), **Manter tela acesa
  no plantão** (desktop screensaver; Android `FLAG_KEEP_SCREEN_ON` via `HotelActivity`/JNI,
  somente no escritório), tela cheia (desktop) e restaurar padrões.
- ✅ **SaveSystem v1:** novas chaves `dragSensitivity`, `vignette`, `grain`, `keepAwake`,
  `sanitize()` com clamps e retrocompatibilidade com saves da v0.1.
- ✅ **Tela de título** com Iniciar Plantão, Continuar (quando há save), Configurações e Sobre;
  **Escritório provisório** em panorama 1920×720 (arrasto/toque, inércia, `<` `>`, teclado),
  HUD, hotspots e **Menu do plantão**.
- ✅ **Áudio próprio em SDL2 puro:** mixer por software no callback de áudio, **9 WAVs** gerados
  pelo projeto (ambiente, cliques, toque, telefone, livro, monitor, estática).
- ✅ **Android:** atividade `HotelActivity` sobre `SDLActivity`, paisagem, tela cheia,
  `extractNativeLibs=true`, assets dentro do APK, recarga de texturas em `SDL_RENDER_DEVICE_RESET`,
  pausa com salvamento em `SDL_APP_WILLENTERBACKGROUND` e reaplicação de `keepAwake` ao retomar.

**Histórico em aparelho (v0.1.0-alpha):** APK instalado e aberto com confirmação do usuário;
título renderizou e o toque em “Iniciar Plantão” abriu o escritório com HUD, `<` `>`, “Menu” e
hotspots nas coordenadas certas (tela virtual retrato 1080×2400, sem rotação, letterboxed).

**Ainda NÃO verificado no aparelho (marcador — a preencher após o teste no aparelho):**
instalação/abertura do APK v0.2.0-alpha, fluxo completo dos modais e do leitor, áudio real,
segundo plano/retomada, rotação/recriação de contexto EGL, `keepAwake` em tela real e desempenho.
Ver [`docs/releases/v0.2.0-alpha.md`](docs/releases/v0.2.0-alpha.md).

**Planejado — ainda NÃO implementado (roadmap):** relógio 00h–06h jogável, consumo de energia
por equipamento e blecaute, câmeras funcionais, IA dos quatro antagonistas (Elias, Helena, Artur
e O Hóspede), lucidez com ilusões, história/gravações, Noite 7 “QUARTO 013” e os 5 finais.
As classes já existem como contratos e estados iniciais, mas **não estão ativas no gameplay**.

---

## 🏨 Descrição oficial

> Hotel Véspera é um jogo independente de terror psicológico e sobrevivência. Explore um hotel
> abandonado, sobreviva a entidades misteriosas, investigue acontecimentos de 1979 e descubra
> os segredos do Projeto Véspera.

- **Ano:** 1998, numa única noite de trabalho na recepção (00h–06h).
- **Paleta:** vinho, dourado envelhecido, preto, bege e marrom — Art Déco desgastado de 1924.
- **Tom:** terror psicológico com **sobrenatural ambíguo**; tensão, exploração, pistas sonoras e
  ritmo, sem depender apenas de sustos.
- **Cânone:** hotel inaugurado em **1924** por **Augusto Valença**; fechado oficialmente em
  **1979** por “problemas estruturais”; **Projeto Véspera** era a central subterrânea que
  registrava hábitos, conversas, comportamentos e preferências dos hóspedes para atendimento
  automatizado; **6 noites + Noite 7 secreta “QUARTO 013”**; **5 finais**: A Última Reserva,
  O Novo Gerente, Check-out, Quarto 013 e O Primeiro Hóspede. Detalhes completos e o que ainda
  é espaço aberto em [`docs/HISTORIA.md`](docs/HISTORIA.md).

---

## 📸 Capturas reais

| | |
|---|---|
| ![Tela de título](docs/images/capturas/01_titulo.png) **Tela de título** | ![Configurações](docs/images/capturas/13_configuracoes_completo.png) **Configurações completas** |
| ![Sobre](docs/images/capturas/04_sobre.png) **Sobre: história e personagens** | ![Escritório](docs/images/capturas/05_escritorio_centro.png) **Escritório (centro)** |
| ![Telefone](docs/images/capturas/07_telefone.png) **Leitor · Telefone** | ![Livro de hóspedes](docs/images/capturas/08_livro_hospedes.png) **Leitor · Livro de hóspedes** |
| ![Histórico](docs/images/capturas/14_telefone_historico.png) **Histórico do telefone** | ![Feedback](docs/images/capturas/16_escritorio_feedback.png) **Feedback de ponteiro** |

As 16 capturas (incluindo escritório à direita, configurações ajustadas, leitor de documentos,
título com “Continuar” e retomada do escritório) estão em
[`docs/images/capturas/`](docs/images/capturas) e descritas em
[`docs/CAPTURAS.md`](docs/CAPTURAS.md).

---

## 🛠️ Tecnologias

| Camada | Escolha |
|---|---|
| Linguagem | **C++17** (sem exceções na lógica de jogo, sem dependências além da biblioteca padrão) |
| Multimídia/plataforma | **SDL2 2.32.10** (apenas o núcleo `SDL2`: vídeo, render 2D, eventos, áudio, arquivos Android) |
| Áudio | Mixer próprio em `AudioManager` sobre `SDL_AudioDeviceID` + `SDL_LoadWAV_RW` |
| Texto | Fontes bitmap BMFont geradas por script e renderizadas por `Font` (sem SDL_ttf) |
| Gráficos | Assets `.bmp` gerados por `tools/generate_assets.py` (Pillow), sem imagens de terceiros |
| Build Android | **Android NDK r30**, CMake 3.18+, Ninja, Gradle 8.14.4 + AGP 8.11.1, Java 17 |
| Alvo Android | arm64-v8a, minSdk 26 (Android 8.0), targetSdk 35, paisagem, tela cheia |
| Build desktop | CMake + SDL2 do sistema (usado para autotest e capturas) |
| Unreal Engine | **Nenhuma** — ver [`docs/MIGRACAO_UNREAL_SDL2.md`](docs/MIGRACAO_UNREAL_SDL2.md) |

---

## 📂 Estrutura do projeto

```text
HOTEL_VESPERA/
├─ CMakeLists.txt              # build desktop (testes) e Android (libSDL2.so + libmain.so)
├─ cmake/android-toolchain.cmake  # toolchain NDK (clang do NDK ou fallback host clang + sysroot)
├─ include/hotel/              # cabeçalhos C++ (Game, DocumentReader, Graphics, Player, sistemas, personagens)
├─ src/                        # implementação C++ (Game.cpp, DocumentReader.cpp, Graphics.cpp, sistemas, main.cpp)
├─ assets/
│  ├─ backgrounds/             # title.bmp (1280×720), office_reception.bmp (1920×720)
│  ├─ characters/              # elias.bmp, helena.bmp, artur.bmp, hospede.bmp (512×320)
│  ├─ fonts/                   # 3 fontes bitmap (.bmp + .fnt) + README
│  ├─ audio/                   # 9 WAV 16-bit mono 22050 Hz
│  └─ images/                  # logo.bmp
├─ android/                    # projeto Gradle (AGP 8.11.1), HotelActivity, SDLActivity Java, res/
├─ scripts/
│  ├─ fetch-sdl2.sh            # baixa SDL2 2.32.10 (com SHA-256) para third_party/SDL2
│  ├─ build-native-android.sh  # compila e organiza libSDL2.so, libmain.so e assets
│  └─ host-clang*.sh           # wrappers opcionais para host Alpine/musl
├─ tools/generate_assets.py    # gera fontes bitmap, arte, áudio e ícones (Pillow)
├─ docs/                       # documentação completa e capturas reais
├─ third_party/SDL2/           # baixado por script, ignorado pelo Git
├─ CHANGELOG.md · ROADMAP.md · THIRD_PARTY.md · LICENSE
```

`third_party/SDL2/` **não** é versionado (81 MB de código de terceiros); `scripts/fetch-sdl2.sh`
baixa a release oficial 2.32.10 e confere o SHA-256.

---

## 🚀 Como compilar

### Desktop Linux (autotest e capturas)

Requer CMake, Ninja (opcional), SDL2 ≥ 2.0.18 de desenvolvimento (`sdl2-config`/pkg-config) e um
compilador C++17.

```bash
cmake -S . -B build/desktop -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/desktop -j4
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy \
  ./build/desktop/hotel_vespera --autotest=/tmp/hotel-autotest --save-dir=/tmp/hotel-autotest/save
```

O autotest cria a pasta, joga sozinho (título → configurações → sobre → escritório → modais →
leitor → salvar → continuar → sondas de save) e grava 16 BMPs + `savegame.dat` (e sondas em
`save-tests/`). Em host Alpine/musl sem gcc, use
`-DCMAKE_C_COMPILER="$PWD/scripts/host-clang.sh" -DCMAKE_CXX_COMPILER="$PWD/scripts/host-clang++.sh"`
(veja as flags completas de link em [`docs/TESTES.md`](docs/TESTES.md)).

### Android (APK real)

Pré-requisitos: Android NDK r26+ (testado com r30), JDK 17, Gradle 8.14.4, Android SDK com
plataforma 35 e build-tools 37.0.0.

```bash
# 1. SDL2 (uma vez)
bash scripts/fetch-sdl2.sh

# 2. Bibliotecas nativas + assets organizados em build/android-native/
ANDROID_NDK_HOME=/caminho/do/ndk bash scripts/build-native-android.sh \
  --out "$PWD/build/android-native" --jobs 4

# 3. APK
cd android
JAVA_HOME=/caminho/do/jdk17 ANDROID_HOME=/caminho/do/android-sdk \
  gradle --no-daemon :app:assembleDebug
# saída: android/app/build/outputs/apk/debug/app-debug.apk
```

Detalhes, solução de problemas (inclusive o override de `aapt2` em Alpine/musl e o fallback de
toolchain) e o que cada validação verifica em [`docs/ANDROID.md`](docs/ANDROID.md).

---

## 📥 Como instalar o APK

1. Baixe o APK preparado em `dist/hotel-vespera-v0.2.0-alpha.apk` (fora do repositório Git)
   (ou compile com os passos acima); a versão publicada anteriormente é a
   **v0.1.0-alpha**, anexada à Release correspondente.
2. No Android 8.0 ou superior (ARM64), permita a instalação de apps da fonte usada
   (navegador/gerenciador de arquivos) e abra o APK; ou instale pelo PC com
   `adb install -r hotel-vespera-v0.2.0-alpha.apk`.
3. Abra **Hotel Véspera**. O jogo inicia em paisagem, em tela cheia.

Requisitos: Android 8.0+ (API 26), aparelho ARM64 (`arm64-v8a`), tamanho e SHA-256 do APK em
[`docs/RELEASES.md`](docs/RELEASES.md), toque em tela paisagem. Não requer internet nem permissões.

---

## 🎮 Controles

| Ação | Toque (Android) | Desktop |
|---|---|---|
| Olhar o escritório | Arrastar na cena ou tocar em `<` / `>` | Arrastar com o mouse ou `A`/`D` / `←`/`→` |
| Abrir Telefone / Livro / Monitor | Tocar no objeto ou no botão correspondente | Clique |
| Abrir/fechar o Menu do plantão | Botão **Menu** (canto superior direito) | Clique ou `Esc` |
| Voltar/fechar modal | Botão **Voltar/Fechar** ou `Esc`/voltar do Android | `Esc` |
| Virar página do Livro/Telefone | Botões `< Anterior` / `Próxima >`, ou arrastar a página | Setas/PageUp/PageDown/Espaço/Home/End ou arrastar |
| Ajustar sliders (inclui sensibilidade do arrasto) | Tocar ou arrastar na barra | Clique/arraste |
| Tela cheia (desktop) | — | `F11` ou botão nas Configurações |

Na tela de escritório, o modal aberto fecha com o botão próprio, com `Esc` (desktop) ou com o
botão voltar do Android (interceptado por `SDL_HINT_ANDROID_TRAP_BACK_BUTTON=1`). O som de
feedback e o realce de pressed ocorrem ao tocar; a ação acontece ao soltar dentro do botão.

---

## 📦 Versão mais recente e histórico

- **Versão atual:** v0.2.0 Alpha — Escritório, interações e validação em aparelho
  (APK preparado; **sem tag/Release no GitHub**, aguarda teste em aparelho).
- **Notas da versão:** [`docs/releases/v0.2.0-alpha.md`](docs/releases/v0.2.0-alpha.md) e
  [`CHANGELOG.md`](CHANGELOG.md). A versão publicada no GitHub é a
  [`v0.1.0-alpha`](docs/releases/v0.1.0-alpha.md).
- **Próximas versões:** [`ROADMAP.md`](ROADMAP.md) — v0.3.0 Alpha (câmeras e energia),
  v0.4.0 Alpha (antagonistas), v0.5.0 Alpha (terror psicológico e eventos do telefone),
  v0.6.0 Alpha (história), v0.7.0 Beta (noites), v0.8.0 Beta (segredos e finais),
  v0.9.0 Beta (otimização), v1.0.0.
- **Regra do projeto:** cada versão só é marcada como pronta — e só ganha tag/Release — depois
  de compilar, executar, ter APK real validado com SHA-256 e **teste em aparelho concluído**.
  Datas não são prometidas.

---

## ⚠️ Limitações honestas

- **v0.2.0 Alpha é uma fundação interativa**, não o jogo completo: é possível navegar pelos
  menus, olhar o escritório provisório, abrir o leitor de documentos (Livro/Telefone) e o
  Monitor, ajustar volumes, sensibilidade do arrasto, efeitos e tela acesa, salvar e retomar.
  Não há ainda noite com relógio, ameaça, câmeras ativas, energia com consequências nem
  história além do bilhete e do histórico de prévia do telefone.
- **Assets são provisórios e gerados por script** (Pillow): servem para validar a pipeline e a
  direção de arte (paleta vinho/dourado, Art Déco), não são a arte final.
- **Teste em aparelho da v0.2.0 ainda pendente:** na v0.1.0 o APK foi instalado e aberto
  parcialmente (título + escritório, confirmado pelo usuário); modais, áudio, segundo
  plano/retomada, rotação e desempenho não foram concluídos. Ver marcador em
  [`docs/releases/v0.2.0-alpha.md`](docs/releases/v0.2.0-alpha.md).
- **APK alpha assinado com a chave de depuração padrão do Android** (esquema v2). É instalável,
  mas não é um pacote de loja; a chave de distribuição própria será adotada antes de sair do
  Alpha, exigindo desinstalar/reinstalar uma única vez.
- **Sem áudio de voz nem música**: os 9 WAVs são ambiências e efeitos sintetizados.
- **Fontes bitmap** cobrem latim básico + acentos do português (157 glifos), não cirílico/emoji.
- **Sem loja, sem rede, sem anúncios, sem compras**: o jogo é 100% offline.
- A versão Unreal na `main` continua sem compilação/APK; ela não é afetada por esta branch.

---

## 📄 Licença

**Proprietária — todos os direitos reservados.** Ver [`LICENSE`](LICENSE). O código está
público apenas para transparência, portfólio e acompanhamento do desenvolvimento; não é
permitido copiar, modificar, distribuir ou explorar comercialmente sem autorização por escrito
do titular. Componentes de terceiros (SDL2 — zlib; Noto Serif e Open Sans — SIL OFL 1.1) estão
listados em [`THIRD_PARTY.md`](THIRD_PARTY.md).
