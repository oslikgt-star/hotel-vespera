# Testes e validação — v0.2.0 Alpha

Este documento registra **somente o que foi executado**. Onde algo não foi testado, está dito
explicitamente. A validação da v0.1.0-alpha está preservada em
[`docs/releases/v0.1.0-alpha.md`](releases/v0.1.0-alpha.md).

## 1. Autotest embutido (`--autotest=<dir>`)

O jogo percorre sozinho o fluxo principal usando eventos de ponteiro e teclado reais
(`pointerDown`/`pointerMove`/`pointerUp` sintéticos, `autoClick`, `autoDragSlider`,
`autoDragReader`, `autoKey`), sem atalhos internos para os botões. Uso:

```bash
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy ./build/desktop/hotel_vespera \
  --autotest=/tmp/hotel-autotest --save-dir=/tmp/hotel-autotest/save
```

- Cria a pasta de saída e as subpastas `save/` e `save-tests/` (isoladas para as sondas de
  `SaveSystem`).
- Grava 16 capturas BMP em cada etapa-chave, convertidas sem retoques para
  `docs/images/capturas/*.png` (ver [`CAPTURAS.md`](CAPTURAS.md)).
- Ao final imprime `HOTEL: AUTOTEST OK (16 capturas)` e retorna código 0.

### Checagens (70)

