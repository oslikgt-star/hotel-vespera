# Migração: Unreal Engine 5.4.4 → C++17 + SDL2

## 1. Por que migrar

A versão original do HOTEL VÉSPERA na branch `main` foi escrita como projeto C++ da Unreal
Engine 5.4.4 (classe `UHotelGameInstance`, `AHotelGameMode`, `AHotelPlayerCharacter`, recepção
provisória com formas básicas etc.). Ela **nunca chegou a ser compilada**: o ambiente de
desenvolvimento disponível não tinha Unreal Engine 5.4.4, Visual Studio 2022 nem a toolchain
Android da Epic, e por isso nunca produziu um APK real.

Para cumprir o objetivo de ter um jogo Android instalável, sem depender de uma engine de vários
gigabytes e de uma cadeia de build indisponível, o projeto foi reescrito do zero em
**C++17 + SDL2**, com build Android via **NDK + CMake + Gradle**.

## 2. Como a migração foi feita

- **Branch órfã `android-native`:** criada sem ancestral comum com `main`, para que nenhum
  arquivo, configuração ou histórico da Unreal se misture com a nova implementação. O termo
  “órfã” aqui é técnico (git orphan branch); a branch não é apagada nem substitui a `main`.
- **`main` preservada:** continua exatamente como estava (projeto Unreal, 9 commits, sem
  tags/Releases). Nada nela foi alterado.
- **O que foi preservado do projeto original:**
  - nome, descrição oficial, identidade visual (vinho, dourado envelhecido, preto, bege, marrom;
    Art Déco de 1924) e o pacote Android `com.hotelvespera.game`;
  - o cânone de [`HISTORIA.md`](HISTORIA.md) e [`PERSONAGENS.md`](PERSONAGENS.md): datas
    1924/1979/1998, Augusto Valença, Projeto Véspera, bilhete *“Bem-vindo de volta, senhor. Seu
    quarto continua reservado.”*, 6 noites + Noite 7 secreta “QUARTO 013”, os 5 finais, os quatro
    antagonistas (Elias, Helena, Artur, O Hóspede), o sobrenatural ambíguo;
  - as mecânicas planejadas de [`SISTEMAS.md`](SISTEMAS.md) e a numeração de versões do
    [`ROADMAP.md`](../ROADMAP.md);
  - a licença proprietária (adaptada para remover a cláusula da Unreal Engine) e a exigência de
    só publicar Release com APK real validado.
- **O que foi descartado:** todo o código Unreal, `.uproject`, `Config/*.ini`, `Source/` com
  macros `UCLASS`/`GENERATED_BODY`, `Content/` vazio e a documentação específica da engine
  (permanecem acessíveis na `main`).

## 3. Comparação das duas implementações

| Aspecto | `main` (Unreal, preservada) | `android-native` (esta branch) |
|---|---|---|
| Engine | Unreal Engine 5.4.4 | Nenhuma: C++17 + SDL2 2.32.10 |
| Compilação | Nunca realizada (exige UE 5.4.4 + VS 2022) | Realizada: desktop Linux e Android ARM64 (NDK r30 + CMake + Gradle) |
| APK | Nunca gerado | **Gerado, assinado, verificado e instalado** (v0.1.0-alpha; v0.2.0-alpha preparada, aguarda teste em aparelho) |
| Câmera/personagem | Cápsula 3D em primeira pessoa, WASD/mouse/joysticks | Panorama 2D 1920×720 com pan por arrasto/toque/teclado (provisório) |
| Recepção | Sala 3D feita de cubos/cilindros do motor | Escritório ilustrado gerado por script (1920×720) |
| Interação | Line trace 3D + interface `IHotelInteractable` | Hotspots/botões 2D na UI imediata |
| Bilhete | `AHotelWelcomeNoteActor` | Leitor `DocumentReader` do Livro de Hóspedes com o texto cânone |
| Noite/energia | `UHotelGameInstance` (noite 1..7 em memória) | `NightManager`, `PowerSystem`, `LuciditySystem` como fontes únicas |
| Save | Não existia | `SaveSystem` com `savegame.dat` atômico, autosave e sanitize |
| Áudio | Não existia | `AudioManager` + 9 WAV próprios |
| Interface | Prompts de debug | Título, Configurações, Sobre, HUD, modais e leitor de documentos — legíveis em celular |
| Tamanho do APK | — | ~8,6 MB (v0.1.0-alpha), 100% offline |

## 4. O que mudou de fato no jogo (v0.2.0 Alpha)

A v0.2.0 Alpha nativa já entrega mais do que a Fase 1 da Unreal: além de título/escritório,
inclui configurações persistentes (volumes, sensibilidade do arrasto, efeitos e tela acesa),
feedback de toque, animação de modais, leitor reutilizável de documentos (Livro de Hóspedes e
histórico do telefone), áudio, save/load com sanitize, tela “Sobre” com o cânone e os dossiês, e
um autotest automático de 70 verificações. Em compensação, a movimentação em primeira pessoa 3D da versão Unreal
foi substituída, por ora, por um panorama 2D com pan — decisão coerente com o formato de
recepção/escritório fixo do jogo (estilo “point-and-click” de escritório) e com a meta de
celular. Um modo de movimentação mais rico poderá ser adicionado nas próximas versões sem
quebrar o cânone nem os sistemas já criados.

Os quatro antagonistas e os sistemas de câmeras, energia, lucidez, relógio e noite existem como
**contratos e estado inicial** (uma única fonte de verdade, API e enums de estado), prontos
para receber a lógica nas versões v0.3.0 a v0.6.0, conforme o roadmap.

## 5. Regras para não repetir a mistura

1. Nada de código, assets ou configurações da Unreal nesta branch.
2. A `main` não é alterada nem apagada por causa desta branch.
3. Documentos de cânone (`HISTORIA.md`, `PERSONAGENS.md`) são a referência única; qualquer
   detalhe novo de história entra primeiro neles.
4. Releases só com APK real validado; sem tags ou Releases “de fachada”.
