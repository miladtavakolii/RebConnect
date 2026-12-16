+++
title = "OTP and backup"
description = "The built-in TOTP/HOTP authenticator, local backups, restore, and WebDAV sync."
weight = 100
toc = true
+++

Two safety nets live here. The OTP Manager keeps your two-factor codes next to the configs that need them. Backup copies your whole setup — profiles, routing, settings, OTP entries — into one file you can restore on this or another computer. Both are simple; both deserve care, because both involve secrets.

## OTP Manager {#otp}

RebConnect includes an authenticator for two-factor codes, so the codes for your panel and servers live next to the configs that need them. Open it from `Settings` → `General` → `OTP Manager`, or from the tray's `OTP codes`.

<figure class="shot">
  <img src="../../images/screens/otp-manager.webp" alt="OTP Manager" loading="lazy">
  <figcaption>OTP Manager: your two-factor entries, with Import and Scan QR code at the bottom.</figcaption>
</figure>

1. **Entry list**: your two-factor entries with their codes; empty until you import or add one.
2. **Import**: add entries from a link, text, file or clipboard.
3. **Scan QR code**: add an entry by scanning its QR code.
Each entry shows its name, the current code, and a countdown for TOTP or the counter for HOTP. Click an entry to copy the code. Hover for edit, export and delete; drag to reorder. The tray popup has search and stays open so you can copy several codes in a row.

Quick vocabulary, because the setup screens use these words: **TOTP** codes change every 30 seconds by default and are what most services mean by "authenticator app". **HOTP** codes change each time you use one, driven by a counter. If a service shows you a QR code, it is almost certainly TOTP with the defaults.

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

#### Add from a QR code on screen {#otp-qr}

The most common case: a service shows a QR code in your browser and asks you to scan it with an authenticator app.

1. Keep the QR code visible on screen. Do not confirm anything on the service yet.
2. Open `Settings` → `General` → `OTP Manager` and choose `Import` → `Scan QR code`. RebConnect captures the screen and decodes what it finds.
3. Check the new entry: the name should match the service, and a code with a countdown should be showing.
4. Type that code into the service to confirm. Only after the service accepts it is the setup complete.

If scanning finds nothing, the QR code may be too small or partly covered. Zoom the browser page, move the manager window aside, and scan again. Alternatively, most services offer a text secret ("can't scan?") — copy it and use manual entry below.

#### Add manually with a secret {#otp-manual}

1. In the OTP Manager, choose `Import` → `Add manually`.
2. Give it a `Name` you will recognise later, for example the service and account.
3. Paste the base32 `Secret` exactly as the service gave it. Spaces are usually fine; missing characters are not.
4. Leave type `TOTP`, algorithm `SHA1`, digits `6` and period `30` unless the service explicitly says otherwise. These defaults match nearly every service.
5. Watch the live preview: a code appears when the secret is valid. Save, then confirm the code on the service.

#### Import from another authenticator {#otp-import}

Moving codes from a phone app or another program: export from there first (a migration link, an `otpauth://` link, or a JSON file), then in the manager choose `Import` → `From link or text` and paste it, or `From clipboard` with **Ctrl+V**, or `From QR image file` if you saved QR images. Duplicates are skipped, and the result tells you what came in and what did not, with reasons — read that report before deleting anything from the old app.

<div class="verify">

**Check it worked:** the entry shows a code, clicking it copies the code, and the service accepts it. Test this before you rely on it — ideally right after adding, while the service's setup screen is still open.

</div>

<div class="mistakes">

**Common mistakes:**

- Deleting the old authenticator entry before confirming the new one works. Keep both until a code from RebConnect is accepted.
- Changing digits, period or algorithm "to be safe". Non-default values produce codes the service rejects, with no hint why.
- Treating the secret like a config link and sharing it. Anyone with the secret can generate your codes forever, until you reset two-factor on the service.

</div>

### Exporting {#otp-export}

Per entry: export as an `otpauth://` link with QR. For everything: an `otpauth-migration://` link with QR, or a JSON file. Treat exports like passwords; anyone with the secret can generate your codes. Export when moving to a new device or making an offline copy you store somewhere private — not as a file that lives in your Downloads folder.

### Using a code in a profile {#otp-placeholder}

OpenVPN and OpenConnect profiles have an `OTP` picker. Choose an entry and write `{otp}` in the username or password; RebConnect substitutes the current code when connecting. For HOTP entries the counter advances and is saved.

Step by step, for a VPN that asks for username, password and a one-time code:

1. Add the VPN's two-factor secret to the OTP Manager first, and confirm a code works.
2. Edit the OpenVPN or OpenConnect profile.
3. In the profile's `OTP` picker, choose that entry.
4. In the password field (or username, wherever the server expects the code), write `{otp}` — exactly that, braces included. It can be part of a longer value if the server expects password and code together.
5. Save and connect. At connection time RebConnect replaces `{otp}` with the current code.

<div class="example">

**Example:** the server wants your password followed by the six-digit code. The password field holds your password with `{otp}` right after it. You type nothing at connect time; the current code is substituted automatically, and a fresh one is used on the next connection.

</div>

Note the placeholder is only the literal text `{otp}`. There is no menu of other placeholders, and it works in these VPN profile editors, not in arbitrary fields elsewhere.

## Backup {#backup}

`Basic Settings` → `Backup` creates one backup file containing the parts you tick:

<figure class="shot">
  <img src="../../images/screens/basic-backup.webp" alt="Backup settings" loading="lazy">
  <figcaption>Basic Settings, Backup: choose what goes into the backup file and where it is kept.</figcaption>
</figure>

1. **Create backup**: choose the parts — profiles, routing profiles, settings, OTP entries, IP lists and custom icons — then **Create backup**.
2. **Restore backup**: pick a backup file and the parts to restore; the app restarts after restoring.
- Profiles (groups and proxies)
- Routing profiles
- Settings
- OTP entries
- IP lists and scans
- Custom icons

Traffic statistics, logs, geo assets and the API key file are not included. WebDAV credentials never enter a backup.

> [!WARNING]
> Backup files are **not encrypted**. The `.thrbackup` file contains your server credentials and OTP secrets in readable form. Anyone who gets the file gets your configs and can generate your two-factor codes. Store it somewhere private, and encrypt the file yourself before putting it on shared or cloud storage.

That warning is the whole security model, so plainly: a backup is as sensitive as your passwords. Treat it like one. A private folder on an encrypted disk is fine. A public link, a shared drive, or a chat attachment is not.

### Make a backup {#backup-make}

1. Open `Basic Settings` → `Backup`.
2. Tick the parts to include. For a full safety net, tick everything: profiles, routing profiles, settings, OTP entries, IP lists and scans, custom icons.
3. Create the backup and save the `.thrbackup` file somewhere private.
4. Note what you did not include. A backup without OTP entries will not rescue your two-factor codes.

Make one before big changes: importing a pile of configs, rewriting routing rules, reinstalling the system, or handing the computer to someone else.

### Restore a backup {#backup-restore}

1. Open `Basic Settings` → `Backup` and choose restore, then pick the `.thrbackup` file.
2. Choose which parts to bring back. Only the ticked parts are replaced; the rest of your current setup stays.
3. Confirm. RebConnect replaces those parts and restarts.
4. After the restart, check the things that matter: your groups are there, the routing profile is the one you expect, and a test connection works.

Restore replaces, it does not merge. Restoring profiles on top of a setup you wanted to keep will overwrite it — make a backup of the current state first if there is any doubt. Restoring settings also restores host-level choices such as the API key, kill switch and inbound authentication, so review them after restoring onto a different machine: a kill switch that made sense on the old computer may surprise you on the new one.

<div class="verify">

**Check it worked:** after the restart, your groups and routing profiles are present, OTP entries show codes, and one known profile passes a URL test. If settings were restored, glance at `Settings` → `Network` to confirm the switches are what this machine should have.

</div>

## WebDAV {#webdav}

For syncing between your own machines, backups can go to a WebDAV server you control: Nextcloud, a NAS, or any WebDAV host. This is the same backup file, stored on your server instead of only on disk — the not-encrypted warning applies exactly the same, so use a server and account you trust.

### Set up WebDAV {#webdav-setup}

1. Open `Basic Settings` → `Backup` and open `WebDAV Settings`.
2. Enter the server URL, username and password. Set the folder (default `RebConnect`) and a device name you will recognise in the backup list, for example the computer's name.
3. Decide whether to connect through the proxy. Turn it on if the WebDAV server is only reachable through your tunnel; leave it off if it is on your local network.
4. Press `Test`. Fix URL or credentials until the test passes; do not upload blind.
5. Save the settings. These credentials are never written into a backup file.

### Upload and restore {#webdav-use}

1. `Upload to WebDAV` writes a timestamped backup with an index entry.
2. On the other machine, `Restore from WebDAV` lists backups with created time, device, platform, version, parts and size.
3. Pick the backup from the right device and time, choose the parts, and restore. The file's checksum is verified before anything is applied.
4. Old backups can be deleted from the same list, so the folder does not grow forever.

Uploads are manual; there is no scheduled auto-backup. That is worth repeating because it shapes the habit: upload after changes you care about, the same moments you would make a local backup. A WebDAV folder whose newest backup is from last year restores last year's setup.
