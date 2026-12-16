+++
title = "Installation"
description = "Install RebConnect on Windows, Linux and macOS, and keep it updated."
weight = 10
toc = true
+++

This page takes you from having no copy of RebConnect to having it open on your computer, ready for its first configuration. By the end, the app will be running, you will see the empty **Default** group on **Home**, and you will know where your data is kept and how updates work. You do not need a server or a subscription link to install the program; adding configs is the next page, the [Quick Start](@/get_started/configuration.md).

Before you start, decide which of the two packages on the [Downloads](@/get_started/downloads.md) page suits you. Every release offers an installer and a portable package. The installer is the normal choice for your own computer: it places the program in the usual location and gives you the usual shortcuts and menu entries. The portable package needs no installation at all and keeps its data in a folder next to the program, which makes it the right choice for a USB stick, for a work computer where you cannot install software, or for simply trying the app before committing to it. With the portable package, deleting the folder removes every trace of the program and its data together.

One principle applies on every operating system, so it is worth understanding before you meet a permission prompt: RebConnect itself always runs as your normal user. Only the core — the engine that creates the virtual adapter in Tun mode and enforces the kill switch — needs administrator or root rights. The app asks for those rights once, the first time you use either feature, and not during installation. If you only ever use **System Proxy**, you will never see that prompt at all, because **System Proxy** needs no administrator rights.

## Windows {#windows}

### With the installer {#windows-installer}

1. Download the installer from [Downloads](@/get_started/downloads.md) and run it.
2. Follow the wizard. The defaults are fine for a normal installation, so you can accept them as they are.
3. When the wizard finishes, start RebConnect from the Start menu or the desktop shortcut.
4. Check what you see: the main window should open on **Home** with an empty **Default** group. That empty group is correct — no configs exist yet — and it means the installation is complete.

{% alert_warning() %}
Windows may interrupt the first run with a blue "Windows protected your PC" screen. That is SmartScreen reacting to a program without a signed certificate, which is common for open-source software. If, and only if, you downloaded the file from the official GitHub Releases page, click **More info** and then **Run anyway** to continue. If the file came from anywhere else, stop and download it again from the official page instead.
{% end %}

### Portable, without installing {#windows-portable}

1. Download the portable ZIP from [Downloads](@/get_started/downloads.md).
2. Unzip it somewhere you can write to, such as your user folder or a USB stick. Do not unzip it into `Program Files`, because the program needs to write its data next to itself and that folder is protected.
3. Start the program inside the unzipped folder. The main window opens on **Home** with the empty **Default** group, exactly as with the installer.
4. Look inside the folder after the first launch: your data appears in a `config` folder next to the program. Because the data travels with the program, moving the whole folder to another place moves your configs with it.

On Windows, **Tun Mode** and the kill switch need administrator rights for the core only. RebConnect asks you to grant them once, the first time you turn on either feature; after that, the program itself continues to run as a normal user and later launches do not repeat the prompt. If you decline the prompt, nothing breaks: everything else still works, and only **Tun Mode** and the kill switch stay unavailable until you allow the rights.

## Linux {#linux}

### With a package {#linux-package}

1. Download the package for your distribution — deb, rpm, or AUR — from [Downloads](@/get_started/downloads.md). Pick the one that matches the package manager your distribution already uses.
2. Install it with your package manager, in the same way you install any other program on your system.
3. Start RebConnect from your applications menu.
4. Check what you see: you should land on **Home** with an empty **Default** group. As on the other systems, the empty group simply means no configs have been added yet.

### Portable archive {#linux-portable}

1. Download the portable archive from [Downloads](@/get_started/downloads.md) and unpack it in a folder you own.
2. Run the binary inside the unpacked folder.
3. Check the folder after the first launch: the data is kept in a `config` folder next to the program, so the whole setup is a single folder you can copy to another place or delete when you no longer want it.

On Linux, **Tun Mode** and the kill switch need the core to run with root rights or capabilities. RebConnect asks to set that up the first time you use either feature; it does not ask during installation, and **System Proxy** never needs it. Declining is safe: **System Proxy** and everything else keep working, and if you change your mind later you can allow it then by simply trying **Tun Mode** again.

One Linux-specific note concerns keyboard shortcuts. Global hotkeys — shortcuts that work while other programs are in front — work on X11 and on KDE/Wayland. On other Wayland sessions they may be unavailable, and the app says so in **Integration Settings** rather than failing silently. This limitation only affects system-wide hotkeys; shortcuts inside the RebConnect window always work.

## macOS {#macos}

macOS asks for two extra steps, because Apple blocks apps that do not carry a signed certificate. The steps are simple, but their order matters, so do them exactly in this sequence:

