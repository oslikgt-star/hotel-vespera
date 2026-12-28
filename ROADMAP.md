# Roadmap — HOTEL VÉSPERA

Este roadmap segue a numeração de versões definida para o projeto e preserva as **6 fases oficiais** da bíblia. Datas não foram prometidas: cada versão só recebe data quando é de fato publicada. O princípio é o mesmo em todas as etapas: **nada é marcado como pronto sem compilar, executar e validar**; a fase seguinte não começa antes de a anterior passar pelo critério de saída.

## Regras gerais

- Versões antigas **nunca** são apagadas; cada Release mantém seu APK (quando houver) e seu changelog.
- `Latest Release` só é marcada quando a versão está realmente pronta e o APK real, testado e com SHA-256 foi anexado.
- APKs ficam **fora do histórico Git** (anexos das Releases).
- A história e a bíblia não são descaracterizadas; novos detalhes narrativos entram primeiro nos documentos de História/Personagens e depois no jogo.
- Uma atualização de engine Unreal (por exemplo, para atender à exigência de target SDK 35 da Google Play) só acontece com decisão registrada e teste de regressão.

## Mapa rápido

| Versão | Nome | Fases | Pré-requisito | Estado |
|---|---|---|---|---|
| v0.1.0 Alpha | Estrutura inicial funcional | Fase 1 — Preparação | — | 🟡 Código, docs e identidade visual prontos; compilação/APK pendentes |
| v0.2.0 Alpha | Movimentação e interações | Fase 1 → Fase 2 | v0.1.0 validada (build + PIE + APK teste) | ⚪ Planejada |
| v0.3.0 Alpha | Câmeras e energia | Fase 2 — Mecânicas Básicas | v0.2.0 publicada | ⚪ Planejada |
| v0.4.0 Alpha | Primeiro antagonista | Fase 3 — IA | v0.3.0 publicada | ⚪ Planejada |
| v0.5.0 Alpha | Lucidez | Fase 4 — Terror Psicológico | v0.4.0 publicada | ⚪ Planejada |
| v0.6.0 Alpha | História e gravações | Fase 5 — História | v0.5.0 publicada | ⚪ Planejada |
| v0.7.0 Beta | Noites e progressão | Fase 5 | v0.6.0 publicado | ⚪ Planejada |
| v0.8.0 Beta | Segredos e finais | Fase 5 | v0.7.0 publicado | ⚪ Planejada |
| v0.9.0 Beta | Otimização Android | Fase 6 — Finalização | v0.8.0 publicado | ⚪ Planejada |
| v1.0.0 | Lançamento | Fase 6 | v0.9.0 validada em dispositivos-alvo | ⚪ Planejada |

---

## v0.1.0 Alpha — Estrutura inicial funcional (Fase 1)

**Foco:** fundação C++ do jogo, recepção provisória, personagem em primeira pessoa, interação, bilhete, estado mínimo de noite, configuração Android, documentação e identidade visual.

**O que já existe no repositório:**
- Projeto UE 5.4.4 C++ puro (sem `.uasset`/`.umap`), mapa `/Engine/Maps/Entry`.
- `UHotelGameInstance` (noite 1..7 em memória), `AHotelGameMode`, `AHotelPlayerCharacter`, `UHotelInteractionComponent` + `IHotelInteractable`, `AHotelReceptionPlaceholder`, `AHotelWelcomeNoteActor`.
- Configuração Android (`com.hotelvespera.game`, min SDK 26, target 34, arm64, paisagem, dados no APK) e controles de toque/gamepad configurados.
- Documentação completa, licença proprietária, `.gitignore`, arte conceitual e identidade visual.

**O que falta para sair (critério de saída):**
1. Compilar no Windows com UE 5.4.4 + VS 2022 sem erros (Development Editor e jogo Android Development).
2. Executar o checklist de PIE (README/docs): spawn correto, recepção montada, iluminação aceitável, WASD/mouse/pulo/colisão, prompt e leitura do bilhete.
3. Gerar o APK real com a toolchain oficial da UE 5.4.4, instalá-lo em dispositivo Android 8+ arm64 e validar abertura, controles de toque, interface em paisagem e leitura do bilhete.
4. Capturar telas reais e, se possível, um GIF curto de gameplay (substituindo a ausência atual).
5. Publicar a Release `HOTEL VÉSPERA v0.1.0 Alpha` com `HOTEL_VESPERA_v0.1.0.apk` e SHA-256, e então marcar como Latest.

**Data:** a definir. **APK:** pendente.

## v0.2.0 Alpha — Movimentação e interações

**Foco:** consolidar o controle em primeira pessoa e a interação como base das mecânicas seguintes.

**Planejado:**
- Refinar resposta de movimento/câmera para toque e teclado/mouse; sensibilidade ajustável (base para as configurações da Fase 6).
- UI básica de interação e mensagens (substituir o prompt de debug em tela por widget/HUD leve, legível em telas de celular e com respeito a áreas seguras/notch).
- Feedback de interação (som de clique/papel, realce sutil do alvo) e mais objetos de teste na recepção.
- Base do sistema de coleta/leitura de documentos, que será reutilizada na história.
- Preparar estrutura de save apenas como desenho/arquitetura (implementação na Fase 6).

**Critério de saída:** build Windows + APK Android validados em dispositivo; nenhuma regressão no checklist da Fase 1. **Data e APK:** a definir.

