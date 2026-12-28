# Atribuições de terceiros — HOTEL VÉSPERA (edição nativa)

O código, a arte, o áudio, a história e a identidade visual de HOTEL VÉSPERA são proprietários
(ver [`LICENSE`](LICENSE)). A edição nativa C++17 + SDL2 usa os seguintes componentes de terceiros:

| Componente | Versão | Licença | Onde é usado | Redistribuído neste repositório? |
|---|---|---|---|---|
| **SDL 2** (libsdl-org) | 2.32.10 | zlib License | Janela, renderização 2D, entrada de toque/teclado, áudio (WAV), ciclo de vida Android e acesso aos assets do APK | Não em código: baixado por `scripts/fetch-sdl2.sh` para `third_party/SDL2/` (ignorado pelo Git). Compilado em `libSDL2.so` dentro do APK. |
| **Android NDK** (toolchain LLVM/clang, sysroot, `libc++`) | r30 (testado) | Apache 2.0 / LLVM/BSD | Compilação cruzada ARM64 | Não |
| **Android SDK / Gradle / Android Gradle Plugin** | build-tools 37.0.0, compileSdk 35; Gradle 8.14.4; AGP 8.11.1 | Apache 2.0 | Empacotamento do APK | Não (baixados pelo ambiente de build) |
| **Noto Serif** (Google) | Bold 72 px → bitmap | SIL Open Font License 1.1 | Fonte de origem dos bitmaps em `assets/fonts/` | Apenas os bitmaps derivados (`.bmp`/`.fnt`). Os `.ttf` não são redistribuídos. |
| **Open Sans** (Google / equipe Open Sans) | Regular e SemiBold 48 px → bitmap | SIL Open Font License 1.1 | Fonte de origem dos bitmaps em `assets/fonts/` | Apenas os bitmaps derivados (`.bmp`/`.fnt`). Os `.ttf` não são redistribuídos. |
| **Pillow** (Python Imaging Library) | 12.x | HPND / MIT-CMU | Ferramenta de build (`tools/generate_assets.py`), não vai para o APK | Não |

## Observações

- **Nenhuma parte desta implementação usa Unreal Engine**, nem código, nem cabeçalhos, nem
  assets da Epic Games. A versão Unreal anterior permanece preservada na branch `main`.
- O texto da licença zlib da SDL2 está em `third_party/SDL2/LICENSE.txt` após rodar
  `scripts/fetch-sdl2.sh`; os avisos de copyright da SDL2 também acompanham o código-fonte
  não modificado da biblioteca.
- Os arquivos de `assets/audio/` são tons e ruídos sintetizados pelo próprio
  `tools/generate_assets.py` (Pillow/estrutura WAV via `struct`/`wave` do Python), sem
  amostras de terceiros.
- As imagens de `assets/backgrounds/`, `assets/characters/`, `assets/images/` e os ícones
  Android são desenhados por `tools/generate_assets.py` com Pillow, sem imagens de terceiros.
