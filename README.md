# Vault Server — Héberger Vaultwarden sur Android avec Bitwarden

![Vault Server pour Android](vault-server-banner.png)

<p align="center">
  <a href="https://youtu.be/YV5mQOLelhI"><img src="https://i.ytimg.com/vi/YV5mQOLelhI/maxresdefault.jpg" width="600" alt="Voir la démonstration de Vaultwarden sur Android avec Vault Server"></a><br>
  <a href="https://youtu.be/YV5mQOLelhI"><strong>▶ Voir le tutoriel sur YouTube · Watch the demo</strong></a> · 2 min 03 · Français
</p>

**Votre téléphone Android héberge votre coffre-fort de mots de passe.** Vault Server configure et lance le serveur Vaultwarden. Utilisez ensuite le gestionnaire de mots de passe Bitwarden pour consulter et synchroniser votre coffre en local, en Wi-Fi ou à distance via votre VPN.

**Self-host Vaultwarden on Android.** Vault Server turns your Android phone into a password vault server compatible with Bitwarden clients. Access your vault on the same phone, over Wi-Fi or through your VPN. No VPS, NAS or dedicated computer required.

[Participer au test](#participer-au-test) · [Sauvegardes](#sauvegardes-du-coffre) · [Verrouillage](#verrouillage-de-vault-server) · [Fonctionnement](#principes-de-fonctionnement) · [Architecture](#architecture-technique) · [Sources et licences](#sources-et-licences) · [Remerciements](#remerciements)

## Comment utiliser Bitwarden sans NAS ni VPS ?

Le téléphone joue le rôle de serveur. Pour connecter Bitwarden, choisissez le mode d’accès dans Vault Server, puis copiez l’adresse HTTPS affichée dans les paramètres du serveur auto-hébergé de Bitwarden.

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

## Participer au test

La version **alpha** est disponible sur Google Play pour les testeurs. Utilisez **le même compte Google** à chaque étape.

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

### Version 1.0.14 · préversion

- [Parcourir les sources sur GitHub](sources/1.0.14/README.md)
- [Télécharger les sources au format ZIP](https://raw.githubusercontent.com/sannour080/Vault-Server-Android/main/sources/1.0.14/VaultServer-1.0.14-sources-composants.zip) · [Vérifier les empreintes SHA-256](sources/1.0.14/SHA256SUMS)
- [Consulter les notices et les archives des versions précédentes](sources/README.md)

## Remerciements

Un grand merci à toutes celles et ceux qui développent et maintiennent [Vaultwarden](https://github.com/dani-garcia/vaultwarden). C’est grâce à votre travail que Vault Server peut proposer à chacun d’héberger son coffre directement sur son téléphone Android.

Merci aussi aux membres de la communauté qui testent les versions, signalent les problèmes et enrichissent la documentation. Vous rendez l’auto-hébergement plus accessible à tous.
