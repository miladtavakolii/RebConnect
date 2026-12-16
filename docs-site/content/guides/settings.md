+++
title = "Settings"
description = "Every RebConnect setting explained: the Settings page, Basic Settings tabs, Tun, Preset and Integration settings."
weight = 70
toc = true
+++

`Settings` in the sidebar is the front door. Everyday switches are there; detailed options open as dialogs. **Ctrl+K** searches every setting by name and opens its dialog with the field highlighted, which is usually faster than remembering where things live. If you only remember one thing from this page, remember that: press **Ctrl+K**, type a few letters of what you want, press `Enter`.

<figure class="shot">
  <img src="../../images/screens/settings.webp" alt="The Settings page" loading="lazy">
  <figcaption>Settings: Appearance, General, Network, Tools, About.</figcaption>
</figure>

## Where is it? {#finder}

The settings people look for most, and exactly where each one lives:

| I want to… | Go to |
| --- | --- |
| Change the language | `Settings` → `General` → `Basic Settings` → `General` → `Language` (then restart) |
| Change the theme or Home layout | `Settings` → `Appearance` |
| Share the proxy with my phone or another computer | `Settings` → `Network` → `Allow other devices to connect`, then see [sharing walkthrough](#walkthroughs) |
| Turn on the kill switch | `Settings` → `Network` → `Kill switch` |
| Start RebConnect with the system | `Settings` → `Network` → `Start with system` |
| Reconnect automatically after a restart | `Settings` → `Network` → `Remember last profile` |
| Change the local proxy port (`2080`) | `Basic Settings` → `Connection` → `Listen Port` |
| Require a password for the local proxy | `Basic Settings` → `Connection` → `Enable authorization` |
| Change how latency tests work | `Basic Settings` → `Testing` |
| Make subscriptions update themselves | `Basic Settings` → `Subscriptions`, see [Subscriptions](@/guides/subscriptions.md#auto-update) |
| See how much traffic I used | `Settings` → `Tools` → `Traffic Statistics` |
| Add a two-factor code | `Settings` → `General` → `OTP Manager` |
| Back up everything | `Basic Settings` → `Backup`, see [OTP and backup](@/guides/otp_backup.md#backup) |
| Set a keyboard shortcut | `Settings` → `General` → `Keyboard shortcuts` |
| Fix Tun mode problems | `Settings` → `General` → `Tun Settings` |
| Open the config folder | `Settings` → `Tools` → `Open config folder` |
| Check for updates | `Settings` → `About` → `Check for updates` |

<div class="example">

**Example:** you want RebConnect in Persian. Press **Ctrl+K**, type `language`, press `Enter`. The Basic Settings dialog opens on the General tab with `Language` highlighted. Pick فارسی, confirm, and restart RebConnect. Done — no hunting through tabs.

</div>

## The Settings page {#settings-page}

### Appearance {#appearance}

<figure class="shot">
  <img src="../../images/screens/settings-annotated.webp" alt="The Settings page, numbered" loading="lazy">
  <figcaption>The Settings page, numbered</figcaption>
</figure>

1. **Appearance**: **Theme** and **Home layout** (Cards or Table).
2. **General**: the setting dialogs — Basic, Tun, Preset, Integration, Keyboard shortcuts and OTP Manager.
3. **Network**: allow other devices, kill switch, remember last profile, start with system and restart core.
| Option | Default | Meaning |
| --- | --- | --- |
| Theme | `Default` | The bundled dark theme, `System`, your platform's Qt styles, or a bundled theme: QDarkStyle, FlatGray, LightBlue, SoftPink, BlackSoft |
| Home layout | `Cards` | `Cards` group list, or `Table` with sorting, filters and choosable columns |

Change these whenever you like; they only affect how the window looks. `Cards` is friendlier when you have a few groups; `Table` pays off when you have hundreds of configs and want to sort by latency or filter by country. The same theme choice also exists in `Basic Settings` → `Appearance`, with a live preview.

### General {#general-dialogs}

Rows that open dialogs: `Basic Settings`, `Tun Settings`, `Preset Settings`, `Integration Settings`, `Keyboard shortcuts` (Integration Settings on the Shortcuts tab) and `OTP Manager`. Think of this section as the toolbox drawer: nothing here changes behaviour by itself, each row just opens the place where you change it.

<figure class="shot">
  <img src="../../images/screens/tun-settings.webp" alt="Tun Settings" loading="lazy">
  <figcaption>Tun Settings: MTU, strict route, Tun addresses and the private ranges that bypass the tunnel.</figcaption>
</figure>

1. **MTU**: the Tun interface packet size; 1500 unless your network needs less.
2. **Switches**: IPv6, strict route, Tun routing and auto redirect.
3. **Tun addresses**: the IPv4 and IPv6 ranges the tunnel interface uses.
4. **Private Range Bypass**: local ranges that never enter the tunnel.
### Network {#network}

<figure class="shot">
  <img src="../../images/screens/settings-network.webp" alt="Network switches in Settings" loading="lazy">
  <figcaption>Network switches.</figcaption>
</figure>

| Option | Default | Meaning |
| --- | --- | --- |
| Allow other devices to connect | Off | Open the local proxy inbound to your LAN; see [sharing](@/guides/proxy_modes.md#lan) |
| Kill switch | Off | Block all traffic outside RebConnect while it runs |
| Remember last profile | Off | Restart the last profile, in its last mode, on launch |
| Start with system | Off | Launch RebConnect when you sign in |
| Restart core | Action | Restart the core without restarting the program |

These five are the switches with real consequences, so here is when you would touch each one:

- **Allow other devices to connect** — only when another device on your network (phone, console, second computer) should use this computer's proxy. Leave it off otherwise; an open proxy on a shared network is an invitation. Full walkthrough below.
- **Kill switch** — when a dropped tunnel must never leak your real address. Read [Kill switch](@/guides/kill_switch.md) before the first time, because with it on and no profile running, the internet simply stops.
- **Remember last profile** and **Start with system** — together they make a restart invisible: RebConnect launches at sign-in and reconnects to the same config in the same mode. See [Start with the system](@/guides/startup.md).
- **Restart core** — the "have you tried turning it off and on" button for the engine only. Use it when a profile misbehaves but the program itself is fine; it is faster than quitting and relaunching.

### Tools and About {#tools-about}

`Auto Selector Stats` appears while an auto selector runs. `Open web dashboard` appears when the sing-box API port is enabled. `Traffic Statistics`, `Route lookup`, `Update rule-sets` (only while a profile runs) and `Open config folder` are always here. `Check for updates` and `About` show the version, core versions and project links; `Hide window`, `Restart program` and `Quit` finish the page.

<figure class="shot">
  <img src="../../images/screens/preset-settings.webp" alt="Preset Settings" loading="lazy">
  <figcaption>Preset Settings: multiplex, TLS and HTTP/2 & QUIC defaults applied to profiles.</figcaption>
</figure>

1. **Tabs**: **Multiplex**, **TLS** and **HTTP/2 & QUIC** presets.
2. **Sing-box multiplex**: protocol, mode, max streams and padding defaults.
3. **Xray multiplex**: concurrency and UDP handling defaults.
Two of these deserve a sentence each. `Route lookup` answers "where would this site go?" without connecting — use it before blaming a server. `Open config folder` is where your data lives; you rarely need it, but it is the first place to look when a support answer mentions a file.

## Walkthroughs {#walkthroughs}

### Change language and theme {#language-theme}

1. Open `Settings` → `General` → `Basic Settings` and stay on the `General` tab.
2. Set `Language` to the language you want. `System` follows your operating system.
3. Confirm the dialog and restart RebConnect; the language applies after restart.
4. For the theme, go back to `Settings` → `Appearance` and pick a `Theme`. `Default` is the bundled dark theme; `System` follows your OS light/dark choice.
5. While you are there, try `Home layout`: `Cards` for a simple list, `Table` for sorting and filters.

<div class="verify">

**Check it worked:** after the restart the sidebar and menus are in the new language, and the window uses the theme you picked. If the language did not change, you probably did not restart yet.

</div>

### Share the proxy with other devices (LAN) {#lan-sharing}

This lets a phone, console or second computer on the same network send its traffic through this computer's RebConnect. It is handy at home and risky on networks you do not control, so set a password first.

<figure class="shot">
  <img src="../../images/screens/basic-connection.webp" alt="Connection settings" loading="lazy">
  <figcaption>Basic Settings, Connection: listen address and port, and sharing the proxy with other devices.</figcaption>
</figure>

1. **Local proxy**: **Listen Address** and **Listen Port** other programs connect to, plus random port and mixed inbound switches.
2. **Inbound options**: proxy format, custom inbound JSON and restarting the proxy with the system proxy.
3. **Authentication**: require a username and password on the local proxy.
1. Open `Basic Settings` → `Connection` and turn on `Enable authorization`.
2. Set an `Inbound Username` and `Inbound Password`. Anyone on the network who can reach the port will need these.
3. Confirm the dialog, then go to `Settings` → `Network` and turn on `Allow other devices to connect`.
4. Start a profile, so there is something to share.
5. On the other device, set its proxy to this computer's LAN address and port `2080` (the `Listen Port`, unless you changed it), and enter the username and password when asked.

<div class="verify">

**Check it worked:** on the other device, open a site that shows your IP address; it should show the exit of the profile running here. In RebConnect, the `Connections` page shows those connections with the other device's address in the `Source` column.

</div>

<div class="mistakes">

**Common mistakes:**

- Turning on `Allow other devices to connect` on café or dorm Wi-Fi without authorization. Everyone on that network can then use your proxy — and your bandwidth and exit IP.
- Forgetting step 4: sharing is on, but no profile is running, so the other device connects to a proxy that goes nowhere.
- Pointing the other device at `127.0.0.1`. That address means "this device itself", never the computer running RebConnect. Use the computer's LAN address.

</div>

When you are done sharing, turn `Allow other devices to connect` back off. The authorization settings can stay; they also protect the local port.

## Basic Settings {#basic-settings}

Nine tabs with a search field on the left. Changes apply when you confirm the dialog. The search field filters settings by name inside the dialog; **Ctrl+K** from the main window does the same across all dialogs and is usually quicker. Below, each tab in plain words: what it is for, when you would change it, and what to leave alone.

<figure class="shot">
  <img src="../../images/screens/basic-settings.webp" alt="Basic Settings" loading="lazy">
  <figcaption>Basic Settings: search on the left, sections from General to Backup, Apply at the top.</figcaption>
</figure>

1. **Sections**: search at the top, then General, Appearance, Connection, Testing, Subscriptions, Core, Logs, Security and Backup.
2. **Language**: interface language; a restart applies it.
3. **Window**: hide at startup, tray behaviour and delete confirmation.
4. **Updates and downloads**: beta versions and how RebConnect's own requests travel.
### General {#basic-general}

Everyday program behaviour. Most people change `Language` here once and never come back.

| Option | Default | Meaning |
| --- | --- | --- |
| Language | `System` | English, 简体中文, فارسی, Русский, العربية; applies after restart |
| Hide main window at startup | Off | Start in the tray |
| Disable tray | Off | Closing the window quits instead of hiding to the tray |
| Skip confirmation when deleting profiles | Off | Delete without asking |
| Allow updating to beta versions | Off | Include prereleases in update checks |
| Send RebConnect's own requests through the proxy | Off | Subscription and update fetches use the running profile |
| Ignore TLS errors in RebConnect's own requests | Off | For broken certificate setups; weakens safety |
| Register rebconnect:// links at startup | Install-dependent | Handle `rebconnect://` deep links, with Install/Uninstall buttons |
| Register config files at startup | Off | Open JSON/YAML config files with RebConnect |

When you would change these: `Hide main window at startup` pairs with start-with-system so the window never pops up at sign-in. `Disable tray` is for people who expect the close button to really quit. `Send RebConnect's own requests through the proxy` helps when subscription links are blocked on your direct connection — but note it needs a profile already running to fetch through. Leave `Ignore TLS errors…` off unless a provider's certificate is genuinely broken; it removes a real safety check. `Skip confirmation when deleting profiles` saves clicks and causes regrets; the default is safer.

### Appearance {#basic-appearance}

Theme again, with live preview. `Enable custom icons` replaces the tray/status icons with your own square PNG files for the off, proxy, connected and Tun states. `Follow status icon in taskbar` mirrors the state there. `Animations` toggles interface animation. `Font` and `Font Size` set the interface font. `Show profile security` adds transport and TLS detail to the Type column. `Table style` chooses `Classic` or `Refined` row highlighting.

When you would change these: a bigger `Font Size` if the config list is hard to read; `Show profile security` when comparing many similar configs and the transport/TLS detail matters; `Animations` off on a slow machine or if motion bothers you. Everything here is cosmetic and safe to experiment with.

### Connection {#connection}

How other programs on this computer — and, if you allow it, on your network — talk to RebConnect. The default is a mixed SOCKS+HTTP proxy on `127.0.0.1:2080`, reachable only from this computer.

| Option | Default | Meaning |
| --- | --- | --- |
| Listen Address | `127.0.0.1` | Where the local mixed inbound listens |
| Listen Port | `2080` | SOCKS and HTTP on one port |
| Random port | Off | Pick a free port each start |
| Proxy Format | `{ip}:{port}` | How the address is copied for other programs (Windows) |
| Disable mixed inbound | Off | No local proxy port at all |
| Custom Inbound | Empty | Extra sing-box inbounds as JSON |
| Restart proxy when the system proxy is turned off | Off | Restart the core when System Proxy goes off |
| Enable authorization | Off | Require username and password on the inbound |
| Inbound Username / Password | Empty | Credentials for the above |
| DNS server Listen Port | `5533` | Built-in DNS server port |
| Allow other devices to use this DNS server | Off | Share that DNS server with your LAN |

When you would change these: `Listen Port` if `2080` is taken by another program, or a specific app expects a different port. `Enable authorization` before any LAN sharing, as in the walkthrough above. `Random port` if you keep hitting port conflicts and nothing depends on a fixed port — but then anything you configured by hand must be updated each start. Leave `Listen Address`, `Custom Inbound` and `Disable mixed inbound` alone unless you know exactly why; the defaults are what the rest of the documentation assumes. The DNS server options matter only if you point other devices at RebConnect for DNS.

### Testing {#testing}

How the latency, speed, exit and service tests behave. The defaults are sensible; change them when tests lie to you.

<figure class="shot">
  <img src="../../images/screens/basic-testing.webp" alt="Testing settings" loading="lazy">
  <figcaption>Basic Settings, Testing: the URL test address, timeout and how many profiles are tested at once.</figcaption>
</figure>

1. **Latency**: **Latency Test URL**, **Concurrency** and **Timeout** for the URL test.
2. **Speed test**: mode, timeout and the simple-download address.
3. **Exit country**: look up the exit country and choose the lookup service.
| Option | Default | Meaning |
| --- | --- | --- |
| Latency Test URL | `http://cp.cloudflare.com/` | Address the URL test requests through each profile |
| Concurrency | `10` | Profiles tested at once |
| Timeout | `5000` ms | Per-request limit |
| Direct Test URL | Empty | Optional address checked outside the proxy to detect a dead local network |
| Speed test mode | Download + upload | Or only download, only upload, simple download |
| Speed test Timeout | `5000` ms | Per direction |
| Simple Download URL | `http://cachefly.cachefly.net/5mb.test` | File for simple download mode |
| Look up exit country | On | Resolve exit IP to a country after tests |
| Lookup service | `Automatic` | Or ip-api.com, ipwho.is, ipinfo.io, ipapi.co, IP2Location.io, FreeIPAPI, Cloudflare |
| Service Check list | All on | Which services the service check covers |

When you would change these: lower `Concurrency` on a weak connection if group tests time out in waves; raise `Timeout` if good servers keep showing as unavailable on a slow network. Turn off services you never use in the `Service Check list` to make service checks faster. Change `Lookup service` only if exit countries come back wrong or empty. The test URLs rarely need changing.

### Subscriptions {#basic-subscriptions}

Auto-update schedule, clear-before-update, change window, stopping the active profile, User Agent, TLS and HTTP versions, HWID sending and custom system parameters. All explained in [Subscriptions](@/guides/subscriptions.md#auto-update). In short: this tab decides whether groups refresh themselves and what RebConnect tells the provider when fetching. If you added a subscription and it never updates, this tab (plus the group's own settings) is where the answer lives.

### Core {#core}

Engine-level behaviour: statistics, time sync, and where geo data comes from.

| Option | Default | Meaning |
| --- | --- | --- |
| Enable connection statistics | On | Feeds the Connections page |
| Disable traffic statistics | Off | Stop recording traffic history |
| NTP Settings | Off | Sync time through the core: server, port, interval, direct or proxy outbound. Helps when a wrong clock breaks TLS |
| Xray VLESS Preference | XHTTP And Reality | Which VLESS links open in the Xray editor: XHTTP Only, XHTTP And Reality, All VLESS |
| GeoIP / GeoSite Asset URL | Loyalsoldier | Where Xray geo data downloads from; Iran, Russia and upstream providers offered |

When you would change these: keep `Enable connection statistics` on — the `Connections` page and several diagnostics depend on it. Turn on `Disable traffic statistics` only if you do not want usage history recorded. `NTP Settings` is a fix for a specific pain: if TLS connections fail and your system clock is wrong, syncing time through the core can rescue you. Geo asset providers matter when the default source is unreachable from your network; the Iran and Russia options exist for exactly that.

### Logs {#basic-logs}

`Max log lines` (default 500), log font and size, sing-box log level (`info` default, from `trace` to `panic`), Xray log level (`warning` default), and `Hide lines matching`, a pattern for lines you never want to see.

When you would change these: raise `Max log lines` before reproducing a problem you want to report, so the interesting part is not pushed out. Lower the log level to `debug` or `trace` only while diagnosing — the stream becomes a flood. `Hide lines matching` is for the one repetitive line that drowns everything else. Day to day, the defaults are right; see [Connections, logs and traffic](@/guides/connections_logs.md#logs) for reading what is there.

### Security {#security}

| Option | Default | Meaning |
| --- | --- | --- |
| Kill switch | Off | Same switch as Settings → Network |
| Use Mozilla certificate store | Off | Verify TLS against Mozilla's root store |
| Trust system certificates in Xray | Off | Let Xray use the OS certificate store |
| Skip TLS certificate authentication by default | Off | New profiles allow insecure TLS; convenient and unsafe |
| TLS engine | `Go` | Or the system engine where available |
| Disable privilege request | Off | Never ask for administrator/root rights |
| Always start as standard user | Off | Windows only |

When you would change these: honestly, rarely. `Skip TLS certificate authentication by default` is the dangerous one — it makes new profiles accept any certificate, which quietly removes protection against man-in-the-middle attacks. Leave it off; if one specific server needs insecure TLS, set that on the profile itself so the exception is visible. `Disable privilege request` means Tun mode and the kill switch cannot start; only use it if you run RebConnect in an environment where elevation is impossible and you accept system-proxy-only operation. Certificate store options are for corporate networks with their own roots.

### Backup and Diagnostics {#backup-diagnostics}

Backup, restore and WebDAV are covered in [OTP and backup](@/guides/otp_backup.md#backup). `Diagnostics` can record a performance profile of the running core and `Save logs` writes the session log, including core output, to a file for bug reports. If someone asks you for logs, this is the button they mean — reproduce the problem first, then save, so the file actually contains it.

## Tun Settings {#tun-settings}

Tun mode creates a virtual network adapter and carries the whole computer's traffic. These settings tune that adapter. Most people never open this dialog, and that is fine: the defaults work. Come here when Tun mode fails to start, games misbehave, or your network is unusual.

| Option | Default | Meaning |
| --- | --- | --- |
| MTU | `1500` | Adapter packet size, 1000–10000; 9000 for jumbo networks |
| Enable IPv6 | Off | Add an IPv6 address to the adapter |
| Strict route | On for Windows 10+, off elsewhere | Force all traffic into the adapter at the OS level |
| Enable Tun routing | Off | Also exclude direct addresses and rule-sets in OS routing; large rule-sets cost CPU |
| Auto redirect | On, Linux only | Faster nftables routing; the machine cannot act as a gateway |
| L3 bridge bypass | Off | Forward bypassed UDP and ICMP directly, keeping NAT for games |
| IPv4 / IPv6 CIDR | `172.19.0.1/24`, `fdfe:dcba:9876::1/96` | Adapter addresses, with a restore-defaults button |
| Private Range Bypass | On | Private and link-local ranges skip the core entirely; editable list |
| Restart core | Action | Stop the profile and restart the core, e.g. when Tun fails to start |

Plain guidance: if Tun mode will not start, try `Restart core` here first. If some local devices (printer, NAS) became unreachable, `Private Range Bypass` is the relevant list — it is on by default precisely so local traffic stays local. `Enable IPv6` only if your network and servers actually use IPv6. `MTU` changes are for specific broken networks; guessing values usually makes things worse. If you changed things and lost track, the restore-defaults buttons put the adapter addresses and bypass list back.

## Preset Settings {#preset-settings}

Presets fill profile fields left on `Keep default` or empty. A value typed in a profile always wins. Think of presets as "my usual choices, applied to every profile that does not say otherwise" — useful when you have many profiles from a subscription and want one behaviour everywhere without editing each.

- **Multiplex**: sing-box protocol (`smux` default, `yamux`, `h2mux`), mode, max streams/connections, min streams, padding, TCP Brutal with upload/download rates, and whether mux is on by default. Xray concurrency, max connections, XUDP concurrency, UDP/443 handling and default-on.
- **TLS**: fragment implementation and timing, TLS Tricks (mixed-case SNI), default uTLS fingerprint, and TLS spoof SNI with method, each with a default-on switch.
- **HTTP/2 & QUIC**: idle timeout, keep-alive, stream and connection receive windows, max concurrent streams, QUIC initial packet size and path MTU discovery. Empty keeps the core default. HTTP/2 values also apply to Hysteria and TUIC.

These are advanced knobs. The safe way to use them: change one thing, test a profile you know well, and only keep the change if it clearly helps. If profiles start failing after a preset change, undo the preset before debugging the profiles — the preset is the common factor.

## Integration Settings {#integration-settings}

Four tabs: `Global Hotkeys` and `Shortcuts` are covered in [Shortcuts and command palette](@/guides/shortcuts.md).

**RebConnect API** exposes remote control for scripts: enable it, choose this-computer-only or local-network listening, port (default 9095), allowed addresses, whether LAN clients may manage, and the access key with show/copy/regenerate. `Copy for scripts` copies ready-made environment lines. The headless side is documented in [Headless, API and web UI](@/reference/headless.md). It is off by default in the GUI; leave it off unless you actually script RebConnect, and if you enable LAN listening, treat the access key like a password.

**Core APIs** enables the Clash API (address, port, secret) and the sing-box API with its web dashboard (loopback port and generated secret). Empty port means off. Ports must not collide with each other, the mixed inbound or the DNS server; the dialog checks. Enable these only for a dashboard or tool that asks for them.

## Safe defaults {#safe-defaults}

If you are not sure about a setting, the default is almost always the right answer. The short list of things to keep off unless you have a specific reason: `Allow other devices to connect`, `Skip TLS certificate authentication by default`, `Ignore TLS errors in RebConnect's own requests`, the RebConnect API, and the Core APIs. The short list of things to keep on: `Enable connection statistics` and `Private Range Bypass`. Everything else is preference, and **Ctrl+K** will find it when you need it.
