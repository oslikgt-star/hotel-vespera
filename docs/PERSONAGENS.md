# Personagens — HOTEL VÉSPERA

> **Estado real (v0.2.0 Alpha):** o jogador é uma câmera fixa na recepção que olha o escritório
> por um panorama 2D (sem corpo/modelo visível). Os quatro antagonistas existem no código como
> **identidade + enum de estados + assinatura de `update()`**, com o `EnemyManager` desligado:
> **não há IA, aparição em jogo nem ameaça**. As fichas abaixo reúnem o que é cânone e separam
> claramente o que ainda será definido na fase de história. Os retratos em
> `assets/characters/*.bmp` são arte provisória gerada por script, exibida apenas na tela Sobre.

## Resumo

| Personagem | Papel | Associações de cânone | No código hoje | Previsão |
|---|---|---|---|---|
| **O jogador** | Encarregado da recepção, 1998 | Primeira pessoa; história pessoal em aberto | Panorama 2D com pan (`Player`, sensibilidade ajustável), hotspots e leitor de documentos; sem corpo | Interações/progressão em v0.3.0+, história em v0.6.0 |
| **Elias** | Recepcionista | Sino do balcão; sofre interferência quando é encarado | `Elias` (identidade, estados, `update` inativo) | v0.4.0 Alpha |
| **Helena** | Camareira | Carrinho de limpeza; portão de manutenção / corredor de serviço | `Helena` (idem) | v0.4.0 Alpha |
| **Artur** | Criança / pequeno hóspede | Elevador; 13º andar; reiniciar o painel | `Artur` (idem) | v0.4.0+ (integração com elevador) |
| **O Hóspede** | Homem de terno antigo | Tenta convencer o jogador a abandonar a recepção; ilusões × aparições reais | `Guest` (idem) | v0.4.0–v0.5.0 Alpha |
| **Augusto Valença** | Fundador do hotel (1924) | Obsessão por preservar memórias e padrões; Projeto Véspera | Citado na tela Sobre/HISTORIA | Presença histórica/narrativa (v0.6.0) |

---

## O jogador

- **Quem é:** o encarregado da recepção do Hotel Véspera na noite de 1998.
- **No jogo (v0.2.0 Alpha):** câmera fixa no escritório; o panorama de 1920×720 desliza
  horizontalmente (pan de 0 a 640 px) por arrasto/toque, botões `<`/`>` ou teclado, com
  sensibilidade configurável (40–200%), inércia, feedback de toque e dica contextual. Não há
  movimentação livre nem colisão.
- **História pessoal:** a definir na fase de história (quem é, por que aceitou o trabalho, o que
  sabe do hotel). Não há detalhes canônicos além de ser o encarregado da recepção.

## Elias — o recepcionista

- **Papel:** recepcionista.
- **Cânone:** associado ao **sino do balcão**; **sofre interferência quando é encarado**.
- **Leitura de design (a confirmar na IA):** o olhar do jogador provoca interferência — mecânica
  que dialoga com câmeras/energia e com o sistema de lucidez.
- **A definir (história):** aparência definitiva, história pessoal, relação com Augusto/Projeto
  Véspera, destino após 1979.
- **No código:** `Elias::State { Dormant, BellRinging, Watching, Interference, Retreating }`;
  texto da tela Sobre: “Sino do balcão. Falha quando encarado.”

## Helena — a camareira

- **Papel:** camareira.
- **Cânone:** associada ao **carrinho de limpeza** e ao **portão de manutenção / corredor de
  serviço**.
- **Leitura de design (a confirmar na IA):** presença ligada ao corredor de serviço e ao portão
  de manutenção, controlando/atravessando esse espaço.
- **A definir (história):** aparência definitiva, história, motivações, comportamento detalhado.
- **No código:** `Helena::State { Dormant, CartMoving, CrossingServiceGate, Cleaning, Retreating }`.

## Artur — a criança do elevador

- **Papel:** criança / pequeno hóspede.
- **Cânone:** associado ao **elevador** e ao **13º andar**; o jogador pode **reiniciar o painel**.
- **Leitura de design (a confirmar na IA):** a interação com o painel do elevador e o 13º andar
  se conecta ao mistério do botão do 13º andar e à Noite 7 “QUARTO 013”.
- **A definir (história):** aparência definitiva, história, relação com o hotel e com o 13º andar.
- **No código:** `Artur::State { Dormant, ElevatorCalling, PanelGlitching, Peeking, Retreating }`;
  previsto com integração ao sistema do elevador.

## O Hóspede — o hóspede de terno antigo

- **Papel:** hóspede.
- **Cânone:** homem de **terno antigo**; **tenta convencer o jogador a abandonar a recepção**;
  a bíblia distingue **ilusões** de **aparições reais**.
- **Leitura de design (a confirmar na IA):** sua mecânica se apoia na separação entre ilusão
  (lucidez, v0.5.0) e aparição real (IA, v0.4.0) — o jogador precisa aprender a diferenciar as
  duas.
- **A definir (história):** quem foi em vida, o que deseja, natureza real (dentro da ambiguidade
  sobrenatural).
- **No código:** `Guest::State { Dormant, Illusion, Knocking, Apparition, Persuading, Retreating }`.

## Augusto Valença — o fundador

- **Papel:** fundador do Hotel Véspera em **1924**.
- **Cânone:** obcecado por **preservar memórias e padrões** dos hóspedes; o **Projeto Véspera**
  (central subterrânea com sistema experimental que registrava hábitos, conversas,
  comportamentos e preferências para atendimento automatizado/personalizado) é fruto dessa
  obsessão.
- **Presença no jogo:** histórico/narrativo — documentos, gravações e o arquivo subterrâneo.
  Não é previsto como inimigo.
- **A definir (história):** biografia, aparência, o que aconteceu com ele, grau de envolvimento
  no fechamento de 1979.

---

## Regras de escrita de personagens

1. **Humanos primeiro, monstros depois:** cada entidade tem função no hotel, rotina e memória —
   o terror vem da quebra sutil dessa rotina.
2. **Nada de jumpscare como única linguagem:** tensão, som, ritmo, pistas ambientais e presença
   fora do campo de visão.
3. **Sobrenatural ambíguo:** nenhuma fala, documento ou interface confirma explicitamente o
   sobrenatural.
4. **Ilusão tem pista:** ilusões nunca são a fonte de verdade da progressão nem roubam o
   controle de forma injusta.
5. **Ficha mínima ao implementar:** papel, aparência, sons, estados de IA, regras de
   percepção/reação, condições de vitória/derrota, relação com a história e o que foi testado.
6. **Continuidade:** qualquer novo detalhe entra primeiro aqui e em [`HISTORIA.md`](HISTORIA.md).
