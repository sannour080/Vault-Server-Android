# Vault Server 1.0.26 · Android ARM64 · 232

[Archive complète des composants libres / Complete open-source component archive](VaultServer-1.0.26-sources-composants.zip) · [SHA-256](SHA256SUMS) · [FR](NOTICE-FR.txt) · [EN](NOTICE-EN.txt)

Le lanceur [engine-guard.c](code/engine-guard.c) utilise désormais [local.h](code/local.h) pour filtrer les connexions sortantes du moteur. [Instructions de compilation](code/README.txt) · [Empreintes des exécutables](code/SHA256.txt).

The [launcher](code/engine-guard.c) now uses [local.h](code/local.h) to restrict outbound connections from the engine. [Build instructions](code/README.txt) · [Binary checksums](code/SHA256.txt).

Les versions de Vaultwarden, Rocket HTTP et du coffre web restent inchangées. Les sources communes se consultent également dans la version précédente. Pour compiler la version 1.0.26, utilisez l’archive ci-dessus.

The Vaultwarden, Rocket HTTP and web vault sources are unchanged. Browse the shared code below and use the archive above to build this release.

- [Vaultwarden 1.38.0](../1.0.14/code/source/) · [AGPLv3](../1.0.14/AGPL-3.0.txt)
- [Rocket HTTP](../1.0.14/code/rocket_http/) · [TLS](../1.0.14/code/rocket-http-handshake.patch)
- [Web Vault](../1.0.14/code/web-client/) · [Web build](../1.0.14/code/web-build/)

[Procédure de vérification et limites des essais](verification.md)
