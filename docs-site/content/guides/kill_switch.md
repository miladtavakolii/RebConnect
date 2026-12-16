+++
title = "Kill switch"
description = "Block all traffic outside RebConnect while it runs, so a dropped tunnel never leaks your real address."
weight = 110
toc = true
+++

The kill switch blocks all traffic that does not go through RebConnect while it runs, even when no profile is on. If the connection drops, nothing leaks out of your real network. Use it for sensitive sites and services.

## Turn it on {#turn-on}

`Settings` → `Network` → `Kill switch`. The same switch is in `Basic Settings` → `Security` → `Protection`. It needs administrator or root rights for the core, like Tun mode.

## What it does {#behaviour}

- While RebConnect runs, traffic that would bypass it is blocked at the OS level.
- With no profile started, you have no internet through the blocked paths. That is the point, and also the most common confusion: if the internet is dead and nothing is running, check this switch first.
- Starting a profile restores connectivity through the tunnel. Stopping the profile does not open the network while the switch stays on.
- Turning the switch off, or quitting RebConnect, removes the block.

Pair it with Tun mode for full coverage. With only the system proxy, programs that ignore proxy settings are blocked rather than proxied, which is safe but may surprise you.

## When to use it {#when}

- Services that must never see your real address, even for a second during a reconnect.
- Untrusted networks where a dropped tunnel would expose traffic.
- Any setup where "no connection" is better than "direct connection".

If you only browse and a leak costs nothing, leave it off; you will have fewer "why is the internet dead" moments.

## Check it worked {#check-it-worked}

<div class="verify"><p><b>Check it worked:</b> with the switch on and the profile stopped, a harmless page fails to load instead of loading directly; start the profile and it loads through the tunnel. Never make this check with a sensitive account.</p></div>
