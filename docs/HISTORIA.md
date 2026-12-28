# História — Bíblia de HOTEL VÉSPERA

> **Documento de continuidade.** Tudo o que está aqui é o cânone conhecido do projeto,
> preservado da versão original (branch `main`). Onde a história ainda não foi definida, o
> texto diz isso de forma explícita em vez de inventar detalhes. Alterações de narrativa devem
> ser registradas no `CHANGELOG.md` e neste arquivo.
>
> **Regra de honestidade:** na v0.2.0 Alpha o jogo **não implementa** a história além do
> bilhete de boas-vindas, do registro de prévia do Livro de Hóspedes, do histórico de prévia do
> telefone (somente com texto já existente na v0.1.0) e da lista de câmeras do monitor. Este
> documento descreve a história planejada, não conteúdo jogável atual.

## 1. Premissa

**HOTEL VÉSPERA** é um jogo independente de terror psicológico e sobrevivência. O jogador está
no **Hotel Véspera**, um hotel abandonado, no ano de **1998**. O hotel foi fechado oficialmente
em **1979**, mas algo continua funcionando lá dentro. Explorando os ambientes, sobrevivendo a
entidades misteriosas e investigando os acontecimentos de 1979, o jogador precisa descobrir os
segredos do **Projeto Véspera**.

O tom do jogo é de **terror psicológico com sobrenatural ambíguo**: a narrativa e a interface
**nunca confirmam explicitamente o sobrenatural**. O jogador deve poder interpretar os eventos
tanto como algo sobrenatural quanto como consequência de algo humano, tecnológico ou
psicológico.

## 2. Linha do tempo do cânone

| Ano | Acontecimento |
|---|---|
| **1924** | O **Hotel Véspera** é inaugurado por **Augusto Valença**. |
| **1979** | O hotel é fechado. A versão oficial divulgada é de “problemas estruturais”. |
| **1998** | O jogador volta ao hotel abandonado. Os equipamentos continuam funcionando. |

## 3. O Projeto Véspera

- O **Projeto Véspera** é uma **central subterrânea** do hotel.
- Ela abrigava um **sistema experimental** que registrava **hábitos, conversas, comportamentos
  e preferências dos hóspedes**.
- O objetivo declarado era oferecer **atendimento automatizado e personalizado**.
- **Augusto Valença** tinha uma obsessão por **preservar memórias e padrões** dos hóspedes.
- Em 1998, mesmo com o hotel oficialmente abandonado, **os equipamentos continuam
  funcionando**.
- O que exatamente o sistema fazia com os registros, o que aconteceu com os hóspedes e por que
  o hotel foi realmente fechado em 1979 são **mistérios a serem revelados na fase de história
  (v0.6.0 Alpha)** — não há resposta canônica além do acima.

## 4. O jogo em 1998

- A história se passa em **uma única noite de trabalho na recepção**, dividida em noites
  jogáveis (ver seção 5).
- O jogador é o **encarregado da recepção**; sua história pessoal (quem é, por que aceitou o
  trabalho, o que sabe do hotel) será aprofundada na v0.6.0 Alpha. Não há detalhes canônicos
  além disso.
- **Elementos de mistério** presentes na bíblia:
  - o bilhete de boas-vindas: *“Bem-vindo de volta, senhor. Seu quarto continua reservado.”*;
  - a **Noite 7 secreta “QUARTO 013”**, desbloqueada após as 6 noites e os segredos;
  - o **botão do 13º andar**;
  - a **ligação de 1979**;
  - as **gravações**;
  - o **livro de hóspedes**;
  - os **documentos**;
  - o **arquivo subterrâneo**.
- Esses elementos são **planejados**; na v0.2.0 Alpha apenas o bilhete aparece em jogo (no
  leitor do Livro de Hóspedes), junto com o histórico de prévia do telefone e a lista do monitor,
  sem fatos narrativos novos.

## 5. Noites

- O jogo principal tem **6 noites** (00h–06h) mais a **Noite 7 secreta “QUARTO 013”**,
  desbloqueada depois de completar as 6 noites e encontrar os segredos.
- Na v0.2.0 Alpha existe apenas o estado `NightManager` (noite 1..7, com teto 7) e o HUD
  “turno de teste” com relógio parado em 00:00 — **não há relógio avançando, objetivos,
  desbloqueio nem progressão**. A Noite 7 é só um limite numérico até a v0.8.0 Beta.
- O conteúdo narrativo de cada noite será definido na fase de história e registrado aqui e em
  [`SISTEMAS.md`](SISTEMAS.md).

## 6. Finais

O projeto tem **5 finais** planejados:

1. **A Última Reserva**
2. **O Novo Gerente**
3. **Check-out**
4. **Quarto 013**
5. **O Primeiro Hóspede**

