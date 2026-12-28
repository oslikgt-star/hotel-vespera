# Contribuindo com o HOTEL VÉSPERA

Obrigado pelo interesse no **HOTEL VÉSPERA**. Este é um projeto independente com licença **proprietária** ([`LICENSE`](LICENSE)); o código está público para leitura, portfólio e acompanhamento do desenvolvimento, mas **não** é um projeto de código aberto para cópia ou redistribuição.

## Antes de contribuir

- **Bugs e sugestões:** abra uma *issue* descrevendo o problema ou a ideia. Relatórios de bugs em builds reais devem incluir versão/commit, dispositivo ou PC, passos para reproduzir, resultado esperado e resultado obtido.
- **Segurança:** nunca abra issue pública para vulnerabilidades. Siga o [`SECURITY.md`](SECURITY.md) (relato privado).
- **Pull requests:** envie apenas se a mudança tiver sido combinada antes em uma issue. Ao enviar um PR, você concorda que o conteúdo pode ser incorporado ao projeto sob a [`LICENSE`](LICENSE) proprietária, mantendo a autoria registrada no histórico do Git. Não copie código, arte, áudio, texto ou outros materiais de terceiros sem licença compatível e permissão de uso.
- **Código de conduta:** todas as interações seguem o [`CODE_OF_CONDUCT.md`](CODE_OF_CONDUCT.md).

## Regras do projeto

1. **Ordem das fases é obrigatória.** A Fase 1 precisa estar compilada, testada (PIE + APK) e validada antes de qualquer trabalho de Fase 2+. Não abra PR que pule fases ou que misture sistemas de fases futuras.
2. **A história e a bíblia não mudam por acidente.** Alterações de narrativa, personagens, noites, finais ou tom (sobrenatural ambíguo) precisam estar refletidas em [`docs/HISTORIA.md`](docs/HISTORIA.md), [`docs/PERSONAGENS.md`](docs/PERSONAGENS.md) e [`docs/SISTEMAS.md`](docs/SISTEMAS.md). Nunca contradiga o cânone existente sem discussão prévia.
3. **Nada é “pronto” sem verificação.** Um item só entra no [`CHANGELOG.md`](CHANGELOG.md) como concluído quando foi compilado, executado e testado de verdade. O que não foi testado fica claramente marcado como **não verificado**.
4. **Sem APK fictício.** Nunca publique Release, tag ou anexo dizendo que é um APK funcional sem que o binário tenha sido gerado pela toolchain real (UE 5.4.4 + Android SDK/NDK) e testado.
5. **Sem segredos no repositório.** Nunca faça commit de keystores, senhas, tokens, `key.properties`, `local.properties`, `.env`, certificados ou arquivos `Intermediate/`, `Saved/`, `Binaries/`, `DerivedDataCache/`. O [`.gitignore`](.gitignore) cobre os casos comuns, mas revise o diff antes de enviar.
6. **APKs ficam em Releases**, nunca no histórico normal do Git.
7. **Imagens:** arte conceitual nunca é apresentada como captura de tela real. Toda ilustração deve vir com rótulo e descrição em [`docs/IMAGENS_CONCEITUAIS.md`](docs/IMAGENS_CONCEITUAIS.md). Capturas reais precisam ser de builds executados e registradas em [`docs/CAPTURAS_DE_TELA.md`](docs/CAPTURAS_DE_TELA.md).

## Estilo de código (C++ / Unreal Engine 5.4.4)

- Lógica de jogo em **C++**; Blueprints apenas para apresentação quando houver assets.
- `Source/` em **ASCII puro** (sem acentos nem caracteres especiais em comentários e strings).
- Header refletido: `GENERATED_BODY()` e `#include "NomeDoArquivo.generated.h"` **sempre como último include**.
- Interfaces no padrão Unreal: `UINTERFACE` + classe `I...` com `GENERATED_BODY()`, funções `BlueprintNativeEvent` (sem `const` por padrão) e chamadas via `Execute_*`.
- Prefixos Unreal (`A`, `U`, `F`, `E`, `I`), nomes de arquivos iguais aos nomes das classes (`HotelGameMode.h/.cpp`).
- Sem `Tick` por frame para lógica que pode usar timers/eventos (a interação usa timer de 0,1 s; o movimento usa o `CharacterMovementComponent`).
- Evite dependências novas no `HotelVespera.Build.cs` sem necessidade; hoje são `Core`, `CoreUObject`, `Engine`, `InputCore`.
- Não versione `.uasset`/`.umap` binários sem necessidade; a Fase 1 usa apenas conteúdo do motor.

## Estilo de documentação

- Documentação do projeto em **pt-BR** (o código-fonte e seus comentários permanecem em ASCII/inglês simples).
- Datas no formato `DD/MM/AAAA`; versões no formato `v0.x.0 Alpha`, `v0.x.0 Beta`, `v1.0.0`.
- Toda alteração relevante entra no [`CHANGELOG.md`](CHANGELOG.md) na seção “Não lançado” e, quando a versão for publicada, em `docs/releases/`.
- O [`README.md`](README.md) mantém os 20 itens (identidade, história, personagens, mecânicas, noites, finais, tecnologias, desenvolvimento, Android, download, instalação, requisitos, histórico, versão recente, roadmap, créditos).

## Commits

Use mensagens claras, curtas e no imperativo. Exemplos adotados no projeto:

- `Initial project structure`
- `Add core game mode and game instance`
- `Implement first person controls`
- `Fix interaction interface`
- `Add reception environment`
- `Add Android configuration and touch input`
- `Add documentation and project governance`
- `Add original concept art and visual identity`
- `Prepare first Android APK`

## O que uma contribuição de código precisa trazer

- [ ] Descrição do problema/objetivo e da fase a que pertence.
- [ ] Código em ASCII, headers com `.generated.h` por último, sem segredos.
- [ ] Documentação afetada atualizada (mínimo: `CHANGELOG.md` e o doc do sistema/fase).
- [ ] Lista do que foi **realmente testado** (build, PIE, aparelho, versão da engine) e do que ficou pendente.
- [ ] Nenhuma regressão no checklist da Fase 1 (`docs/FASE_1.md`).

Obrigado por ajudar a construir o Hotel Véspera.
