+++
title = "OTP and backup"
description = "The built-in TOTP/HOTP authenticator, local backups, restore, and WebDAV sync."
weight = 100
toc = true
+++

This page covers two safety nets. The OTP Manager keeps your two-factor codes beside the configs that need them, so signing in to a panel or connecting to a VPN does not send you hunting for your phone. Backup puts your whole setup — profiles, routing, settings, and OTP entries — into a single file that you can restore on this computer or another one. Both features are straightforward to use, and both handle secrets, so both deserve a little care. The most important fact comes first in spirit, even though its section is below: a backup file is not encrypted, and anyone who obtains it obtains what is inside.

## OTP Manager {#otp}

RebConnect has a built-in authenticator for two-factor codes. Open it from `Settings` → `General` → `OTP Manager`, or from `OTP codes` in the tray. Keeping the codes here means the code for your panel or server lives next to the config that will ask for it.

<figure class="shot">
  <img src="../../images/screens/otp-manager.webp" alt="OTP Manager" loading="lazy">
  <figcaption>OTP Manager: your two-factor entries, with Import and Scan QR code at the bottom.</figcaption>
</figure>

1. **Entry list**: your two-factor entries with their codes; empty until you import or add one.
2. **Import**: add entries from a link, text, file or clipboard.
3. **Scan QR code**: add an entry by scanning its QR code.

Each entry shows its name and current code, with a countdown for TOTP entries or the counter for HOTP entries. Click an entry to copy its code. Hover over an entry for edit, export, and delete actions, and drag entries to reorder them. The tray popup includes search and stays open, so you can copy several codes one after another without reopening it each time.

Two terms appear throughout the setup screens. **TOTP** codes change on a timer — every 30 seconds by default — and are what most services mean when they ask for an "authenticator app". **HOTP** codes change each time one is used, driven by a counter rather than the clock. If a service shows you a QR code during setup, it is almost certainly TOTP with the default settings.

### Adding entries {#otp-add}

Everything starts from `Import`, which offers these ways in:

| Way | Accepts |
| --- | --- |
| Add manually | Name, base32 secret, issuer, type, algorithm, digits, period or counter |
| From link or text | `otpauth://` links, `otpauth-migration://` links, JSON exports, or a bare base32 secret |
| From clipboard | Text or a QR image (Ctrl+V in the manager) |
| From QR image file | One or more images, detected by content |
| Scan QR code | Captures the screen and decodes what it finds |

Whichever way you choose, duplicates are skipped, and the result reports what was imported and what was not, with reasons. In the editor, the secret is validated as you type and the current code is previewed live, so you can see whether the entry works before saving it. The defaults are TOTP, SHA1, 6 digits, and a 30-second period.

#### Add from a QR code on screen {#otp-qr}

This is the most common case: a service displays a QR code in your browser and asks you to scan it with an authenticator app. The goal is to add the entry and prove it works before you confirm anything on the service.

1. Keep the QR code visible on screen, and do not confirm anything on the service yet.
2. Open `Settings` → `General` → `OTP Manager`, then choose `Import` → `Scan QR code`. RebConnect captures the screen and decodes what it finds.
3. Check the new entry: its name should match the service, and it should be showing a code with a countdown.
4. Type that code into the service to confirm. Setup is complete only after the service accepts it.

If the scan finds nothing, the QR code may be too small or partly covered. Zoom in on the browser page, move the manager window aside, and scan again. Most services also offer a text secret for people who cannot scan; if scanning keeps failing, copy that secret and add the entry manually as described next.

#### Add manually with a secret {#otp-manual}

Use this when the service gives you a text secret instead of, or as well as, a QR code.

1. In the OTP Manager, choose `Import` → `Add manually`.
2. Give the entry a `Name` you will still recognise months from now, such as the service together with the account.
3. Paste the base32 `Secret` exactly as the service gave it. Spaces are usually harmless; missing characters are not.
4. Leave the type as `TOTP`, the algorithm as `SHA1`, digits as `6`, and the period as `30`, unless the service explicitly tells you otherwise. These defaults match nearly every service.
5. Watch the live preview: a code appears when the secret is valid. Save the entry, then confirm the code on the service.

#### Import from another authenticator {#otp-import}

When you are moving codes from a phone app or another program, export from there first — a migration link, an `otpauth://` link, or a JSON file. Then, in the manager, choose `Import` → `From link or text` and paste it, use `From clipboard` with **Ctrl+V**, or choose `From QR image file` if what you saved was QR images. Duplicates are skipped, and the result tells you what came in and what did not, with reasons. Read that report before deleting anything from the old app.

<div class="verify">

**Check it worked:** the entry displays a code, clicking it copies the code, and the service accepts that code. Test this before you rely on it — ideally immediately after adding the entry, while the service's setup screen is still open.

</div>

<div class="mistakes">

**Common mistakes:**

- Deleting the entry from the old authenticator before confirming the new one works. Keep both until a code from RebConnect has been accepted.
- Changing the digits, period, or algorithm "to be safe". Non-default values produce codes the service rejects, with no hint as to why.
- Treating the secret like an ordinary config link and sharing it. Anyone who has the secret can generate your codes indefinitely, until you reset two-factor authentication on the service.

</div>

### Exporting {#otp-export}

You can export a single entry as an `otpauth://` link with a QR code, or export everything at once as an `otpauth-migration://` link with a QR code, or as a JSON file. Export when you are moving to a new device, or when you want an offline copy kept somewhere private. Treat every export like a password, because anyone who obtains the secret can generate your codes; an export should not simply live in your Downloads folder.

### Using a code in a profile {#otp-placeholder}

