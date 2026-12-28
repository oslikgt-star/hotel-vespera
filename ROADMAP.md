# Roadmap — HOTEL VÉSPERA (edição nativa C++17 + SDL2)

Este roadmap preserva a numeração de versões do projeto original (agora na forma nativa) e a
regra de ouro: **nada é marcado como pronto sem compilar, executar e validar**; a versão
seguinte não começa antes de a anterior cumprir o critério de saída. Datas não são prometidas:
cada versão só recebe data quando é publicada. A versão Unreal histórica permanece na branch
`main`, congelada, sem tags nem Releases.

## Regras gerais

- Versões antigas **nunca** são apagadas; cada Release mantém seu APK (quando houver) e seu
  changelog.
- `Latest Release` só é marcada quando a versão está realmente pronta e o APK real, testado e
  com SHA-256 foi anexado.
- APKs ficam **fora do histórico Git** (anexos das Releases).
- A história e a bíblia não são descaracterizadas; novos detalhes narrativos entram primeiro
  em `docs/HISTORIA.md`/`docs/PERSONAGENS.md` e depois no jogo.
- Toda Release é publicada na branch `android-native`, com confirmação do titular.

## Mapa rápido

| Versão | Nome | Estado |
|---|---|---|
| **v0.1.0 Alpha** | Estrutura inicial nativa + primeiro APK real | 🟢 **Publicada** (build desktop, build Android, APK instalado) |
| **v0.2.0 Alpha** | Escritório, interações e validação em aparelho | 🟡 **Pronta para validação em aparelho** (build desktop/Android, APK validado; sem tag/Release e sem teste em aparelho ainda) |
| v0.3.0 Alpha | Câmeras, energia e relógio ativo | ⚪ Planejada |
| v0.4.0 Alpha | Antagonistas (IA) | ⚪ Planejada |
| v0.5.0 Alpha | Lucidez e terror psicológico | ⚪ Planejada |
| v0.6.0 Alpha | História e gravações | ⚪ Planejada |
| v0.7.0 Beta | Noites e progressão | ⚪ Planejada |
| v0.8.0 Beta | Segredos e finais | ⚪ Planejada |
| v0.9.0 Beta | Otimização Android e assets definitivos | ⚪ Planejada |
| v1.0.0 | Lançamento | ⚪ Planejada |

---

## v0.1.0 Alpha — Estrutura inicial nativa (publicada em 2026-12-28)

**Entregue:**
- Implementação C++17 + SDL2 2.32.10 sem Unreal Engine, branch órfã `android-native`.
- Telas Título, Configurações, Sobre e Escritório provisório navegável; modais Telefone, Livro
  de Hóspedes, Monitor e Menu do plantão; HUD; toque/teclado/mouse.
- Áudio próprio (8 WAVs), save/load em `savegame.dat`, autotest com 28 verificações e 12
  capturas reais.
- Build Android ARM64 (NDK r30 + CMake + Gradle 8.14.4/AGP 8.11.1), APK assinado (debug, v2),
  verificado e instalado em aparelho.
- Documentação completa, licença proprietária e atribuições de terceiros.

**Critério de saída cumprido:** APK real instalável gerado e instalado; capturas reais geradas;
Release `v0.1.0-alpha` com SHA-256. **Pendência honesta:** inspeção visual/toque no aparelho
após a instalação (pareamento de depuração indisponível na sessão) — transferida como primeiro
item da v0.2.0.

## v0.2.0 Alpha — Escritório, interações e validação em aparelho (pronta; aguarda teste em aparelho)

**Entregue:**
- **Feedback de toque e mouse:** hover/pressed visíveis (realce/borda/deslocamento leve), som
  `ui_press.wav` no toque, pressed no pointer-down e ação apenas no pointer-up dentro do mesmo
  botão; dica contextual dinâmica (hotspot, arrasto, padrão) e animação de modais ~0,18 s com
  `easeOutCubic` sem bloquear cliques.
- **Polimento discreto do escritório:** brilho quente do abajur, poeira sutil e realce de
  hotspots em SDL2 puro.
- **Configurações novas, persistidas e sanitizadas:** Sensibilidade do arrasto (40–200%, padrão
  100%) aplicada ao pan/inércia, toggles independentes Vinheta e Granulação (“Baixo” tem
  precedência sobre ambos) e “Manter tela acesa no plantão” (desktop `SDL_DisableScreenSaver`;
  Android `FLAG_KEEP_SCREEN_ON` via `HotelActivity`/JNI, somente no escritório). Tela em
  1280×720 sem sobreposição; “Restaurar padrões” volta todos os campos.
- **SaveSystem v1 mantido:** novas chaves `dragSensitivity=100`, `vignette=1`, `grain=1`,
  `keepAwake=1`, retrocompatibilidade com saves da v0.1 e `sanitize()` com clamps.
- **Base reutilizável `DocumentReader`:** papel envelhecido, tipografia serifada, kicker/título/
  corpo/rodapé, “Página X de Y”, navegação por botões (desabilitados nos extremos), arrasto
  horizontal e teclado.
