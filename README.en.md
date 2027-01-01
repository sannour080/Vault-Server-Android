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

> **Project update · Strict local mode**
>
> **Under consideration — not available in the current release.** Local mode already limits vault access to this phone via `localhost`. The proposed option would also block outbound connections from Vault Server and disable automatic external checks.
>
> The goal is to use the vault without Internet access, Wi-Fi or a VPN and switch back to other modes on demand. Planned tests would check for external traffic from the app. We plan to document the steps so users can repeat these checks independently.
>
> [Follow project announcements](https://github.com/sannour080/Vault-Server-Android/discussions/categories/announcements)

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

| Mode | Bitwarden connection |
| --- | --- |
| This phone | Use `https://127.0.0.1:8223` on the host phone only. On a computer this address refers to the computer itself. |
| Home | Confirm the trusted Wi-Fi network. On another device on that network, use the address shown in Vault Server. |
| Anywhere | Connect to your private VPN and use the VPN address shown in Vault Server. |

All modes use HTTPS. The phone must stay on and the server must be reachable for other devices to sync.

<details>
<summary>Changing networks and returning to local access</summary>

At home, Vault Server advertises `https://vaultserver.local:8223` via mDNS so compatible devices can find the phone when its IP changes. To return to local access, disconnect the VPN and select **Ce téléphone**. Check the mode after a network change because a recognized VPN may take priority.

</details>

## How it works

Vault Server prepares certificates, configures networking and monitors the server. Vaultwarden runs in a separate process and stores the vault in a local SQLite database. Bitwarden is the client you use to view and edit entries.

<details>
<summary>Architecture diagram (French)</summary>

On ARM64 Android, Vaultwarden runs without a container or separate Linux VM. When networks change, Vault Server checks access rules and may reconfigure or suspend the server.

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

Local mode restricts incoming vault access to the phone. It does not block all outbound connections. Before installing, verify the signature and compare the APK’s SHA-256 digest with the published value.

- [VirusTotal](https://www.virustotal.com/) lets you look up the digest or scan the public APK with multiple antivirus engines.
- [Triage](https://tria.ge/) lets you observe behavior and network activity in an isolated environment.

> Public submissions and reports may be shared. Only submit the public APK. Never upload credentials, backups or vault data.

These checks cannot rule out every risk.

## Download and installation

<p align="center">
  <a href="https://github.com/sannour080/Vault-Server-Android/releases/download/v1.0.25/VaultServer-1.0.25.apk"><strong>⬇ Download Vault Server 1.0.25 for Android</strong></a><br>
  Android 14+ · ARM64 · Pre-release · <a href="https://github.com/sannour080/Vault-Server-Android/releases/tag/v1.0.25">Release notes</a> · <a href="https://github.com/sannour080/Vault-Server-Android/releases/download/v1.0.25/VaultServer-1.0.25.apk.sha256">SHA-256</a>
</p>

> **Test release.** Use a dummy account and sample data. Some features have restrictions on extended use.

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

[Vaultwarden 1.38.0](https://github.com/dani-garcia/vaultwarden/tree/1.38.0) is licensed under [AGPL-3.0-only](sources/1.0.14/AGPL-3.0.txt). Vault Server 1.0.25 uses the open-source components archived under 1.0.14. Their licenses, changes and build instructions are included. The Android interface source is private.

- [Browse sources](sources/1.0.14/README.md)
- [Download source ZIP](https://raw.githubusercontent.com/sannour080/Vault-Server-Android/main/sources/1.0.14/VaultServer-1.0.14-sources-composants.zip) · [Verify SHA-256 checksums](sources/1.0.14/SHA256SUMS)
- [Notices and previous releases](sources/README.md)

Thank you to the [Vaultwarden](https://github.com/dani-garcia/vaultwarden) maintainers and everyone testing Vault Server, reporting issues and improving the documentation.
