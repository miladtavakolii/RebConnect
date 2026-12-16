+++
title = "Installation"
description = "Install RebConnect on Windows, Linux and macOS, and keep it updated."
weight = 10
toc = true
+++

Get the files from [Downloads](@/get_started/downloads.md). Every release offers an installer and a portable package; the portable one needs no installation and keeps its data next to the program. Not sure which to pick? The installer is the normal choice for your own computer. The portable package is for a USB stick, a work computer where you cannot install software, or simply trying the app before committing — delete the folder and every trace is gone.

One idea runs through this page: RebConnect itself always runs as your normal user. Only the core — the engine that creates the virtual adapter in Tun mode and enforces the kill switch — needs administrator or root rights, and the app asks for those once, the first time you use either feature. If you only ever use `System Proxy`, you will never see that prompt.

## Windows {#windows}

### With the installer {#windows-installer}

1. Download the installer from [Downloads](@/get_started/downloads.md) and run it.
2. Follow the wizard; the defaults are fine. When it finishes, start RebConnect from the Start menu or the desktop shortcut.
3. You should see the main window with an empty **Default** group on `Home`. That is the whole installation — go to the [Quick Start](@/get_started/configuration.md).

If Windows shows a blue "Windows protected your PC" screen, that is SmartScreen reacting to an unsigned program, which is common for open-source software. Click `More info`, then `Run anyway`, but only if you downloaded the file from the official GitHub Releases page.

### Portable, without installing {#windows-portable}

1. Download the portable ZIP and unzip it anywhere you can write to — your user folder or a USB stick, not `Program Files`.
2. Start the program inside the unzipped folder.
3. Your data appears in a `config` folder next to the program. Moving the folder moves your configs with it.

Tun mode and the kill switch need administrator rights for the core only: RebConnect asks once to grant them, and after that the program itself runs as a normal user. If you decline that prompt, everything else still works; only `Tun Mode` and the kill switch stay unavailable until you allow it.

## Linux {#linux}

### With a package {#linux-package}

1. Download the package for your distribution (deb, rpm, or AUR) from [Downloads](@/get_started/downloads.md).
2. Install it with your package manager, the same way you install any other program.
3. Start RebConnect from your applications menu. You should land on `Home` with an empty **Default** group.

### Portable archive {#linux-portable}

1. Download and unpack the portable archive in a folder you own.
2. Run the binary inside it.
3. Data is kept in a `config` folder next to the program, so the whole setup is one folder you can copy or delete.

Tun mode and the kill switch need the core to run with root rights or capabilities; RebConnect asks to set that up the first time you use either. Declining is safe: `System Proxy` and everything else keep working, and you can allow it later by simply trying `Tun Mode` again.

Global hotkeys work on X11 and on KDE/Wayland. On other Wayland sessions they may be unavailable, and the app says so in Integration Settings. That only affects system-wide hotkeys; shortcuts inside the window always work.

## macOS {#macos}

macOS needs two extra steps because Apple blocks apps without a signed certificate. Do them in this order:

1. Move the app to `/Applications` **before** the first launch. Do not run it from `~/Downloads`: the built-in privilege escalation opens Terminal to make the core setuid-root, and that step can fail while the app is still inside `~/Downloads`.
2. Open `Terminal` and remove the quarantine flag once:

```text
xattr -d com.apple.quarantine /Applications/RebConnect.app
```

3. Start RebConnect from `/Applications` or Launchpad. You should see `Home` with an empty **Default** group.

If macOS still says the app "is damaged" or "cannot be opened", the quarantine flag is still there — usually because the command was run before moving the app, or with a different path. Move the app to `/Applications` first, then run the command exactly as written.

## First launch {#first-launch}

On first launch you get an empty **Default** group and a **Default** routing profile with no rules, which sends everything through the proxy. Nothing is connected yet, and that is expected: the app has no servers until you add some. Add a subscription or a link from the `+` button on Home, run a latency test, and connect. The [Quick Start](@/get_started/configuration.md) walks through it step by step.

<figure class="shot">
  <img src="../../images/screens/home.webp" alt="RebConnect on first launch: empty Default group" loading="lazy">
  <figcaption>First launch. The Default group is empty until you add a subscription or a link with the + button.</figcaption>
</figure>

The interface language follows your system by default. Change it in `Settings` → `Basic Settings` → `General` → `Language`; it takes effect after a restart. English, فارسی, العربية, Русский and 简体中文 are included. If the window looks mirrored after switching to a right-to-left language, that is correct — the whole layout follows the language direction.

<div class="example">

**Example, start to finish on Windows:** you download the installer, run it, and open RebConnect. `Home` shows the empty **Default** group and the status area says `Not Running`. You paste your subscription link (next page), configs appear, you test them, pick one, and turn on `Tun Mode`. Windows asks once for administrator rights for the core; you allow it. The status now shows your profile and `Tun mode`. Every later launch skips the prompt.

</div>

## Updates {#updates}

`Settings` → `About` → `Check for updates` checks the latest RebConnect release and shows its release notes. Read the notes before updating if you rely on a specific behaviour; they say what changed in plain language. To also receive beta versions, turn on `Allow updating to beta versions` in `Basic Settings` → `General`. Leave that off if you want only stable releases — beta builds can contain unfinished changes.

Updating never deletes your configs: profiles, subscriptions and settings live in the data folder, separate from the program files. With the portable package, replace the program files but keep the `config` folder, or your setup goes with it.

## Where your data lives {#data}

Profiles, subscriptions, routing profiles, settings and OTP entries live in a local database in the data folder. `Settings` → `Tools` → `Open config folder` opens it — use that instead of hunting through system folders, because the exact path differs per system and install type. Portable builds keep it in a `config` folder next to the program; installed builds use the per-user application data folder.

To move to another computer, use a [backup](@/guides/otp_backup.md#backup) instead of copying files by hand. A backup is one file you can carry over and restore, and it knows which parts belong together; copying database files while the app is running can produce a broken copy.

<div class="mistakes">

**Common installation mistakes:**

- **Running the macOS app from Downloads.** Move it to `/Applications` first, then remove the quarantine flag, then launch.
- **Unzipping the portable build into a protected folder.** If the program cannot write its `config` folder, settings will not save. Use a folder you own.
- **Declining the administrator prompt and expecting Tun mode.** The prompt is only for the core, only once, and only `Tun Mode` and the kill switch need it. `System Proxy` works without it.
- **Deleting the portable folder to "reinstall".** That deletes your configs too, because they live inside it. Back up first.

</div>

<div class="verify">

**Check it worked:** RebConnect opens to `Home`, the sidebar shows `Home`, `Routing`, `Subscriptions`, `Logs`, `Connections` and `Settings`, the **Default** group is there (empty is fine), and the status area at the bottom of the sidebar says `Not Running`. If you see that, installation is done — the next page adds your first configs.

</div>
