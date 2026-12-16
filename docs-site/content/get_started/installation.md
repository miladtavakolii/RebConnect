+++
title = "Installation"
description = "Install RebConnect on Windows, Linux and macOS, and keep it updated."
weight = 10
toc = true
+++

Get the files from [Downloads](@/get_started/downloads.md). Every release offers an installer and a portable package; the portable one needs no installation and keeps its data next to the program.

## Windows {#windows}

Run the installer, or unzip the portable package anywhere and start the program. Tun mode and the kill switch need administrator rights for the core only: RebConnect asks once to grant them, and after that the program itself runs as a normal user.

## Linux {#linux}

Install the package for your distribution, or unpack the portable archive and run the binary. Tun mode and the kill switch need the core to run with root rights or capabilities; RebConnect asks to set that up the first time you use either.

Global hotkeys work on X11 and on KDE/Wayland. On other Wayland sessions they may be unavailable, and the app says so in Integration Settings.

## macOS {#macos}

Apple blocks apps without a signed certificate, so remove the quarantine flag once:

```text
xattr -d com.apple.quarantine /Applications/RebConnect.app
```

Move the app to `/Applications` before the first launch. The built-in privilege escalation opens Terminal to make the core setuid-root, and that step can fail while the app is still inside `~/Downloads`.

## First launch {#first-launch}

On first launch you get an empty **Default** group and a **Default** routing profile with no rules, which sends everything through the proxy. Add a subscription or a link from the `+` button on Home, run a latency test, and connect. The [Quick Start](@/get_started/configuration.md) walks through it.

The interface language follows your system by default. Change it in `Settings` → `Basic Settings` → `General` → `Language`; it takes effect after a restart. English, فارسی, العربية, Русский and 简体中文 are included.

## Updates {#updates}

`Settings` → `About` → `Check for updates` checks the latest RebConnect release and shows its release notes. To also receive beta versions, turn on `Allow updating to beta versions` in `Basic Settings` → `General`.

## Where your data lives {#data}

Profiles, subscriptions, routing profiles, settings and OTP entries live in a local database in the data folder. `Settings` → `Tools` → `Open config folder` opens it. Portable builds keep it in a `config` folder next to the program; installed builds use the per-user application data folder. To move to another computer, use a [backup](@/guides/otp_backup.md#backup) instead of copying files by hand.
