+++
title = "Downloads"
description = "Where to get RebConnect for Windows, Linux and macOS."
weight = 15
toc = true
+++

Installers and portable packages for every release are on [GitHub Releases](https://github.com/rebeccapanel/RebConnect/releases). That page is the only official source. This page helps you pick the right file on it; then follow [Installation](@/get_started/installation.md) for the steps on your system.

## Which package {#which-package}

First find your system, then decide between installing and portable. Installed is the normal choice for your own computer: shortcuts, updates and data in your user profile. Portable needs no installation and keeps everything in one folder — good for a USB stick, a computer where you cannot install software, or trying the app before deciding.

| System | Choose | Pick portable instead when |
| --- | --- | --- |
| Windows | The installer for a normal setup | You cannot install software, or want it on a USB stick: the portable ZIP |
| Linux | The package for your distribution (deb, rpm, AUR) | Your distribution has no matching package: the portable archive |
| macOS | The app bundle; move it to `/Applications` before the first launch | — |

The portable packages keep all data in a `config` folder next to the program, which makes them easy to carry or delete. Installed packages keep data in your user profile. Either way the app itself is identical; only where the files live changes, and you can switch later by taking a [backup](@/guides/otp_backup.md#backup) and restoring it in the other build.

<div class="example">

**Example:** you use a Windows laptop that is yours, so you take the installer. Your friend wants to try RebConnect on a work laptop where installing is blocked, so they take the portable ZIP, unzip it in their user folder, and run it from there. Both of you paste the same kind of subscription link and follow the same Quick Start.

</div>

### Step by step on the Releases page {#releases-steps}

1. Open [GitHub Releases](https://github.com/rebeccapanel/RebConnect/releases). The newest release is at the top.
2. Read its notes quickly; they say what changed and whether anything needs your attention.
3. In the assets list, find the file for your system and your choice above — installer or portable.
4. Download it, then continue with [Installation](@/get_started/installation.md) for your system.

If the assets list looks empty, expand it: GitHub sometimes folds long asset lists behind a small toggle. If there is genuinely no file for your system, do not grab a random build from a search result — see the next section.

## Verify what you downloaded {#verify}

Only download RebConnect from the GitHub repository above. A proxy client sees all your traffic, so a copy from an unknown mirror is a real risk, not a formality. A modified client could quietly send your traffic somewhere else, and you would have no way to notice from the interface.

Practical checks before you run anything:

- The address bar really says `github.com/rebeccapanel/RebConnect` — not a look-alike name.
- The file came from the Releases page of that repository, not from a forum attachment, a chat file, or a "download accelerator" site.
- If a site offers you a "premium" or "unlocked" build, it is not RebConnect. The real app is free and open-source; there is nothing to unlock.

## Building from source {#building}

Most people never need this. Building is for developers, for systems with no package, or for checking the code yourself. RebConnect needs Qt 6, CMake, Ninja and a C++20 compiler; the Go core is built from `core/`.

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/gcc_64
cmake --build build
```

Replace `/path/to/Qt/6.x/gcc_64` with the real path of your Qt 6 installation. If CMake cannot find Qt, that path is almost always the reason. A build you made yourself behaves like the portable package: keep its data folder safe if you rebuild over it.

## Older versions {#older-versions}

Every release stays on the Releases page, so you can go back if a new version misbehaves on your machine. Downgrading is possible, but a newer database may not open in an older build, so take a [backup](@/guides/otp_backup.md#backup) before you go back. With a backup you can return to the new version and restore everything; without one, a failed downgrade can mean re-adding your subscriptions by hand.

<div class="mistakes">

**Common download mistakes:**

- **Downloading from a mirror or a chat file.** Only the official GitHub Releases page is trustworthy for a program that sees all your traffic.
- **Picking the portable ZIP and unzipping it into a protected folder.** Use a folder you can write to, or settings will not save.
- **Grabbing an old version "because it worked".** Old versions miss fixes. Try the newest first, and downgrade only with a backup in hand.
- **Looking for a phone version here.** This project is desktop only; your subscription link is what carries over to mobile clients.

</div>

<div class="verify">

**Check it worked:** you have one file, downloaded from `github.com/rebeccapanel/RebConnect/releases`, matching your system, and you know whether it is the installer or the portable package. Next: [Installation](@/get_started/installation.md).

</div>
