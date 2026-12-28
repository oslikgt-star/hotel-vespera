<p align="center">
  <img src="docs/images/logo.png" alt="Logo do Hotel Véspera" width="220">
</p>

<h1 align="center">HOTEL VÉSPERA</h1>
<p align="center"><strong>Terror psicológico e sobrevivência · Edição nativa C++17 + SDL2 · Android</strong></p>
<p align="center">
  <a href="CHANGELOG.md"><img alt="Versão" src="https://img.shields.io/badge/vers%C3%A3o-v0.1.0%20Alpha-7a1f2b?style=for-the-badge"></a>
  <a href="https://isocpp.org/"><img alt="C++17" src="https://img.shields.io/badge/C%2B%2B-17-00599c?style=for-the-badge&logo=cplusplus&logoColor=white"></a>
  <a href="https://www.libsdl.org/"><img alt="SDL2" src="https://img.shields.io/badge/SDL-2.32.10-1e6b52?style=for-the-badge"></a>
  <a href="https://developer.android.com/ndk"><img alt="Android NDK" src="https://img.shields.io/badge/Android-NDK%20r30%20%C2%B7%20arm64--v8a-3ddc84?style=for-the-badge&logo=android&logoColor=white"></a>
  <a href="LICENSE"><img alt="Licença" src="https://img.shields.io/badge/licen%C3%A7a-propriet%C3%A1ria-555?style=for-the-badge"></a>
</p>

![Tela de título do Hotel Véspera — captura real do build nativo](docs/images/capturas/01_titulo.png)

> **Captura real** gerada pelo próprio jogo (build desktop com renderizador SDL2) durante o
> autotest da v0.1.0 Alpha. Não é arte conceitual.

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

## 🎯 Estado real da v0.1.0 Alpha

**Entregue e verificado nesta versão:**

- ✅ **Build nativo Android ARM64** (`libSDL2.so` 2.32.10 + `libmain.so`), compilado com NDK r30,
  CMake e Ninja, usando `scripts/build-native-android.sh`.
- ✅ **APK real assinado** (`com.hotelvespera.game`, versionCode 1, versionName `0.1.0-alpha`,
  minSdk 26 / Android 8.0+, targetSdk 35, arm64-v8a), verificado com `readelf`, `nm`,
  `apksigner`, `aapt2` e `zipalign`.
- ✅ **APK instalado e aberto em aparelho Android** (usuário confirmou). Teste real pela tela em
  segundo plano do Buddy: a tela de título renderizou corretamente; um toque em “Iniciar Plantão”
  abriu o escritório com HUD (00:00, Noite 1, ENERGIA 100%, LUCIDEZ 100%), botões `<` `>`,
  “Menu” e hotspots “Telefone”, “Livro de hóspedes” e “Monitor”; os toques foram entregues nas
  coordenadas certas. (A tela em segundo plano do Buddy é retrato 1080×2400 e não gira, então o
  jogo apareceu letterboxed pequeno no topo — limitação da tela virtual, não do aparelho em uso normal.)
- ✅ **Build desktop Linux** (mesmo código C++ e SDL2) executado com autotest automático:
  **28 verificações aprovadas** e **12 capturas reais** (`docs/images/capturas/`).
- ✅ **Tela de título** com Iniciar Plantão, Continuar (quando há save), Configurações e Sobre.
- ✅ **Escritório provisório** em panorama 1920×720 com rolagem horizontal por arrasto/toque,
  inércia, botões `<` `>` e teclado (A/D ou setas).
- ✅ **Interações provisórias:** Telefone, Livro de Hóspedes (com o bilhete cânone) e Monitor
  (lista de câmeras como `OFF`), além do **Menu do plantão** (continuar / salvar e sair).
- ✅ **HUD** com relógio 00:00, noite atual, energia que drena lentamente e lucidez estável.
- ✅ **Controles de toque** (arrastar para olhar, tocar em botões/hotspots, sliders) e de
  teclado/mouse no desktop, com escala lógica 1280×720 em letterbox.
- ✅ **Configurações reais:** volumes geral/ambiente/efeitos, qualidade gráfica (Baixo/Alto),
  tela cheia (desktop) e restaurar padrões — aplicadas na hora e salvas.
- ✅ **Áudio próprio em SDL2 puro:** mixer por software no callback de áudio, 8 WAVs gerados
  pelo projeto (ambiente, cliques, telefone, livro, monitor, estática).
- ✅ **Salvamento real** em `savegame.dat` (texto versionado) com autosave, retomada do
  escritório (pan, energia, noite) e recuperação segura de arquivo ausente/corrompido.
- ✅ **Android:** atividade `HotelActivity` sobre `SDLActivity`, paisagem, tela cheia,
  `extractNativeLibs=true`, assets dentro do APK, recarga de texturas em `SDL_RENDER_DEVICE_RESET`
  e pausa com salvamento em `SDL_APP_WILLENTERBACKGROUND`.

**Ainda NÃO verificado no aparelho (próxima verificação):** fluxo completo dos modais
(Livro/Monitor/Telefone/Menu), áudio real, segundo plano/retomada, rotação/recriação de contexto
e desempenho (a tela em segundo plano foi encerrada antes desses testes).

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
| ![Tela de título](docs/images/capturas/01_titulo.png) **Tela de título** | ![Configurações](docs/images/capturas/02_configuracoes.png) **Configurações** |
| ![Sobre](docs/images/capturas/04_sobre.png) **Sobre: história e personagens** | ![Escritório](docs/images/capturas/05_escritorio_centro.png) **Escritório (centro)** |
| ![Telefone](docs/images/capturas/07_telefone.png) **Telefone** | ![Livro de hóspedes](docs/images/capturas/08_livro_hospedes.png) **Livro de hóspedes** |
| ![Monitor](docs/images/capturas/09_monitor.png) **Monitor (câmeras OFF)** | ![Menu do plantão](docs/images/capturas/10_menu_plantao.png) **Menu do plantão** |

