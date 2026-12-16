+++
title = "Downloads"
description = "Where to get RebConnect for Windows, Linux and macOS."
weight = 15
toc = true
+++

Installers and portable packages for every release are on [GitHub Releases](https://github.com/rebeccapanel/RebConnect/releases). Pick your system, then follow [Installation](@/get_started/installation.md).

## Which package {#which-package}

| System | Choose |
| --- | --- |
| Windows | The installer for a normal setup, or the portable ZIP if you want no installation |
| Linux | The package for your distribution (deb, rpm, AUR), or the portable archive |
| macOS | The app bundle; move it to `/Applications` before the first launch |

The portable packages keep all data in a `config` folder next to the program, which makes them easy to carry or delete. Installed packages keep data in your user profile.

## Verify what you downloaded {#verify}

Only download RebConnect from the GitHub repository above. A proxy client sees all your traffic, so a copy from an unknown mirror is a real risk, not a formality. If a site offers you a "premium" or "unlocked" build, it is not RebConnect.

## Building from source {#building}

RebConnect needs Qt 6, CMake, Ninja and a C++20 compiler; the Go core is built from `core/`.

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/gcc_64
cmake --build build
```

## Older versions {#older-versions}

Every release stays on the Releases page. Downgrading is possible, but a newer database may not open in an older build, so take a [backup](@/guides/otp_backup.md#backup) before you go back.
