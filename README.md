# Vault Server pour Android

![Vault Server](vault-server-banner.png)

**Hébergez votre coffre sur votre téléphone Android.** Vault Server configure et lance Vaultwarden sur votre téléphone. Vous utilisez ensuite Bitwarden pour consulter et synchroniser vos mots de passe, sans VPS, NAS ni ordinateur dédié.

[Participer au test](#participer-au-test) · [Fonctionnement](#principes-de-fonctionnement) · [Architecture](#architecture-technique) · [Sources et licences](#sources-et-licences)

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

## Principes de fonctionnement

| Composant | Rôle |
| --- | --- |
| **Vault Server** | Prépare les certificats et le réseau, lance le serveur, supervise son état et gère les sauvegardes. |
| **Vaultwarden** | Héberge le coffre, utilise une base SQLite locale et répond aux demandes de synchronisation. |
| **Bitwarden** | Permet de consulter et de modifier les identifiants depuis l’application ou l’extension de navigateur. |

Sur un téléphone Android ARM64 compatible, Vaultwarden s’exécute dans un processus distinct, sans conteneur ni machine virtuelle Linux supplémentaire. Vault Server permet de planifier les sauvegardes, de les lancer manuellement et de restaurer le coffre.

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

Vault Server intègre **Vaultwarden 1.38.0** sous [GNU AGPLv3](sources/1.0.14/AGPL-3.0.txt). Ce dépôt fournit les sources des composants libres, les modifications apportées et les instructions de compilation. Le code de l’interface Android est exclu de ces archives.

### Version 1.0.14 · préversion

- [Parcourir les sources sur GitHub](sources/1.0.14/README.md)
- [Télécharger les sources au format ZIP](https://raw.githubusercontent.com/sannour080/Vault-Server-Android/main/sources/1.0.14/VaultServer-1.0.14-sources-composants.zip) · [Vérifier les empreintes SHA-256](sources/1.0.14/SHA256SUMS)
- [Consulter les notices et les archives des versions précédentes](sources/README.md)