| Grupo | # | Verificações | O que prova |
|---|---|---|---|
| Título e configurações | 1–10 | tela-titulo inicial; configuracoes aberta; sliders volume geral/ambiente/**arrasto**; valores aplicados; sensibilidade no `Player`; toggle vinheta; toggle manter tela acesa; efeitos independentes | Novos controles aplicados na hora, precedência de “Baixo” e independência dos toggles |
| Persistência e padrões | 11–20 | save recarregado por instância separada de `SaveSystem`; novas chaves gravadas; opções restauradas do disco; qualidade Baixo/Alto; restaurar padrões (campos novos); título após configurações | `savegame.dat` mantém `HOTEL_VESPERA_SAVE 1` e persiste `dragSensitivity`, `vignette`, `grain`, `keepAwake` |
| Sobre e escritório | 21–32 | Sobre e retorno; escritório aberto; save criado; `keepAwake` ativo; hotspot visível; **hover**, **pressed no down sem abrir modal**, **pointer-up fora não aciona**; pan por arrasto e botão; sensibilidade altera o pan efetivo | Feedback real de ponteiro e multiplicador do arrasto sobre o pan/inércia |
| Leitor · Telefone | 33–41 | modal aberto com animação em curso; animação concluída (≥0,999); 4 entradas; “Anterior” desabilitado na 1ª; botão → página 2; arrasto → página 3; teclado ←/→; `Escape` fecha e animação conclui | `DocumentReader` e histórico só com texto da v0.1; fechamento por teclado |
| Leitor · Livro e modais | 42–51 | livro aberto; 2 páginas; “Próxima” desabilitado na última; arrasto volta à 1ª; fechamento por botão; monitor; Menu do plantão (abrir/fechar); `Escape` abre/fecha o Menu | Navegação e fechamento dos modais por botão, arrasto e teclado |
| `keepAwake` e retomada | 52–59 | desligar/liberar, religar/reaplicar no escritório; voltar ao título; limpo fora do escritório; progresso salvo; Continuar reabre e reaplica; finaliza no título | Estado de tela acesa restrito ao escritório e reaplicado ao reentrar |
| SaveSystem (isolado) | 60–70 | fixture v0.1 sem chaves novas; retrocompatibilidade com padrões; cabeçalho corrompido rejeitado; truncado aceita campos válidos; fora de limite sanitiza todos os clamps | Sem regressão de saves antigos e tratamento seguro de arquivos inválidos |

### Resultado da última execução (2026-12-28)

- Build desktop: **17/17 alvos** OK (`build=0`), em `/tmp/opencode/build-desktop-v020`
  (`cmake -S . -B /tmp/opencode/build-desktop-v020 -G Ninja -DCMAKE_BUILD_TYPE=Release`
  com flags de host Alpine/musl documentadas em `docs/ANDROID.md`).
- Autotest: **exit 0**, `AUTOTEST OK (16 capturas)`, **70/70** verificações aprovadas,
  0 falhas, 16 BMPs gerados em `/tmp/opencode/autotest-v020`.
- Save final de `/tmp/opencode/autotest-v020/save/savegame.dat`:

  ```text
  HOTEL_VESPERA_SAVE 1
  master=80
  ambience=70
  sfx=80
  quality=1
  fullscreen=0
  dragSensitivity=100
  vignette=1
  grain=1
  keepAwake=1
  hasProgress=1
  currentNight=1
  shiftsStarted=1
  officePan=320
  lastSaved=2026-12-28 18:11:39
  END
  ```

- Capturas convertidas de BMP para PNG com Pillow (o jogo grava BMP via SDL;
  `docs/images/capturas/*.png` são a conversão fiel sem edição).

## 2. Build nativo Android (ARM64)

| Etapa | Resultado |
|---|---|
| `ANDROID_NDK_HOME=/root/android-tools/android-ndk-r30 bash scripts/build-native-android.sh --out "$PWD/build/android-native" --build-dir /tmp/opencode/build-android-arm64 --clean --jobs 2` | exit 0; 280/280 alvos; `libSDL2.so` (1.728.096 bytes) e `libmain.so` (4.788.432 bytes) ARM64 gerados e organizados com assets |
| `readelf -d libmain.so` | `NEEDED libSDL2.so, libm.so, libdl.so, libc.so`; `SONAME libmain.so`; sem RPATH/RUNPATH |
| `readelf -d libSDL2.so` | `NEEDED libm, libOpenSLES, libdl, liblog, libandroid, libGLESv1_CM, libGLESv2, libc`; `SONAME libSDL2.so`; sem RPATH/RUNPATH |
| `readelf -h libmain.so` | ELF64, AArch64, shared object |
| `nm -D libmain.so` | `T SDL_main` presente |
| `readelf -lW` | `LOAD` alinhados em `0x4000` (16 KB) |

## 3. APK (Gradle / Android)

| Etapa | Resultado |
|---|---|
| `gradle --no-daemon :app:assembleDebug` (Java 17, AGP 8.11.1, Gradle 8.14.4) | `BUILD SUCCESSFUL` (35 tarefas) |
| Artefato | `android/app/build/outputs/apk/debug/app-debug.apk` → `dist/hotel-vespera-v0.2.0-alpha.apk` (7.370.166 bytes; SHA-256 `42786d749e94d421facedd2e4107d049a2dd37ce63655a7e8c8a29b78eaf6578`) |
| `apksigner verify --verbose` (Java 17, `java -jar .../apksigner.jar`) | `Verifies`; APK Signature Scheme v2: true; 1 signer (Android Debug) |
| `aapt2 dump badging` / `aapt2 dump xmltree --file AndroidManifest.xml` | `com.hotelvespera.game`, versionCode 2, versionName `0.2.0-alpha`, minSdk 26, targetSdk 35, `extractNativeLibs=true`, `screenOrientation=6`, `native-code: arm64-v8a` |
| `/usr/bin/zipalign -c -v 4` | `Verification successful` |
| `unzip -l` | `lib/arm64-v8a/libSDL2.so`, `libmain.so`, `classes.dex` e 9 WAV + assets presentes |

### Validação em aparelho (histórico da v0.1.0 e pendência da v0.2.0)

Na v0.1.0-alpha o APK foi **instalado e aberto em aparelho** (confirmação do usuário). Teste
real pela tela em segundo plano do Buddy: tela de título renderizou; toque em “Iniciar Plantão”
abriu o escritório com HUD (00:00, Noite 1, ENERGIA 100%, LUCIDEZ 100%), botões `<` `>`, “Menu”
e hotspots “Telefone”, “Livro de hóspedes” e “Monitor”; toques entregues nas coordenadas certas.
A tela virtual é retrato 1080×2400 e não gira, então o jogo apareceu letterboxed pequeno no topo
(limitação da tela virtual, não do aparelho em uso normal).

**Ainda NÃO testado em aparelho (marcador explícito — a preencher após o teste no aparelho):**
instalação do APK v0.2.0-alpha, fluxo completo dos modais/leitor, áudio real, segundo
plano/retomada, `keepAwake` em tela real, rotação/recriação de contexto EGL e desempenho (FPS,
carregamento, memória), além de multi-touch e áreas de corte/notch.
