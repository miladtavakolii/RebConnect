+++
title = "OTP and backup"
description = "The built-in TOTP/HOTP authenticator, local backups, restore, and WebDAV sync."
weight = 100
toc = true
+++

## OTP Manager {#otp}

RebConnect includes an authenticator for two-factor codes, so the codes for your panel and servers live next to the configs that need them. Open it from `Settings` → `General` → `OTP Manager`, or from the tray's `OTP codes`.

Each entry shows its name, the current code, and a countdown for TOTP or the counter for HOTP. Click an entry to copy the code. Hover for edit, export and delete; drag to reorder. The tray popup has search and stays open so you can copy several codes in a row.

### Adding entries {#otp-add}

`Import` offers:

| Way | Accepts |
| --- | --- |
| Add manually | Name, base32 secret, issuer, type, algorithm, digits, period or counter |
| From link or text | `otpauth://` links, `otpauth-migration://` links, JSON exports, or a bare base32 secret |
| From clipboard | Text or a QR image (Ctrl+V in the manager) |
| From QR image file | One or more images, detected by content |
| Scan QR code | Captures the screen and decodes what it finds |

Duplicates are skipped and the result reports what was imported and what was not, with reasons. The editor validates the secret and previews the current code live. Defaults are TOTP, SHA1, 6 digits, 30 seconds.

### Exporting {#otp-export}

Per entry: export as an `otpauth://` link with QR. For everything: an `otpauth-migration://` link with QR, or a JSON file. Treat exports like passwords; anyone with the secret can generate your codes.

### Using a code in a profile {#otp-placeholder}

OpenVPN and OpenConnect profiles have an `OTP` picker. Choose an entry and write `{otp}` in the username or password; RebConnect substitutes the current code when connecting. For HOTP entries the counter advances and is saved.

## Backup {#backup}

`Basic Settings` → `Backup` creates one backup file containing the parts you tick:

- Profiles (groups and proxies)
- Routing profiles
- Settings
- OTP entries
- IP lists and scans
- Custom icons

Traffic statistics, logs, geo assets and the API key file are not included. WebDAV credentials never enter a backup.

> [!WARNING]
> Backup files are **not encrypted**. They contain your server credentials and OTP secrets in readable form. Store them somewhere private, and encrypt the file yourself before putting it on shared storage.

Restore asks which parts to bring back, replaces those parts, and restarts the app. Restoring settings also restores host-level choices such as the API key, kill switch and inbound authentication, so review them after restoring onto a different machine.

## WebDAV {#webdav}

For syncing between your own machines, backups can go to a WebDAV server you control: Nextcloud, a NAS, or any WebDAV host.

1. `WebDAV Settings`: server URL, username, password, folder (default `Throne`), device name, and whether to connect through the proxy. `Test` checks the connection.
2. `Upload to WebDAV` writes a timestamped backup with an index entry.
3. `Restore from WebDAV` lists backups with created time, device, platform, version, parts and size; restore or delete from there.

Uploads are manual; there is no scheduled auto-backup. Restores verify the file checksum before applying.
