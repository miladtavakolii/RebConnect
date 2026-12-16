+++
title = "Settings"
description = "Every RebConnect setting explained: the Settings page, Basic Settings tabs, Tun, Preset and Integration settings."
weight = 70
toc = true
+++

Your goal on this page is simple: find the one control you need, change it once, and know what should happen next. Start with `Settings` in the sidebar. The switches you touch day to day sit on that page itself; everything more detailed opens in a dialog. Faster still, press **Ctrl+K**, type part of the setting's name, and press `Enter` — the right dialog opens with the field already highlighted, so you never have to memorise which tab hides what.

<figure class="shot">
  <img src="../../images/screens/settings.webp" alt="The Settings page" loading="lazy">
  <figcaption>Settings: Appearance, General, Network, Tools, About.</figcaption>
</figure>

## Where is it? {#finder}

Use this table when you know what you want to achieve but not where the control lives. Follow the path from left to right, clicking each label in turn:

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

**Example:** you want the interface in Persian. Press **Ctrl+K**, type `language`, and press `Enter`. You land in the Basic Settings dialog, on its General tab, with `Language` highlighted. Choose فارسی, confirm the dialog, restart RebConnect, and the whole window comes back in Persian.

</div>

## The Settings page {#settings-page}

Open `Settings` from the sidebar and you see one scrolling page divided into named sections. Work through them top to bottom below; each section answers a different kind of question, from "how does it look?" to "who may connect?".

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

Nothing in this section can break a connection, so experiment freely and watch the window change as you choose. Pick `Cards` while your list of groups is short and you just want to tap one and go. Switch to `Table` once you juggle many configs and need to sort by latency, filter by country, or choose which columns are visible. If you prefer to see a theme before committing to it, the same choice lives in `Basic Settings` → `Appearance` with a live preview.

### General {#general-dialogs}

This section is a row of doors. Each row — `Basic Settings`, `Tun Settings`, `Preset Settings`, `Integration Settings`, `Keyboard shortcuts` (which opens Integration Settings on its Shortcuts tab) and `OTP Manager` — opens a dialog where the actual change happens. Clicking a row by itself changes nothing, which makes this a safe place to look around.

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

Unlike Appearance, these five switches have consequences beyond the window, so decide based on the situation in front of you:

- **Allow other devices to connect** — turn this on only when a phone, console or second computer on your network should route through this machine's proxy. On any network you do not fully control, an open proxy invites strangers to spend your bandwidth and borrow your exit address, so leave it off until you need it. The full, password-first procedure is in the walkthrough further down.
- **Kill switch** — off by default. Turn it on when a dropped tunnel must never expose your real address, but read [Kill switch](@/guides/kill_switch.md) first: with the switch on and no profile running, ordinary internet access stops entirely, which can look like a broken connection if you are not expecting it.
- **Remember last profile** and **Start with system** — enable both when you want reboots to take care of themselves: RebConnect launches as you sign in and reconnects to the same config, in the same mode, without you opening the window. See [Start with the system](@/guides/startup.md).
- **Restart core** — reach for this when a profile misbehaves yet the program itself looks healthy. It restarts only the engine, which is quicker than quitting and relaunching everything.

### Tools and About {#tools-about}

The remaining rows mix everyday utilities with information about the program. Some appear only when relevant: `Auto Selector Stats` shows while an auto selector is running, `Open web dashboard` shows when the sing-box API port is enabled, and `Update rule-sets` shows only while a profile runs. Always present are `Traffic Statistics`, `Route lookup` and `Open config folder`. At the bottom, `Check for updates` and `About` report the version, the core versions and links to the project, and `Hide window`, `Restart program` and `Quit` close out the page.

<figure class="shot">
  <img src="../../images/screens/preset-settings.webp" alt="Preset Settings" loading="lazy">
  <figcaption>Preset Settings: multiplex, TLS and HTTP/2 & QUIC defaults applied to profiles.</figcaption>