## v0.3.0 Alpha — Câmeras e energia (Fase 2 — Mecânicas Básicas)

**Planejado:**
- `HotelNightManager` como fonte autoritativa do relógio 00h–06h e do estado da noite; eventos/delegates para os demais sistemas.
- `HotelPowerComponent` como fonte única de energia (consumo por equipamento, sem disputa entre sistemas).
- `HotelCameraManager`: câmeras de segurança com interferência, lendo energia do `HotelPowerComponent`.
- Base do painel do elevador, portão de manutenção, telefone (`HotelPhoneSystem`) e HUD de câmeras.
- Pelo menos uma noite jogável em modo mínimo (00h–06h) com objetivos de recepção.

**Critério de saída:** ciclo de noite completo em PIE e Android, com energia/câmeras funcionando e documentação de sistemas atualizada. **Data e APK:** a definir.

## v0.4.0 Alpha — Primeiro antagonista (Fase 3 — IA)

**Planejado:**
- `AHotelEnemyBase` com estados de percepção, perseguição, busca e regras de gameplay.
- Primeiro antagonista implementado de ponta a ponta (o primeiro da lista oficial: Elias, recepcionista, sino do balcão, interferência quando encarado), com dificuldade inicial.
- Integração com estado da noite/energia e testes de justiça (o jogador consegue entender e reagir).
- Estrutura preparada para Helena, Artur e Hóspede nas versões seguintes.

**Critério de saída:** antagonista completo, balanceado e testado em build Android; documentação de personagem atualizada sem contradizer a bíblia. **Data e APK:** a definir.

## v0.5.0 Alpha — Lucidez (Fase 4 — Terror Psicológico)

**Planejado:**
- `HotelLucidityComponent`: estado de lucidez que afeta **apresentação e ilusões controladas com pistas**.
- Ilusões nunca roubam o controle do jogador de forma injusta e não são fonte de verdade da progressão narrativa.
- Interferências visuais/sonoras, eventos controlados e áudio dinâmico seguindo a lucidez.
- Sinalização acessível das pistas (para que a ambiguidade sobrenatural continue justa).

**Critério de saída:** sistema de lucidez documentado, testado em PIE e Android, com opções de conforto (redução de efeitos) planejadas para a acessibilidade. **Data e APK:** a definir.

## v0.6.0 Alpha — História e gravações (Fase 5 — História)

**Planejado:**
- `HotelGuestbookSystem` (livro de hóspedes) e documentos/gravações colecionáveis.
- Eventos narrativos das 6 noites, ligação de 1979, arquivo subterrâneo e pistas do Projeto Véspera.
- Novos ambientes do hotel (além da recepção) com assets definitivos ou provisórios documentados.
- Primeira camada de gravações em áudio/voz e legendas em pt-BR.

**Critério de saída:** arco narrativo principal das 6 noites jogável, com continuidade conferida contra `docs/HISTORIA.md` e `docs/PERSONAGENS.md`. **Data e APK:** a definir.

## v0.7.0 Beta — Noites e progressão

**Planejado:**
- Progressão completa entre as 6 noites, com relógio, objetivos, dificuldade crescente e desbloqueios.
- Noite 7 secreta **“QUARTO 013”** desbloqueável após as 6 noites + segredos (botão 13 / elevador / 13º andar).
- Balanceamento de economia de energia, câmeras e encontros com base em testes.

**Critério de saída:** campanha de 7 noites jogável do início ao desbloqueio da Noite 7, testada em Android. **Data e APK:** a definir.

## v0.8.0 Beta — Segredos e finais

**Planejado:**
- Todos os segredos e os **5 finais**: A Última Reserva, O Novo Gerente, Check-out, Quarto 013 e O Primeiro Hóspede.
- Condições de final documentadas e testadas; tela de finais/registro de conquistas internas.
- Revisão de continuidade narrativa e de pistas (nada de sobrenatural confirmado explicitamente).

**Critério de saída:** os 5 finais alcançáveis e testados; guia interno de QA dos finais. **Data e APK:** a definir.

## v0.9.0 Beta — Otimização Android (Fase 6 — Finalização)

**Planejado:**
- Otimização de desempenho e memória para celulares (luzes/sombras, materiais, texturas, tempo de carregamento, tamanho do APK).
- Menus, save/load (`UHotelSaveGame`/`USaveGame`), configurações de áudio/vídeo/controles e acessibilidade.
- Assets definitivos, animações, áudio final, polimento de iluminação.
- QA completo em dispositivos variados; build de distribuição assinada.
- Avaliação registrada de atualização da engine/API alvo para os requisitos vigentes das lojas (ex.: target SDK 35+) e decisão sobre publicação na Google Play.

**Critério de saída:** build candidata a lançamento estável em Android, sem bugs bloqueadores conhecidos, com matriz de dispositivos testados. **Data e APK:** a definir.

## v1.0.0 — Lançamento

**Planejado:**
- Versão estável do jogo completo (7 noites, 5 finais, menus, save/load, configurações, áudio e assets definitivos).
- APK de lançamento (e formato exigido pela loja, se houver publicação) com SHA-256, changelog final e créditos.
- Página do repositório atualizada com capturas reais, GIFs de gameplay e trailer (se houver).
- Suporte pós-lançamento conforme política descrita em `SECURITY.md` e `CONTRIBUTING.md`.

**Data:** a definir. **APK:** pendente.
