# Sistemas — HOTEL VÉSPERA (edição nativa C++17 + SDL2)

Este documento separa o que **existe e está ativo no código** (v0.1.0 Alpha) do que é
**planejado** para as versões seguintes. Nada da coluna “planejado” deve ser tratado como
implementado.

## 1. Implementado e ativo na v0.1.0 Alpha

| Sistema | Onde | O que faz de fato | Limites conhecidos |
|---|---|---|---|
| Aplicação e laço principal | `main.cpp`, `Game` | Inicializa SDL2 (vídeo, áudio), janela 1280×720 lógica, máquina de telas, `dt` limitado, encerramento limpo | — |
| Renderização 2D | `Graphics` | Renderer SDL2 com letterbox, retângulos, linhas, painéis, texturas BMP, vinheta e granulação procedurais, captura BMP | Sem aceleração 3D; pós-processamento desligado em “Baixo” |
| Texto bitmap | `Font`, `Graphics` | Lê `.fnt` + atlas `.bmp`, renderiza UTF-8 com acentos, sombra, alinhamento e quebra de linha; cache de texturas | 157 glifos (latim + português); sem rich text |
| Tela de título | `Game::drawTitle` | Logo, prédio, Iniciar Plantão, Continuar (habilitado se há save), Configurações, Sobre; ambiência própria | — |
| Configurações | `Game::drawSettings`, `Settings` | Volumes geral/ambiente/efeitos (0–100), qualidade Baixo/Alto, tela cheia (desktop), restaurar padrões; aplica na hora e salva | Sem opções de acessibilidade/controles ainda |
| Tela Sobre | `Game::drawAbout` | Resumo do cânone, escopo da versão, dossiês dos 4 personagens com retratos, créditos | — |
| Escritório provisório | `Game::drawOffice`, `Player` | Panorama 1920×720 com pan 0..640 px por arrasto/toque, inércia, botões `<`/`>` e teclado; hotspots Telefone/Livro/Monitor; botão Menu | Sem movimentação 3D; sem personagens em cena |
| Modais | `Game::drawModal*` | Telefone, Livro de Hóspedes (bilhete cânone), Monitor (6 câmeras `OFF`), Menu do plantão (continuar / salvar e sair) | Conteúdo de prévia; não alteram o mundo do jogo |
| HUD | `Game::drawOffice` | Relógio 00:00, Noite 1, Energia (percentual), Lucidez (percentual), “turno de teste”, dica | — |
| Entrada | `Game::handleEvent`, `pointer*` | Mouse, toque normalizado, teclado, botão voltar do Android; botões disparam no `pointerUp` dentro; sliders em down/move/up; hover só para mouse | Sem foco por teclado/gamepad |
| Áudio | `AudioManager` | Mixer por software em callback SDL2; 1 ambiência em loop com crossfade + 12 vozes de efeitos; 8 WAV carregados; volumes separados | Sem voice-over/música; sem spatialização |
| Save/load | `SaveSystem` | `savegame.dat` texto v1, escrita atômica, validação, fallback, autosave (0,35 s), save em `WILLENTERBACKGROUND` | Não salva energia/lucidez (recalculadas ao abrir o plantão) |
| Ciclo de vida Android | `Game`, `HotelActivity` | Pausa/salva ao ir para segundo plano; recarrega fontes e texturas em `SDL_RENDER_DEVICE_RESET`; botão voltar interceptado | Não exercitado em hardware real ainda |
| Autotest | `Game::runAutoTest` | 28 verificações de UI/interação e 12 capturas via eventos de ponteiro sintéticos | Só desktop (linha de comando) |

## 2. Fontes únicas de verdade já criadas (contratos, parcialmente dormentes)