</figure>

1. **Tabs**: **Multiplex**, **TLS** and **HTTP/2 & QUIC** presets.
2. **Sing-box multiplex**: protocol, mode, max streams and padding defaults.
3. **Xray multiplex**: concurrency and UDP handling defaults.
Two rows here are worth learning before you need them. `Route lookup` tells you where a given site would be sent, without connecting to anything — check it before blaming a server for a routing decision. `Open config folder` opens the folder where your data lives; you will rarely need it, but whenever a support answer names a file, this is where that file is.

## Walkthroughs {#walkthroughs}

The two tasks people most often come to Settings for, done end to end: changing how the program looks and speaks, and sharing its proxy with another device.

### Change language and theme {#language-theme}

Goal: the interface in your language, in a theme you like, with a Home layout that suits your list.

1. Click `Settings` in the sidebar, then in the `General` section click `Basic Settings`. The dialog opens; stay on its `General` tab.
2. Find `Language` and choose your language. Choosing `System` makes RebConnect follow your operating system's language instead.
3. Confirm the dialog, then quit and restart RebConnect. The new language only takes over after that restart — nothing is wrong if the window still looks unchanged before it.
4. Back in `Settings`, scroll to `Appearance` and pick a `Theme`. `Default` is the bundled dark theme; `System` follows your operating system's light or dark choice.
5. In the same section, set `Home layout`: `Cards` for a simple, tappable list, or `Table` when you want sorting and filters.

<div class="verify">

**Check it worked:** after the restart, the sidebar and menus read in the new language and the window wears the theme you chose. If the language looks unchanged, the restart in step 3 has almost certainly not happened yet.

</div>

### Share the proxy with other devices (LAN) {#lan-sharing}

Goal: a phone, console or second computer on the same network sends its traffic through this computer's RebConnect. This is convenient at home and a liability on networks you do not control, so the order below matters: set a password first, open the door second.

<figure class="shot">
  <img src="../../images/screens/basic-connection.webp" alt="Connection settings" loading="lazy">
  <figcaption>Basic Settings, Connection: listen address and port, and sharing the proxy with other devices.</figcaption>
</figure>

1. **Local proxy**: **Listen Address** and **Listen Port** other programs connect to, plus random port and mixed inbound switches.
2. **Inbound options**: proxy format, custom inbound JSON and restarting the proxy with the system proxy.
3. **Authentication**: require a username and password on the local proxy.
1. Open `Settings` → `General` → `Basic Settings`, switch to the `Connection` tab, and turn on `Enable authorization`.
2. Fill in `Inbound Username` and `Inbound Password`. From now on, anything that reaches the proxy port — on this computer or across the network — must present these credentials.
3. Confirm the dialog. Then go to `Settings` → `Network` and turn on `Allow other devices to connect`. The local proxy, which normally listens only on `127.0.0.1:2080`, now also accepts connections from your LAN.
4. Start a profile. Sharing only forwards traffic; without a running profile there is nowhere for the other device's traffic to go.
5. On the other device, enter this computer's LAN address as the proxy host and `2080` as the port (or whatever you set as `Listen Port`), then supply the username and password from step 2 when asked.

<div class="verify">

**Check it worked:** on the other device, open a page that displays your IP address; it should show the exit address of the profile running on this computer. Back in RebConnect, open the `Connections` page: the other device's connections appear there, with its address in the `Source` column.

</div>

<div class="mistakes">

**Common mistakes:**

- Turning on `Allow other devices to connect` on café or dormitory Wi-Fi before setting authorization. Everyone on that network can then use your proxy, your bandwidth and your exit IP.
- Skipping step 4. Sharing is switched on but no profile is running, so the other device connects successfully to a proxy that leads nowhere.
- Entering `127.0.0.1` on the other device. That address always means "this device itself", never the computer running RebConnect — use that computer's LAN address instead.

