<p align="center">
  <img src="docs/images/logo.png" alt="Logo do Hotel Véspera" width="190">
</p>

<h1 align="center">HOTEL VÉSPERA</h1>
<p align="center"><strong>Terror psicológico e sobrevivência em primeira pessoa · 1998</strong></p>
<p align="center">
  <a href="CHANGELOG.md"><img alt="Versão" src="https://img.shields.io/badge/vers%C3%A3o-v0.1.0%20Alpha%20(em%20prepara%C3%A7%C3%A3o)-7a1f2b?style=for-the-badge"></a>
  <a href="docs/FASE_1.md"><img alt="Fase" src="https://img.shields.io/badge/fase-1%20%C2%B7%20Prepara%C3%A7%C3%A3o-4a2d1a?style=for-the-badge"></a>
  <a href="https://www.unrealengine.com/"><img alt="Unreal Engine" src="https://img.shields.io/badge/Unreal%20Engine-5.4.4-c9a45c?style=for-the-badge"></a>
  <a href="docs/ANDROID.md"><img alt="Android" src="https://img.shields.io/badge/Android-APK%20pendente-3a3a3a?style=for-the-badge"></a>
</p>

![Banner ilustrativo do Hotel Véspera — arte conceitual original, não é captura de tela](docs/images/banner.png)

