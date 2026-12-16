+++
title = "System Proxy and Tun mode"
description = "How traffic enters RebConnect: system proxy, Tun mode, both together, and sharing with other devices."
weight = 30
toc = true
+++

Starting a profile runs the core, but that alone does not move any traffic. Two independent switches on the Home connect card — `System Proxy` and `Tun Mode`, both off by default — decide how your traffic gets into the core. Either one can be on, both can be on at once, or neither. Whichever you choose, your routing rules still apply to everything that enters.

It helps to separate two questions that are easy to blur together:

1. **How does traffic get in?** That is this page: through the system proxy, through the Tun adapter, through both, or only from programs you point at RebConnect by hand.
2. **Where does it go out?** That is [Routing](@/guides/routing.md): through your profile, direct, or blocked.

Think of RebConnect as a building with two doors. System Proxy is a door only programs that knock on it use. Tun Mode moves the whole street, so every program walks through whether it knocks or not. Picking a door changes *coverage* — which programs are captured — not the exit each connection takes.

<figure class="shot">
  <img src="../../images/diagrams/proxy-vs-tun.webp" alt="Diagram comparing System Proxy and Tun Mode" loading="lazy">
  <figcaption>System Proxy covers programs that follow it; Tun Mode covers the whole computer.</figcaption>
</figure>

## System Proxy {#system-proxy}

With `System Proxy` on, RebConnect writes its local inbound — `127.0.0.1:2080` by default — into the operating system proxy settings. Browsers and every other program that follows the system proxy then send their requests to RebConnect, which applies your routing rules and sends each one out through the profile, direct, or blocked.

The sidebar status shows this inbound as `Mixed: 127.0.0.1:2080`: one port serving both SOCKS and HTTP. A program with its own proxy setting can point at that same address manually, whether or not the system proxy switch is on.

System Proxy needs no administrator rights, installs nothing, and switches instantly. Its limit is coverage. It only captures programs that follow the system setting or that you configure by hand; games, many command-line tools, and anything else that ignores proxy settings bypass it entirely, and DNS may still resolve outside RebConnect.

### Turning it on, step by step {#system-proxy-steps}

1. On `Home`, select a profile and start it with the connect switch. The card shows the profile name.
2. Turn on `System Proxy`. RebConnect writes `127.0.0.1:2080` into the operating system proxy settings.
3. Open your browser. It reads the system setting, sends its requests to RebConnect, and routing decides each request's exit.
4. When you are done, turn `System Proxy` off. RebConnect removes the system setting; the profile keeps running, so programs pointed at `127.0.0.1:2080` by hand keep working.

No password is asked at any point. One catch: a program that was already open may have read the proxy setting only at startup, so if an open app seems unaffected, restart that app before assuming something is wrong.

## Tun Mode {#tun}

Tun Mode creates a virtual network adapter and routes the whole computer through RebConnect: every program, every protocol, and DNS lookups too. Nothing needs a proxy setting, and nothing can quietly go around it. This is the mode to use when you want no leaks around the proxy.