</div>

When you finish sharing, return to `Settings` → `Network` and turn `Allow other devices to connect` off again. The authorization you set can stay in place; it also guards the local port against other programs on this computer.

## Basic Settings {#basic-settings}

This is the largest dialog: nine tabs, with a search field on the left that filters settings by name as you type. Changes take effect when you confirm the dialog, not while you are still editing, so you can look around and back out safely. From the main window, **Ctrl+K** searches across every dialog at once and is usually the quicker route in. The sections below follow the tabs in order: what each one controls, when you would change it, and what is best left alone.

<figure class="shot">
  <img src="../../images/screens/basic-settings.webp" alt="Basic Settings" loading="lazy">
  <figcaption>Basic Settings: search on the left, sections from General to Backup, Apply at the top.</figcaption>
</figure>

1. **Sections**: search at the top, then General, Appearance, Connection, Testing, Subscriptions, Core, Logs, Security and Backup.
2. **Language**: interface language; a restart applies it.
3. **Window**: hide at startup, tray behaviour and delete confirmation.
4. **Updates and downloads**: beta versions and how RebConnect's own requests travel.
### General {#basic-general}

Everyday behaviour of the program itself. For most people this tab is visited once, to set `Language`, and then forgotten — which is exactly how it should be.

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

When to touch these: pair `Hide main window at startup` with start-with-system if you want RebConnect running after sign-in without a window popping up. Turn on `Disable tray` if you expect the close button to quit the program outright, as in most applications. `Send RebConnect's own requests through the proxy` helps when subscription links are blocked on your direct connection — but it can only fetch through a profile that is already running, so it cannot rescue a first-time setup with nothing connected. Keep `Ignore TLS errors…` off unless a provider's certificate is genuinely broken; it switches off a real safety check. And think twice about `Skip confirmation when deleting profiles`: it saves one click per deletion and removes your last chance to catch a misclick.

### Appearance {#basic-appearance}

The theme choice again, this time with a live preview so you see the result before confirming. Beyond that: `Enable custom icons` swaps the tray and status icons for your own square PNG files, one each for the off, proxy, connected and Tun states. `Follow status icon in taskbar` mirrors the current state there as well. `Animations` turns interface animation on or off. `Font` and `Font Size` control the interface font. `Show profile security` adds transport and TLS detail to the Type column, and `Table style` chooses between `Classic` and `Refined` row highlighting.

When to touch these: raise `Font Size` if the config list strains your eyes; enable `Show profile security` when you compare many similar configs and the transport or TLS difference is the deciding factor; switch `Animations` off on a slow machine, or simply if motion distracts you. Everything on this tab is cosmetic, so the worst outcome of experimenting is a window you dislike looking at.

### Connection {#connection}

This tab defines how other programs reach RebConnect — programs on this computer, and, if you allow it, devices on your network. Out of the box, RebConnect offers a mixed SOCKS+HTTP proxy listening on `127.0.0.1:2080`, which only this computer can reach.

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

When to touch these: change `Listen Port` if another program already occupies `2080`, or if a particular application insists on a different port — then update that application to match. Turn on `Enable authorization` before any LAN sharing, following the walkthrough above. Consider `Random port` only if port conflicts keep biting and nothing you configured by hand depends on a fixed number, because a changing port means re-entering it wherever you typed it manually. Leave `Listen Address`, `Custom Inbound` and `Disable mixed inbound` at their defaults unless you have a specific reason: the rest of this documentation assumes `127.0.0.1:2080`. The two DNS options — the built-in server on port `5533` and sharing it with your LAN — matter only if you deliberately point other devices at RebConnect for DNS.

### Testing {#testing}

Here you tune how the latency, speed, exit-country and service tests behave. The defaults are chosen to be sensible on an ordinary connection; adjust them when test results stop matching reality.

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