As 12 capturas (incluindo escritório à direita, configurações ajustadas, título com “Continuar”
e retomada do escritório) estão em [`docs/images/capturas/`](docs/images/capturas) e descritas
em [`docs/CAPTURAS.md`](docs/CAPTURAS.md).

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
├─ include/hotel/              # cabeçalhos C++ (Game, Graphics, Player, sistemas, personagens)
├─ src/                        # implementação C++ (Game.cpp, Graphics.cpp, sistemas, main.cpp)
├─ assets/
│  ├─ backgrounds/             # title.bmp (1280×720), office_reception.bmp (1920×720)
│  ├─ characters/              # elias.bmp, helena.bmp, artur.bmp, hospede.bmp (512×320)
│  ├─ fonts/                   # 3 fontes bitmap (.bmp + .fnt) + README
│  ├─ audio/                   # 8 WAV 16-bit mono 22050 Hz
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
salvar → continuar) e grava 12 BMPs + `savegame.dat`. Em host Alpine/musl sem gcc, use
`-DCMAKE_C_COMPILER="$PWD/scripts/host-clang.sh" -DCMAKE_CXX_COMPILER="$PWD/scripts/host-clang++.sh"`.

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

1. Baixe o APK anexado na Release **v0.1.0-alpha** (ou compile com os passos acima).
2. No Android 8.0 ou superior (ARM64), permita a instalação de apps da fonte usada
   (navegador/gerenciador de arquivos) e abra o APK; ou instale pelo PC com
   `adb install hotel-vespera-v0.1.0-alpha.apk`.
3. Abra **Hotel Véspera**. O jogo inicia em paisagem, em tela cheia.

Requisitos: Android 8.0+ (API 26), aparelho ARM64 (`arm64-v8a`), ~8,3 MB de APK e ~20,5 MB após
instalar (14,0 MB de assets + 1,7 MB de `libSDL2.so` + ~4,7 MB de `libmain.so`), toque em tela
paisagem. Não requer internet nem permissões.

---

## 🎮 Controles

| Ação | Toque (Android) | Desktop |
|---|---|---|
| Olhar o escritório | Arrastar na cena ou tocar em `<` / `>` | Arrastar com o mouse ou `A`/`D` / `←`/`→` |
| Abrir Telefone / Livro / Monitor | Tocar no objeto ou no botão correspondente | Clique |
| Abrir/fechar o Menu do plantão | Botão **Menu** (canto superior direito) | Clique ou `Esc` |
| Voltar/fechar modal | Botão **Voltar/Fechar** ou `Esc`/voltar do Android | `Esc` |
| Ajustar sliders | Tocar ou arrastar na barra | Clique/arraste |
| Tela cheia (desktop) | — | `F11` ou botão nas Configurações |

Na tela de escritório, o modal aberto fecha com o botão próprio, com `Esc` (desktop) ou com o
botão voltar do Android (interceptado por `SDL_HINT_ANDROID_TRAP_BACK_BUTTON=1`).

---

## 📦 Versão mais recente e histórico

- **Versão atual:** v0.1.0 Alpha — Estrutura inicial nativa funcional (primeiro APK real).
- **Release:** [`docs/releases/v0.1.0-alpha.md`](docs/releases/v0.1.0-alpha.md) e página de
  Releases no GitHub (APK + SHA-256).
- **Próximas versões:** [`ROADMAP.md`](ROADMAP.md) — v0.2.0 Alpha (escritório e interações
  refinados), v0.3.0 Alpha (câmeras e energia), v0.4.0 Alpha (antagonistas), v0.5.0 Alpha
  (terror psicológico), v0.6.0 Alpha (história), v0.7.0 Beta (noites), v0.8.0 Beta (segredos e
  finais), v0.9.0 Beta (otimização), v1.0.0.
- **Regra do projeto:** cada versão só é marcada como pronta — e só ganha tag/Release — depois
  de compilar, executar e ter APK real validado com SHA-256. Datas não são prometidas.

---

## ⚠️ Limitações honestas

- **v0.1.0 Alpha é uma fundação jogável**, não o jogo completo: é possível navegar pelos menus,
  olhar o escritório provisório, abrir telefone/livro/monitor, ajustar volumes/qualidade,
  salvar e retomar. Não há ainda noite com relógio, ameaça, câmeras ativas, energia com
  consequências nem história além do bilhete.
- **Assets são provisórios e gerados por script** (Pillow): servem para validar a pipeline e a
  direção de arte (paleta vinho/dourado, Art Déco), não são a arte final.
- **Teste em aparelho:** o APK foi **instalado** no aparelho com confirmação do usuário, mas a
  abertura visual no aparelho não pôde ser inspecionada nesta sessão (pareamento de depuração
  sem fio indisponível). O código e os assets são os mesmos do build desktop aprovado no
  autotest; ainda assim, **teste visual e de toque em aparelho real é o primeiro item de
  verificação da v0.2.0**.
- **APK alpha assinado com a chave de depuração padrão do Android** (esquema v2). É instalável,
  mas não é um pacote de loja; a chave de distribuição própria será adotada antes de sair do
  Alpha, exigindo desinstalar/reinstalar uma única vez.
- **Sem áudio de voz nem música**: os 8 WAVs são ambiências e efeitos sintetizados.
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
