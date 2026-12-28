# Política de versões e Releases

## Numeração

- `v0.1.0 Alpha` … `v0.6.0 Alpha`: fundação, mecânicas e conteúdo principal.
- `v0.7.0 Beta` … `v0.9.0 Beta`: campanha, segredos/finais e otimização.
- `v1.0.0`: lançamento.
- Versões seguem SemVer (`MAJOR.MINOR.PATCH`); durante o Alpha/Beta o incremento de `MINOR`
  acompanha as entregas do roadmap. O `versionName` Android usa o formato `0.1.0-alpha`,
  `0.2.0-alpha`, …, e o `versionCode` é sempre incrementado em cada Release.

## Regras

1. **Só existe Release com APK real validado e teste em aparelho concluído.** Nada de tag ou
   Release “para marcar”; uma versão pronta para teste em aparelho fica registrada como
   “preparada, não publicada” até a confirmação do titular.
2. Cada Release publicada contém:
   - tag anotada `vX.Y.Z-alpha`/`vX.Y.Z-beta`/`vX.Y.Z` no commit da versão na branch
     `android-native`;
   - APK assinado anexado como asset (`hotel-vespera-vX.Y.Z-alpha.apk` ou
     `HOTEL_VESPERA_vX.Y.Z.apk`), **fora do histórico Git**;
   - SHA-256 do APK no corpo da Release e em `docs/releases/`;
   - descrição com novidades, correções, limitações conhecidas, requisitos e instruções de
     instalação;
   - changelog correspondente em `CHANGELOG.md`.
3. Versões antigas nunca são apagadas; uma Release só é marcada como *Latest* quando é a mais
   recente de fato.
4. `main` (versão Unreal histórica) não recebe tags, Releases nem alterações por causa desta
   linha nativa; o desenvolvimento nativo acontece na branch `android-native`.
5. **Assinatura:** Releases Alpha usam o APK de depuração assinado (v2) enquanto não houver
   chave de distribuição própria. Antes da primeira Beta será criada uma chave de release
   guardada fora do repositório; a partir dela, atualizações exigem a mesma chave.
6. Toda publicação (push, tag, Release, edição de descrição do repositório) é ação externa e
   depende de confirmação explícita do titular.

## Histórico de Releases

| Versão | Data | Commit | APK | SHA-256 | Estado |
|---|---|---|---|---|---|
| `v0.1.0-alpha` | 2026-12-28 | tag `v0.1.0-alpha` | `hotel-vespera-v0.1.0-alpha.apk` (8.657.891 bytes) | `19bb2832d7548cbbe378bd0e3b5d8a978195d54b5e33d9c29a6ea36419b24434` | Publicada na branch `android-native` (ver [`releases/v0.1.0-alpha.md`](releases/v0.1.0-alpha.md)) |
| `v0.2.0-alpha` | 2026-12-28 | branch `android-native` (sem tag) | `hotel-vespera-v0.2.0-alpha.apk` (7.370.166 bytes) | `42786d749e94d421facedd2e4107d049a2dd37ce63655a7e8c8a29b78eaf6578` | **Preparada, não publicada** — aguarda teste em aparelho (ver [`releases/v0.2.0-alpha.md`](releases/v0.2.0-alpha.md)) |

> A tabela é atualizada a cada Release. Se a publicação de uma versão falhar, ela fica
> registrada como “preparada, não publicada” e o motivo é anotado na página da versão.
