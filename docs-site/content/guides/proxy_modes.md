+++
title = "System Proxy and Tun mode"
description = "How traffic enters RebConnect: system proxy, Tun mode, both together, and sharing with other devices."
weight = 30
toc = true
+++

Starting a profile runs the core. `System Proxy` and `Tun Mode` decide how your traffic gets into it. They are independent switches on the Home connect card, and both can be on at once. Routing rules apply either way.

Think of it as two doors into the same building. System Proxy is a door only programs that knock on it use. Tun Mode moves the whole street so every program walks through. Which door you pick changes *coverage*, not where traffic exits — that is [Routing](@/guides/routing.md).

<figure class="shot">
  <img src="../../images/diagrams/proxy-vs-tun.webp" alt="Diagram comparing System Proxy and Tun Mode" loading="lazy">
  <figcaption>System Proxy covers programs that follow it; Tun Mode covers the whole computer.</figcaption>
</figure>

## System Proxy {#system-proxy}

RebConnect sets the operating system proxy to its local inbound, `127.0.0.1:2080` by default. Browsers and every program that follows the system proxy go through it. Programs with their own proxy setting can point at the same address manually; the sidebar status shows it as `Mixed: 127.0.0.1:2080`, one port serving both SOCKS and HTTP.

System Proxy needs no administrator rights and switches instantly. Its limit is coverage: games, many command-line tools and anything that ignores proxy settings bypass it, and DNS may still resolve outside.

### Turning it on, step by step {#system-proxy-steps}

1. On `Home`, select a profile and start it with the connect switch. The card shows the profile name.
2. Turn on `System Proxy`. RebConnect writes `127.0.0.1:2080` into the operating system proxy settings.
3. Open your browser. It reads the system setting and sends its requests to RebConnect, which applies your routing rules and sends them out through the profile, direct, or blocked.
4. Turn `System Proxy` off again and RebConnect removes the system setting; the profile keeps running for manual use.

Nothing is installed and no password is asked. If a program was already open, some need a restart before they notice the new system proxy.

## Tun Mode {#tun}

Tun mode creates a virtual network adapter and routes the whole computer through RebConnect: every program, every protocol, and DNS. It is the mode to use when you want nothing to leak around the proxy.

