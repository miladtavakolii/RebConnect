+++
title = "Start with the system"
description = "Launch RebConnect at sign-in and reconnect to the last profile in the last mode."
weight = 120
toc = true
+++

Two switches in `Settings` → `Network` work together:

| Switch | Effect |
| --- | --- |
| Start with system | RebConnect launches when you sign in |
| Remember last profile | On launch, restart the last profile in its last mode: System Proxy, Tun Mode, or both |

With both on, a restart returns you to the same config in the same mode without touching anything. Subscriptions marked `Update when the app starts` refresh a few seconds after launch, and the remembered profile reconnects with fresh data.

Useful companions in `Basic Settings` → `General`:

- `Hide main window at startup` starts in the tray.
- A global hotkey for `Trigger main window` brings it back; see [Shortcuts](@/guides/shortcuts.md#global-hotkeys).

> [!NOTE]
> Tun mode and the kill switch need core privileges. Once granted, startup reconnects without asking again. If privilege requests are disabled in `Basic Settings` → `Security`, Tun cannot start until you grant them another way.
