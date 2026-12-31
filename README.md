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

## Comment fonctionne Vault Server ?

<p align="center">
  <a href="fonctionnement.svg"><img src="fonctionnement.svg" width="600" alt="Vault Server configure et lance Vaultwarden sur Android. Le coffre est accessible en HTTPS sur ce téléphone, sur le même Wi-Fi ou par VPN privé, depuis Bitwarden ou un navigateur."></a>
</p>

## Architecture technique

<p align="center">
  <a href="architecture-technique.svg"><img src="architecture-technique.svg" width="680" alt="Vault Server configure et supervise Vaultwarden dans un processus distinct via Engine Guard. Les clients accèdent au serveur en HTTPS par le relais local, le Wi-Fi ou le VPN. La base SQLite reste sur le téléphone."></a>
</p>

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