It needs administrator (Windows) or root (Linux, macOS) rights for the core, asked once. Options such as MTU, IPv6, strict route and private-range bypass are in `Settings` → `General` → `Tun Settings`, documented in [Settings](@/guides/settings.md#tun-settings).

If Tun fails to start, the Tun Settings dialog has a `Restart core` button that stops the running profile and restarts the core cleanly.

### Turning it on, step by step {#tun-steps}

1. Start a profile on `Home`.
2. Turn on `Tun Mode`. The first time, the system asks for administrator or root rights so the core can create the virtual adapter.
3. From that moment the operating system sends the computer's traffic into the adapter: browser, games, terminal tools, DNS lookups — including programs that have no proxy setting at all.
4. Routing rules still decide each connection's exit, so a domestic site can go direct even in Tun Mode.
5. Turn `Tun Mode` off and the adapter and its routes are removed.

<div class="example">

**Example:** a game has no proxy option and connects to its servers directly. With System Proxy only, the game never touches RebConnect and you see nothing of it in [Connections](@/guides/connections_logs.md#connections). Turn on Tun Mode and the same game appears in Connections, follows your routing rules, and exits through your profile.

</div>

## Both together {#both}

With both on, programs that follow the system proxy enter through the proxy inbound and everything else through the adapter. This is a common setup: the browser is fast and explicit, and nothing else escapes. The connect card subtitle shows which mode is carrying traffic: `Tun mode`, `System proxy`, or `Local proxy only` when neither is on but a profile is running for manual use.

## Local proxy only {#local-only}

With both switches off and a profile running, RebConnect is a plain local proxy at `127.0.0.1:2080`. Point a single program at it when you want only that program proxied. The listen address, port, random port, authentication and custom inbounds are in `Basic Settings` → `Connection`.

<div class="example">

**Example — only the browser:** leave both switches off, start a profile, then set your browser's proxy to SOCKS5 or HTTP, host `127.0.0.1`, port `2080`. That browser is proxied; every other program on the computer is untouched. The connect card subtitle reads `Local proxy only`, which is this state — not an error.

</div>

## Share with other devices {#lan}

`Settings` → `Network` → `Allow other devices to connect` opens the inbound to your local network, so a phone or another computer can use this machine as its proxy by pointing at its LAN address and port 2080. The sidebar then shows the LAN address instead of `127.0.0.1`.

> [!WARNING]
> Anyone on the network can then use your proxy, and your subscription traffic. Turn on `Enable authorization` in `Basic Settings` → `Connection` and set a username and password, especially on shared networks.

A separate switch, `Allow other devices to use this DNS server` in the same Connection tab, shares the built-in DNS server on port 5533.

### Phone through this computer {#phone}

1. Connect the phone and this computer to the same Wi-Fi.
2. Start a profile and turn on `Allow other devices to connect`. The sidebar status now shows the computer's LAN address, for example `Mixed: 192.168.1.20:2080`.
3. On the phone, open the Wi-Fi network's proxy settings and set the proxy host to that LAN address and the port to `2080`.
4. Browse on the phone. Its traffic enters RebConnect on this computer and follows the same routing rules.

This is a proxy, not a VPN, for the phone: apps that ignore the Wi-Fi proxy setting bypass it. When you finish, turn `Allow other devices to connect` off.

## Five situations, walked through {#scenarios}

### "I only browse and chat" {#scenario-browse}

System Proxy alone. Start a profile, turn on `System Proxy`, done. No admin rights, instant on/off, and domestic sites can still go direct through routing rules.

### "My game / terminal tool must go through the proxy" {#scenario-game}

Tun Mode. Games and many command-line tools ignore proxy settings, so System Proxy never sees them. Tun Mode captures the whole computer, including their DNS.

### "Nothing may leak, ever" {#scenario-nothing-leaks}

Tun Mode plus the [kill switch](@/guides/kill_switch.md). Tun captures everything while connected; the kill switch blocks traffic that would bypass RebConnect if the tunnel drops or no profile is running. Check the result in Connections: every program you use should appear there.

### "Only one program, nothing else" {#scenario-one-app}

Both switches off (`Local proxy only`) and point that one program at `127.0.0.1:2080`. Everything else on the computer stays exactly as it was.

### "My phone, through this PC" {#scenario-phone}

Start a profile here, turn on `Allow other devices to connect`, and set the phone's Wi-Fi proxy to this computer's LAN address, port `2080` — the full steps are under [Share with other devices](#lan). Add authorization if the network is shared.

## Which mode should you use {#which}

| Situation | Mode |
| --- | --- |
| Browsing, everyday apps | System Proxy |
| Games, terminal tools, apps ignoring proxies | Tun Mode |
| Nothing may leak, ever | Tun Mode, plus the [kill switch](@/guides/kill_switch.md) |
| One program only | Neither; point it at `127.0.0.1:2080` |
| Phone or console through this computer | Tun or System Proxy, plus Allow other devices |

## Common confusion {#confusion}

<div class="mistakes">

**"System Proxy is on but this app still shows my real IP."** The app ignores the system proxy — common for games and terminal tools. Use Tun Mode, or point the app itself at `127.0.0.1:2080` if it has a proxy setting.

**"Both switches are on; is traffic going through twice?"** No. A program enters once, through whichever door it uses: proxy-aware programs through the system proxy inbound, everything else through the Tun adapter. Routing then applies once.

**"The subtitle says Local proxy only. Is something broken?"** No. It means a profile is running but neither switch is on, so only programs you point at `127.0.0.1:2080` manually are proxied.

**"I turned on System Proxy but nothing changed in an already-open app."** Some programs read the proxy setting only at startup. Restart that program.

**"Tun Mode asks for a password every time?"** It needs administrator/root rights to create the adapter; that request is expected. System Proxy never asks.

</div>

## Check it worked {#check-it-worked}

<div class="verify">

**Check it worked:** the connect card subtitle names the mode carrying traffic (`Tun mode`, `System proxy` or `Local proxy only`), the sidebar shows live Proxy speeds while you browse, and a site that shows your IP reports the profile's exit address. In Tun Mode a terminal tool or game also appears in [Connections](@/guides/connections_logs.md#connections); in System Proxy only, their absence is expected. If the IP is still your real one in the browser, check the profile is actually started, then restart the browser.

</div>
