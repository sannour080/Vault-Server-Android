Vault Server Android 1.0.26 – composants redistribués – 2 janvier 2027
Vaultwarden 1.38.0 et contributeurs, GNU AGPL v3 uniquement, sans garantie. Licence dans source/LICENSE.txt.
Modification du 28 décembre 2026 : Cargo.toml et Cargo.lock sélectionnent Rocket HTTP 0.5.4 local corrigé pour la fin de négociation TLS. Correctif déjà appliqué dans rocket_http. Voir ses licences MIT et Apache. Le lanceur externe est fourni dans engine-guard.c.
Compilation sur Linux ARM64 avec rustup, GCC, musl-tools, make, pkg-config, Perl, git, Python 3 et les dépendances décrites dans source. Installer avec rustup toolchain install 1.100.1 puis rustup target add --toolchain 1.100.1 aarch64-unknown-linux-musl. Exécuter bash build.sh. Le script adapté utilise musl-gcc du système. Le binaire dans source/target/aarch64-unknown-linux-musl/release/vaultwarden est installé sous lib/arm64-v8a/libvaultwarden.so. Empreinte du moteur distribué dans SHA256.txt. La reproduction octet par octet peut dépendre de l’environnement.
Coffre Web 2026.11.5 : voir WEB.txt et les archives de sources et de compilation. L’ajout local du lien vers les sources est décrit dans web-link.py. L’application copie cette archive sous vault-sources-220.zip à la racine du coffre Web.
Le modèle local.specs.in correspond aux paramètres GCC d’origine, avec MUSL_ROOT à remplacer par la racine du sysroot musl.

Lanceur mis à jour le 2 janvier 2027. Filtrage seccomp des connexions sortantes du moteur local. Compiler engine-guard.c avec local.h dans le même dossier sur Linux ARM64 / Build on Linux ARM64:
musl-gcc -static-pie -fPIE -O2 -s -Wl,-z,max-page-size=16384 -o libengineguard.so engine-guard.c
