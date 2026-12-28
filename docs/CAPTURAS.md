# Capturas de tela — v0.1.0 Alpha

Todas as imagens em `docs/images/capturas/` são **capturas reais** produzidas pelo próprio jogo
durante o autotest (`--autotest`), no build desktop (mesmo código C++ e SDL2 da versão
Android), em 1280×720. O jogo grava em BMP (via `SDL_RenderReadPixels`) e as imagens foram
convertidas fielmente para PNG com Pillow, sem retoques, recortes ou edição de conteúdo.

> Não há ainda capturas do APK rodando no aparelho porque o pareamento de depuração sem fio
> caiu após a instalação; veja [`TESTES.md`](TESTES.md).

| Arquivo | Tela | O que mostra |
|---|---|---|
| `01_titulo.png` | Título | Prédio Art Déco em névoa com janelas acesas, logo “HOTEL VÉSPERA”, botões Iniciar Plantão, Continuar (desabilitado sem save), Configurações e Sobre |
| `02_configuracoes.png` | Configurações | Sliders de volume geral (80%), ambiente (70%) e efeitos (80%), qualidade gráfica (Alto selecionado), tela cheia, nota sobre o modo “Baixo” e save automático |
| `03_configuracoes_ajustado.png` | Configurações | Após o autotest arrastar os sliders e alternar qualidade/restaurar padrões: valores alterados e feedback visual |
| `04_sobre.png` | Sobre | Resumo do cânone, bloco “Nesta versão (v0.1.0 Alpha)” e os quatro cartões de personagens (Elias, Helena, Artur, O Hóspede) com retratos e créditos |
| `05_escritorio_centro.png` | Escritório (centro) | Panorama centralizado: relógio, quadro de chaves, mesa com telefone, livro, luminária e CRT, HUD (00:00, Noite 1, Energia, Lucidez), botões Menu, `<` `>`, hotspots “Telefone” e “Livro de hóspedes”, barra de pan |
| `06_escritorio_direita.png` | Escritório (direita) | Após arrastar para a direita: arquivo, elevador “13”, janela e o hotspot “Monitor” em foco |
| `07_telefone.png` | Modal Telefone | “Linha interna · Recepção”: texto atmosférico sobre o telefone mudo, citação em destaque e aviso de prévia da v0.1.0 |
| `08_livro_hospedes.png` | Modal Livro de Hóspedes | Páginas em branco e o bilhete cânone “Bem-vindo de volta, senhor. Seu quarto continua reservado.” |
| `09_monitor.png` | Modal Monitor | Lista das 6 câmeras (Recepção, Corredor de serviço, Elevador, Lavanderia, Cozinha, Andar 13) com indicador e status `OFF` |
| `10_menu_plantao.png` | Modal Menu do plantão | Opções “Continuar no escritório” e “Salvar e voltar ao título”, com nota sobre `savegame.dat` |
| `11_titulo_continuar.png` | Título (com save) | Tela de título com o botão **Continuar** habilitado após o salvamento |
| `12_continuar_escritorio.png` | Escritório (retomada) | Escritório reaberto pelo botão Continuar, com o estado restaurado do save |

Outras imagens:

- `docs/images/logo.png` — logotipo (convertido de `assets/images/logo.bmp`).
- `docs/images/banner.png` — banner do README (convertido de `assets/backgrounds/title.bmp`).

## Como regenerar

```bash
rm -rf /tmp/hotel-autotest
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy \
  ./build/desktop/hotel_vespera --autotest=/tmp/hotel-autotest --save-dir=/tmp/hotel-autotest/save
python3 - <<'EOF'
from PIL import Image
import glob
for f in sorted(glob.glob('/tmp/hotel-autotest/*.bmp')):
    Image.open(f).convert('RGB').save(f.replace('.bmp', '.png'))
EOF
```

As capturas são determinísticas: o autotest não usa números aleatórios para posicionar a UI
(a granulação de filme é procedural por quadro e pode variar levemente entre execuções).
