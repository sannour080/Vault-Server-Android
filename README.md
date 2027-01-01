# Vault Server — Héberger Vaultwarden sur Android avec Bitwarden

![Vault Server pour Android](vault-server-banner.png)

**Votre téléphone héberge votre coffre.** En mode local, Bitwarden communique avec Vaultwarden sur le même appareil, sans VPS, NAS, ordinateur dédié ni VPN. Votre serveur n’a pas besoin d’être exposé sur Internet.

<p align="center">
  <a href="https://github.com/sannour080/Vault-Server-Android/releases/download/v1.0.25/VaultServer-1.0.25.apk"><strong>⬇ Télécharger Vault Server 1.0.25 pour Android · Download APK</strong></a><br>
  Android 14+ · ARM64 · Préversion · <a href="https://github.com/sannour080/Vault-Server-Android/releases/tag/v1.0.25">Notes de version</a> · <a href="https://github.com/sannour080/Vault-Server-Android/releases/download/v1.0.25/VaultServer-1.0.25.apk.sha256">SHA-256</a>
</p>

> **ℹ️ Recommandations et conditions d’utilisation**
>
> Cette version est mise à disposition à des fins de test et d’évaluation. Nous vous recommandons d’utiliser un compte fictif et des données non sensibles afin de découvrir l’application, d’évaluer son fonctionnement et de vous assurer qu’elle répond à vos attentes en matière de sécurité et de fiabilité.
>
> Certaines fonctionnalités de cette version de test sont soumises à des restrictions dans le cadre d’une utilisation prolongée.

<p align="center">
  <a href="https://youtu.be/YV5mQOLelhI"><img src="https://i.ytimg.com/vi/YV5mQOLelhI/maxresdefault.jpg" width="600" alt="Voir la démonstration de Vaultwarden sur Android avec Vault Server"></a><br>
  <a href="https://youtu.be/YV5mQOLelhI"><strong>▶ Voir le tutoriel sur YouTube · Watch the demo</strong></a> · 2 min 03 · Français
</p>

**Self-host Vaultwarden on Android.** Vault Server turns your Android phone into a password vault server compatible with Bitwarden clients. Use localhost without a VPN or public Internet access. For other devices, choose trusted Wi-Fi or your own VPN. No VPS, NAS or dedicated computer required.

