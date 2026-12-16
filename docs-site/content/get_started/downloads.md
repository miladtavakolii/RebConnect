+++
title = "Downloads"
description = "Where to get RebConnect for Windows, Linux and macOS."
weight = 15
toc = true
+++

RebConnect is distributed through [GitHub Releases](https://github.com/rebeccapanel/RebConnect/releases), and that page is the only official source for installers and portable packages. If you obtained the program anywhere else — a mirror, a file-sharing link, an attachment in a chat — treat it as untrusted and replace it with a copy from Releases before you use it. This page explains how to choose the right file there; the actual setup steps for each system are covered in [Installation](@/get_started/installation.md).

You do not need an account on GitHub to download. You also do not need to decide anything permanent at this stage: the installer and the portable package contain the same application, and moving from one to the other later is a matter of taking a [backup](@/guides/otp_backup.md#backup) and restoring it, as explained below.

## Which package {#which-package}

Two questions decide which file you take. First, which operating system are you on? Second, do you want RebConnect installed on that machine, or kept self-contained in a folder you control?

An installed copy is the ordinary choice for a computer that belongs to you. It integrates with the system in the usual ways — shortcuts where you expect them, removal through the system's normal mechanism — and it stores your profiles, subscriptions and settings in your user profile, separate from the program files. Updating then means installing the newer package over the old one; your data stays where it was.

A portable copy needs no installation at all. You unpack it into a folder and run it from there, and everything it needs to remember lives in a `config` folder beside the program. That makes it the right choice when you cannot install software (a work laptop with restrictions, for example), when you want to carry RebConnect on a USB stick between machines, or when you simply want to try the application before committing to it. Deleting a portable copy is equally simple: remove the folder, and nothing is left behind in your user profile.

| System | Choose | Pick portable instead when |
| --- | --- | --- |
| Windows | The installer, for a normal setup on your own machine | Installing is not allowed, or you want the app on a USB stick: take the portable ZIP |
| Linux | The package built for your distribution (deb, rpm, or AUR) | No package matches your distribution: take the portable archive |
| macOS | The app bundle, moved into `/Applications` before you launch it the first time | — |

A few notes per system:

- **Windows.** The installer and the portable ZIP run the identical program. The difference is only where your data lives and whether the system knows the app is there. If you start portable and later install properly, restore a backup into the installed copy and carry on; nothing about your subscriptions changes.
- **Linux.** Prefer the package for your distribution when one exists, because your package manager then handles installation, updates and removal along with everything else on the system. The portable archive is the fallback for distributions without a matching package — it runs the same way, but you are responsible for replacing it yourself when a new version appears.
- **macOS.** There is one form of the download: the app bundle. Move it into `/Applications` first and launch it from there, rather than running it from the folder it downloaded into, so that it has a stable home and your data ends up in the expected place.

Whichever form you choose, the application itself does not change: the same interface, the same subscription handling, the same routing. The choice is purely about where files live and how updates reach you, which is why switching later is painless. Take a [backup](@/guides/otp_backup.md#backup) in the copy you are leaving, install or unpack the other form, and restore the backup there.

{% alert_info() %}
Not sure which to take? If the computer is yours and you expect to keep using RebConnect, install it. If you are evaluating the app, or the machine is not yours to modify, go portable — you can always install later and bring your setup with you through a backup.
{% end %}

<div class="example">

**Example:** your own Windows laptop gets the installer, so RebConnect sits in your user profile like any other program. A colleague who wants to try it on a locked-down work laptop takes the portable ZIP instead, unpacks it into a folder in their user directory, and runs it from there without installing anything. Both of you then add the same kind of subscription link and follow the same first-run steps; the only difference is where each copy keeps its data.

</div>

### Step by step on the Releases page {#releases-steps}

1. Open [GitHub Releases](https://github.com/rebeccapanel/RebConnect/releases). Releases are listed newest first, so the current version is the one at the top.
2. Skim the release notes before downloading. They describe what changed and call out anything that needs your attention — for instance, a change you should know about before upgrading an existing setup.
3. Look in the **Assets** list of that release and find the file that matches your system and the form you chose above: installer or portable.
4. Download that one file, then continue with [Installation](@/get_started/installation.md) and follow the section for your system.

If the **Assets** list appears empty or truncated, expand it — GitHub folds long lists of files behind a toggle, and the file you need is usually hidden there rather than missing. If, after expanding, there is genuinely no package for your system in the newest release, do not substitute a build you found through a search engine. Check whether an older release carries a package for your system, or consider [building from source](#building); both are safer than an unknown binary.

## Verify what you downloaded {#verify}

Verification here means one thing above all: confirming that the file in your downloads folder really came from the project's own repository. RebConnect is a proxy client — by design, your traffic passes through it. A tampered copy could route that traffic somewhere else, or record it, and nothing in the interface would look any different. For a program in this position, the source of the download is not a formality; it is the main security decision you make.

{% alert_warning() %}
Download RebConnect only from `github.com/rebeccapanel/RebConnect`. A copy from any other site, mirror or chat message should be deleted, not run — even if it has the right name and icon.
{% end %}

Before you run anything, run through these checks:

- **The address is exact.** The browser's address bar should show `github.com/rebeccapanel/RebConnect` — that owner, that repository name, spelled exactly. Look-alike names with an extra letter or a different owner are a standard trick.
- **The file came from Releases.** It should be an asset attached to a release in that repository, not a file attached to a forum post, sent in a chat, or served by a "download accelerator" or software-catalog site that repackages other people's programs.
- **Nobody is selling you an unlock.** RebConnect is free and open-source. A "premium", "pro" or "unlocked" build is not a better edition of RebConnect; it is something else wearing its name.
- **A hash from the same untrusted place proves nothing.** If someone sends you a file together with a checksum in the same message, the checksum only confirms the file matches what that person sent. It says nothing about whether the file is genuine.

If any of these checks fail, delete the file and download again from Releases. It takes a minute, and it removes the one risk you cannot detect later from inside the app.

## Building from source {#building}

Most users should never need this section, and if a package exists for your system, using it is the better choice: it is the build the project itself publishes. Building from source is for developers, for systems with no suitable package, and for anyone who wants to inspect or modify the code before running it.

You will need Qt 6, CMake, Ninja and a C++20 compiler. The graphical application is C++/Qt; the proxy core, RebCore, is written in Go and is built from the `core/` directory of the repository, and the `rebctl` command-line tool comes with it. Clone the repository, then configure and build:

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/gcc_64
cmake --build build
```

Replace `/path/to/Qt/6.x/gcc_64` with the actual location of your Qt 6 installation. If CMake stops with an error saying it cannot find Qt, that path is almost always the cause: check that it points at the Qt 6 kit for your compiler and architecture, not at the top of the Qt folder or at a Qt 5 installation.

A build you compile yourself behaves like the portable package: it keeps its data in a `config` folder next to the program rather than in your user profile. Remember that when you rebuild — if you overwrite or clean the directory containing your working build, keep the `config` folder, or take a [backup](@/guides/otp_backup.md#backup) first, so your subscriptions and settings survive the rebuild.

## Older versions {#older-versions}

Previous releases remain available on the Releases page, below the current one. Going back to an older version is reasonable when a new release misbehaves on your particular machine and you need a working setup today rather than after a fix. It is not a good long-term position: older versions miss later fixes, including ones that matter for a program handling all your traffic, so treat a downgrade as a temporary measure and return to the current release when you can.

The one real hazard in downgrading is your data. A newer version may store its database in a form an older build does not understand, and the older build may then fail to open it — or worse, start as if you had no setup at all. Protect yourself before you go back:

1. Take a [backup](@/guides/otp_backup.md#backup) of your current setup while the newer version is still installed and working.
2. Download the older package for your system from Releases and install or unpack it.
3. If the older version does not pick up your existing data, restore the backup into it.

With a backup in hand, the trip back is reversible: reinstall the current release, restore, and you are where you started. Without one, a downgrade that goes wrong can mean re-adding every subscription and rebuilding your settings by hand.

<div class="mistakes">

**Common download mistakes:**

- **Taking the file from a mirror, a catalog site or a chat.** For a program that sees all your traffic, only the official GitHub Releases page is trustworthy; everything else is a risk you cannot inspect away.
- **Unpacking the portable ZIP into a protected folder.** If the folder is not writable by your user, the `config` folder cannot be created or updated and your settings will not save. Use a folder you own.
- **Reaching for an old version because it "worked before".** Start with the current release; downgrade only for a specific problem, and only with a backup taken first.
- **Choosing the Linux portable archive when a distribution package exists.** It works, but you give up package-manager updates for no benefit.
- **Looking for a phone version on this page.** RebConnect is a desktop application for Windows, Linux and macOS. What carries over to a mobile client is your subscription link, not this download.

</div>

<div class="verify">

**Check it worked:** you have exactly one downloaded file, it came from `github.com/rebeccapanel/RebConnect/releases`, it matches your operating system, and you know whether it is the installer or the portable package and where it will keep your data. Next: [Installation](@/get_started/installation.md).

</div>