When to touch these: if testing a whole group produces waves of timeouts on a weak connection, lower `Concurrency` so fewer profiles compete at once. If servers you know are good keep reporting as unavailable on a slow network, raise `Timeout` to give each request more time. Switch off entries in the `Service Check list` that you never use, and service checks finish sooner. Change `Lookup service` only when exit countries come back wrong or empty. The test URLs themselves rarely need changing.

### Subscriptions {#basic-subscriptions}

This tab governs how subscription groups refresh: the auto-update schedule, whether old profiles are cleared before an update, the change window, whether the active profile stops during an update, the User Agent sent to the provider, TLS and HTTP versions, HWID sending, and custom system parameters. Each option is explained where it is used, in [Subscriptions](@/guides/subscriptions.md#auto-update). In short, this tab decides whether groups keep themselves current and what RebConnect tells the provider when it fetches. If a subscription you added never updates, the answer is here or in that group's own settings.

### Core {#core}

Engine-level behaviour: what statistics are collected, whether the clock is synced through the core, and where geo data is downloaded from.

| Option | Default | Meaning |
| --- | --- | --- |
| Enable connection statistics | On | Feeds the Connections page |
| Disable traffic statistics | Off | Stop recording traffic history |
| NTP Settings | Off | Sync time through the core: server, port, interval, direct or proxy outbound. Helps when a wrong clock breaks TLS |
| Xray VLESS Preference | XHTTP And Reality | Which VLESS links open in the Xray editor: XHTTP Only, XHTTP And Reality, All VLESS |
| GeoIP / GeoSite Asset URL | Loyalsoldier | Where Xray geo data downloads from; Iran, Russia and upstream providers offered |

When to touch these: leave `Enable connection statistics` on — the `Connections` page and several diagnostics are built on it, and turning it off blinds them. Enable `Disable traffic statistics` only if you actively do not want a usage history kept. `NTP Settings` solves one specific problem: TLS fails when your system clock is wrong, and syncing time through the core can get you connected again. Switch the geo asset provider when the default source is unreachable from your network; the Iran and Russia options exist for precisely that situation.

### Logs {#basic-logs}

Four controls: `Max log lines` (default 500) caps how much history is kept, the log font and size set how it reads, the sing-box log level (default `info`, ranging from `trace` to `panic`) and Xray log level (default `warning`) set how much each engine reports, and `Hide lines matching` takes a pattern for lines you never want to see again.

When to touch these: before reproducing a problem you intend to report, raise `Max log lines` so the interesting part is not pushed out of the buffer before you can copy it. Drop a log level to `debug` or `trace` only while actively diagnosing — the output becomes a flood, and everyday use drowns in it. Use `Hide lines matching` for the one repetitive line that buries everything else. Otherwise the defaults are right; for reading what the log is telling you, see [Connections, logs and traffic](@/guides/connections_logs.md#logs).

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

When to touch these: honestly, almost never. The dangerous row is `Skip TLS certificate authentication by default`: it makes every new profile accept any certificate, quietly removing your protection against man-in-the-middle attacks. Keep it off; if one particular server truly needs insecure TLS, set that on the profile itself, where the exception stays visible. `Disable privilege request` means Tun mode and the kill switch can never start, so use it only where elevation is impossible and system-proxy-only operation is acceptable. The certificate-store options serve corporate networks that run their own roots. Note the `Kill switch` row here is the same switch as in `Settings` → `Network`, and it is off by default in both places because they are one setting.

### Backup and Diagnostics {#backup-diagnostics}

Backup, restore and WebDAV sync are covered in [OTP and backup](@/guides/otp_backup.md#backup). The `Diagnostics` area can record a performance profile of the running core, and `Save logs` writes the session log, core output included, to a file you can attach to a bug report. If someone asks you for logs, this button is what they mean — reproduce the problem first and save afterwards, so the file actually contains the failure.

## Tun Settings {#tun-settings}

Tun mode builds a virtual network adapter and carries the whole computer's traffic through it; this dialog tunes that adapter. Most people never open it, and that is fine, because the defaults work. Come here when Tun mode refuses to start, a game misbehaves under it, or your network is unusual enough that the standard values do not fit.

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

Plain guidance, in the order you are likely to need it: if Tun mode will not start, try `Restart core` in this dialog before changing any values. If local devices such as a printer or NAS became unreachable once Tun was on, look at `Private Range Bypass` — it is on by default precisely so local traffic stays local, and its list is editable. Enable `Enable IPv6` only when your network and your servers genuinely use IPv6. Treat `MTU` as a remedy for specific broken networks, not a tuning dial; guessing values usually makes things worse. And if you have changed several things and lost track, the restore-defaults buttons return the adapter addresses and the bypass list to their original state.

## Preset Settings {#preset-settings}

Presets supply the value for any profile field left on `Keep default` or empty; a value you typed into a profile always wins over the preset. Read that as "my usual choices, applied to every profile that does not say otherwise" — exactly what you want when a subscription hands you many profiles and you need one consistent behaviour without editing each of them.

- **Multiplex**: sing-box protocol (`smux` by default, or `yamux` or `h2mux`), mode, max streams/connections, min streams, padding, TCP Brutal with its upload/download rates, and whether mux is on by default. For Xray: concurrency, max connections, XUDP concurrency, UDP/443 handling and default-on.
- **TLS**: fragment implementation and timing, TLS Tricks (mixed-case SNI), the default uTLS fingerprint, and TLS spoof SNI with its method, each with a default-on switch.
- **HTTP/2 & QUIC**: idle timeout, keep-alive, stream and connection receive windows, max concurrent streams, QUIC initial packet size and path MTU discovery. Leaving a field empty keeps the core's own default. HTTP/2 values also apply to Hysteria and TUIC.

These are advanced knobs, so change them like an experiment: alter one thing, test a profile you know well, and keep the change only if it clearly helps. If profiles start failing right after a preset change, undo the preset before debugging the profiles — the preset is the one factor they all share.

## Integration Settings {#integration-settings}

Four tabs live here. `Global Hotkeys` and `Shortcuts` are covered in [Shortcuts and command palette](@/guides/shortcuts.md); the other two expose APIs.

**RebConnect API** lets scripts control RebConnect remotely. You enable it, choose whether it listens only on this computer or on the local network, set the port (default `9095`), list allowed addresses, decide whether LAN clients may manage, and manage the access key with show, copy and regenerate actions. `Copy for scripts` copies ready-made environment lines — `REBCONNECT_ADDR` and `REBCONNECT_KEY_FILE` — that tools such as `rebctl` read to reach the API. The API is off by default in the GUI; leave it off unless you actually script RebConnect, and if you enable LAN listening, guard the access key like a password. The headless side, where the binary is `RebConnect` and the core `RebCore`, is documented in [Headless, API and web UI](@/reference/headless.md).

**Core APIs** enables the Clash API (address, port and secret) and the sing-box API together with its web dashboard (loopback port and a generated secret). An empty port means that API is off. Ports must not collide with each other, with the mixed inbound on `2080`, or with the DNS server on `5533`; the dialog checks this for you. Enable these only when a dashboard or tool you use asks for them by name.

## Safe defaults {#safe-defaults}

If you are unsure about a setting, the default is almost always the right answer — defaults here are chosen so a fresh install is private and predictable: the proxy listens on `127.0.0.1:2080`, the kill switch is off, and no API is exposed. Keep these off unless you have a specific reason to change them: `Allow other devices to connect`, `Skip TLS certificate authentication by default`, `Ignore TLS errors in RebConnect's own requests`, the RebConnect API and the Core APIs. Keep these on: `Enable connection statistics` and `Private Range Bypass`. Everything else is preference, and when you need it, **Ctrl+K** will find it by name.
