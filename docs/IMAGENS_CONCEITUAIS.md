# Imagens conceituais e identidade visual

Todas as imagens desta pasta foram produzidas **especificamente para o HOTEL VÉSPERA** pelo script `tools/art/generate_art.py` (Python + Pillow), sem uso de imagens de terceiros. As fontes usadas para desenhar os textos (Noto Serif e Open Sans, ambas SIL Open Font License) são carregadas apenas na geração; os arquivos `.ttf` não são distribuídos no repositório.

> **Importante:** nenhuma das imagens abaixo é captura de tela do jogo. Elas são **arte conceitual / identidade visual** e trazem um rótulo no rodapé deixando isso explícito. Capturas reais só existirão depois de o jogo ser compilado e executado (ver [`CAPTURAS_DE_TELA.md`](CAPTURAS_DE_TELA.md)).

## Arquivos

| Arquivo | Dimensões | Tipo | Descrição |
|---|---|---|---|
| `docs/images/logo.png` | 512 × 512 | Identidade visual | Emblema de fechadura em estilo art-déco com raios e anel dourado; nome “HOTEL VÉSPERA” e subtítulo “PROJETO VÉSPERA · 1924—1979” |
| `docs/images/banner.png` | 1600 × 640 | Banner de apresentação | Fundo vinho/preto com arcos discretos, emblema à direita, título e as frases “Um hotel fechado em 1979. Uma reserva que nunca foi cancelada.”; rodapé com status e aviso de que é arte conceitual |
| `docs/images/social_preview.png` | 1280 × 640 | Imagem de compartilhamento | Versão compacta do banner para redes sociais / social preview do GitHub |
| `docs/images/conceituais/recepcao_conceitual.png` | 1280 × 720 | Arte conceitual | Interpretação ilustrada da recepção provisória: balcão de madeira escura à direita, tapete vinho com borda dourada, arcos art-déco na parede, luminárias, sino, livro e o bilhete sob um foco de luz quente |
| `docs/images/conceituais/bilhete_conceitual.png` | 1280 × 720 | Arte conceitual | Close do bilhete sobre o tampo do balcão com o texto real do código (“Bem-vindo de volta, senhor. Seu quarto continua reservado.”) e selo de lacre carmesim |
| `docs/images/conceituais/personagens_conceitual.png` | 1280 × 720 | Arte conceitual | Silhuetas estilizadas dos personagens **planejados** (Elias, Helena, Artur e Hóspede), com o rótulo de que ainda não foram implementados no jogo |

Todas as ilustrações conceituais têm uma faixa inferior com o texto “ARTE CONCEITUAL — … (ILUSTRAÇÃO ORIGINAL, NÃO É CAPTURA DE TELA)” (ou equivalente).

## Paleta oficial

| Cor | Uso |
|---|---|
| Vinho (`#400E18`) | Tapete, cortinas, selo, fundo do banner |
| Dourado envelhecido (`#C9A45C`) | Molduras, emblema, detalhes, título secundário |
| Dourado claro (`#EEC58A`) | Destaques, textos pequenos |
| Preto (`#0B0708`) | Sombras, fundo, silhuetas |
| Bege (`#F1E3C6`) | Papel do bilhete, textos principais, paredes |
| Marrom (`#2E1E14`) | Madeira, balcão, piso |

## Como as imagens são geradas

```bash
# requer Python 3 com Pillow e as fontes Noto Serif / Open Sans instaladas
python3 tools/art/generate_art.py docs/images
```

O script é determinístico (seed fixa para o grão das imagens) e não faz rede. Os caminhos das fontes estão no topo do arquivo (`SERIF_BOLD`, `SERIF`, `SERIF_ITALIC`, `SANS`, `SANS_BOLD`); se o seu sistema guardar as fontes em outra pasta, ajuste os caminhos.

## O que é arte conceitual x o que é captura

| | Arte conceitual (existe hoje) | Captura de tela (não existe ainda) |
|---|---|---|
| Origem | Script `tools/art/generate_art.py` | Jogo executado (PIE ou APK) |
| Retrata | Interpretação artística do clima e do cânone | O que a build realmente mostra |
| Rótulo | Faixa “ARTE CONCEITUAL … NÃO É CAPTURA DE TELA” | Legenda com build, origem e aparelho |
| Onde fica | `docs/images/` e `docs/images/conceituais/` | `docs/images/capturas/` |

## Limitações honestas

- As silhuetas de personagens são **ilustrativas**: não representam aparência final, modelos 3D nem gameplay; os personagens planejados ainda não existem no jogo.
- A ilustração da recepção é uma **impressão artística** da sala provisória descrita no código (dimensões, balcão, tapete, 4 luzes, bilhete). O resultado real no motor depende de materiais, iluminação e exposição que só serão vistos no primeiro PIE.
- O logo e o banner são a identidade visual provisória do projeto; podem evoluir com o desenvolvimento (mudanças registradas no `CHANGELOG.md`).

## Direitos

As imagens e o script que as gera fazem parte do projeto e seguem a licença proprietária do repositório (`LICENSE`). Não reutilize, recorte ou redistribua sem autorização escrita do titular.
