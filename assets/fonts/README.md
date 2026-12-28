# Fontes bitmap — HOTEL VÉSPERA

Esta pasta contém **fontes bitmap** (`.bmp` + `.fnt`, formato BMFont em texto) geradas pelo
script `tools/generate_assets.py` a partir de fontes tipográficas de código aberto. O jogo
**não** usa SDL_ttf nem FreeType em tempo de execução: o renderizador em
`src/Graphics.cpp` lê o `.fnt`, recorta os glifos do atlas e desenha com SDL2 puro.

| Arquivo | Fonte de origem | Tamanho | Uso |
|---|---|---|---|
| `NotoSerif-Bold.bmp/.fnt` | Noto Serif Bold | 72 px | Títulos e logotipo textual |
| `OpenSans-Regular.bmp/.fnt` | Open Sans Regular | 48 px | Textos corridos e descrições |
| `OpenSans-SemiBold.bmp/.fnt` | Open Sans SemiBold | 48 px | Rótulos, botões e HUD |

- **Glifos:** 157 por fonte, incluindo acentos do português (á, ã, ç, é, í, ó, õ, ú, â, ê, ô, º, ª etc.).
- **Atlas:** 1024 × 512 (Noto Serif) e 1024 × 256 (Open Sans), com tinta branca e canal alfa de
  cobertura; a cor é aplicada em tempo de execução com `SDL_SetTextureColorMod`.
- **Licença das fontes de origem:** Noto Serif e Open Sans são distribuídas sob a
  **SIL Open Font License 1.1** (Google / equipe Open Sans). Os arquivos `.ttf` originais
  **não são redistribuídos** neste repositório; apenas os bitmaps derivados.
- **Regeneração:** `python3 tools/generate_assets.py --only fonts` (requer Pillow e os `.ttf`
  instalados no sistema, ou `--fonts-dir <pasta>`).
