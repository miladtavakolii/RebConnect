+++
title = "Installation"
description = "Install RebConnect on Windows, Linux and macOS."
weight = 10
toc = true
+++

Get the files from [Downloads](@/get_started/downloads.md).

## Windows {#windows}

Run the installer, or unzip the portable package anywhere and start `RebConnect.exe`. Tun mode and the kill switch need administrator rights: RebConnect asks for them the first time you use either.

## Linux {#linux}

Install the package for your distribution, or unpack the portable archive and run the `RebConnect` binary. Tun mode and the kill switch need the core to run with root rights, and RebConnect asks to set that up.

## macOS {#macos}

Apple blocks apps without a signed certificate, so remove the quarantine flag once:

```text
xattr -d com.apple.quarantine /path/to/RebConnect.app
```

Move the app to `/Applications` before the first launch. The built-in privilege escalation opens `Terminal` to make the core setuid-root, and that can fail while the app is still in `Downloads`.

## Updates {#updates}

`Settings` → `About` → `Check for updates` looks at the latest release of RebConnect.
