# Vault Server Android — Sources et licences / Source code and licenses

Sélectionnez la version de Vault Server installée. Les archives sont gratuites et contiennent les sources des composants libres, les modifications locales, les instructions de compilation et les avis de licence.

Select your installed Vault Server version. Each free download includes open-source component sources, local changes, build instructions and license notices.

| Version | Sources | Notices | SHA-256 |
| --- | --- | --- | --- |
| 1.0.7 (213) | [Code](1.0.7/README.md) · [ZIP](1.0.7/VaultServer-1.0.7-sources-composants.zip) | [FR](1.0.7/NOTICE-FR.txt) · [EN](1.0.7/NOTICE-EN.txt) | [SHA256SUMS](1.0.7/SHA256SUMS) |
| 1.0.14 (220) · préversion / preview | [Code](1.0.14/README.md) · [ZIP](1.0.14/VaultServer-1.0.14-sources-composants.zip) | [FR](1.0.14/NOTICE-FR.txt) · [EN](1.0.14/NOTICE-EN.txt) | [SHA256SUMS](1.0.14/SHA256SUMS) |

## Périmètre du dépôt / Repository scope

Ces archives concernent les composants libres distribués avec Vault Server. Elles permettent d’étudier et de reconstruire les composants concernés. Elles ne contiennent ni le projet Android complet ni les clés de signature de Vault Server. Les exemples de clés présents dans les fichiers de développement et de test des projets amont ne doivent jamais être utilisés en production.

These archives cover the open-source components shipped with Vault Server. They include component sources and build material. The full Android project and Vault Server signing keys are excluded. Never use upstream development or test keys in production.

## Composants / Components

- [Vaultwarden 1.38.0](https://github.com/dani-garcia/vaultwarden/tree/1.38.0) · [GNU AGPL v3](1.0.14/AGPL-3.0.txt)
- Rocket HTTP 0.5.4 · correctif TLS / TLS patch · MIT / Apache-2.0
- [Web Vault 2026.11.5](https://github.com/dani-garcia/bw_web_builds/releases/tag/v2026.11.5)

Après extraction, consultez README.txt, WEB.txt et le dossier notices. Chaque composant conserve sa propre licence. Ce dépôt couvre les composants libres de Vault Server.

After extraction, see README.txt, WEB.txt and the notices directory. Each component retains its own license. This repository covers the open-source components of Vault Server.
