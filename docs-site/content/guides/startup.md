+++
title = "Start with the system"
description = "Start RebConnect at boot and reconnect to the last config in the last mode."
weight = 40
toc = true
+++

Two options in `Settings` → `Network` work together:

- `Start with system` starts RebConnect when you sign in (Windows, Linux and macOS).
- `Remember last proxy` reconnects the config that was running when you closed the app, and restores `System Proxy` and `Tun Mode` the way they were.

With both on, a restart brings you back to where you were. For example, config X in Tun mode comes back as config X in Tun mode.

Tun mode and the kill switch need administrator or root rights. Without them, RebConnect starts and says it could not restore the mode.
