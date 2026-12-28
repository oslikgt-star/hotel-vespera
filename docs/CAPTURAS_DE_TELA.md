# Capturas de tela e GIFs — política e plano

## Estado atual: nenhuma captura real

**Não existe nenhuma captura de tela real, GIF ou vídeo de gameplay do HOTEL VÉSPERA neste repositório.** O motivo é simples e verificável: o projeto **ainda não foi compilado nem executado** em Unreal Engine 5.4.4 (ver [`AUDITORIA_FASE_1.md`](AUDITORIA_FASE_1.md) e [`ANDROID.md`](ANDROID.md)). Sem execução, não há tela do jogo para capturar.

A pasta `docs/images/capturas/` existe apenas com um `.gitkeep` para reservar o lugar das capturas reais.

## O que existe hoje (e não é captura)

| Imagem | Onde | O que é |
|---|---|---|
| Logo, banner, social preview | `docs/images/` | Identidade visual original (arte gráfica) |
| Recepção conceitual, bilhete conceitual, personagens conceituais | `docs/images/conceituais/` | **Arte conceitual** ilustrativa, com rótulo no rodapé |

Regra: **arte conceitual nunca é chamada de captura de tela** — nem no README, nem em posts, nem em Releases. Ver [`IMAGENS_CONCEITUAIS.md`](IMAGENS_CONCEITUAIS.md).

## Regras para capturas reais (quando existirem)

1. **Origem verdadeira:** só entra em `docs/images/capturas/` imagem gerada por uma execução real — PIE/standalone no Windows com UE 5.4.4 ou APK instalado em aparelho Android.
2. **Legenda obrigatória:** cada arquivo tem uma linha dizendo origem, build (versão/commit) e, no caso de Android, aparelho, versão do Android e GPU.
3. **Sem “photoshop” de gameplay:** ajustes só de recorte/escala/compressão; nada de montagem que faça parecer uma cena jogável que não existe.
4. **Sem dados pessoais:** nada de notificações, nomes, e-mails ou barra de status com informação pessoal na captura. No Android, prefira capturar só a tela do app.
5. **Fidelidade à build:** a captura publicada corresponde à build da Release em que aparece. Se a build mudar visualmente, novas capturas substituem as antigas na documentação, mantendo as antigas na Release correspondente.
6. **Formato:** PNG para telas estáticas (resolução nativa do aparelho ou 1280×720/1920×1080 no PC); GIF curto (até ~10 s, 640–960 px de largura) ou vídeo MP4 para movimento.
7. **Direitos:** capturas do jogo são do próprio projeto (licença proprietária, ver `LICENSE`). Não usar capturas de outros jogos, filmes ou bancos de imagens.

## Plano de captura (para quem rodar a Fase 1)

### No Windows (PIE/Standalone, UE 5.4.4)

| # | Arquivo sugerido | O que mostrar |
|---|---|---|
| 1 | `pc_01_spawn_recepcao.png` | Vista inicial do jogador: recepção, balcão ao fundo, iluminação e tapete |
| 2 | `pc_02_balcao_bilhete.png` | Aproximação do balcão com o bilhete e o prompt `[E] Ler bilhete` |
| 3 | `pc_03_mensagem_bilhete.png` | Mensagem *“Bem-vindo de volta, senhor. Seu quarto continua reservado.”* visível na tela |
| 4 | `pc_04_detalhe_sala.png` | Outro ângulo da sala (prateleiras, sino, porta simbólica, vigas) |
| 5 | `pc_gif_movimento.gif` | Caminhada curta até o balcão e leitura do bilhete |

Ferramentas: `F9` (screenshot padrão do editor/HighResShot, conforme configuração), Windows `Win+Shift+S` ou OBS para o GIF.

### No Android (APK em aparelho real)

| # | Arquivo sugerido | O que mostrar |
|---|---|---|
| 1 | `android_01_abertura.png` | App aberto em paisagem com a recepção e os joysticks virtuais |
| 2 | `android_02_prompt.png` | Prompt `Toque para interagir: Ler bilhete` olhando para o bilhete |
| 3 | `android_03_mensagem.png` | Mensagem do bilhete após o toque |
| 4 | `android_gif_toque.gif` | Movimento com o joystick e toque para interagir |

Captura via `adb exec-out screencap -p > android_01_abertura.png` ou pelo botão do aparelho; `adb shell screenrecord` + conversão para GIF.

### Checklist antes de publicar uma captura

- [ ] Foi tirada de uma build real (PIE ou APK), não é arte conceitual.
- [ ] Está em `docs/images/capturas/` com nome descritivo.
- [ ] Tem legenda com origem, build/commit e (Android) aparelho/versão/GPU.
- [ ] Não mostra dados pessoais nem notificações.
- [ ] Está referenciada em `README.md` e/ou `docs/HISTORICO_DE_DESENVOLVIMENTO.md`.
- [ ] Substituiu o aviso “nenhuma captura real ainda” no README somente se houver captura real de verdade.

## Limpeza de imagem

- Remover do `.gitkeep` não é necessário enquanto a pasta tiver arquivos.
- Imagens grandes (> 1 MB) podem ser otimizadas/recortadas, desde que não alterem o conteúdo do jogo mostrado.
- Capturas não precisam de Git LFS na Fase 1; se o volume crescer (vídeos, muitas telas), avaliar LFS ou armazenar vídeos fora do Git (ex.: anexo de Release).