OpenVPN and OpenConnect profiles each have an `OTP` picker. The entry is chosen per profile: in that profile's picker you select which OTP entry it uses, and in the username or password you write the literal placeholder `{otp}`. When you connect, RebConnect replaces `{otp}` with the current code from the chosen entry. For HOTP entries, the counter advances at that point and the new value is saved.

For a VPN that asks for a username, a password, and a one-time code, set it up in this order:

1. Add the VPN's two-factor secret to the OTP Manager first, and confirm that a code from it works.
2. Edit the OpenVPN or OpenConnect profile.
3. In the profile's `OTP` picker, choose that entry. This choice belongs to this profile; other profiles can choose different entries.
4. In the password field — or the username, wherever the server expects the code — write `{otp}`, exactly that, braces included. It can form part of a longer value if the server expects the password and code together.
5. Save the profile and connect. At connection time, RebConnect substitutes the current code for `{otp}`.

<div class="example">

**Example:** the server wants your password immediately followed by the six-digit code. The password field holds your password with `{otp}` directly after it. You type nothing extra when connecting; the current code is substituted automatically, and the next connection uses a fresh one.

</div>

Note that `{otp}` is a literal placeholder, not a variable with options: that exact text is the only placeholder, there is no menu of alternatives, and it works in these VPN profile editors rather than in arbitrary fields elsewhere.

## Backup {#backup}

Go to `Basic Settings` → `Backup` to create one backup file containing the parts you tick. You decide what goes in, so a backup can be everything or only the parts you want to move or protect.

<figure class="shot">
  <img src="../../images/screens/basic-backup.webp" alt="Backup settings" loading="lazy">
  <figcaption>Basic Settings, Backup: choose what goes into the backup file and where it is kept.</figcaption>
</figure>

1. **Create backup**: choose the parts — profiles, routing profiles, settings, OTP entries, IP lists and custom icons — then **Create backup**.
2. **Restore backup**: pick a backup file and the parts to restore; the app restarts after restoring.

The parts you can include are:

- Profiles (groups and proxies)
- Routing profiles
- Settings
- OTP entries
- IP lists and scans
- Custom icons

Some things are never included: traffic statistics, logs, geo assets, and the API key file stay out of every backup. WebDAV credentials never enter a backup either, so restoring a backup never restores — or exposes — the password to your WebDAV server.

{% alert_warning() %}
**Backup files are not encrypted.** The `.thrbackup` file contains your server credentials and OTP secrets in readable form. Anyone who gets the file gets your configs and can generate your two-factor codes. Store it somewhere private, and encrypt the file yourself before putting it on shared or cloud storage.
{% end %}

That warning is the entire security model, so it is worth stating plainly: a backup is as sensitive as your passwords, and it should be handled like one. A private folder on an encrypted disk is a reasonable home for it. A public link, a shared drive, or a chat attachment is not.

### Make a backup {#backup-make}

1. Open `Basic Settings` → `Backup`.
2. Tick the parts to include. For a full safety net, tick everything: profiles, routing profiles, settings, OTP entries, IP lists and scans, and custom icons.
3. Create the backup and save the `.thrbackup` file somewhere private.
4. Make a note of anything you left out. In particular, a backup without OTP entries will not rescue your two-factor codes.

The moments that call for a backup are the moments before big changes: importing a large pile of configs, rewriting routing rules, reinstalling the system, or handing the computer to someone else.

### Restore a backup {#backup-restore}

1. Open `Basic Settings` → `Backup`, choose restore, and pick the `.thrbackup` file.
2. Choose which parts to bring back. Only the ticked parts are replaced; the rest of your current setup stays as it is.
3. Confirm. RebConnect replaces those parts and restarts.
4. After the restart, check the things that matter: your groups are present, the routing profile is the one you expect, and a test connection works.

Restore replaces; it does not merge. Restoring profiles over a setup you wanted to keep will overwrite that setup, so if there is any doubt, back up the current state first. Restoring settings also brings back host-level choices such as the API key, kill switch, and inbound authentication. Review those after restoring onto a different machine, because a kill switch that made sense on the old computer may surprise you on the new one.

<div class="verify">

**Check it worked:** after the restart, your groups and routing profiles are present, OTP entries show codes, and one known profile passes a URL test. If settings were among the restored parts, glance at `Settings` → `Network` to confirm the switches there are what this machine should have.

</div>

## WebDAV {#webdav}

If you want the same backup available on more than one of your own machines, backups can be stored on a WebDAV server you control, such as Nextcloud, a NAS, or any other WebDAV host. It is the same backup file, kept on your server instead of only on disk, so the warning above applies in full: the file is not encrypted, and you should use only a server and account you trust.

### Set up WebDAV {#webdav-setup}

1. Open `Basic Settings` → `Backup`, then open `WebDAV Settings`.
2. Enter the server URL, username, and password. Set the folder (the default is `RebConnect`) and a device name you will recognise in the backup list, such as the computer's name.
3. Decide whether to connect through the proxy. Turn it on if the WebDAV server is reachable only through your tunnel; leave it off if the server is on your local network.
4. Press `Test`. Correct the URL or credentials until the test passes; do not upload blind and hope.
5. Save the settings. These credentials are stored for WebDAV use only and are never written into a backup file.

### Upload and restore {#webdav-use}

1. `Upload to WebDAV` writes a timestamped backup together with an index entry.
2. On the other machine, `Restore from WebDAV` lists the available backups with their created time, device, platform, version, parts, and size.
3. Pick the backup from the right device and time, choose the parts, and restore. The file's checksum is verified before anything is applied.
4. Old backups can be deleted from the same list, so the folder does not grow forever.

Uploads are manual; there is no scheduled auto-backup. That is worth repeating because it shapes the habit you need: upload after changes you care about, at the same moments you would make a local backup. A WebDAV folder whose newest backup is from last year will faithfully restore last year's setup.
