# Vault Server — Héberger Vaultwarden sur Android avec Bitwarden

![Vault Server pour Android](vault-server-banner.png)

Français · [English](README.en.md)

**Votre coffre-fort, sur votre téléphone, sous votre contrôle.**

Vault Server héberge Vaultwarden sur Android. Utilisez Bitwarden sur ce même téléphone ou synchronisez vos autres appareils quand vous en avez besoin. Aucun VPS, NAS ou ordinateur dédié n’est nécessaire.

**Sommaire**

1. [Présentation et démonstration](#présentation-et-démonstration)
2. [Modes d’utilisation](#modes-dutilisation)
3. [Fonctionnement technique](#fonctionnement-technique)
4. [Sécurité et transparence](#sécurité-et-transparence)
5. [Téléchargement et installation](#téléchargement-et-installation)
6. [Sauvegardes et protection](#sauvegardes-et-protection)
7. [Sources, licences et communauté](#sources-licences-et-communauté)

## Présentation et démonstration

Commencez sur votre téléphone avec `localhost`, sans VPN et sans exposer votre coffre sur Internet. Activez le Wi-Fi de confiance ou votre VPN privé uniquement pour synchroniser d’autres appareils.

<p align="center">
  <a href="https://youtu.be/YV5mQOLelhI"><img src="https://i.ytimg.com/vi/YV5mQOLelhI/maxresdefault.jpg" width="600" alt="Voir la démonstration de Vaultwarden sur Android avec Vault Server"></a><br>
  <a href="https://youtu.be/YV5mQOLelhI"><strong>▶ Voir le tutoriel sur YouTube</strong></a> · 2 min 03 · Français
</p>

## Modes d’utilisation

<p align="center">
  <a href="vault-server-local.png"><img src="vault-server-local.png" width="31%" alt="Mode Local sur le téléphone"></a>
  <a href="vault-server-wifi.png"><img src="vault-server-wifi.png" width="31%" alt="Mode Maison sur le réseau Wi-Fi"></a>
  <a href="vault-server-vpn.png"><img src="vault-server-vpn.png" width="31%" alt="Mode Partout avec un VPN privé"></a>
</p>

### Sécurité renforcée du mode « Ce téléphone » · 1.0.26

Le coffre était déjà accessible uniquement depuis le téléphone en mode local. Depuis la version 1.0.26, un filtre système (`seccomp`) empêche aussi le moteur Vaultwarden d’ouvrir de nouvelles connexions vers Internet ou le réseau local. Si le filtre ne peut pas être installé, le moteur refuse de démarrer.

**Ce téléphone** est sélectionné par défaut à la première installation. Vous pouvez garder votre VPN actif. Quand vous revenez à ce mode, Vault Server ferme les accès Wi-Fi et VPN au coffre, suspend les téléchargements d’icônes et les vérifications sur GitHub. Les logos déjà enregistrés restent disponibles.

### Connexion à Bitwarden

| Mode | Adresse à utiliser dans Bitwarden |
| --- | --- |
| **Ce téléphone** | Sur le téléphone qui héberge le coffre, utilisez `https://127.0.0.1:8223` (`localhost`). |
| **À la maison** | Confirmez le Wi-Fi de confiance et utilisez l’adresse affichée par Vault Server sur les autres appareils du même réseau. |
| **Partout** | Connectez-vous à votre VPN privé et utilisez l’adresse VPN affichée par Vault Server. |

Les trois modes utilisent HTTPS. Pour synchroniser un autre appareil, le téléphone qui héberge le coffre doit rester allumé et le serveur doit être accessible.

<details>
<summary>Adresse locale, changement d’IP et retour au mode local</summary>

En mode **À la maison**, Vault Server annonce automatiquement le nom local `https://vaultserver.local:8223` via mDNS, ce qui permet aux appareils compatibles de retrouver votre coffre même si l’adresse IP du téléphone change, sans avoir à configurer une IP fixe sur votre box.

Sur un ordinateur, `127.0.0.1` désigne cet ordinateur, pas le téléphone.

**Ce téléphone** est sélectionné à la première installation. Vous pouvez y revenir sans couper votre VPN. Sur le téléphone, touchez une adresse pour ouvrir le coffre à `https://127.0.0.1:8223`. Pour un autre appareil, copiez l’adresse Wi-Fi ou VPN affichée.

</details>

## Fonctionnement technique

| Composant | Rôle |
| --- | --- |
| **Vault Server** | Prépare les certificats et le réseau, lance le serveur, supervise son état et gère les sauvegardes. |
| **Vaultwarden** | Héberge le coffre, utilise une base SQLite locale et répond aux demandes de synchronisation. |
| **Bitwarden** | Permet de consulter et de modifier les identifiants depuis l’application ou l’extension de navigateur. |

Sur un téléphone Android ARM64 compatible, Vaultwarden s’exécute dans un processus distinct, sans conteneur ni machine virtuelle Linux supplémentaire.

<details>
<summary>Architecture technique et changements de réseau</summary>

Le premier volet du schéma montre comment Android lance et supervise le moteur. Le second présente le trajet des échanges HTTPS entre les appareils et le serveur.

<p align="center">
  <a href="architecture-technique.svg"><img src="architecture-technique.svg" width="680" alt="Vault Server configure et supervise Vaultwarden dans un processus distinct via Engine Guard. Les clients accèdent au serveur en HTTPS par le relais local, le Wi-Fi ou le VPN. La base SQLite reste sur le téléphone."></a>
</p>

En cas de changement de réseau, Vault Server vérifie les accès autorisés. Lors du passage entre les trois modes, le relais local reste actif. Le relais réseau précédent se ferme avant l’ouverture du nouvel accès autorisé. Le verrouillage automatique du coffre reste indépendant.

</details>

<details>
<summary>Séquence de démarrage</summary>

Lorsque vous appuyez sur **Démarrer**, Vault Server prépare le téléphone avant de lancer Vaultwarden. Voici les étapes d’un démarrage réussi.

```mermaid
sequenceDiagram
    participant A as Vault Server
    participant V as Vaultwarden
    participant D as SQLite
    A->>A: Vérifier le réseau et le mode autorisé
    A->>A: Préparer le stockage et les certificats TLS
    A->>V: Lancer le moteur via Engine Guard
    V->>D: Ouvrir ou créer la base locale
    D-->>V: Base disponible
    V->>V: Ouvrir le service HTTPS
    A->>V: Vérifier la disponibilité en HTTPS
    V-->>A: Confirmer la disponibilité
    A->>A: Démarrer le relais local
    A->>A: Afficher le statut « En ligne »
```

Le contrôle HTTPS confirme que le serveur répond sur le téléphone. Pour accéder au coffre depuis un autre appareil, celui-ci doit aussi pouvoir joindre le serveur et reconnaître son certificat.

</details>

## Sécurité et transparence

[Fonctionnement et tests du mode local strict](sources/1.0.26/verification.md) — Le filtrage concerne le moteur Vaultwarden. Le navigateur, le fournisseur de sauvegarde et les autres services Android gardent leurs propres accès réseau.

**Icônes des sites** — L’option est désactivée par défaut. En mode Maison ou Partout, activez-la dans **Paramètres → Confidentialité** pour autoriser les requêtes HTTPS vers les sites concernés. Ces sites peuvent voir votre adresse IP. Les logos et les noms de domaine sont conservés sur le téléphone. Actualisez le coffre après le téléchargement. Les logos enregistrés restent disponibles hors connexion.

Avant d’installer l’APK, comparez son empreinte SHA-256 à celle de la version publiée et vérifiez sa signature.

- **[VirusTotal](https://www.virustotal.com/)** permet de rechercher un rapport avec l’empreinte SHA-256 ou de soumettre l’APK à plusieurs moteurs antivirus.
- **[Triage](https://tria.ge/)** permet d’exécuter l’APK dans un environnement isolé et d’examiner les connexions réseau observées pendant le test.

> Les fichiers et les rapports soumis aux services publics peuvent être partagés. Soumettez uniquement l’APK public. Ne transmettez jamais votre coffre-fort, vos sauvegardes ou vos identifiants.

Ces vérifications ne garantissent pas l’absence de risques.

## Téléchargement et installation

<p align="center">
  <a href="https://github.com/sannour080/Vault-Server-Android/releases/download/v1.0.26/VaultServer-1.0.26.apk"><strong>⬇ Télécharger Vault Server 1.0.26 pour Android</strong></a><br>
  Android 14+ · ARM64 · Préversion · <a href="https://github.com/sannour080/Vault-Server-Android/releases/tag/v1.0.26">Notes de version</a> · <a href="https://github.com/sannour080/Vault-Server-Android/releases/download/v1.0.26/VaultServer-1.0.26.apk.sha256">SHA-256</a>
</p>

> **Mise à jour depuis la 1.0.25 GitHub** — Sauvegardez le coffre sur un autre appareil, conservez la phrase secrète séparément, puis installez l’APK par-dessus la version existante. Ne désinstallez rien et n’effacez pas les données. Si Android refuse la mise à jour, gardez la version installée.
>
> **Préversion** — Utilisez un compte fictif et des données de test. L’accès local reste gratuit. Des restrictions s’appliquent aux modes Maison et Partout.

1. Après vérification, ouvrez l’APK sur votre téléphone pour l’installer.
2. Choisissez **Ce téléphone**, vérifiez le certificat et installez-le avec l’assistant.
3. Appuyez sur **Démarrer**. Une fois le serveur en ligne, copiez son adresse HTTPS.
4. Dans Bitwarden, choisissez le serveur auto-hébergé et collez cette adresse.

<details>
<summary>Observer les connexions après installation</summary>

Avec **[PCAPdroid](https://github.com/emanuele-f/PCAPdroid)**, vous pouvez filtrer les connexions de Vault Server et examiner les adresses IP et les noms de domaine visibles, directement sur Android, sans accès root. Une connexion observée ne révèle pas à elle seule le contenu des échanges chiffrés.

</details>

## Sauvegardes et protection

### Verrouillage de Vault Server

Le verrouillage protège l’accès aux paramètres et à l’administration du serveur. Votre mot de passe principal Bitwarden reste celui du coffre.

1. **Déverrouillage Android.** Activez le verrouillage de l’application dans les paramètres. Utilisez le code de votre téléphone ou activez **Empreinte digitale** sur un appareil compatible.
2. **Double authentification facultative.** Activez **Double authentification** et suivez le guide de configuration. Après le déverrouillage Android, Vault Server vous demandera aussi un code temporaire généré par Google Authenticator.

Conservez le code de secours en lieu sûr pour pouvoir accéder à l’administration si vous perdez l’accès à votre application d’authentification.

### Sauvegardes du coffre

Dans **Paramètres → Sauvegardes**, vous pouvez créer une copie chiffrée du coffre à la demande ou programmer des sauvegardes régulières.

| Mode | Marche à suivre |
| --- | --- |
| **Manuel** | Touchez **Sauvegarde manuelle**, suivez les étapes de chiffrement, puis choisissez où enregistrer le fichier. |
| **Automatique** | Ouvrez **Dossier et phrase secrète**, choisissez la destination et définissez la phrase de chiffrement. Activez **Sauvegarde automatique**, puis réglez la **Fréquence**. |

Consultez **Dernière sauvegarde** pour vérifier le résultat. Conservez une copie de la sauvegarde hors du téléphone et gardez la phrase secrète séparément. Vous en aurez besoin pour restaurer le coffre.

## Sources, licences et communauté

**Un retour à partager ?** [Poser une question](https://github.com/sannour080/Vault-Server-Android/discussions) ou [signaler un problème](https://github.com/sannour080/Vault-Server-Android/issues/new). Précisez la version d’Android, le mode d’accès et l’étape concernée. Ne publiez aucun mot de passe, code d’accès ou contenu du coffre.

Vault Server s’appuie sur [**Vaultwarden 1.38.0**](https://github.com/dani-garcia/vaultwarden/tree/1.38.0), le serveur libre qui héberge votre coffre et synchronise vos données avec les clients Bitwarden.

Vaultwarden est distribué sous la [GNU Affero General Public License, version 3 uniquement (AGPLv3)](sources/1.0.14/AGPL-3.0.txt). Cette licence vous permet d’utiliser, d’étudier, de modifier et de redistribuer Vaultwarden dans le respect de ses conditions.

L’archive 1.0.26 inclut le lanceur mis à jour, les sources des composants libres, les modifications et les instructions de compilation. Chaque composant conserve sa licence. Le code de l’interface Android est privé.

- [Parcourir les sources sur GitHub](sources/1.0.26/README.md)
- [Télécharger les sources au format ZIP](https://raw.githubusercontent.com/sannour080/Vault-Server-Android/main/sources/1.0.26/VaultServer-1.0.26-sources-composants.zip) · [Vérifier les empreintes SHA-256](sources/1.0.26/SHA256SUMS)
- [Consulter les notices et les archives des versions précédentes](sources/README.md)

Merci à l’équipe de [Vaultwarden](https://github.com/dani-garcia/vaultwarden) et à toutes les personnes qui testent Vault Server, signalent des problèmes et améliorent la documentation.