The price is privilege: creating the adapter needs administrator rights on Windows or root on Linux and macOS, asked once when the core starts Tun. Finer options — MTU, IPv6, strict route, and private-range bypass — live in `Settings` → `General` → `Tun Settings` and are documented in [Settings](@/guides/settings.md#tun-settings). If Tun fails to start, that same Tun Settings dialog has a `Restart core` button, which stops the running profile and restarts the core cleanly.

### Turning it on, step by step {#tun-steps}

1. Start a profile on `Home`.
2. Turn on `Tun Mode`. The first time, the system asks for administrator or root rights so the core can create the virtual adapter.
3. From that moment the operating system sends the computer's traffic into the adapter: browser, games, terminal tools, DNS lookups — including programs that have no proxy setting at all.
4. Routing rules still decide each connection's exit, so a domestic site can go direct even in Tun Mode. Tun decides what is *captured*; routing decides where it *goes*.
5. Turn `Tun Mode` off and the adapter and its routes are removed.

<div class="example">

**Example:** a game has no proxy option and connects to its servers directly. With System Proxy only, the game never touches RebConnect and you see nothing of it in [Connections](@/guides/connections_logs.md#connections). Turn on Tun Mode and the same game appears in Connections, follows your routing rules, and exits through your profile.

</div>

## Both together {#both}

The two switches are independent, so both can be on at once — and that is a common setup. Programs that follow the system proxy enter through the proxy inbound; everything else is captured by the Tun adapter. The browser path stays fast and explicit, and nothing else escapes. No program goes through twice: each one enters once, through whichever door it uses, and routing applies once.

The connect card subtitle always names the state you are in:

- `Tun mode` — Tun Mode is on and carrying the computer's traffic.
- `System proxy` — only the system proxy is on.
- `Local proxy only` — a profile is running but neither switch is on, so only programs you point at `127.0.0.1:2080` yourself are proxied.

## Local proxy only {#local-only}

With both switches off and a profile running, RebConnect is simply a local proxy listening on `127.0.0.1:2080` by default. Nothing on the computer is captured automatically; you point individual programs at that address when you want only those programs proxied and everything else untouched. The listen address and port, the random-port option, authentication, and custom inbounds are all in `Basic Settings` → `Connection`.

<div class="example">

**Example — only the browser:** leave both switches off, start a profile, then set your browser's proxy to SOCKS5 or HTTP, host `127.0.0.1`, port `2080`. That browser is proxied; every other program on the computer behaves exactly as before. The connect card subtitle reads `Local proxy only` — that is this state working as intended, not an error.

</div>

## Share with other devices {#lan}

RebConnect can also serve other devices on your local network. `Settings` → `Network` → `Allow other devices to connect` opens the inbound beyond this machine, so a phone or another computer can use this computer as its proxy by pointing at its LAN address on port 2080. The sidebar status then shows that LAN address instead of `127.0.0.1`, which is how you know sharing is active and which address to give the other device.

{% alert_warning() %}
Anyone on the network can then use your proxy — and your subscription traffic. Turn on `Enable authorization` in `Basic Settings` → `Connection` and set a username and password, especially on shared networks.
{% end %}

A separate switch, `Allow other devices to use this DNS server` in the same `Connection` tab, shares the built-in DNS server with the network on port 5533 by default. It is independent of the proxy sharing above: each switch opens only its own service.

### Phone through this computer {#phone}

1. Connect the phone and this computer to the same Wi-Fi.
2. Start a profile and turn on `Allow other devices to connect`. The sidebar status now shows the computer's LAN address, for example `Mixed: 192.168.1.20:2080`.
3. On the phone, open the Wi-Fi network's proxy settings and set the proxy host to that LAN address and the port to `2080`.
4. Browse on the phone. Its traffic enters RebConnect on this computer and follows the same routing rules as local traffic.

For the phone this is a proxy, not a VPN: apps that ignore the Wi-Fi proxy setting bypass it, exactly as programs that ignore the system proxy do on the computer. When you finish, turn `Allow other devices to connect` off so the inbound closes again.

## Five situations, walked through {#scenarios}

### "I only browse and chat" {#scenario-browse}

System Proxy alone. Start a profile, turn on `System Proxy`, done. No administrator rights, instant on and off, and domestic sites can still go direct through your routing rules. This is enough for browsers and everyday apps that follow the system setting.

### "My game / terminal tool must go through the proxy" {#scenario-game}

Tun Mode. Games and many command-line tools ignore proxy settings, so System Proxy never sees them at all. Tun Mode captures the whole computer — those programs and their DNS included — without configuring each one.

### "Nothing may leak, ever" {#scenario-nothing-leaks}

Tun Mode plus the [kill switch](@/guides/kill_switch.md). Tun captures everything while connected; the kill switch blocks traffic that would bypass RebConnect if the tunnel drops or no profile is running. Verify the result in Connections: every program you use should appear there.

### "Only one program, nothing else" {#scenario-one-app}

Both switches off — the `Local proxy only` state — and point that one program at `127.0.0.1:2080`. Everything else on the computer stays exactly as it was, and stopping is just removing that program's proxy setting.

### "My phone, through this PC" {#scenario-phone}

Start a profile here, turn on `Allow other devices to connect`, and set the phone's Wi-Fi proxy to this computer's LAN address, port `2080` — the full steps are under [Share with other devices](#lan). Add authorization if the network is shared.

## Which mode should you use {#which}

| Situation | Mode | Why |
| --- | --- | --- |
| Browsing, everyday apps | System Proxy | No admin rights, instant switching, covers proxy-aware programs |
| Games, terminal tools, apps ignoring proxies | Tun Mode | Captures the whole computer, DNS included |
| Nothing may leak, ever | Tun Mode, plus the [kill switch](@/guides/kill_switch.md) | Tun captures; the kill switch covers drops |
| One program only | Neither; point it at `127.0.0.1:2080` | Everything else stays untouched |
| Phone or console through this computer | Tun or System Proxy, plus Allow other devices | The other device uses this machine as its proxy |

## Common confusion {#confusion}

<div class="mistakes">

**"System Proxy is on but this app still shows my real IP."** The app ignores the system proxy — common for games and terminal tools. Use Tun Mode, or point the app itself at `127.0.0.1:2080` if it has a proxy setting.

**"Both switches are on; is traffic going through twice?"** No. A program enters once, through whichever door it uses: proxy-aware programs through the system proxy inbound, everything else through the Tun adapter. Routing then applies once.

**"The subtitle says Local proxy only. Is something broken?"** No. It means a profile is running but neither switch is on, so only programs you point at `127.0.0.1:2080` manually are proxied.

**"I turned on System Proxy but nothing changed in an already-open app."** Some programs read the proxy setting only at startup. Restart that program.

**"Tun Mode is on, but a domestic site still goes direct. Is Tun broken?"** No — that is routing working. Tun captures the connection; your routing rules then send it direct. Capture and exit are separate decisions.

**"Tun Mode asks for a password every time?"** It needs administrator or root rights to create the virtual adapter; that request is expected. System Proxy never asks.

</div>

## Check it worked {#check-it-worked}

<div class="verify">

**Check it worked:**

1. The connect card subtitle names the mode carrying traffic: `Tun mode`, `System proxy`, or `Local proxy only`.
2. While you browse, the sidebar shows live Proxy speeds, and a site that shows your IP reports the profile's exit address rather than your real one.
3. In Tun Mode, a terminal tool or game also appears in [Connections](@/guides/connections_logs.md#connections). In System Proxy only, their absence is expected — they were never captured.
4. If the browser still shows your real IP, first check that the profile is actually started, then restart the browser so it re-reads the system proxy setting.

</div>