> **Banner ilustrativo.** A imagem acima é arte conceitual original (identidade visual do projeto), **não** uma captura de tela do jogo. Ainda não existem capturas reais porque o projeto **ainda não foi compilado nem executado** — veja [Status real](#-status-real-desta-entrega).

---

## 📌 Status real desta entrega

| Item | Situação |
|---|---|
| Código C++ da Fase 1 (UE 5.4.4) | ✅ Escrito e auditado estaticamente (2 revisões independentes + verificação contra a API real da engine) |
| Configuração Android + toque | ✅ Configurada no projeto (build settings, empacotamento, mapeamentos, toque para interagir) — **não compilada** |
| Compilação real (UHT/UBT/Visual Studio) | ❌ **Não realizada**: o ambiente de desenvolvimento usado até aqui é Linux/Android, **sem Unreal Engine 5.4.4, Visual Studio 2022 ou Android SDK/NDK da UE** |
| Teste em dispositivo/emulador | ❌ Não realizado (nenhum dispositivo conectado e não há APK) |
| **APK Android** | ❌ **Ainda não gerado.** Nenhum APK, Release ou checksum fictício foi publicado |
| Capturas de tela / GIFs reais | ❌ Não existem ainda (dependem de um build executado) |
| Imagens conceituais e identidade visual | ✅ Originais, geradas por script local (`tools/art/generate_art.py`) e **rotuladas como arte conceitual** |
| Repositório GitHub | ✅ Público: `oslikgt-star/hotel-vespera` |
| Release `v0.1.0-alpha` | ⏳ **Não criada** (decisão do projeto: só publicar Release com APK real). Notas preparadas em [`docs/releases/v0.1.0-alpha.md`](docs/releases/v0.1.0-alpha.md) |
| Fase 2 | 🚫 Não iniciada — a ordem obrigatória é validar a Fase 1 primeiro |

**Resumo honesto:** o que existe hoje é o projeto C++ da Fase 1, completo em código, documentado, com configuração Android e identidade visual. Para existir o APK real, é preciso abrir o projeto no **Windows com Unreal Engine 5.4.4 + Visual Studio 2022 + Android Studio (toolchain da UE)** e seguir o passo a passo de [`docs/ANDROID.md`](docs/ANDROID.md). Os comandos, versões e critérios de aceite estão documentados lá; nada aqui foi “compilado por suposição”.

---

## 📖 Índice

1. [Logo e banner](#-logo-e-banner)
2. [Nome](#-nome)
3. [Descrição oficial](#-descrição-oficial)
4. [História](#-história)
5. [Personagens](#-personagens)
6. [Imagens e capturas](#-imagens-e-capturas)
7. [Mecânicas](#-mecânicas)
8. [Noites](#-noites)
9. [Finais](#-finais)
10. [Tecnologias](#-tecnologias)
11. [Desenvolvimento em C++](#-desenvolvimento-em-c)
12. [Unreal Engine 5.4.4](#-unreal-engine-544)
13. [Android](#-android)
14. [Como baixar o APK](#-como-baixar-o-apk)
15. [Como instalar](#-como-instalar)
16. [Requisitos mínimos](#-requisitos-mínimos)
17. [Histórico de versões](#-histórico-de-versões)
18. [Versão mais recente](#-versão-mais-recente)
19. [Roadmap](#-roadmap)
20. [Créditos](#-créditos)

---

## 🎨 Logo e banner

<p align="center">
  <img src="docs/images/logo.png" alt="Logo: emblema de fechadura art-déco com o nome Hotel Véspera" width="260">
</p>

- **Logo oficial (ilustrativo):** `docs/images/logo.png` — emblema de fechadura em estilo art-déco, paleta vinho, dourado envelhecido, preto, bege e marrom.
- **Banner:** `docs/images/banner.png` — peça de apresentação do repositório.
- **Social preview:** `docs/images/social_preview.png` — imagem de compartilhamento (1280 × 640). Para exibi-la no cartão de compartilhamento do GitHub, carregue o arquivo em **Settings → Social preview** do repositório; o GitHub não permite esse envio por API.
- Todos são **arte gráfica original** produzida por script (Pillow), sem imagens de terceiros. Não são capturas do jogo.

## 🏨 Nome

**HOTEL VÉSPERA** (nome do projeto Unreal: `HotelVespera`; pacote Android: `com.hotelvespera.game`).

## 📜 Descrição oficial

> Hotel Véspera é um jogo independente de terror psicológico e sobrevivência. Explore um hotel abandonado, sobreviva a entidades misteriosas, investigue acontecimentos de 1979 e descubra os segredos do Projeto Véspera.

## 📚 História

*(Resumo fiel à bíblia do projeto; detalhes narrativos serão revelados nas fases de História.)*

- **1924** — O **Hotel Véspera** é inaugurado por **Augusto Valença**.
- **1979** — O hotel é fechado. A versão oficial: “problemas estruturais”.
- **Projeto Véspera** — Uma central subterrânea com um sistema experimental que registrava hábitos, conversas, comportamentos e preferências dos hóspedes para oferecer atendimento automatizado e personalizado. Augusto tinha uma obsessão por **preservar memórias e padrões** dos hóspedes.
- **1998** — O jogador volta ao hotel, agora abandonado. Apesar do fechamento, **os equipamentos continuam funcionando**.
- **Tom** — Sobrenatural **ambíguo**: o jogo nunca confirma explicitamente o sobrenatural na lógica ou na interface.
- **Mistérios** — A Noite 7 secreta “QUARTO 013”, o botão do 13º andar, a ligação de 1979, gravações, o livro de hóspedes e o arquivo subterrâneo.

**O que existe em jogo hoje (Fase 1):** apenas a recepção provisória e o bilhete de boas-vindas — *“Bem-vindo de volta, senhor. Seu quarto continua reservado.”* Todo o restante da história ainda **não** foi implementado. Documento completo: [`docs/HISTORIA.md`](docs/HISTORIA.md).

## 👥 Personagens

| Personagem | Papel | Estado no jogo |
|---|---|---|
| **O jogador** | Encarregado da recepção na noite de 1998; sua história é aprofundada na Fase 5 | ✅ Cápsula em primeira pessoa (sem modelo visível) |
| **Elias** | Recepcionista · sino do balcão · sofre interferência quando encarado | 🕓 Planejado — Fase 3 (ainda não existe) |
| **Helena** | Camareira · carrinho · portão de manutenção / corredor de serviço | 🕓 Planejado — Fase 3 (ainda não existe) |
| **Artur** | Criança · elevador · 13º andar · reiniciar o painel | 🕓 Planejado — Fase 3 (ainda não existe) |
| **Hóspede** | Homem de terno antigo · tenta convencer o jogador a abandonar a recepção | 🕓 Planejado — Fase 3 (ainda não existe) |
| **Augusto Valença** | Fundador do hotel (1924), obcecado por preservar memórias e padrões | 🕓 Presença histórica / narrativa — Fase 5 |

Ficha completa em [`docs/PERSONAGENS.md`](docs/PERSONAGENS.md).

**Arte conceitual (ilustração, não são modelos nem capturas do jogo):**

![Silhuetas conceituais de Elias, Helena, Artur e Hóspede — personagens planejados para fases futuras](docs/images/conceituais/personagens_conceitual.png)

## 🖼️ Imagens e capturas

| Tipo | Onde está | Observação |
|---|---|---|
| Logo, banner e social preview | `docs/images/` | Identidade visual original (ilustração) |
| Ilustrações conceituais | `docs/images/conceituais/` | **Arte conceitual**, rotulada como tal em cada imagem |
| **Capturas de tela reais** | `docs/images/capturas/` (vazia) | ⚠️ **Nenhuma captura real ainda** — dependem de build executado |
| **GIFs de gameplay** | — | ⚠️ Ainda não existem |

Regras do projeto, registradas em [`docs/CAPTURAS_DE_TELA.md`](docs/CAPTURAS_DE_TELA.md) e [`docs/IMAGENS_CONCEITUAIS.md`](docs/IMAGENS_CONCEITUAIS.md):

- **Nunca** apresentar arte conceitual como se fosse captura de tela real; todas as ilustrações trazem rótulo no rodapé e são descritas como conceituais no README e nos docs.
- Capturas reais só serão adicionadas depois de executar o jogo (PIE no Windows e/ou APK em dispositivo), com legenda dizendo a origem.
- Os GIFs de gameplay seguirão a mesma regra.

**Ilustração conceitual da recepção** *(não é captura de tela)*:

![Ilustração conceitual da recepção do Hotel Véspera com balcão, tapete vinho e luminárias](docs/images/conceituais/recepcao_conceitual.png)

## ⚙️ Mecânicas

### Implementado no código (Fase 1)

- **Primeira pessoa:** câmera na altura dos olhos, cápsula 42 × 96 cm, velocidade de caminhada 360 cm/s, pulo com velocidade Z de 380 cm/s.
- **Controles no PC:** `W/A/S/D` mover, mouse olhar, `Espaço` pular, `E` interagir.
- **Controles no Android (configurados, não testados em aparelho):** joystick virtual esquerdo move, joystick virtual direito olha, botão/face mapeado interage e **um toque curto fora das áreas dos joysticks** dispara a interação; o prompt mostra “Toque para interagir: …”. Requer o asset padrão do motor `/Engine/MobileResources/HUD/DefaultVirtualJoysticks` (carregado via `DefaultInput.ini`).
- **Interação:** `UHotelInteractionComponent` faz line trace por `ECC_Visibility` a cada 0,1 s (timer, sem Tick por frame) a partir da câmera, alcance padrão de 300 cm; detecta atores que implementam `IHotelInteractable`; exibe o prompt e chama `Interact`.
- **Bilhete de boas-vindas:** ao interagir, mostra na tela (mensagem de debug) e no log a frase *“Bem-vindo de volta, senhor. Seu quarto continua reservado.”* com a noite atual.
- **Recepção provisória 100% em C++:** sala fechada de 18 m × 12 m × 4 m com piso, quatro paredes, teto, vigas, pilastras, porta simbólica, balcão, prateleiras/livros, sino, tapete e iluminação — tudo com formas básicas do motor (`/Engine/BasicShapes`), com colisão.
- **Iluminação:** 4 luzes em lúmens — `PointLightLobbyCenter` (1800 lm, sombra), `PointLightCounterFill` (1400 lm, sombra), `SpotLightWelcomeNote` (2600 lm, sombra) e `PointLightEntrance` (900 lm, sem sombra).
- **Estado de sessão:** `UHotelGameInstance` guarda a noite atual em memória, limitada a 1..7 (`AdvanceNight` para no topo; `ResetSession` volta a 1).
- **Sem salvamento ainda:** o estado é só em memória, como previsto para a Fase 1 (save/load pertence à Fase 6).

### Planejado (NÃO implementado)

- **Fase 2 — Mecânicas básicas:** relógio da noite (00h–06h), energia por equipamento, câmeras de segurança com interferência, HUD, portão de manutenção, telefone e base do painel do elevador.
- **Fase 3 — IA:** `AHotelEnemyBase` + Elias, Helena, Artur e Hóspede, com dificuldade e integração do elevador/13º andar.
- **Fase 4 — Terror psicológico:** sistema de lucidez, ilusões com pistas, interferências, eventos controlados e áudio dinâmico.
- **Fase 5 — História:** gravações, livro de hóspedes, documentos, segredos, 7 noites, 5 finais, botão 13, ligação de 1979 e arquivo subterrâneo.
- **Fase 6 — Finalização:** menus, save/load, configurações, áudio, animações, assets definitivos, otimização, QA e builds.

Detalhamento por sistema em [`docs/SISTEMAS.md`](docs/SISTEMAS.md).

## 🌙 Noites

- Estrutura narrativa oficial: **6 noites + Noite 7 secreta “QUARTO 013”**, desbloqueada após as 6 noites e os segredos.
- **No código da Fase 1:** existe apenas o estado `CurrentNight` em memória, com intervalo 1..7. **Não há relógio, loop de noite, objetivos, desbloqueio da Noite 7 nem progressão** — a Noite 7 é apenas o teto numérico até a Fase 5.
- Planejamento de progressão por versão: [`ROADMAP.md`](ROADMAP.md).

## 🎭 Finais

O projeto tem **5 finais** planejados:

1. **A Última Reserva**
2. **O Novo Gerente**
3. **Check-out**
4. **Quarto 013**
5. **O Primeiro Hóspede**

**Estado real:** nenhum final está implementado. Os nomes são a referência da bíblia para a Fase 5; as condições e o conteúdo de cada final serão definidos e documentados junto com o sistema narrativo, sem antecipar detalhes que ainda não fazem parte do cânone.

## 🧰 Tecnologias

- **Linguagem:** C++ (padrão de C++ do Unreal Engine 5.4.4), com Unreal Header Tool (UHT) e Unreal Build Tool (UBT).
- **Engine:** Unreal Engine **5.4.4** (sem plugins de terceiros).
- **Módulo runtime:** `HotelVespera` — dependências `Core`, `CoreUObject`, `Engine`, `InputCore`.
- **Configuração:** `Config/DefaultEngine.ini`, `DefaultGame.ini`, `DefaultInput.ini`.
- **Render/estrutura:** apenas conteúdo do motor (`/Engine/Maps/Entry` e `/Engine/BasicShapes`), sem `.uasset`/`.umap` binários na Fase 1.
- **Input:** mapeamentos clássicos (teclado/mouse), gamepad e joysticks virtuais de toque.
- **Arte conceitual:** script Python + Pillow (`tools/art/generate_art.py`), sem imagens de terceiros.
- **Plataformas-alvo:** Windows (desenvolvimento/execução) e **Android** (alvo do APK; toolchain oficial da UE 5.4.4 — ver [`docs/ANDROID.md`](docs/ANDROID.md)).

## 💻 Desenvolvimento em C++

Estrutura real do módulo (Fase 1):

```
HOTEL_VESPERA/
├── HotelVespera.uproject
├── Config/
│   ├── DefaultEngine.ini
│   ├── DefaultGame.ini
│   └── DefaultInput.ini
├── Content/                       (pastas reservadas, sem assets ainda)
├── Source/
│   ├── HotelVespera.Target.cs
│   ├── HotelVesperaEditor.Target.cs
│   └── HotelVespera/
│       ├── HotelVespera.Build.cs
│       ├── HotelVespera.h/.cpp
│       ├── Core/
│       │   ├── HotelGameInstance.h/.cpp
│       │   └── HotelGameMode.h/.cpp
│       ├── Player/
│       │   ├── HotelInteractable.h
│       │   ├── HotelInteractionComponent.h/.cpp
│       │   └── HotelPlayerCharacter.h/.cpp
│       └── World/
│           ├── HotelReceptionPlaceholder.h/.cpp
│           └── HotelWelcomeNoteActor.h/.cpp
├── docs/
└── tools/art/generate_art.py
```

| Classe / Interface | Arquivo | Responsabilidade |
|---|---|---|
| `UHotelGameInstance` | `Core/HotelGameInstance` | Estado de sessão: noite atual (1..7) |
| `AHotelGameMode` | `Core/HotelGameMode` | Define o pawn, cria a recepção e o `PlayerStart` (`HotelVesperaStart`) em `(-320, 0, 100)` |
| `AHotelPlayerCharacter` | `Player/HotelPlayerCharacter` | Personagem em primeira pessoa, câmera, movimento, interação e toque |
| `UHotelInteractable` / `IHotelInteractable` | `Player/HotelInteractable` | Interface `UINTERFACE` + `I` com `Interact` e `GetInteractionText` (`BlueprintNativeEvent`), chamadas via `Execute_*` gerados pelo UHT |
| `UHotelInteractionComponent` | `Player/HotelInteractionComponent` | Timer de 0,1 s, line trace, prompt e `TryInteract` |
| `AHotelReceptionPlaceholder` | `World/HotelReceptionPlaceholder` | Monta a recepção provisória em C++ (idempotente) |
| `AHotelWelcomeNoteActor` | `World/HotelWelcomeNoteActor` | Bilhete interativo; implementa `IHotelInteractable` |

Detalhes de arquitetura, fluxo e decisões: [`docs/ARQUITETURA.md`](docs/ARQUITETURA.md). Auditoria da Fase 1: [`docs/AUDITORIA_FASE_1.md`](docs/AUDITORIA_FASE_1.md).

Padrões seguidos no código:

- Lógica de jogo em C++; Blueprints apenas para apresentação quando houver assets (fases futuras).
- `Source/` 100% ASCII (sem acentos), `.generated.h` sempre o último include dos headers refletidos.
- Interface no padrão Unreal: `UINTERFACE` + classe `I...` com `GENERATED_BODY()`, funções `BlueprintNativeEvent` e implementação `_Implementation` nos atores.
- Sem `Tick` por frame nos atores/componentes de gameplay da Fase 1 (movimento pelo `CharacterMovementComponent`; interação por timer de 0,1 s).

## 🎮 Unreal Engine 5.4.4

- `HotelVespera.uproject`: `"EngineAssociation": "5.4"`.
- Targets com `BuildSettingsVersion.V5` e `EngineIncludeOrderVersion.Unreal5_4`.
- Mapa padrão: `/Engine/Maps/Entry` (mapa embutido do motor, sem `.umap` customizado).
- GameMode e GameInstance padrão definidos em `DefaultEngine.ini`:
  `GlobalDefaultGameMode=/Script/HotelVespera.HotelGameMode` e `GameInstanceClass=/Script/HotelVespera.HotelGameInstance`.
- **Plano de atualização da engine:** manter 5.4.4 na Fase 1. Uma futura atualização (por exemplo, para suportar target SDK 35 exigido pela Google Play desde agosto de 2025) será avaliada e registrada no CHANGELOG antes de acontecer — não é feita silenciosamente.

## 🤖 Android

Configuração já presente no projeto:

| Configuração | Valor | Onde |
|---|---|---|
| Package name | `com.hotelvespera.game` | `Config/DefaultEngine.ini` |
| Nome exibido | `Hotel Vespera` | `[/Script/AndroidRuntimeSettings.AndroidRuntimeSettings]` |
| `StoreVersion` | `1` | idem |
| SDK mínimo (dispositivo) | API 26 (Android 8.0) | idem |
| SDK alvo | API 34 (Android 14) | idem |
| Orientação | `SensorLandscape` (paisagem) | idem |
| ABI | `arm64` (`bBuildForArm64=True`) | idem |
| Dados no APK | `bPackageDataInsideApk=True` (sem OBB) | idem |
| App Bundle | `bEnableBundle=False` (APK direto) | idem |
| Empacotamento | `PPBC_Development`, mapa `/Engine/Maps/Entry` | `Config/DefaultGame.ini` |
| Toque | Joysticks virtuais do motor + toque para interagir | `Config/DefaultInput.ini` + código |

Toolchain oficial indicada pela Epic para a **UE 5.4.4** (documentação “Android Development Requirements”, versão 5.4):

- **Android Studio** Flamingo 2022.2.1 Patch 2 (24/05/2023)
- **Android SDK** 34 (recomendado e mínimo para compilação na UE 5.4.4)
- **NDK** r25b
- **Build-tools** 34.0.0
- **Java runtime** OpenJDK 17.0.6
- Dispositivo: Android 8 ou superior, CPU Arm 64 bits, GPU compatível com OpenGL ES 3.2 ou Vulkan 1.1 (Android 10+)

⚠️ **Aviso importante sobre a Google Play:** desde 31/08/2025 a Play Store exige target SDK 35 para novos apps e atualizações; segundo a Epic, isso requer UE 5.7 ou mais recente. A build da Fase 1 com UE 5.4.4 tem alvo 34 e serve para **instalação direta do APK (sideload)**, não para publicação na Play Store como está. Isso será tratado no roadmap (versão v0.9.0 Beta / v1.0.0).

📖 **Guia completo de compilação, assinatura, instalação e teste do APK:** [`docs/ANDROID.md`](docs/ANDROID.md). O projeto **não foi compilado** ainda; o guia traz os passos reais e um checklist de aceite.

## ⬇️ Como baixar o APK

> **Estado atual: APK ainda não disponível.** Não existe nenhum APK real gerado até o momento — por isso **nenhuma Release foi publicada** e nenhum link de download de APK é oferecido aqui. Publicar um APK fictício ou marcar uma Release “Latest” sem build real seria enganoso.

Quando o APK real for gerado (ver [`docs/ANDROID.md`](docs/ANDROID.md)) e validado, ele será publicado na página de Releases:

- **Releases:** https://github.com/oslikgt-star/hotel-vespera/releases
- **Arquivo previsto:** `HOTEL_VESPERA_v0.1.0.apk` (anexo da Release `HOTEL VÉSPERA v0.1.0 Alpha`)
- **Integridade:** SHA-256 do APK será publicado no corpo da Release e conferido com `sha256sum`/`certutil -hashfile` antes da instalação
- **APKs não entram no histórico Git**: são anexos das Releases

## 📲 Como instalar

> Ainda não há APK para instalar. Quando a Release `v0.1.0-alpha` for publicada, o procedimento será:

1. Baixar o APK (`HOTEL_VESPERA_v0.1.0.apk`) na página de Releases.
2. Conferir o SHA-256 publicado na Release.
3. No Android, permitir a instalação de apps da fonte usada (navegador/gerenciador de arquivos) ou instalar via PC com `adb install -r HOTEL_VESPERA_v0.1.0.apk`.
4. Abrir o app **Hotel Vespera** (ícone/identidade visual ainda será definido; na build inicial pode aparecer o ícone padrão da engine).
5. **Controles esperados:** paisagem; joystick esquerdo move, joystick direito olha; toque curto fora dos joysticks (ou botão de gamepad) interage quando o prompt aparecer.

## 📱 Requisitos mínimos

### Para jogar (Android — requisitos oficiais da UE 5.4.4)

| Requisito | Mínimo |
|---|---|
| Sistema | Android 8.0 (API 26) ou superior |
| CPU | Arm 64 bits (arm64-v8a) |
| GPU | OpenGL ES 3.2 **ou** Vulkan 1.1 (Android 10+ com drivers compatíveis); séries documentadas pela Epic: Mali T8xx/G68/G71/G72/G76/G77/G78/G7xx, Adreno 5xx/6xx/7xx, PowerVR GM9xxx, Samsung Xclipse 9xx |
| Armazenamento / RAM | **A confirmar em teste real** (estimativa depende do tamanho do APK e dos assets; a Fase 1 não tem assets pesados) |
| Gráficos | Sensível ao desempenho: 3 luzes dinâmicas com sombra na Fase 1; verificação de FPS em aparelho real está no checklist |

> Os requisitos de GPU/API vêm da documentação oficial de requisitos Android da Epic para a UE 5.4.4. Ainda **não** houve teste em dispositivo real; o desempenho pode exigir ajustes (ver “problemas conhecidos” no CHANGELOG).

### Para desenvolver/compilar (Windows)

| Requisito | Versão |
|---|---|
| Sistema | Windows 10/11 64 bits |
| Engine | Unreal Engine 5.4.4 (Epic Games Launcher) |
| IDE C++ | Visual Studio 2022 com workloads “Desenvolvimento para desktop com C++” e “Desenvolvimento de jogos com C++” (MSVC v143, Windows SDK) |
| Android (para APK) | Android Studio Flamingo 2022.2.1 Patch 2, SDK 34, NDK r25b, build-tools 34.0.0, OpenJDK 17.0.6 |
| Dispositivo de teste | Android 8+ arm64 com depuração USB ativada (ou emulador x86_64, que exigiria configuração extra na UE) |

## 🕰️ Histórico de versões

O projeto adota versionamento semântico com sufixos Alpha/Beta. **Todas as versões abaixo de v0.1.0 até v1.0.0 são planejadas**; apenas a v0.1.0 Alpha tem código escrito (em preparação, sem compilação/APK). Detalhes completos em [`CHANGELOG.md`](CHANGELOG.md).

| Versão | Nome | Data | Estado | APK |
|---|---|---|---|---|
| **v0.1.0 Alpha** | Estrutura inicial funcional (Fase 1 — Preparação) | A definir (aguardando compilação/validação) | 🟡 Em preparação — código, docs e identidade visual prontos; sem build | ❌ Pendente |
| v0.2.0 Alpha | Movimentação e interações | A definir | ⚪ Planejada | ❌ |
| v0.3.0 Alpha | Câmeras e energia | A definir | ⚪ Planejada | ❌ |
| v0.4.0 Alpha | Primeiro antagonista | A definir | ⚪ Planejada | ❌ |
| v0.5.0 Alpha | Lucidez | A definir | ⚪ Planejada | ❌ |
| v0.6.0 Alpha | História e gravações | A definir | ⚪ Planejada | ❌ |
| v0.7.0 Beta | Noites e progressão | A definir | ⚪ Planejada | ❌ |
| v0.8.0 Beta | Segredos e finais | A definir | ⚪ Planejada | ❌ |
| v0.9.0 Beta | Otimização Android | A definir | ⚪ Planejada | ❌ |
| v1.0.0 | Lançamento | A definir | ⚪ Planejada | ❌ |

**Regra de ouro:** versões antigas nunca são apagadas; cada versão publicada terá número, nome, data, descrição, novidades, correções, problemas conhecidos e APK (quando disponível), com SHA-256 e Release própria.

## 📦 Versão mais recente

- **Versão em desenvolvimento:** `v0.1.0 Alpha` — Fase 1 (Preparação).
- **Última versão publicada / Latest Release:** **nenhuma**. Nenhuma Release foi criada e a tag `v0.1.0-alpha` ainda **não** foi marcada (decisão registrada: publicar Release somente com APK real e validado).
- Notas preparadas (não publicadas): [`docs/releases/v0.1.0-alpha.md`](docs/releases/v0.1.0-alpha.md).

## 🗺️ Roadmap

| Versão | Foco | Fase(s) da bíblia |
|---|---|---|
| v0.1.0 Alpha | Estrutura C++, recepção, personagem FPS, interação, bilhete, estado de noite 1..7, config Android | Fase 1 |
| v0.2.0 Alpha | Movimentação e interações refinadas (feedback, UI básica, objetos interativos) | Fase 1 → 2 |
| v0.3.0 Alpha | Câmeras de segurança, energia, relógio, portão, telefone, base do elevador | Fase 2 |
| v0.4.0 Alpha | Primeiro antagonista (base `AHotelEnemyBase` + primeiro comportamento) | Fase 3 |
| v0.5.0 Alpha | Lucidez: ilusões com pistas, interferências, eventos controlados, áudio dinâmico | Fase 4 |
| v0.6.0 Alpha | História: gravações, livro de hóspedes, documentos, arquivo subterrâneo | Fase 5 |
| v0.7.0 Beta | Noites jogáveis (00h–06h) e progressão; Noite 7 “QUARTO 013” | Fase 5 |
| v0.8.0 Beta | Segredos e os 5 finais | Fase 5 |
| v0.9.0 Beta | Otimização Android, QA, acessibilidade, build de distribuição | Fase 6 |
| v1.0.0 | Lançamento estável | Fase 6 |

Os nomes/focos seguem exatamente a numeração planejada do projeto; a distribuição das atividades por fase é uma indicação de trabalho e será ajustada com registro no CHANGELOG. Roadmap detalhado (critérios de saída por versão): [`ROADMAP.md`](ROADMAP.md).

## 🤝 Créditos

- **Criação, história, direção e desenvolvimento:** projeto independente **HOTEL VÉSPERA** (mantido em `oslikgt-star/hotel-vespera`).
- **Engine:** Unreal Engine 5.4.4 — Epic Games. *Unreal Engine é marca da Epic Games; este projeto é independente e não é afiliado, patrocinado ou endossado pela Epic Games.*
- **Arte conceitual e identidade visual:** originais, geradas por script Python/Pillow do próprio projeto (`tools/art/generate_art.py`). Fontes usadas apenas nas ilustrações: Noto Serif (Google, SIL Open Font License) e Open Sans (Google, SIL Open Font License).
- **Ícones/badges:** shields.io (somente no README).
- **Contribuições:** projeto proprietário; ver [`CONTRIBUTING.md`](CONTRIBUTING.md), [`SECURITY.md`](SECURITY.md), [`CODE_OF_CONDUCT.md`](CODE_OF_CONDUCT.md) e [`LICENSE`](LICENSE).

---

## 📄 Licença

**Proprietária — todos os direitos reservados.** Ver [`LICENSE`](LICENSE). O código-fonte está público para transparência, portfólio e acompanhamento do desenvolvimento; não é permitido copiar, modificar, distribuir ou usar comercialmente sem autorização por escrito do titular. A engine Unreal Engine continua regida pela licença da Epic Games.

## 📚 Documentação do projeto

| Documento | Conteúdo |
|---|---|
| [`docs/ARQUITETURA.md`](docs/ARQUITETURA.md) | Arquitetura técnica, módulo, classes, fluxo e decisões |
| [`docs/FASE_1.md`](docs/FASE_1.md) | Escopo e estado real da Fase 1 |
| [`docs/AUDITORIA_FASE_1.md`](docs/AUDITORIA_FASE_1.md) | Auditoria completa da Fase 1 (método, achados, evidências, pendências) |
| [`docs/ANDROID.md`](docs/ANDROID.md) | Guia real de compilação do APK, toolchain UE 5.4.4, assinatura, instalação, testes e limitações |
| [`docs/HISTORIA.md`](docs/HISTORIA.md) | Bíblia da história |
| [`docs/PERSONAGENS.md`](docs/PERSONAGENS.md) | Personagens |
| [`docs/SISTEMAS.md`](docs/SISTEMAS.md) | Sistemas implementados e planejados |
| [`docs/CAPTURAS_DE_TELA.md`](docs/CAPTURAS_DE_TELA.md) | Política e plano de capturas reais |
| [`docs/IMAGENS_CONCEITUAIS.md`](docs/IMAGENS_CONCEITUAIS.md) | Descrição das artes conceituais |
| [`docs/HISTORICO_DE_DESENVOLVIMENTO.md`](docs/HISTORICO_DE_DESENVOLVIMENTO.md) | Linha do tempo do desenvolvimento |
| [`docs/releases/v0.1.0-alpha.md`](docs/releases/v0.1.0-alpha.md) | Notas preparadas da Release v0.1.0 Alpha (não publicada) |
| [`CHANGELOG.md`](CHANGELOG.md) | Versões, mudanças, correções e problemas conhecidos |
| [`ROADMAP.md`](ROADMAP.md) | Planejamento das 10 versões |
