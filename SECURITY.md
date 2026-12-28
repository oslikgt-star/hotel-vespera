# Política de Segurança — HOTEL VÉSPERA

O **HOTEL VÉSPERA** é um jogo independente em desenvolvimento. Levamos a sério a integridade do código, dos builds e dos arquivos distribuídos.

## Como relatar uma vulnerabilidade

**Não abra uma issue pública** para vulnerabilidades ou para qualquer conteúdo sensível (chaves, tokens, senhas, keystores, dados pessoais).

Use um dos canais privados abaixo:

1. **GitHub Security Advisories (preferido):** na página do repositório, aba **Security → Report a vulnerability**. O relato fica visível apenas para os mantenedores.
2. **Contato direto:** mensagem privada ao mantenedor pelo perfil https://github.com/oslikgt-star, informando que se trata de um relato de segurança.

Inclua, se possível:

- Descrição do problema e impacto.
- Passos para reproduzir ou evidência (trecho de código, commit, versão).
- Arquivo ou componente afetado.
- Sugestão de correção, se tiver.

## Escopo

Estão no escopo, entre outros:

- Código-fonte C++ deste repositório (`Source/`), configurações (`Config/`) e scripts (`tools/`).
- APKs, AABs e artefatos publicados nas Releases oficiais do repositório `oslikgt-star/hotel-vespera`.
- Exposição acidental de credenciais, segredos, keystores ou dados pessoais no repositório ou no histórico Git.
- Dependências ou conteúdo de terceiros incorporados indevidamente.

Fora do escopo:

- Vulnerabilidades em componentes da Unreal Engine, Android, Windows ou serviços de terceiros (relate ao fornecedor responsável; se afetar o jogo, avise-nos mesmo assim).
- Ataques que dependam de aparelho comprometido, depuração USB habilitada por terceiros ou engenharia social.
- Falhas em builds modificados/ressignados por terceiros (não distribuímos builds fora das Releases oficiais).

## O que fazemos

- Confirmamos o recebimento do relato em até **7 dias** corridos, quando possível.
- Investigamos e, se confirmado, corrigimos e registramos no [`CHANGELOG.md`](CHANGELOG.md) sem expor detalhes que facilitem exploração antes da correção.
- Damos crédito ao relator, se desejado.

## Práticas de segurança do projeto

- **Nunca** versionar keystores, senhas, tokens, chaves, certificados, `key.properties`, `local.properties` ou `.env` — o [`.gitignore`](.gitignore) bloqueia os padrões mais comuns.
- APKs são assinados com chave de release mantida **fora** do repositório. A chave de debug da engine não deve ser usada para distribuição.
- Toda Release oficial informa o **SHA-256** do APK anexado. Confira o hash antes de instalar.
- Baixe APKs **somente** da página oficial de Releases: https://github.com/oslikgt-star/hotel-vespera/releases
- O projeto não pede senhas, dados bancários nem pagamentos. Qualquer pedido desse tipo em nome do “Hotel Véspera” é fraude.
- Aviso sobre a Google Play: builds com UE 5.4.4 (target SDK 34) são destinadas a instalação direta (sideload); a política de publicação em loja será avaliada antes de qualquer envio.

## Versões suportadas

| Versão | Suporte de segurança |
|---|---|
| `v0.1.0 Alpha` e anteriores (em preparação) | Sim — desenvolvimento ativo |
| Versões futuras | Serão listadas aqui a partir da primeira Release pública |

Obrigado por ajudar a manter o Hotel Véspera seguro.