1. Move the app to `/Applications` **before** the first launch. Do not run it from `~/Downloads`: the built-in privilege escalation opens Terminal to make the core setuid-root, and that step can fail while the app is still inside `~/Downloads`.
2. Open `Terminal` and remove the quarantine flag once, with this command:

```text
xattr -d com.apple.quarantine /Applications/RebConnect.app
```

3. Start RebConnect from `/Applications` or from Launchpad.
4. Check what you see: **Home** with an empty **Default** group, the same starting point as on Windows and Linux.

{% alert_warning() %}
If macOS still says the app "is damaged" or "cannot be opened", the quarantine flag is still present. That usually happens because the command was run before the app was moved, or with a different path than the one above. The fix is to repeat the steps in order: move the app to `/Applications` first, then run the command exactly as written, then launch the app.
{% end %}

## First launch {#first-launch}

Whichever system and package you chose, the first launch looks the same. You get an empty **Default** group and a **Default** routing profile with no rules, which sends everything through the proxy. Nothing is connected yet, and that is expected rather than a sign of a failed installation: the app has no servers until you add some. When you are ready, add a subscription or a link from the **+** button on **Home**, run a latency test, and connect. The [Quick Start](@/get_started/configuration.md) walks through that process step by step.

<figure class="shot">
  <img src="../../images/screens/home.webp" alt="RebConnect on first launch: empty Default group" loading="lazy">
  <figcaption>First launch. The Default group is empty until you add a subscription or a link with the + button.</figcaption>
</figure>

The interface language follows your system by default, so on most computers there is nothing to change. If you want a different language, set it in **Settings** → **Basic Settings** → **General** → **Language**; the change takes effect after a restart. English, فارسی, العربية, Русский and 简体中文 are included. If the window looks mirrored after you switch to a right-to-left language, that is correct behaviour — the whole layout follows the direction of the language.

{% alert_info() %}
**Example, start to finish on Windows:** you download the installer, run it, and open RebConnect. **Home** shows the empty **Default** group and the status area says **Not Running**. You paste your subscription link (the next page explains how), the configs appear, you test them, pick one, and turn on **Tun Mode**. Windows asks once for administrator rights for the core, and you allow it. The status now shows your profile and **Tun mode**. Every later launch skips the prompt, because the rights were granted that one time.
{% end %}

## Updates {#updates}

To check for a newer version, go to **Settings** → **About** → **Check for updates**. This checks the latest RebConnect release and shows its release notes, so you can see what the new version contains before you take it. Read the notes before updating if you rely on a specific behaviour; they describe what changed in plain language, and it is easier to decide with that information than to wonder afterwards.

By default you are offered stable releases only. If you also want beta versions, turn on **Allow updating to beta versions** in **Basic Settings** → **General**. Leave that option off if you prefer only stable releases, because beta builds can contain unfinished changes.

Updating never deletes your configs. Profiles, subscriptions and settings live in the data folder, separate from the program files, so replacing the program leaves your setup untouched. The one case that needs care is the portable package: when you update it by hand, replace the program files but keep the `config` folder, or your setup goes with it.

## Where your data lives {#data}

Profiles, subscriptions, routing profiles, settings and OTP entries live together in a local database inside the data folder. You rarely need to know the exact path, and it differs per system and install type, so instead of hunting through system folders use **Settings** → **Tools** → **Open config folder**, which opens the right folder for you. In general terms, portable builds keep the data in a `config` folder next to the program, while installed builds use the per-user application data folder.

If you move to another computer, carry your setup over with a [backup](@/guides/otp_backup.md#backup) rather than copying files by hand. A backup is a single file you can take with you and restore, and it knows which parts belong together. Copying database files while the app is running, by contrast, can produce a broken copy.

{% alert_warning() %}
**Common installation mistakes:**

- **Running the macOS app from Downloads.** Move it to `/Applications` first, then remove the quarantine flag, then launch it — in that order.
- **Unzipping the portable build into a protected folder.** If the program cannot write its `config` folder, your settings will not save. Use a folder you own.
- **Declining the administrator prompt and then expecting Tun mode.** The prompt is only for the core, it appears only once, and only **Tun Mode** and the kill switch need it. **System Proxy** works without it.
- **Deleting the portable folder to "reinstall".** Your configs live inside that folder, so deleting it deletes them too. Make a backup first.
{% end %}

{% alert_info() %}
**Check it worked:** RebConnect opens to **Home**, the sidebar shows **Home**, **Routing**, **Subscriptions**, **Logs**, **Connections** and **Settings**, the **Default** group is there (empty is fine), and the status area at the bottom of the sidebar says **Not Running**. If you see all of that, the installation is done — the next page adds your first configs.
{% end %}