[Participer au test](#participer-au-test) · [Sauvegardes](#sauvegardes-du-coffre) · [Verrouillage](#verrouillage-de-vault-server) · [Fonctionnement](#principes-de-fonctionnement) · [Architecture](#architecture-technique) · [Sources et licences](#sources-et-licences) · [Remerciements](#remerciements)

## Comment utiliser Bitwarden sans NAS ni VPS ?

**Sur ce téléphone uniquement.** Choisissez **Ce téléphone** dans Vault Server. Dans Bitwarden, sélectionnez le serveur auto-hébergé et collez l’adresse HTTPS affichée par l’application, `https://127.0.0.1:8223`. Cette adresse désigne le téléphone lui-même (*localhost*). Dans ce mode, le serveur écoute uniquement sur l’appareil.

**Pour synchroniser un ordinateur**, sélectionnez **À la maison** et confirmez le réseau Wi-Fi de confiance. Sur l’ordinateur, utilisez l’adresse réseau affichée par Vault Server. L’adresse `127.0.0.1` y désignerait l’ordinateur lui-même. À distance, le mode **Partout** utilise votre VPN privé.

En mode **À la maison**, Vault Server annonce automatiquement le nom local `https://vaultserver.local:8223` via mDNS, ce qui permet aux appareils compatibles de retrouver votre coffre même si l’adresse IP du téléphone change, sans avoir à configurer une IP fixe sur votre box.

**Pour revenir à un usage local**, déconnectez le VPN s’il est actif, puis choisissez **Ce téléphone**. Vérifiez le mode affiché après un changement de réseau, car un VPN reconnu peut reprendre la priorité.

> **Sécurité** · Les connexions utilisent HTTPS. Vérifiez le certificat avant de l’installer, activez le [verrouillage de l’administration](#verrouillage-de-vault-server) et conservez une [sauvegarde chiffrée](#sauvegardes-du-coffre) sur un autre appareil.

## Trois modes d’accès

<p align="center">
  <a href="vault-server-local.png"><img src="vault-server-local.png" width="31%" alt="Mode Local sur le téléphone"></a>
  <a href="vault-server-wifi.png"><img src="vault-server-wifi.png" width="31%" alt="Mode Maison sur le réseau Wi-Fi"></a>
  <a href="vault-server-vpn.png"><img src="vault-server-vpn.png" width="31%" alt="Mode Partout avec un VPN privé"></a>
</p>

| Mode | Comment accéder au coffre ? |
| --- | --- |
| **Local** | Ouvrez Bitwarden sur le téléphone qui héberge le serveur. |
| **Maison** | Connectez un autre appareil au même réseau Wi-Fi de confiance. |
| **Partout** | Utilisez votre VPN privé pour rejoindre le serveur à distance. |

Les trois modes utilisent HTTPS. Pour synchroniser un autre appareil, le téléphone qui héberge le coffre doit rester allumé et le serveur doit être accessible.

## 🔍 Sécurité, transparence et vérification indépendante

Un coffre-fort de mots de passe mérite une attention particulière. Nous vous encourageons à vérifier vous-même le fichier téléchargé et à observer le fonctionnement de Vault Server sur votre téléphone.

### Avant l’installation

Comparez l’empreinte SHA-256 de votre APK avec celle publiée dans les notes de la version correspondante. Vous pouvez ensuite utiliser ces services indépendants.

- **[VirusTotal](https://www.virustotal.com/)** permet de rechercher un rapport avec l’empreinte SHA-256 ou de soumettre l’APK à plusieurs moteurs antivirus.
- **[Triage](https://tria.ge/)** permet d’exécuter l’APK dans un environnement isolé et d’examiner les connexions réseau observées pendant le test.

> Les fichiers et les rapports soumis aux services publics peuvent être partagés. Soumettez uniquement l’APK public. Ne transmettez jamais votre coffre-fort, vos sauvegardes ou vos identifiants.

### Après l’installation

Créez un compte fictif avec des données sans valeur et commencez en mode local (`localhost`). Avec **[PCAPdroid](https://github.com/emanuele-f/PCAPdroid)**, vous pouvez filtrer les connexions de Vault Server et examiner les adresses IP et les noms de domaine visibles, directement sur Android, sans accès root.

Le mode local limite l’accès au coffre à ce téléphone. Il ne bloque pas toutes les communications sortantes. Une connexion observée ne révèle pas à elle seule le contenu des échanges chiffrés.

Ces vérifications ne garantissent pas l’absence de risques. Vos analyses indépendantes, observations techniques et signalements de sécurité sont les bienvenus.

## Participer au test

**Installation directe** · [Télécharger l’APK 1.0.25](https://github.com/sannour080/Vault-Server-Android/releases/download/v1.0.25/VaultServer-1.0.25.apk) sans rejoindre le groupe Google. Vérifiez [la signature et l’empreinte du fichier](https://github.com/sannour080/Vault-Server-Android/releases/tag/v1.0.25) avant installation. Commencez avec un coffre de test.

**Programme Google Play** · La version **alpha** est disponible sur Google Play pour les testeurs. Utilisez **le même compte Google** à chaque étape.

1. [Rejoindre le groupe des testeurs Android](https://groups.google.com/g/vault-server--testeurs-android)
2. [Accepter l’invitation au test sur Google Play](https://play.google.com/apps/testing/fr.nmultiservices.vaultserver)
3. [Installer Vault Server sur le téléphone](https://play.google.com/store/apps/details?id=fr.nmultiservices.vaultserver)

**Première connexion.** Suivez l’assistant pour installer le certificat, puis appuyez sur **Démarrer**. Quand le serveur est en ligne, copiez l’adresse HTTPS affichée dans Vault Server. Dans Bitwarden, choisissez le serveur auto-hébergé et collez cette adresse.

**Un retour à partager ?** [Poser une question](https://github.com/sannour080/Vault-Server-Android/discussions) ou [signaler un problème](https://github.com/sannour080/Vault-Server-Android/issues/new). Précisez la version d’Android, le mode d’accès et l’étape concernée. Ne publiez aucun mot de passe, code d’accès ou contenu du coffre.

## Sauvegardes du coffre

Dans **Paramètres → Sauvegardes**, vous pouvez créer une copie chiffrée du coffre à la demande ou programmer des sauvegardes régulières.

| Mode | Marche à suivre |
| --- | --- |
| **Manuel** | Touchez **Sauvegarde manuelle**, suivez les étapes de chiffrement, puis choisissez où enregistrer le fichier. |
| **Automatique** | Ouvrez **Dossier et phrase secrète**, choisissez la destination et définissez la phrase de chiffrement. Activez **Sauvegarde automatique**, puis réglez la **Fréquence**. |

Vous pouvez programmer une sauvegarde **toutes les 1, 3, 6 ou 12 heures**, **tous les jours**, **tous les 2 jours** ou **chaque semaine**.

Consultez **Dernière sauvegarde** pour vérifier le résultat. Conservez une copie de la sauvegarde hors du téléphone et gardez la phrase secrète séparément. Vous en aurez besoin pour restaurer le coffre.

## Verrouillage de Vault Server

Le verrouillage protège l’accès aux paramètres et à l’administration du serveur. Votre mot de passe principal Bitwarden reste celui du coffre.

1. **Déverrouillage Android.** Activez le verrouillage de l’application dans les paramètres. Utilisez le code de votre téléphone ou activez **Empreinte digitale** sur un appareil compatible.
2. **Double authentification facultative.** Activez **Double authentification** et suivez le guide de configuration. Après le déverrouillage Android, Vault Server vous demandera aussi un code temporaire généré par Google Authenticator.

Conservez le code de secours en lieu sûr pour pouvoir accéder à l’administration si vous perdez l’accès à votre application d’authentification.

## Principes de fonctionnement

| Composant | Rôle |
| --- | --- |
| **Vault Server** | Prépare les certificats et le réseau, lance le serveur, supervise son état et gère les sauvegardes. |
| **Vaultwarden** | Héberge le coffre, utilise une base SQLite locale et répond aux demandes de synchronisation. |
| **Bitwarden** | Permet de consulter et de modifier les identifiants depuis l’application ou l’extension de navigateur. |

Sur un téléphone Android ARM64 compatible, Vaultwarden s’exécute dans un processus distinct, sans conteneur ni machine virtuelle Linux supplémentaire.

## Architecture technique

Le premier volet du schéma montre comment Android lance et supervise le moteur. Le second présente le trajet des échanges HTTPS entre les appareils et le serveur.

<p align="center">
  <a href="architecture-technique.svg"><img src="architecture-technique.svg" width="680" alt="Vault Server configure et supervise Vaultwarden dans un processus distinct via Engine Guard. Les clients accèdent au serveur en HTTPS par le relais local, le Wi-Fi ou le VPN. La base SQLite reste sur le téléphone."></a>
</p>

En cas de changement de réseau, Vault Server vérifie les accès autorisés. Il peut reconfigurer le serveur ou suspendre son fonctionnement.

## Séquence de démarrage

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

## Sources et licences

Vault Server s’appuie sur [**Vaultwarden 1.38.0**](https://github.com/dani-garcia/vaultwarden/tree/1.38.0), le serveur libre qui héberge votre coffre et synchronise vos données avec les clients Bitwarden.

Vaultwarden est distribué sous la [GNU Affero General Public License, version 3 uniquement (AGPLv3)](sources/1.0.14/AGPL-3.0.txt). Cette licence vous permet d’utiliser, d’étudier, de modifier et de redistribuer Vaultwarden dans le respect de ses conditions.

Vous trouverez ci-dessous les sources des composants libres, les modifications apportées, les instructions de compilation et les notices de licence. Chaque composant conserve sa propre licence. Les archives ne contiennent pas le code de l’interface Android de Vault Server.

### Composants libres de la version 1.0.25

La version 1.0.25 reprend les composants libres archivés sous la référence 1.0.14. Les liens ci-dessous conservent cette référence.

- [Parcourir les sources sur GitHub](sources/1.0.14/README.md)
- [Télécharger les sources au format ZIP](https://raw.githubusercontent.com/sannour080/Vault-Server-Android/main/sources/1.0.14/VaultServer-1.0.14-sources-composants.zip) · [Vérifier les empreintes SHA-256](sources/1.0.14/SHA256SUMS)
- [Consulter les notices et les archives des versions précédentes](sources/README.md)

## Remerciements

Un grand merci à toutes celles et ceux qui développent et maintiennent [Vaultwarden](https://github.com/dani-garcia/vaultwarden). C’est grâce à votre travail que Vault Server peut proposer à chacun d’héberger son coffre directement sur son téléphone Android.

Merci aussi aux membres de la communauté qui testent les versions, signalent les problèmes et enrichissent la documentation. Vous rendez l’auto-hébergement plus accessible à tous.
