# Vault Server pour Android

![Vault Server](vault-server-banner.png)

## Votre téléphone. Votre serveur. Votre coffre.

Transformez votre smartphone Android en serveur
Vaultwarden personnel, compatible avec Bitwarden.

- Aucun VPS nécessaire
- Aucun NAS nécessaire
- Aucun ordinateur dédié
- Accès direct depuis votre téléphone
- Accès depuis votre réseau local Wi-Fi
- Accès à distance via VPN
- Connexion HTTPS

## Architecture technique

<p align="center">
  <a href="architecture-technique.svg"><img src="architecture-technique.svg" width="680" alt="Vault Server configure et supervise Vaultwarden dans un processus distinct via Engine Guard. Les clients accèdent au serveur en HTTPS par le relais local, le Wi-Fi ou le VPN. La base SQLite reste sur le téléphone."></a>
</p>

## Principes de fonctionnement

**Vault Server** configure et supervise le serveur depuis Android. **Vaultwarden** héberge le coffre et synchronise les données avec les clients Bitwarden.

- **Exécution native.** Sur un téléphone Android ARM64 compatible, Vaultwarden fonctionne dans un processus distinct, sans conteneur ni machine virtuelle Linux supplémentaire.
- **Stockage local.** Vaultwarden conserve la base SQLite sur le téléphone. Vault Server gère les sauvegardes manuelles ou automatiques et la restauration.
- **Accès HTTPS.** Vault Server prépare les certificats. Selon le mode choisi, vous accédez au coffre depuis le téléphone, le réseau Wi-Fi de confiance ou un VPN privé.
- **Supervision.** Le service Android surveille le processus et les changements de réseau. Il peut reconfigurer ou suspendre le serveur selon les accès autorisés.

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

Vault Server intègre Vaultwarden 1.38.0 sous GNU AGPLv3. Les sources des composants libres, les modifications et les instructions de compilation sont accessibles gratuitement.

**Version 1.0.14 · préversion** — [Lire le code](sources/1.0.14/README.md) · [Télécharger le ZIP](https://raw.githubusercontent.com/sannour080/Vault-Server-Android/main/sources/1.0.14/VaultServer-1.0.14-sources-composants.zip) · [Licences et notices](sources/README.md)

## Découvrez l'application

<p align="center">
  <img src="vault-server-local.png" width="30%">
  <img src="vault-server-wifi.png" width="30%">
  <img src="vault-server-vpn.png" width="30%">
</p>

## Recherche de testeurs Android — Version Alpha

Participez au développement de Vault Server
avant son lancement officiel.

### 1. Rejoindre le groupe des testeurs

https://groups.google.com/g/vault-server--testeurs-android

### 2. Participer au programme de test

https://play.google.com/apps/testing/fr.nmultiservices.vaultserver

### 3. Installer l'application

https://play.google.com/store/apps/details?id=fr.nmultiservices.vaultserver

Utilisez le même compte Google pour les trois étapes.

Vos retours, suggestions et signalements contribueront
directement à l'amélioration de Vault Server.