Os nomes são cânone. **As condições de desbloqueio e o conteúdo de cada final ainda não foram
definidos** e serão documentados na fase de história/segredos — nenhum final está implementado
no código.

## 7. Entidades e personagens

- **Elias** — recepcionista; associado ao sino do balcão; sofre interferência quando é
  encarado.
- **Helena** — camareira; associada ao carrinho de limpeza e ao portão de manutenção /
  corredor de serviço.
- **Artur** — criança; associado ao elevador e ao 13º andar; o jogador pode reiniciar o painel.
- **O Hóspede** — homem de terno antigo; tenta convencer o jogador a abandonar a recepção; a
  bíblia distingue **ilusões** de **aparições reais**.
- **Augusto Valença** — fundador do hotel (1924); presença histórica e narrativa, obcecado por
  preservar memórias e padrões.

Fichas completas em [`PERSONAGENS.md`](PERSONAGENS.md). Na v0.2.0 Alpha os quatro antagonistas
existem apenas como identidade, enum de estados e assinatura de `update()`, com o
`EnemyManager` desligado: **não há IA, spawn ou ameaça em jogo**.

## 8. Ambientes

A bíblia prevê **13 ambientes** no jogo completo. A lista definitiva será fechada nas fases de
ambiente/narrativa; o único ambiente existente hoje é o **escritório/recepção provisório** da
v0.2.0 Alpha (panorama 2D de 1920×720 gerado por script). Ambientes citados no cânone:
recepção, corredor de serviço, elevador (com painel e 13º andar), arquivo subterrâneo (central
do Projeto Véspera).

## 9. Atmosfera e identidade

- **Paleta oficial:** vinho, dourado envelhecido, preto, bege e marrom.
- **Época:** 1998, num hotel de estilo clássico inaugurado em 1924 (opulência art-déco
  desgastada).
- **Princípio de terror:** tensão, exploração, pistas ambientais, áudio e ritmo — **sem
  depender apenas de sustos** (jumpscares).
- **Sobrenatural ambíguo:** ilusões e eventos precisam de pistas; o jogo não deve mentir para o
  jogador nem tirar dele o controle de forma injusta.
- **Continuidade:** novas ideias de história entram primeiro neste documento e em
  `PERSONAGENS.md`; depois viram conteúdo no jogo. Nada é adicionado ao jogo sem registro.

## 10. O que é cânone × o que é espaço aberto

| Elemento | Estado |
|---|---|
| Datas 1924 / 1979 / 1998 | **Cânone** |
| Augusto Valença, fundador | **Cânone** |
| Projeto Véspera: central subterrânea, registro de hábitos/conversas/comportamentos/preferências, atendimento automatizado/personalizado, obsessão de Augusto por preservar memórias/padrões, equipamentos ativos em 1998 | **Cânone** |
| Sobrenatural ambíguo (nunca confirmado explicitamente) | **Cânone** |
| Bilhete: “Bem-vindo de volta, senhor. Seu quarto continua reservado.” | **Cânone** |
| Elias, Helena, Artur, O Hóspede (papéis e associações) | **Cânone** |
| 6 noites + Noite 7 “QUARTO 013”; 5 finais com os nomes listados; 13 ambientes | **Cânone** |
| Elementos de mistério: botão do 13º andar, ligação de 1979, gravações, livro de hóspedes, documentos, arquivo subterrâneo | **Cânone** |
| Biografia detalhada do jogador e de Augusto; condições dos finais; texto de cada gravação/documento; destino final de cada entidade; motivo real do fechamento em 1979 | **A definir na fase de história** — não inventar sem registro |

## 11. Estado real no jogo (v0.2.0 Alpha)

| Elemento da história | No jogo hoje |
|---|---|
| Recepção/escritório | Panorama 2D provisório gerado por script, paleta aplicada, brilho do abajur e poeira sutil, hotspots com feedback e dica contextual |
| Bilhete de boas-vindas | Implementado no leitor `DocumentReader` do Livro de Hóspedes (2 páginas), com o texto cânone exato |
| Telefone / Monitor | Leitor de documentos com histórico de 4 entradas reaproveitando somente texto da v0.1 (ligações/eventos na v0.5.0); monitor com câmeras listadas como `OFF` |
| Noite atual 1..7 | Estado em `NightManager` e HUD; relógio parado em 00:00 (“turno de teste”) |
| Rótulos de personagens na tela Sobre | Nome, papel, associação de cânone e resumo de uma linha |
| Entidades ativas, gravações, documentos, finais, Noite 7, botão 13, ligação de 1979, arquivo subterrâneo | **Não implementados** |

Planejamento de quando cada item entra: [`../ROADMAP.md`](../ROADMAP.md) e
[`SISTEMAS.md`](SISTEMAS.md).
