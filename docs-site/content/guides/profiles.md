+++
title = "Profiles and testing"
description = "Add and import profiles, test latency, exit IP, services and speed, share, clean up, chain and auto-select."
weight = 20
toc = true
+++

A **profile** is one config: a server, a chain, or an auto selector that picks between servers. Profiles live in **groups**; a subscription is a group that refreshes itself. This page covers getting profiles in, finding out which ones are actually good, and keeping the list tidy.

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
| `rebconnect://add/…` deep link | | Default group |

### Paste a config link {#add-paste}

1. Copy the whole link, for example a `vless://…` or `trojan://…` line.
2. Press **Ctrl+V** in RebConnect.

**What you should see:** a new profile in the Default group, named from the link. Paste several links at once and each line becomes a profile. A bare `http(s)://` link is the exception: it is treated as a [subscription](@/guides/subscriptions.md#add), not a profile.

**If nothing appears:** the link was probably cut short when copied, or its scheme is not lowercase — schemes must be lowercase, so `VLESS://…` is refused while `vless://…` works.

### Enter one by hand {#add-manual}

1. Press **Ctrl+N** (or `+` → `Enter manually`).
2. Pick the `Type` — the editor opens with **Auto Selector** preselected, which is a pool, not a server; for a server your provider described in text, choose its protocol instead.
3. Fill in name, address, port and the protocol's own fields, then save.

<figure class="shot">
  <img src="../../images/screens/manual-add.webp" alt="Entering a profile by hand" loading="lazy">
  <figcaption>Enter manually opens the editor; pick the Type first, then fill the fields for that protocol.</figcaption>
</figure>

1. **Type and Name**: pick the protocol type first — it decides which fields appear — then name the profile.
2. **Profiles from**: for Auto Selector, the groups whose profiles it may choose from.
3. **Choose**: how the selector picks, for example **Fastest** by measured latency.
4. **Advanced**: the less common selector options, folded away until needed.
Manual entry is for details given as text ("server: …, port: …, uuid: …") rather than as a link. Every type and its fields are in the [protocols reference](@/reference/protocols.md). The profile lands in the group you are currently viewing, including a subscription group.

### Import from a file {#add-file}

1. Press **Ctrl+O** (or `+` → `Import from file`) and pick one or more files. Dragging files onto the window works the same way.

Files are read by content, up to 50 MB each: share-link lists, base64 documents, sing-box JSON (full config, outbound list or single outbound), Xray JSON (chains kept), Clash/mihomo YAML or JSON with `proxies:`, WireGuard `.conf` including AmneziaWG, OpenVPN `.ovpn`, OpenConnect XML and command-line forms, SIP008, TrustTunnel subscription JSON, and QR images. Clash `proxy-providers` are not downloaded; the import report offers to add them as subscriptions instead.

**What you should see:** the imported profiles in the current group. When something cannot be imported, a report lists what succeeded, what failed and why, with the offending lines redacted — read it before assuming the file was empty.

### Scan a QR code {#add-qr}

1. Show the QR code on screen (a provider page, a chat, another app).
2. Press **Ctrl+Shift+Q** (or `+` → `Scan QR code`).

The window hides for a moment, every screen is captured, and each QR code found is imported. A config QR becomes a profile in the Default group; a subscription QR becomes a subscription group. QR codes inside image files import through file import or drag-and-drop instead.

Plain imports are not deduplicated: the same link twice makes two profiles, and `Clean up` → `Remove duplicates` fixes that. A `rebconnect://add/…` deep link, for example from a provider's "add to app" button, imports into the Default group.

### Link schemes {#schemes}

Share links import for SOCKS (`socks5://`, `socks4://`, `socks4a://`, `socks://`), HTTP(S), `ss://`, `trojan://`, `vmess://`, `vless://` (Xray-only traits route to the Xray editor automatically), `hysteria://`, `hysteria2://` and `hy2://` including realm variants, `tuic://`, `naive+https://` and `naive+quic://`, `tt://` (TrustTunnel), `anytls://`, `mieru://` and `mierus://`, `snell://`, `shadowtls://`, `wg://`, `wireguard://`, `awg://`, `amneziawg://`, `warp://`, `masque://`, `ssh://`, `dnst://` and the `slipnet://` family, `masterdns://` and `stormdns://`, plus `json://` and `rebconnect://add/` for whole profiles and AmneziaVPN `vpn://` links. Schemes must be lowercase.

Wrapper links from other apps (`happ://`, `streisand://`, `hiddify://`, sing-box style) are recognised on paste, drop, QR and file import and become subscription offers. Encrypted `happ://crypt…` links are refused.

### File formats {#files}

See [Import from a file](#add-file) above for the full list. The short version: if another client exported it, RebConnect probably reads it.

## The profile menu {#menu}

Right-click a profile. Multi-select with Ctrl or Shift first to act on several at once.

<figure class="shot">
  <img src="../../images/screens/profile-menu.webp" alt="The profile right-click menu" loading="lazy">
  <figcaption>Right-click a config: Start, Test, Edit, Duplicate, Pin to top, Share and Delete live here.</figcaption>
</figure>

1. **Profile menu**: **Start** connects this config; **Test** opens the test submenu; **Edit**, **Duplicate** and **Pin to top** manage it; **Share** copies or exports it; **Delete** removes it.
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

### Sharing and exporting {#sharing}

`Share` is how a config leaves RebConnect:

<figure class="shot">
  <img src="../../images/screens/profile-editor.webp" alt="Editing a VLESS profile" loading="lazy">
  <figcaption>Edit shows every field of the profile; here a VLESS (Xray) Reality config with its SNI, fingerprint and keys.</figcaption>
</figure>

1. **Common**: **Name**, **Address** and **Port** of the server; **Advanced Settings** holds the rest of the common options.
2. **Protocol fields**: here VLESS (Xray) **UUID**, **Encryption** and **Flow**.
3. **Security Settings**: **SNI**, **Fingerprint** and the Reality public key, short ID and SpiderX.
4. **Settings**: **Network**, **Security**, **Finalmask** and **Multiplex** for this profile.
- `QR code and link` shows a QR code another device can scan, and can switch between the native share link and a `rebconnect://add/…` deep link.
- `Copy link` copies the share link; `Copy deep link` copies the `rebconnect://add/…` form. Send either to yourself on another device and paste it there.
- `Copy test result` copies the latency/exit summary as text — handy when reporting a slow server to your provider.
- `Export config` shows the generated sing-box config, and the Xray config when the profile uses Xray, ready to copy into another tool.

Treat a share link like a password: whoever has it can use the server as you.

### Cleaning up a group {#cleanup}

Group right-click offers the same tests for the whole group, `Clean up`, subscription update, sorting (card layout), edit, and delete. `Clean up` removes four kinds of clutter, each as its own action so you choose:

- `Remove duplicates` — identical profiles, usually from pasting twice.
- `Remove unavailable` — profiles whose last URL test timed out. Run a URL test first, or this removes nothing.
- `Remove invalid` — profiles the core rejects outright.
- `Remove insecure` — profiles with certificate checks off or unprotected traffic.

<div class="example">

**Example — taming a 300-config group.** Run a group URL test, then `Clean up` → `Remove unavailable`, then `Remove duplicates`. What remains is the working set. If the group is a subscription, prefer [filters](@/guides/subscriptions.md#filter) instead: cleanup edits today's list, filters keep every future update trimmed automatically.

</div>

## Testing {#testing}

Tests answer "is this config good?" before you connect to it. They run in a throwaway core and never disturb the running profile, so you can test a whole group while your current connection carries on. One test session runs at a time; `Stop testing` (Ctrl+.) cancels and keeps earlier results, `Clear results` wipes them.

<figure class="shot">
  <img src="../../images/screens/test-menu.webp" alt="The Test submenu" loading="lazy">
  <figcaption>Test holds URL test, Speed test, Service check, Exit IP, Compound test and Resolve domain.</figcaption>
</figure>

1. **Test**: the entry that opens the test submenu for the selected profiles.
2. **Test submenu**: **URL test** measures latency, **Speed test** throughput, **Service check** whether services open, **Exit IP** the address sites see, **Compound test** several at once, **Resolve domain** DNS only.
| Test | What it tells you |
| --- | --- |
| URL test | Real latency through the profile: an HTTP request to the test URL, run twice, best time kept. Working profiles then get an exit-IP lookup automatically |
| Exit IP | The address and country the internet sees through this profile |
| Service check | Whether ChatGPT, Claude, Gemini, Copilot, Netflix, YouTube Premium, Spotify, Prime Video, TikTok and reputation checks work from this exit, and in which region |
| Speed test | Download and upload through the profile |
| Compound test | A pipeline: URL test, then service check, then speed, each step only on survivors |
| Resolve domain | Resolve the server hostname and rewrite the address to the IP |
| Speed test current connection | Speed of the live connection (F6) |

### What the URL test really measures {#url-test}

The URL test opens a real connection through the profile and requests a small page (by default `http://cp.cloudflare.com/`). The number shown is how long that took, in milliseconds — the same path your browser traffic will take, including the handshake with the server. It runs twice and keeps the better time, so one hiccup does not condemn a good server.

> [!NOTE]
> There is no TCP ping test, on purpose. A server can answer pings and still fail every real request; the URL test measures the path your traffic will actually take.

### Reading the results {#reading-results}

| Result | Meaning | What to do |
| --- | --- | --- |
| A number, green (up to 100 ms) | Fast | Good everyday choice |
| A number, amber (up to 300 ms) | Usable | Fine for browsing and video; games may feel it |
| A number, red (above 300 ms) | Slow | Keep as a fallback, or for its country |
| `Unavailable` | The request through the profile failed | The server is down, blocked, or the config is wrong; try again later or remove it |
| `Unknown` | The test itself was inconclusive, for example your own network dropped | Re-run the test; do not judge the profile by this |
| `Connect OK` | A VPN profile connected, without a latency figure | It works; judge it by using it |
| Blank | Not tested yet | Run a URL test |

Latency is not the whole story. A 60 ms server in a country a service blocks is worse, for that service, than a 180 ms server in the right country — which is what the flag and the service check are for.

### Choosing a good config, step by step {#choosing}

1. Right-click the group → `Test` → `URL test`. Wait for it to finish; working profiles also get exit-country flags.
2. Sort or scan by latency. Note the fastest few **and** their flags.
3. If you need a specific service, select those few → `Test` → `Service check` and look for green icons.
4. Start the winner and use it for a minute. If pages feel slow despite a good number, run `Speed test` on it — latency and throughput are different things.
5. Pin the winner (`Pin to top`) so it stays findable after the next subscription update.

<div class="example">

**Example — a config for Gemini.** After a group URL test, the fastest profile is 45 ms but exits in a country Gemini refuses. In the table layout, filter the Exit IP column with `gemini+US`: only profiles where Gemini sees a US exit remain. The best of those is 160 ms. That is the right choice for Gemini, even though it is not the fastest overall. The [recipes](@/guides/recipes.md#service-ready) page walks through this as a full setup.

</div>

Test settings live in `Basic Settings` → `Testing`: the latency URL (default `http://cp.cloudflare.com/`), timeout (5000 ms), concurrency (10), speed test mode and URL, the exit-country lookup service, and which services the service check covers. See [Settings](@/guides/settings.md#testing). If every profile in every group shows `Unavailable` at once, suspect your own connection first and re-test one known-good profile before deleting anything.

`Resolve domain` rewrites the profile address in place. It helps when DNS is filtered, but the profile then keeps that IP even if the provider moves the server.

## Auto Selector {#auto-selector}

An **Auto Selector** is a profile that health-checks a pool of other profiles and always runs a working, fast one. Instead of you re-testing after every provider change, the selector notices a dead server and moves you to a standby. It is the single biggest quality-of-life feature for subscription users.

### Set one up {#auto-setup}

1. Press **Ctrl+N** and leave the type as **Auto Selector**. Name it something obvious, like "Auto — fastest".
2. In `Profiles from`, tick the group or groups to pool. The summary line tells you how many profiles qualify.
3. Optionally narrow the pool: `Only names matching` for name patterns, `Only countries` for tested exit countries.
4. Leave `Choose` on `Fastest` unless you have a reason for priority tiers.
5. Save, then start the selector like any profile, with System Proxy or Tun Mode.

**What you should see:** the selector connects, and `Settings` → `Tools` → `Auto Selector Stats` shows which member is carrying traffic, which standbys are ready, and why it last switched. If one config must win for a while — a call, a game — pin it there with `Use this profile`, and release it later with `Back to automatic`.

**If the pool is empty:** chains, other selectors, Tailscale, VPN-endpoint and extra-core profiles cannot join, and `Only countries` skips profiles whose exit country was never tested. Run a group URL test first so flags exist, then check the editor summary for how many were skipped and why.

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

The defaults are sane: a check every 300 seconds, three warm standbys, and no switching unless the new profile is better by more than 300 ms, so it does not flap between two similar servers. Lower `Check interval` only if your provider's servers die often; every check is real traffic through each pooled profile.

## Proxy chains {#chains}

A **Proxy Chain** profile sends traffic through several profiles in order, top to bottom: your traffic enters the first hop and leaves from the last. A group's Front Proxy and Landing Proxy do the same for every profile in the group.

<div class="example">

**Example — why chain at all?** Your fastest server is in a country a service blocks; your clean-exit server is slow to reach directly. Chain them: fast server first, clean server last. Traffic rides the fast path most of the way and exits where the service wants. The cost is two handshakes and two servers that both must stay up.

</div>

1. Press **Ctrl+N**, set the type to **Proxy Chain**, and name it.
2. Add hops with `Select profile`, in order: first hop at the top, exit at the bottom.
3. Click `Test hops`. Each hop is tested alone and through the hops above it, so you can see exactly which hop is broken instead of guessing.
4. Save and start the chain like any profile.

**If a hop fails alone,** that profile is broken by itself — fix or replace it before blaming the chain. **If it passes alone but fails through the hops above,** the earlier hop cannot reach it; reorder or pick a different pairing.

## Editing a profile {#editing}

The editor's `Common` section holds type, name, address and port. Each protocol adds its own fields, and server profiles get an `Advanced Settings` button for dial options, TLS tricks, QUIC parameters and endpoint sources such as IP lists. Transport, TLS and multiplex sections are shared where the protocol supports them. All fields per protocol are documented in the [protocols reference](@/reference/protocols.md).

Two editing habits save pain. Clone a profile (Ctrl+D) before experimenting with its advanced fields, so the working original survives. And remember the type cannot change after creation: to turn a VLESS profile into something else, create a new profile and delete the old one.
