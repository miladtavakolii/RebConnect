+++
title = "Profiles and testing"
description = "Add and import profiles, test latency, exit IP, services and speed, share, clean up, chain and auto-select."
weight = 20
toc = true
+++

A **profile** is one config: a server, a chain, or an auto selector that picks between servers. Profiles live in **groups**; a subscription is a group that refreshes itself.

<figure class="shot">
  <img src="../../images/screens/home-profiles.webp" alt="Config rows with flags, types and latency" loading="lazy">
  <figcaption>Configs with exit-country flags and latency results.</figcaption>
</figure>

## Adding profiles {#adding}

| Way | Shortcut | Lands in |
| --- | --- | --- |
| `+` → `Paste from clipboard` | Ctrl+V | Default group |
| `+` → `Enter manually` | Ctrl+N | Current group |
| `+` → `Import from file` | Ctrl+O | Current group |
| `+` → `Scan QR code` | Ctrl+Shift+Q | Default group |
| Drag files or text onto the window | | Files to current group, text to Default |
| `throne://add/…` deep link | | Default group |

Manual add opens the editor with **Auto Selector** preselected; pick any of the 32 types from the `Type` list. Every type and its fields are in the [protocols reference](@/reference/protocols.md).

QR scan hides the window for a moment, captures every screen and imports each QR code it finds. QR codes inside image files import through file import or drag-and-drop. Plain imports are not deduplicated: the same link twice makes two profiles, and `Clean up` → `Remove duplicates` fixes that.

### Link schemes {#schemes}

Share links import for SOCKS (`socks5://`, `socks4://`, `socks4a://`, `socks://`), HTTP(S), `ss://`, `trojan://`, `vmess://`, `vless://` (Xray-only traits route to the Xray editor automatically), `hysteria://`, `hysteria2://` and `hy2://` including realm variants, `tuic://`, `naive+https://` and `naive+quic://`, `tt://` (TrustTunnel), `anytls://`, `mieru://` and `mierus://`, `snell://`, `shadowtls://`, `wg://`, `wireguard://`, `awg://`, `amneziawg://`, `warp://`, `masque://`, `ssh://`, `dnst://` and the `slipnet://` family, `masterdns://` and `stormdns://`, plus `json://` and `throne://add/` for whole profiles and AmneziaVPN `vpn://` links. Schemes must be lowercase.

Wrapper links from other apps (`happ://`, `streisand://`, `hiddify://`, sing-box style) are recognised on paste, drop, QR and file import and become subscription offers. Encrypted `happ://crypt…` links are refused.

### File formats {#files}

Files are read by content, up to 50 MB each: share-link lists, base64 documents, sing-box JSON (full config, outbound list or single outbound), Xray JSON (chains kept), Clash/mihomo YAML or JSON with `proxies:`, WireGuard `.conf` including AmneziaWG, OpenVPN `.ovpn`, OpenConnect XML and command-line forms, SIP008, TrustTunnel subscription JSON, and QR images. Clash `proxy-providers` are not downloaded; the import report offers to add them as subscriptions instead.

When something cannot be imported, a report lists what succeeded, what failed and why, with the offending lines redacted.

## The profile menu {#menu}

Right-click a profile. Multi-select with Ctrl or Shift first to act on several at once.

