# Vault Server — Self-host Vaultwarden on Android with Bitwarden

![Vault Server for Android](vault-server-banner.png)

[Français](README.md) · English

Host your vault on your Android phone and access it with Bitwarden. No VPS, NAS or dedicated computer is required.

**Contents**

1. [Overview and demo](#overview-and-demo)
2. [Access modes](#access-modes)
3. [How it works](#how-it-works)
4. [Security and transparency](#security-and-transparency)
5. [Download and installation](#download-and-installation)
6. [Backups and protection](#backups-and-protection)
7. [Sources, licenses and community](#sources-licenses-and-community)

## Overview and demo

Start with `localhost` on your phone. You do not need a VPN or a public server. Enable network access when you want to sync other devices.

<p align="center">
  <a href="https://youtu.be/YV5mQOLelhI"><img src="https://i.ytimg.com/vi/YV5mQOLelhI/maxresdefault.jpg" width="600" alt="Vault Server for Android demo"></a><br>
  <a href="https://youtu.be/YV5mQOLelhI"><strong>▶  Watch the demo</strong></a> · 2 min 03 · French
</p>

## Access modes

<p align="center">
  <a href="vault-server-local.png"><img src="vault-server-local.png" width="31%" alt="Local"></a>
  <a href="vault-server-wifi.png"><img src="vault-server-wifi.png" width="31%" alt="Wi-Fi"></a>
  <a href="vault-server-vpn.png"><img src="vault-server-vpn.png" width="31%" alt="VPN"></a>
</p>

### Stronger security for “This phone” in 1.0.26

Local mode already restricted incoming vault access to the phone. Version 1.0.26 adds a system filter (`seccomp`) that prevents the Vaultwarden engine from opening new connections to the internet or the local network. If the filter cannot be installed, the engine refuses to start.

**This phone** is the default on new installations. You can leave your VPN running. Switching back to this mode closes Wi-Fi and VPN access to the vault and pauses icon downloads and GitHub checks. Cached icons remain available.

### Connecting to Bitwarden

| Mode | Bitwarden connection |
| --- | --- |
| This phone | Use `https://127.0.0.1:8223` on the host phone only. On a computer this address refers to the computer itself. |
| Home | Confirm the trusted Wi-Fi network. On another device on that network, use the address shown in Vault Server. |
| Anywhere | Connect to your private VPN and use the VPN address shown in Vault Server. |

All modes use HTTPS. The phone must stay on and the server must be reachable for other devices to sync.

<details>
<summary>Changing networks and returning to local access</summary>

At home, Vault Server advertises `https://vaultserver.local:8223` via mDNS so compatible devices can find the phone when its IP changes. New installations start in **Ce téléphone**. You can select it even with a VPN running. Tapping an address on the phone opens `https://127.0.0.1:8223`. Copy the displayed Wi-Fi or VPN address for other devices.

</details>

## How it works

Vault Server prepares certificates, configures networking and monitors the server. Vaultwarden runs in a separate process and stores the vault in a local SQLite database. Bitwarden is the client you use to view and edit entries.

<details>
<summary>Architecture diagram (French)</summary>

On ARM64 Android, Vaultwarden runs without a container or separate Linux VM. Switching modes keeps the local server running. The old network relay closes before a new one opens. Vault auto-lock still applies.

<p align="center">
  <a href="architecture-technique.svg"><img src="architecture-technique.svg" width="680" alt="Vault Server architecture"></a>
</p>

</details>

<details>
<summary>Startup sequence</summary>

```mermaid
sequenceDiagram
    participant A as Vault Server
    participant V as Vaultwarden
    participant D as SQLite
    A->>A: Check the network and access mode
    A->>A: Prepare storage and certificates
    A->>V: Launch via Engine Guard
    V->>D: Open or create the local database
    D-->>V: Database ready
    V->>V: Start HTTPS
    A->>V: Check HTTPS availability
    V-->>A: Confirm availability
    A->>A: Start the local relay
    A->>A: Display online status
```

The HTTPS check confirms local availability. Other devices need network access and must trust the certificate.

</details>

## Security and transparency

[Local mode tests and limitations (French)](sources/1.0.26/verification.md) — The network filter applies to the Vaultwarden engine. Browsers, backup providers and other Android services retain their own network access.

**Website icons** are off by default. In Home or Anywhere mode, enable them in **Settings → Privacy** to allow HTTPS requests to the sites. Those sites can see your IP address. Icons and domain names are cached on the phone. Refresh the vault after download. Cached icons remain available offline.

Before installing, verify the signature and compare the APK’s SHA-256 digest with the published value.

- [VirusTotal](https://www.virustotal.com/) lets you look up the digest or scan the public APK with multiple antivirus engines.
- [Triage](https://tria.ge/) lets you observe behavior and network activity in an isolated environment.

> Public submissions and reports may be shared. Only submit the public APK. Never upload credentials, backups or vault data.

These checks cannot rule out every risk.

## Download and installation

<p align="center">
  <a href="https://github.com/sannour080/Vault-Server-Android/releases/download/v1.0.26/VaultServer-1.0.26.apk"><strong>⬇ Download Vault Server 1.0.26 for Android</strong></a><br>
  Android 14+ · ARM64 · Pre-release · <a href="https://github.com/sannour080/Vault-Server-Android/releases/tag/v1.0.26">Release notes</a> · <a href="https://github.com/sannour080/Vault-Server-Android/releases/download/v1.0.26/VaultServer-1.0.26.apk.sha256">SHA-256</a>
</p>

> **Upgrading from GitHub 1.0.25** — Back up your vault on another device and keep your passphrase separately. Install the APK over the existing app. Do not uninstall or clear app data. If Android refuses the update, keep your current installation.
>
> **Test release** — Use a dummy account and sample data. Local access stays free. Home and Anywhere access is subject to restrictions.

1. Open the verified APK on the phone to install it.
2. Select **Ce téléphone**, verify the certificate and install it using the wizard.
3. Tap **Démarrer** and copy the HTTPS address once the server is online.
4. In Bitwarden, select the self-hosted server option and paste the address.

<details>
<summary>Inspect connections after installation</summary>

Use [PCAPdroid](https://github.com/emanuele-f/PCAPdroid) to filter connections by app and inspect visible IP addresses and domains without root. A connection alone does not reveal the contents of encrypted traffic.

</details>

## Backups and protection

### Lock server settings

Use your Android screen lock or fingerprint. For a second step, enable **Double authentification** and follow the setup guide for Google Authenticator. Keep your recovery code safe. The Bitwarden master password still protects the vault.

### Back up your vault

In **Paramètres → Sauvegardes**, select **Sauvegarde manuelle** to encrypt and save a copy. For scheduled backups, choose the folder and passphrase under **Dossier et phrase secrète**, enable **Sauvegarde automatique** and set the frequency.

Check **Dernière sauvegarde**. Keep a copy off the phone and store the passphrase separately. You need it to restore the vault.

## Sources, licenses and community

[Ask a question](https://github.com/sannour080/Vault-Server-Android/discussions) or [report an issue](https://github.com/sannour080/Vault-Server-Android/issues/new). Include your Android version, access mode and the step involved. Remove credentials and vault data.

[Vaultwarden 1.38.0](https://github.com/dani-garcia/vaultwarden/tree/1.38.0) is licensed under [AGPL-3.0-only](sources/1.0.14/AGPL-3.0.txt). The 1.0.26 archive includes the updated launcher and the other open-source components. Their licenses, changes and build instructions are included. The Android interface source is private.

- [Browse sources](sources/1.0.26/README.md)
- [Download source ZIP](https://raw.githubusercontent.com/sannour080/Vault-Server-Android/main/sources/1.0.26/VaultServer-1.0.26-sources-composants.zip) · [Verify SHA-256 checksums](sources/1.0.26/SHA256SUMS)
- [Notices and previous releases](sources/README.md)

Thank you to the [Vaultwarden](https://github.com/dani-garcia/vaultwarden) maintainers and everyone testing Vault Server, reporting issues and improving the documentation.