| Sistema | Onde | Estado na v0.1.0 Alpha | O que falta |
|---|---|---|---|
| Relógio e noite | `NightManager` | Noite 1..7, API de relógio 00:00→06:00 (2 s por minuto de jogo), `clockLabel()`; HUD mostra 00:00; o relógio **não avança** no escritório | Avançar o tempo, virada de hora, fim da noite (06:00), loop jogável e progressão (v0.3.0/v0.7.0) |
| Energia | `PowerSystem` | Fonte única; drena 0,015%/s (placeholder) no escritório para provar a fiação; HUD lê daqui | Consumo por aparelho, blecaute, consequências (v0.3.0) |
| Lucidez | `LuciditySystem` | Fonte única; 100% estável; `addDisturbance()` existe | Distúrbios, ilusões com pistas, efeitos visuais/sonoros (v0.5.0) |
| Câmeras | `CameraSystem` | 6 feeds fixos (Recepção, Corredor de serviço, Elevador, Lavanderia, Cozinha, Andar 13 — este com `restricted=true`); `online_ = false` | Alternar câmeras, interferência, consumo de energia (v0.3.0) |
| Antagonistas | `Elias`, `Helena`, `Artur`, `Guest`, `EnemyManager` | Identidade (`CharacterInfo`), enum de estados, `update(EnemyContext)`; `EnemyManager` desligado | IA, regras de percepção, eventos, derrota/vitória (v0.4.0+) |

## 3. Planejado — v0.2.0 Alpha (escritório e interações)

- Teste em aparelho real (toque, áudio, desempenho) e correções decorrentes.
- Refinar escritório provisório, hotspots e feedback (realce, som, dica contextual).
- Ampliar configurações (sensibilidade do arrasto, opção de reduzir granulação, acessibilidade).
- Base de documentos/leitura reutilizável pela história.

## 4. Planejado — v0.3.0 Alpha (câmeras e energia)

- `NightManager` ativo: relógio 00h–06h e estado da noite dirigindo os demais sistemas.
- `PowerSystem`: consumo por aparelho (monitor, câmeras, luzes), blecaute e consequências.
- `CameraSystem`: monitor online, troca de câmeras, interferência; HUD de câmeras.
- Portão de manutenção, telefone com eventos e base do elevador (painel/13º andar).

## 5. Planejado — v0.4.0 Alpha (antagonistas)

- `EnemyManager` ligado; `EnemyContext` alimentado por noite/energia/lucidez/ações.
- Elias (sino, interferência quando encarado), Helena (carrinho, corredor de serviço/portão),
  Artur (elevador, 13º andar, painel reiniciável), O Hóspede (tenta convencer a deixar a
  recepção; ilusão × aparição real).
- Dificuldade por noite, testada para ser justa e legível.

## 6. Planejado — v0.5.0 Alpha (terror psicológico)

- Lucidez com distúrbios, ilusões sempre com pista, sem roubar controle ou progressão.
- Interferências visuais/sonoras integradas a câmeras, entidades e lucidez.
- Opções de conforto (redução de efeitos) na acessibilidade.

## 7. Planejado — v0.6.0 Alpha (história)

- Livro de hóspedes funcional, gravações, documentos, ligação de 1979, arquivo subterrâneo.
- Eventos narrativos das 6 noites e pistas do Projeto Véspera.

## 8. Planejado — v0.7.0 Beta / v0.8.0 Beta / v0.9.0 Beta / v1.0.0

- **v0.7.0 Beta:** campanha de 6 noites + desbloqueio da Noite 7 “QUARTO 013”.
- **v0.8.0 Beta:** segredos (botão 13, elevador) e os 5 finais (A Última Reserva, O Novo
  Gerente, Check-out, Quarto 013, O Primeiro Hóspede), com condições documentadas e testadas.
- **v0.9.0 Beta:** otimização Android (memória, carregamento, tamanho do APK), QA em
  dispositivos variados, chave de distribuição própria, assets definitivos.
- **v1.0.0:** lançamento.

## 9. Regras de arquitetura

- **Uma única fonte de verdade por estado:** relógio/noite = `NightManager`; energia =
  `PowerSystem`; lucidez = `LuciditySystem`; save = `SaveSystem`.
- **Nada de sistema vazio:** só criar lógica nova quando a versão exigir e com teste.
- **Sem engine e sem dependências extras:** C++17 + SDL2 núcleo; qualquer biblioteca adicional
  precisa de justificativa registrada.
- **Documentar o que foi testado:** cada sistema novo atualiza este arquivo, o `CHANGELOG.md`,
  o `docs/TESTES.md` e o doc da versão.