- **Livro de Hóspedes** em 2 páginas com o bilhete cânone exato e o registro da v0.1;
  **histórico do telefone** em 4 entradas reaproveitando apenas texto da v0.1, com aviso de que
  ligações/eventos entram na v0.5.0. Sem fatos narrativos novos.
- **Autotest ampliado:** 70 verificações (incluindo sliders/toggles novos, persistência,
  restaurar padrões, save v0.1/corrompido/truncado/fora de limite em instância separada,
  leitor e histórico, hover/pressed, animação concluída, Voltar/Escape e `keepAwake`) e 16
  capturas reais.

**Critério de saída restante:** APK v0.2.0 **instalado e jogado em aparelho real** com relato
do que foi verificado (modais, áudio, segundo plano/retomada, rotação e desempenho); sem
regressões no autotest; Release publicada com APK e SHA-256 após confirmação do titular.

## v0.3.0 Alpha — Câmeras e energia (Fase 2 — Mecânicas Básicas)

- `NightManager` ativo: relógio 00h–06h, virada de hora, estado da noite e fim de turno.
- `PowerSystem`: consumo por aparelho (monitor, câmeras, luzes), alerta de energia baixa,
  blecaute com consequência.
- `CameraSystem`: monitor online com as 6 câmeras, troca de visão, interferência estática e
  consumo enquanto ligado; HUD de câmeras.
- Base do painel do elevador (13º andar bloqueado), portão de manutenção e telefone com
  eventos simples controlados pelo relógio.
- Primeira noite mínima jogável (00h–06h) com objetivos de recepção.

**Critério de saída:** ciclo de noite completo jogável em aparelho real, com câmeras e energia
funcionando; documentação de sistemas atualizada; Release com APK.

## v0.4.0 Alpha — Antagonistas (IA)

- `EnemyManager` ligado; `EnemyContext` alimentado por noite, energia, lucidez e ações do
  jogador (sem duplicar estado).
- **Elias:** sino do balcão; sofre interferência quando encarado.
- **Helena:** carrinho de limpeza; portão de manutenção / corredor de serviço.
- **Artur:** elevador e 13º andar; painel reiniciável pelo jogador.
- **O Hóspede:** tenta convencer o jogador a abandonar a recepção; ilusão × aparição real.
- Dificuldade crescente por noite, testada para ser justa e legível; sons e pistas visuais.

**Critério de saída:** os quatro antagonistas ativos e balanceados em aparelho real, com
fichas atualizadas em `PERSONAGENS.md` sem contradizer o cânone; Release com APK.

## v0.5.0 Alpha — Lucidez e terror psicológico

- `LuciditySystem` ativo: distúrbios, queda/recuperação de lucidez e efeitos de apresentação.
- Ilusões sempre com pista, sem roubar controle ou progressão; distinção justa entre ilusão e
  aparição real do Hóspede.
- Interferências visuais/sonoras integradas a câmeras, entidades e lucidez; opções de conforto
  (redução de efeitos) na acessibilidade.
- Eventos aleatórios controlados (com sementes e limites) e áudio dinâmico.

**Critério de saída:** sistema de lucidez documentado e testado em aparelho real; Release com APK.

## v0.6.0 Alpha — História e gravações

- Livro de hóspedes funcional (registro de hóspedes e pistas), documentos e gravações
  colecionáveis; ligação de 1979; arquivo subterrâneo.
- Eventos narrativos das 6 noites e pistas do Projeto Véspera, com continuidade conferida
  contra `docs/HISTORIA.md`.
- Legendas em pt-BR para todo conteúdo em áudio.

**Critério de saída:** arco narrativo principal jogável; Release com APK.

## v0.7.0 Beta — Noites e progressão

- Campanha de 6 noites com relógio, objetivos, dificuldade crescente e desbloqueios.
- Noite 7 secreta **“QUARTO 013”** desbloqueável após as 6 noites + segredos (botão 13,
  elevador, 13º andar).
- Balanceamento com base em testes reais.

**Critério de saída:** campanha de 7 noites jogável até o desbloqueio da Noite 7; Release com APK.

## v0.8.0 Beta — Segredos e finais

- Todos os segredos e os **5 finais**: A Última Reserva, O Novo Gerente, Check-out, Quarto 013
  e O Primeiro Hóspede — condições documentadas, implementadas e testadas.
- Tela de finais/registro interno; revisão de continuidade (sobrenatural nunca confirmado).

**Critério de saída:** os 5 finais alcançáveis e testados; guia interno de QA; Release com APK.

## v0.9.0 Beta — Otimização Android e assets definitivos

- Otimização de memória, tempo de carregamento, tamanho do APK e desempenho em celulares
  variados.
- Menus polidos, acessibilidade completa, chave de distribuição própria (fora do repositório),
  build de release assinada.
- Substituição gradual dos assets provisórios por arte/áudio definitivos, mantendo a paleta e a
  identidade Art Déco.

**Critério de saída:** build candidata a lançamento sem bugs bloqueadores, com matriz de
aparelhos testados; Release com APK.

## v1.0.0 — Lançamento

- Jogo completo (7 noites, 5 finais, menus, save/load, configurações, áudio e assets
  definitivos).
- APK de lançamento com SHA-256, changelog final e créditos; README com capturas e trailer (se
  houver); suporte pós-lançamento.
