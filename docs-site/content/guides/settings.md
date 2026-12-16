+++
title = "Settings"
description = "Every RebConnect setting explained: the Settings page, Basic Settings tabs, Tun, Preset and Integration settings."
weight = 70
toc = true
+++

`Settings` in the sidebar is the front door. Everyday switches are there; detailed options open as dialogs. **Ctrl+K** searches every setting by name and opens its dialog with the field highlighted, which is usually faster than remembering where things live.

<figure class="shot">
  <img src="../../images/screens/settings.webp" alt="The Settings page" loading="lazy">
  <figcaption>Settings: Appearance, General, Network, Tools, About.</figcaption>
</figure>

## The Settings page {#settings-page}

### Appearance {#appearance}

| Option | Default | Meaning |
| --- | --- | --- |
| Theme | `Default` | The bundled dark theme, `System`, your platform's Qt styles, or a bundled theme: QDarkStyle, FlatGray, LightBlue, SoftPink, BlackSoft |
| Home layout | `Cards` | `Cards` group list, or `Table` with sorting, filters and choosable columns |

### General {#general-dialogs}

Rows that open dialogs: `Basic Settings`, `Tun Settings`, `Preset Settings`, `Integration Settings`, `Keyboard shortcuts` (Integration Settings on the Shortcuts tab) and `OTP Manager`.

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

### Tools and About {#tools-about}

`Auto Selector Stats` appears while an auto selector runs. `Open web dashboard` appears when the sing-box API port is enabled. `Traffic Statistics`, `Route lookup`, `Update rule-sets` (only while a profile runs) and `Open config folder` are always here. `Check for updates` and `About` show the version, core versions and project links; `Hide window`, `Restart program` and `Quit` finish the page.

## Basic Settings {#basic-settings}

Nine tabs with a search field on the left. Changes apply when you confirm the dialog.

### General {#basic-general}

| Option | Default | Meaning |
| --- | --- | --- |
| Language | `System` | English, 简体中文, فارسی, Русский, العربية; applies after restart |
| Hide main window at startup | Off | Start in the tray |
| Disable tray | Off | Closing the window quits instead of hiding to the tray |
| Skip confirmation when deleting profiles | Off | Delete without asking |
| Allow updating to beta versions | Off | Include prereleases in update checks |
| Send RebConnect's own requests through the proxy | Off | Subscription and update fetches use the running profile |
| Ignore TLS errors in RebConnect's own requests | Off | For broken certificate setups; weakens safety |
| Register throne:// links at startup | Install-dependent | Handle `throne://` deep links, with Install/Uninstall buttons |
| Register config files at startup | Off | Open JSON/YAML config files with RebConnect |

### Appearance {#basic-appearance}

Theme again, with live preview. `Enable custom icons` replaces the tray/status icons with your own square PNG files for the off, proxy, connected and Tun states. `Follow status icon in taskbar` mirrors the state there. `Animations` toggles interface animation. `Font` and `Font Size` set the interface font. `Show profile security` adds transport and TLS detail to the Type column. `Table style` chooses `Classic` or `Refined` row highlighting.

### Connection {#connection}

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

### Testing {#testing}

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

### Subscriptions {#basic-subscriptions}

Auto-update schedule, clear-before-update, change window, stopping the active profile, User Agent, TLS and HTTP versions, HWID sending and custom system parameters. All explained in [Subscriptions](@/guides/subscriptions.md#auto-update).

### Core {#core}

| Option | Default | Meaning |
| --- | --- | --- |
| Enable connection statistics | On | Feeds the Connections page |
| Disable traffic statistics | Off | Stop recording traffic history |
| NTP Settings | Off | Sync time through the core: server, port, interval, direct or proxy outbound. Helps when a wrong clock breaks TLS |
| Xray VLESS Preference | XHTTP And Reality | Which VLESS links open in the Xray editor: XHTTP Only, XHTTP And Reality, All VLESS |
| GeoIP / GeoSite Asset URL | Loyalsoldier | Where Xray geo data downloads from; Iran, Russia and upstream providers offered |

### Logs {#basic-logs}

`Max log lines` (default 500), log font and size, sing-box log level (`info` default, from `trace` to `panic`), Xray log level (`warning` default), and `Hide lines matching`, a pattern for lines you never want to see.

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

### Backup and Diagnostics {#backup-diagnostics}

Backup, restore and WebDAV are covered in [OTP and backup](@/guides/otp_backup.md#backup). `Diagnostics` can record a performance profile of the running core and `Save logs` writes the session log, including core output, to a file for bug reports.

## Tun Settings {#tun-settings}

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

## Preset Settings {#preset-settings}

Presets fill profile fields left on `Keep default` or empty. A value typed in a profile always wins.

- **Multiplex**: sing-box protocol (`smux` default, `yamux`, `h2mux`), mode, max streams/connections, min streams, padding, TCP Brutal with upload/download rates, and whether mux is on by default. Xray concurrency, max connections, XUDP concurrency, UDP/443 handling and default-on.
- **TLS**: fragment implementation and timing, TLS Tricks (mixed-case SNI), default uTLS fingerprint, and TLS spoof SNI with method, each with a default-on switch.
- **HTTP/2 & QUIC**: idle timeout, keep-alive, stream and connection receive windows, max concurrent streams, QUIC initial packet size and path MTU discovery. Empty keeps the core default. HTTP/2 values also apply to Hysteria and TUIC.

## Integration Settings {#integration-settings}

Four tabs: `Global Hotkeys` and `Shortcuts` are covered in [Shortcuts and command palette](@/guides/shortcuts.md).

**RebConnect API** exposes remote control for scripts: enable it, choose this-computer-only or local-network listening, port (default 9095), allowed addresses, whether LAN clients may manage, and the access key with show/copy/regenerate. `Copy for scripts` copies ready-made environment lines. The headless side is documented in [Headless, API and web UI](@/reference/headless.md).

**Core APIs** enables the Clash API (address, port, secret) and the sing-box API with its web dashboard (loopback port and generated secret). Empty port means off. Ports must not collide with each other, the mixed inbound or the DNS server; the dialog checks.