| Action | Meaning |
| --- | --- |
| Start / Stop | Run or stop the profile (`Enter` / Ctrl+S) |
| Edit | Open the editor; the type cannot change after creation |
| Find WARP endpoint | WARP profiles only; see [DNS, WARP and IP lists](@/guides/dns_warp.md#warp-endpoint) |
| Test | The test submenu below |
| Share | QR code and link, copy link, copy deep link, copy test result, export config |
| Clone | Duplicate in the same group (Ctrl+D) |
| Pin to top | Keep at the top regardless of sorting |
| Move to group | Move to another group, including subscription groups, or a new group |
| Reset traffic | Zero the profile's traffic counters (Ctrl+R) |
| Delete | Remove; stops it first if running (Del) |

`Share` → `Export config` shows the generated sing-box config, and the Xray config when the profile uses Xray, ready to copy. `QR code and link` can switch between the native share link and a `throne://add/…` deep link.

Group right-click offers the same tests for the whole group, `Clean up`, subscription update, sorting (card layout), edit, and delete. `Clean up` removes duplicates, unavailable profiles (last URL test timed out), invalid profiles (the core rejects them) and insecure profiles (certificate checks off or unprotected traffic).

## Testing {#testing}

Tests run in a throwaway core and never disturb the running profile. One test session runs at a time; `Stop testing` (Ctrl+.) cancels and keeps earlier results, `Clear results` wipes them.

| Test | What it tells you |
| --- | --- |
| URL test | Real latency through the profile: an HTTP request to the test URL, run twice, best time kept. Working profiles then get an exit-IP lookup automatically |
| Exit IP | The address and country the internet sees through this profile |
| Service check | Whether ChatGPT, Claude, Gemini, Copilot, Netflix, YouTube Premium, Spotify, Prime Video, TikTok and reputation checks work from this exit, and in which region |
| Speed test | Download and upload through the profile |
| Compound test | A pipeline: URL test, then service check, then speed, each step only on survivors |
| Resolve domain | Resolve the server hostname and rewrite the address to the IP |
| Speed test current connection | Speed of the live connection (F6) |

Latency colours in the table: green up to 100 ms, amber up to 300 ms, red above. `Unavailable` means the request failed, `Unknown` means the test itself was inconclusive (for example your own network dropped), and `Connect OK` is shown for VPN profiles that connected without a latency figure.

> [!NOTE]
> There is no TCP ping test, on purpose. A server can answer pings and still fail every real request; the URL test measures the path your traffic will actually take.

Test settings live in `Basic Settings` → `Testing`: the latency URL (default `http://cp.cloudflare.com/`), timeout (5000 ms), concurrency (10), speed test mode and URL, the exit-country lookup service, and which services the service check covers. See [Settings](@/guides/settings.md#testing).

`Resolve domain` rewrites the profile address in place. It helps when DNS is filtered, but the profile then keeps that IP even if the provider moves the server.

## Auto Selector {#auto-selector}

An **Auto Selector** is a profile that health-checks a pool of other profiles and always runs a working, fast one. Create it with `Enter manually` and leave the type as Auto Selector.

| Option | Meaning |
| --- | --- |
| Profiles from | Groups whose profiles join the pool |
| Only names matching | Keep only names matching this pattern |
| Choose | `Fastest`, or `In priority order` with tiers: the highest tier with a working profile wins |
| Priority tiers | Ordered rules of group plus name pattern |
| Share traffic between the best profiles | Balance across the best profiles, rotating or per connection |
| Only countries | Restrict by tested exit country, e.g. `DE,NL` or `!RU`; untested profiles are skipped |
| Run the best | How many of the best profiles to keep in the running set (default 300) |
| Keep ready | Warm standbys ready to take over (default 3) |
| Check interval | Health-check period (default 300 s) |
| Switch tolerance | Only switch for an improvement larger than this (default 300 ms) |
| Maximum latency | Slower profiles become fallback only; 0 means no ceiling |
| Drop connections when a profile fails | Cut live connections so apps reconnect through the new profile |
| Learn from real connections | Score profiles by real traffic, not only health checks |
| Test URL / Connectivity URL | Override the health-check and network-detection addresses |

Chains, other selectors, Tailscale, VPN-endpoint and extra-core profiles cannot join the pool; the editor summary says how many profiles qualify and why the rest were skipped. While it runs, `Settings` → `Tools` → `Auto Selector Stats` shows every member's status and latency, lets you pin one with `Use this profile`, return with `Back to automatic`, or `Check all now`.

## Proxy chains {#chains}

A **Proxy Chain** profile sends traffic through several profiles in order, top to bottom: your traffic enters the first hop and leaves from the last. Add hops with `Select profile`, and use `Test hops` to test each hop alone and through the hops above it, so you can see exactly which hop is broken. A group's Front Proxy and Landing Proxy do the same for every profile in the group.

## Editing a profile {#editing}

The editor's `Common` section holds type, name, address and port. Each protocol adds its own fields, and server profiles get an `Advanced Settings` button for dial options, TLS tricks, QUIC parameters and endpoint sources such as IP lists. Transport, TLS and multiplex sections are shared where the protocol supports them. All fields per protocol are documented in the [protocols reference](@/reference/protocols.md).
