+++
title = "System Proxy and Tun mode"
description = "How traffic enters RebConnect: system proxy, Tun mode, both together, and sharing with other devices."
weight = 30
toc = true
+++

Starting a profile runs the core. `System Proxy` and `Tun Mode` decide how your traffic gets into it. They are independent switches on the Home connect card, and both can be on at once. Routing rules apply either way.

<figure class="shot">
  <img src="../../images/diagrams/proxy-vs-tun.webp" alt="Diagram comparing System Proxy and Tun Mode" loading="lazy">
  <figcaption>System Proxy covers programs that follow it; Tun Mode covers the whole computer.</figcaption>
</figure>

## System Proxy {#system-proxy}

RebConnect sets the operating system proxy to its local inbound, `127.0.0.1:2080` by default. Browsers and every program that follows the system proxy go through it. Programs with their own proxy setting can point at the same address manually; the sidebar status shows it as `Mixed: 127.0.0.1:2080`, one port serving both SOCKS and HTTP.

System Proxy needs no administrator rights and switches instantly. Its limit is coverage: games, many command-line tools and anything that ignores proxy settings bypass it, and DNS may still resolve outside.

## Tun Mode {#tun}

Tun mode creates a virtual network adapter and routes the whole computer through RebConnect: every program, every protocol, and DNS. It is the mode to use when you want nothing to leak around the proxy.

It needs administrator (Windows) or root (Linux, macOS) rights for the core, asked once. Options such as MTU, IPv6, strict route and private-range bypass are in `Settings` → `General` → `Tun Settings`, documented in [Settings](@/guides/settings.md#tun-settings).

If Tun fails to start, the Tun Settings dialog has a `Restart core` button that stops the running profile and restarts the core cleanly.

## Both together {#both}

With both on, programs that follow the system proxy enter through the proxy inbound and everything else through the adapter. This is a common setup: the browser is fast and explicit, and nothing else escapes. The connect card subtitle shows which mode is carrying traffic: `Tun mode`, `System proxy`, or `Local proxy only` when neither is on but a profile is running for manual use.

## Local proxy only {#local-only}

With both switches off and a profile running, RebConnect is a plain local proxy at `127.0.0.1:2080`. Point a single program at it when you want only that program proxied. The listen address, port, random port, authentication and custom inbounds are in `Basic Settings` → `Connection`.

## Share with other devices {#lan}

`Settings` → `Network` → `Allow other devices to connect` opens the inbound to your local network, so a phone or another computer can use this machine as its proxy by pointing at its LAN address and port 2080. The sidebar then shows the LAN address instead of `127.0.0.1`.

> [!WARNING]
> Anyone on the network can then use your proxy, and your subscription traffic. Turn on `Enable authorization` in `Basic Settings` → `Connection` and set a username and password, especially on shared networks.

A separate switch, `Allow other devices to use this DNS server` in the same Connection tab, shares the built-in DNS server on port 5533.

## Which mode should you use {#which}

| Situation | Mode |
| --- | --- |
| Browsing, everyday apps | System Proxy |
| Games, terminal tools, apps ignoring proxies | Tun Mode |
| Nothing may leak, ever | Tun Mode, plus the [kill switch](@/guides/kill_switch.md) |
| One program only | Neither; point it at `127.0.0.1:2080` |
| Phone or console through this computer | Tun or System Proxy, plus Allow other devices |

## Check it worked {#check-it-worked}

<div class="verify"><p><b>Check it worked:</b> the connect card subtitle names the mode carrying traffic, the sidebar shows live Proxy speeds while you browse, and in Tun Mode a terminal tool or game also appears in Connections. In System Proxy only, their absence is expected.</p></div>
