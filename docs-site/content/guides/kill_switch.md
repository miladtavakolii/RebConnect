+++
title = "Kill switch"
description = "Block all traffic outside RebConnect while it runs."
weight = 30
toc = true
+++

The kill switch blocks all traffic that does not go through RebConnect while it runs, even when no profile is on. If the connection drops, nothing leaks out of your real network. Use it for sensitive sites and services.

## Turn it on {#enable}

`Settings` → `Network` → `Kill switch`. The same option is in `Basic Settings` under `Protection`.

The kill switch needs the core to run with administrator or root rights, like Tun mode. RebConnect asks for them if they are missing.

## What to expect {#expect}

- With the kill switch on and no profile running, your internet is blocked on purpose. Start a profile, or turn the switch off.
- The status area and the start button tell you when the kill switch is armed, blocking or failed.
- If it cannot arm, RebConnect shows why and keeps blocking instead of letting traffic through.

## Turn it off {#disable}

Turn the same switch off. A confirmation appears if a connection is running.
