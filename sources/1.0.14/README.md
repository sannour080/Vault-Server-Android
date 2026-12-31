# Vault Server 1.0.14 — Composants libres / Open-source components

[Parcourir les fichiers / Browse files](code/) · [Télécharger le ZIP / Download ZIP](VaultServer-1.0.14-sources-composants.zip) · [SHA-256](SHA256SUMS)

| Composant / Component | Code | Documentation |
| --- | --- | --- |
| Vaultwarden 1.38.0 | [Rust](code/source/src/) · [main.rs](code/source/src/main.rs) | [AGPLv3](AGPL-3.0.txt) · [Compilation](code/build.sh) |
| Rocket HTTP 0.5.4 | [TLS](code/rocket_http/src/tls/listener.rs) | [Correctif / Patch](code/rocket-http-handshake.patch) |
| Lanceur / Launcher | [engine-guard.c](code/engine-guard.c) | [Instructions](code/README.txt) |
| Coffre Web / Web Vault | [Application](code/web-client/apps/web/src/) · [Bibliothèques / Libraries](code/web-client/libs/) | [Build](code/web-build/) · [Version](code/WEB.txt) |
| Dépendances / Dependencies | [Rust crates](code/crates/) | [Notices](code/notices/) |

[Ajout du lien de téléchargement / Source link adaptation](code/web-link.py)

Les fichiers sont décompressés pour la lecture sur GitHub. Pour retrouver la structure de compilation d’origine, utilisez le ZIP. Les exemples de clés de test ne doivent jamais être utilisés en production.

Files are expanded for browsing on GitHub. Use the ZIP for the original build layout. Never use sample test keys in production.

[Notice française](NOTICE-FR.txt) · [English notice](NOTICE-EN.txt) · [Toutes les versions / All versions](../README.md)
