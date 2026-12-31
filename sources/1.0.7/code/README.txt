Vault Server Android 1.0.7 – composants redistribués – 31 décembre 2026
Vaultwarden 1.38.0 et contributeurs, GNU AGPL v3 uniquement, sans garantie. Licence dans source/LICENSE.txt.
Modification du 28 décembre 2026 : Cargo.toml et Cargo.lock sélectionnent Rocket HTTP 0.5.4 local corrigé pour la fin de négociation TLS. Correctif déjà appliqué dans rocket_http. Voir ses licences MIT et Apache. Le lanceur externe est fourni dans engine-guard.c.
Compilation sur Linux ARM64 avec rustup, GCC, musl-tools, make, pkg-config, Perl, git, Python 3 et les dépendances décrites dans source. Installer avec rustup toolchain install 1.100.1 puis rustup target add --toolchain 1.100.1 aarch64-unknown-linux-musl. Exécuter bash build.sh. Le script adapté utilise musl-gcc du système. Le binaire dans source/target/aarch64-unknown-linux-musl/release/vaultwarden est installé sous lib/arm64-v8a/libvaultwarden.so. Empreinte du moteur distribué dans SHA256.txt. La reproduction octet par octet peut dépendre de l’environnement.
Coffre Web 2026.11.5 : voir WEB.txt et les archives de sources et de compilation.
Version sans ajout du lien dans le coffre Web. Voir local.specs.in pour le modèle GCC.
