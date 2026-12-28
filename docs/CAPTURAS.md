# Capturas de tela — v0.2.0 Alpha

Todas as imagens em `docs/images/capturas/` são **capturas reais** produzidas pelo próprio jogo
durante o autotest (`--autotest`), no build desktop (mesmo código C++ e SDL2 da versão
Android), em 1280×720. O jogo grava em BMP (via `SDL_RenderReadPixels`) e as imagens foram
convertidas fielmente para PNG com Pillow, sem retoques, recortes ou edição de conteúdo.

> Não há capturas do APK rodando no aparelho: a tela virtual de teste não permitiu inspecionar
> nem girar a orientação do jogo. Veja [`TESTES.md`](TESTES.md) para o relato real do que foi
> verificado em aparelho na v0.1.0 e o que segue pendente.

| Arquivo | Tela | O que mostra |
|---|---|---|
| `01_titulo.png` | Título | Prédio Art Déco em névoa com janelas acesas, logo “HOTEL VÉSPERA”, versão `v0.2.0 Alpha`, botões Iniciar Plantão, Continuar (desabilitado sem save), Configurações e Sobre |
| `02_configuracoes.png` | Configurações | Sliders de volume geral (80%), ambiente (70%), efeitos (80%) e **Sensibilidade do arrasto (100%)**; qualidade (Alto), toggles independentes **Vinheta / Granulação / Manter tela acesa no plantão** (Ligadas), tela cheia e nota sobre “Baixo” |
| `03_configuracoes_ajustado.png` | Configurações (ajustado) | Após o autotest arrastar os sliders e alternar toggles: geral 50%, ambiente 30%, arrasto 160%, Vinheta desligada, Granulação ligada e Manter tela acesa desligado |
| `04_sobre.png` | Sobre | Resumo do cânone, bloco “Nesta versão (v0.2.0 ALPHA)” (feedback, dicas, leitor de documentos, sensibilidade do arrasto e tela acesa) e os quatro cartões de personagens com retratos e créditos |
| `05_escritorio_centro.png` | Escritório (centro) | Panorama centralizado: relógio, quadro de chaves, mesa com telefone, livro, luminária (com brilho quente sutil) e CRT, poeira sutil, HUD, botões Menu, `<` `>`, hotspots e chip de dica |
| `06_escritorio_direita.png` | Escritório (direita) | Após arrastar para a direita: arquivo, elevador “13”, janela e o hotspot “Monitor” em foco |
| `07_telefone.png` | Leitor · Telefone (página 1) | Papel envelhecido com kicker “Linha interna · Recepção”, título “Telefone”, corpo sobre o telefone mudo, registro destacado e “Página 1 de 4”; “Anterior” desabilitado |
| `08_livro_hospedes.png` | Leitor · Livro de Hóspedes (página 1) | Páginas em branco e o bilhete cânone “Bem-vindo de volta, senhor. Seu quarto continua reservado.” no rodapé destacado; “Página 1 de 2” |
| `09_monitor.png` | Modal Monitor | Lista das 6 câmeras (Recepção, Corredor de serviço, Elevador, Lavanderia, Cozinha, Andar 13) com indicador e status `OFF`, aviso de prévia v0.2.0 |
| `10_menu_plantao.png` | Modal Menu do plantão | Opções “Continuar no escritório” e “Salvar e voltar ao título”, com nota sobre `savegame.dat` |
| `11_titulo_continuar.png` | Título (com save) | Tela de título com o botão **Continuar** habilitado após o salvamento |
| `12_continuar_escritorio.png` | Escritório (retomada) | Escritório reaberto pelo botão Continuar, com o estado restaurado do save |
| `13_configuracoes_completo.png` | Configurações (estado estável) | Mesmo estado ajustado de `03_configuracoes_ajustado.png` após estabilização de alguns quadros, com todos os campos da tela visíveis em 1280×720 |
| `14_telefone_historico.png` | Leitor · Telefone (página 2) | “Fone fora do gancho” (“Página 2 de 4”), navegada pelo botão “Próxima >” do histórico de 4 entradas |
| `15_livro_pagina.png` | Leitor · Livro de Hóspedes (página 2) | “Folha em branco” (“Página 2 de 2”) e aviso de prévia; “Próxima >” desabilitado |
| `16_escritorio_feedback.png` | Escritório (feedback de ponteiro) | Hotspot “Telefone” em estado pressionado (realce/borda/deslocamento leve) e dica contextual “Telefone · toque para abrir” |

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
