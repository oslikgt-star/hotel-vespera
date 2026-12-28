# Personagens — HOTEL VÉSPERA

> **Estado real:** na Fase 1 existe apenas o **jogador** (uma cápsula em primeira pessoa, sem modelo visível). Todos os demais personagens são **planejados** e **não estão implementados** no jogo. As fichas abaixo reúnem o que é cânone e separam claramente o que ainda será definido na Fase 5. Arte conceitual de personagens planejados: `docs/images/conceituais/personagens_conceitual.png` (ilustração, não é modelo nem captura do jogo).

## Resumo

| Personagem | Papel | Associações de cânone | Implementado? | Previsão |
|---|---|---|---|---|
| **O jogador** | Encarregado da recepção, 1998 | Primeira pessoa; história pessoal na Fase 5 | Cápsula FPS sim; história não | Fases 1 e 5 |
| **Elias** | Recepcionista | Sino do balcão; sofre interferência quando é encarado | Não | Fase 3 (v0.4.0 Alpha) |
| **Helena** | Camareira | Carrinho de limpeza; portão de manutenção / corredor de serviço | Não | Fase 3 |
| **Artur** | Criança | Elevador; 13º andar; reiniciar o painel | Não | Fase 3 (integração com elevador) |
| **Hóspede** | Homem de terno antigo | Tenta convencer o jogador a abandonar a recepção; ilusões x aparições reais | Não | Fase 3 |
| **Augusto Valença** | Fundador do hotel (1924) | Obsessão por preservar memórias e padrões; Projeto Véspera | Não (presença histórica/narrativa) | Fase 5 |

---

## O jogador

- **Quem é:** o encarregado da recepção do Hotel Véspera na noite de 1998.
- **No jogo (Fase 1):** personagem em primeira pessoa (`AHotelPlayerCharacter`), cápsula 42 × 96 cm, câmera na altura dos olhos, sem malha visível, velocidade de caminhada 360 cm/s, pulo 380 cm/s.
- **Mecânicas associadas (Fase 1):** andar (WASD ou joystick virtual esquerdo), olhar (mouse ou joystick direito), pular (Espaço / botão), interagir (`E`, botão ou toque curto).
- **História pessoal:** a definir na Fase 5 (quem é, por que aceitou o trabalho, o que sabe do hotel). Não há detalhes canônicos além de ser o encarregado da recepção.
- **Arte conceitual:** não há (personagem em primeira pessoa).

## Elias — o recepcionista

- **Papel:** recepcionista.
- **Cânone:** associado ao **sino do balcão**; **sofre interferência quando é encarado**.
- **Leitura de design (a confirmar na Fase 3):** o olhar do jogador provoca um efeito de interferência — mecânica que dialoga com câmeras/energia e com o sistema de lucidez.
- **A definir (Fase 5):** aparência, história pessoal, relação com Augusto/Projeto Véspera, destino após 1979.
- **Implementação:** nenhuma. Previsto: classe derivada de `AHotelEnemyBase` na Fase 3, primeiro antagonista do roadmap (v0.4.0 Alpha).

## Helena — a camareira

- **Papel:** camareira.
- **Cânone:** associada ao **carrinho de limpeza** e ao **portão de manutenção / corredor de serviço**.
- **Leitura de design (a confirmar na Fase 3):** presença ligada ao corredor de serviço e ao portão de manutenção, controlando/atravessando esse espaço.
- **A definir (Fase 5):** aparência, história, motivações, comportamento detalhado.
- **Implementação:** nenhuma. Prevista para a Fase 3.

## Artur — a criança do elevador

- **Papel:** criança.
- **Cânone:** associado ao **elevador** e ao **13º andar**; o jogador pode **reiniciar o painel**.
- **Leitura de design (a confirmar na Fase 3):** a interação com o painel do elevador e o 13º andar se conecta ao mistério do botão do 13º andar e à Noite 7 “QUARTO 013”.
- **A definir (Fase 5):** aparência, história, relação com o hotel e com o 13º andar.
- **Implementação:** nenhuma. Previsto para a Fase 3, com integração ao `HotelElevatorSystem` (base na Fase 2).

## Hóspede — o hóspede de terno antigo

- **Papel:** hóspede.
- **Cânone:** homem de **terno antigo**; **tenta convencer o jogador a abandonar a recepção**; a bíblia distingue **ilusões** de **aparições reais**.
- **Leitura de design (a confirmar na Fase 3/4):** sua mecânica se apoia na separação entre ilusão (Fase 4, sistema de lucidez) e aparição real (IA) — o jogador precisa aprender a diferenciar as duas.
- **A definir (Fase 5):** quem foi em vida, o que deseja, natureza real (dentro da ambiguidade sobrenatural).
- **Implementação:** nenhuma. Previsto para a Fase 3.

## Augusto Valença — o fundador

- **Papel:** fundador do Hotel Véspera em **1924**.
- **Cânone:** obcecado por **preservar memórias e padrões** dos hóspedes; o **Projeto Véspera** (central subterrânea com sistema experimental que registrava hábitos, conversas, comportamentos e preferências para atendimento automatizado/personalizado) é fruto dessa obsessão.
- **Presença no jogo:** histórico/narrativo — documentos, gravações e o arquivo subterrâneo (Fase 5). Não é previsto como inimigo na Fase 3.
- **A definir (Fase 5):** biografia, aparência, o que aconteceu com ele, grau de envolvimento no fechamento de 1979.

---

## Regras de escrita de personagens (a partir da Fase 3)

1. **Humanos primeiro, monstros depois:** cada entidade tem função no hotel, rotina e memória — o terror vem da quebra sutil dessa rotina.
2. **Nada de jumpscare como única linguagem:** tensão, som, ritmo, pistas ambientais e presença fora do campo de visão.
3. **Sobrenatural ambíguo:** nenhuma fala, documento ou interface confirma explicitamente o sobrenatural.
4. **Ilusão tem pista:** ilusões (Fase 4) nunca são a fonte de verdade da progressão nem roubam o controle de forma injusta.
5. **Ficha mínima ao implementar:** papel, aparência, sons, estados de IA, regras de percepção/reação, condições de vitória/derrota, relação com a história e o que foi testado.
6. **Continuidade:** qualquer novo detalhe entra primeiro aqui e em [`HISTORIA.md`](HISTORIA.md).
