+++
title = "Profiles and testing"
description = "Add and import profiles, test latency, exit IP, services and speed, share, clean up, chain and auto-select."
weight = 20
toc = true
+++

A **profile** is one config. It can be a single server, a chain that passes traffic through several servers, or an auto selector that picks between servers for you. Profiles live in **groups**, and a subscription is simply a group that refreshes itself from its provider.

This page follows the life of a profile from start to finish: getting profiles into RebConnect, finding out which ones are actually good before you connect to them, sharing or removing the ones you do not need, and finally combining profiles into an auto selector or a chain so you stop choosing by hand.

<figure class="shot">
  <img src="../../images/screens/home-profiles.webp" alt="Config rows with flags, types and latency" loading="lazy">
  <figcaption>Configs with exit-country flags and latency results.</figcaption>
</figure>

## Adding profiles {#adding}

There are six ways in, and they differ mainly in where the new profile lands. Paste and QR scan always go to the Default group, because they have no group context of their own. Manual entry and file import go to the group you are currently viewing, which is what you want when you are building up one particular group.

| Way | Shortcut | Lands in |
| --- | --- | --- |
| `+` → `Paste from clipboard` | Ctrl+V | Default group |
| `+` → `Enter manually` | Ctrl+N | Current group |
| `+` → `Import from file` | Ctrl+O | Current group |
| `+` → `Scan QR code` | Ctrl+Shift+Q | Default group |
| Drag files or text onto the window | | Files to current group, text to Default |
| `rebconnect://add/…` deep link | | Default group |

### Paste a config link {#add-paste}

Pasting is the fastest route when a provider hands you a share link.

1. Copy the whole link, for example a `vless://…` or `trojan://…` line. Copy it in full; a link cut short in the middle will not import.
2. Bring RebConnect to the front and press **Ctrl+V**, or use `+` → `Paste from clipboard`.

**Verify:** a new profile appears in the Default group, named from the link itself. If you paste several links at once, each line becomes its own profile, so a block of links from a provider imports in one go.

One exception is worth remembering: a bare `http(s)://` link is not treated as a profile at all. It is treated as a [subscription](@/guides/subscriptions.md#add), because an ordinary web address is how subscription feeds are delivered.

**Common mistakes:**

- **Nothing appears.** The link was probably cut short when copied. Copy it again, making sure the selection covers the entire line.
- **The link is refused outright.** Check the scheme: schemes must be lowercase, so `VLESS://…` is refused while `vless://…` works.
- **The profile is not in the group you expected.** Paste always lands in the Default group. Move it afterwards with `Move to group` if it belongs elsewhere.

### Enter one by hand {#add-manual}

Manual entry is for details given as text — "server: …, port: …, uuid: …" — rather than as a ready-made link.

1. Press **Ctrl+N**, or use `+` → `Enter manually`.
2. Pick the `Type` first. This step matters: the editor opens with **Auto Selector** preselected, and an auto selector is a pool of other profiles, not a server. If your provider described a server in text, choose that server's protocol instead.
3. Fill in the name, address, port and the fields belonging to that protocol, then save.

<figure class="shot">
  <img src="../../images/screens/manual-add.webp" alt="Entering a profile by hand" loading="lazy">
  <figcaption>Enter manually opens the editor; pick the Type first, then fill the fields for that protocol.</figcaption>
</figure>

1. **Type and Name**: pick the protocol type first — it decides which fields appear — then name the profile.
2. **Profiles from**: for Auto Selector, the groups whose profiles it may choose from.
3. **Choose**: how the selector picks, for example **Fastest** by measured latency.
4. **Advanced**: the less common selector options, folded away until needed.

**Verify:** the saved profile appears in the group you were viewing when you opened the editor. That includes a subscription group, so check you are looking at the right group before you start if the destination matters.

Every type and its fields are documented in the [protocols reference](@/reference/protocols.md). If a field name in your provider's text does not match anything in the editor, that reference is the place to check which protocol the details belong to.

**Common mistake:** filling in the Auto Selector form with server details. If the form asks for `Profiles from` and `Choose`, you are building a pool, not a server — go back and change the `Type`.

### Import from a file {#add-file}

File import covers everything another client can export, and RebConnect reads files by their content rather than by their extension.

1. Press **Ctrl+O**, or use `+` → `Import from file`, and pick one or more files.
2. Alternatively, drag the files onto the RebConnect window; dragging works the same way.

Each file can be up to 50 MB. The formats read are: share-link lists, base64 documents, sing-box JSON (a full config, an outbound list or a single outbound), Xray JSON with its chains kept, Clash/mihomo YAML or JSON with `proxies:`, WireGuard `.conf` including AmneziaWG, OpenVPN `.ovpn`, OpenConnect XML and command-line forms, SIP008, TrustTunnel subscription JSON, and QR images.

One thing file import deliberately does not do: Clash `proxy-providers` are not downloaded. Instead, the import report offers to add them as subscriptions, which is the better home for something that is meant to refresh itself.

**Verify:** the imported profiles appear in the current group. When something cannot be imported, do not guess — a report lists what succeeded, what failed and why, with the offending lines redacted so credentials do not sit on screen. Read that report before assuming the file was empty; a file that imported nothing usually says exactly which lines it choked on.

**Example:** a provider sends a Clash YAML file. You drag it onto the window, the `proxies:` entries become profiles in the group you are viewing, and the report notes that the file also contained `proxy-providers` and offers to add those as subscriptions instead of fetching them silently.

### Scan a QR code {#add-qr}

QR import has two routes, depending on where the code is: on your screen, or inside an image file.

For a code on screen:

1. Show the QR code on screen — a provider page, a chat, another app.
2. Press **Ctrl+Shift+Q**, or use `+` → `Scan QR code`.

The window hides for a moment, every screen is captured, and each QR code found is imported. A config QR becomes a profile in the Default group; a subscription QR becomes a subscription group. If several codes are visible at once, all of them are imported, so close or cover any code you do not want.

For a QR code inside an image file, use file import or drag-and-drop instead: drop the image onto the window, or pick it through `Import from file`, and the code inside it is read from the file.

**Verify:** look in the Default group for a config profile, or in your group list for a new subscription group. If nothing arrived, the code was probably not fully visible on screen when the capture happened; show it larger and scan again.

Two general import rules apply to every route above. First, plain imports are not deduplicated: importing the same link twice makes two profiles. That is intentional — RebConnect does not silently decide two configs are "the same" — and `Clean up` → `Remove duplicates` is the tool that fixes it afterwards. Second, a `rebconnect://add/…` deep link, for example from a provider's "add to app" button, imports into the Default group just like a paste.

### Link schemes {#schemes}

Share links import for SOCKS (`socks5://`, `socks4://`, `socks4a://`, `socks://`), HTTP(S), `ss://`, `trojan://`, `vmess://`, `vless://` (Xray-only traits route to the Xray editor automatically), `hysteria://`, `hysteria2://` and `hy2://` including realm variants, `tuic://`, `naive+https://` and `naive+quic://`, `tt://` (TrustTunnel), `anytls://`, `mieru://` and `mierus://`, `snell://`, `shadowtls://`, `wg://`, `wireguard://`, `awg://`, `amneziawg://`, `warp://`, `masque://`, `ssh://`, `dnst://` and the `slipnet://` family, `masterdns://` and `stormdns://`, plus `json://` and `rebconnect://add/` for whole profiles and AmneziaVPN `vpn://` links. Schemes must be lowercase.

Wrapper links from other apps (`happ://`, `streisand://`, `hiddify://`, sing-box style) are recognised on paste, drop, QR and file import and become subscription offers rather than profiles. Encrypted `happ://crypt…` links are refused: RebConnect cannot read what is inside them, so it says so instead of importing something broken.

### File formats {#files}

See [Import from a file](#add-file) above for the full list. The short version: if another client exported it, RebConnect probably reads it.

## The profile menu {#menu}

Everything you can do to an existing profile starts with a right-click on it. To act on several profiles at once, multi-select them first with Ctrl or Shift, then right-click; the menu then applies to the whole selection.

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

A few of these deserve a sentence each. `Pin to top` keeps a profile at the top of its group no matter how the group is sorted, which is how you keep a proven winner findable after a subscription update reshuffles the list. `Move to group` can target any group, including a subscription group, or create a new group on the spot. `Reset traffic` zeroes only that profile's counters, for example when you want to measure one server's usage from today. `Delete` is safe to use on the running profile: it stops the profile first, then removes it.

### Sharing and exporting {#sharing}

`Share` is how a config leaves RebConnect — to your other device, to a friend, or into another tool.

<figure class="shot">
  <img src="../../images/screens/profile-editor.webp" alt="Editing a VLESS profile" loading="lazy">
  <figcaption>Edit shows every field of the profile; here a VLESS (Xray) Reality config with its SNI, fingerprint and keys.</figcaption>
</figure>

1. **Common**: **Name**, **Address** and **Port** of the server; **Advanced Settings** holds the rest of the common options.
2. **Protocol fields**: here VLESS (Xray) **UUID**, **Encryption** and **Flow**.
3. **Security Settings**: **SNI**, **Fingerprint** and the Reality public key, short ID and SpiderX.
4. **Settings**: **Network**, **Security**, **Finalmask** and **Multiplex** for this profile.

The share actions are:

- `QR code and link` shows a QR code another device can scan, and can switch between the native share link and a `rebconnect://add/…` deep link.
- `Copy link` copies the share link; `Copy deep link` copies the `rebconnect://add/…` form. Send either to yourself on another device and paste it there.
- `Copy test result` copies the latency/exit summary as text — handy when reporting a slow server to your provider, because it carries the measured numbers instead of an impression.
- `Export config` shows the generated sing-box config, and the Xray config when the profile uses Xray, ready to copy into another tool.

**Example:** you have a working profile on your desktop and want it on your laptop. Right-click it, choose `Share` → `Copy link`, send the link to yourself, and paste it into RebConnect on the laptop with Ctrl+V. It lands in the laptop's Default group, ready to test and start.

Treat a share link like a password: whoever has it can use the server as you. The same goes for the QR code, which is only the link in picture form.

### Cleaning up a group {#cleanup}

Groups accumulate clutter: duplicates from double pastes, servers that died months ago, configs the core rejects. Right-clicking a group offers the same tests as a profile, applied to the whole group, plus `Clean up`, subscription update, sorting (in the card layout), edit, and delete.

`Clean up` removes four kinds of clutter, each as its own action so you choose what goes:

- `Remove duplicates` — identical profiles, usually from pasting twice.
- `Remove unavailable` — profiles whose last URL test timed out. Run a URL test first, or this removes nothing, because without a test there is no "last result" to judge by.
- `Remove invalid` — profiles the core rejects outright.
- `Remove insecure` — profiles with certificate checks off or unprotected traffic.

Order matters. `Remove unavailable` is only as fresh as your last URL test, so test first and clean second; cleaning on stale results can delete a server that has since recovered, or keep one that died yesterday.

<div class="example">

**Example — taming a 300-config group.** Run a group URL test, then `Clean up` → `Remove unavailable`, then `Remove duplicates`. What remains is the working set. If the group is a subscription, prefer [filters](@/guides/subscriptions.md#filter) instead: cleanup edits today's list, filters keep every future update trimmed automatically.

</div>

**Verify:** after cleanup, the group's profile count drops and the remaining profiles are the ones with working test results. If `Remove unavailable` removed nothing, that almost always means no URL test has run on the group yet.

## Testing {#testing}

Tests answer "is this config good?" before you connect to it. They run in a throwaway core and never disturb the running profile, so you can test a whole group while your current connection carries on untouched. One test session runs at a time. `Stop testing` (Ctrl+.) cancels the current session and keeps the results gathered so far; `Clear results` wipes the results entirely.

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

Reach for the tests in this order of usefulness. The URL test is the everyday workhorse: it separates working profiles from dead ones and ranks the working ones. `Exit IP` and `Service check` answer where you appear to be and what opens from there. `Speed test` measures throughput, which latency alone does not tell you. `Compound test` chains them — URL test first, then service check, then speed, each step only on the survivors of the previous one — so a large group narrows down without wasting time speed-testing dead servers.

### What the URL test really measures {#url-test}

The URL test opens a real connection through the profile and requests a small page (by default `http://cp.cloudflare.com/`). The number shown is how long that took, in milliseconds — the same path your browser traffic will take, including the handshake with the server. It runs twice and keeps the better time, so one hiccup does not condemn a good server.

> [!NOTE]
> There is no TCP ping test, on purpose. A server can answer pings and still fail every real request; the URL test measures the path your traffic will actually take.

That distinction is the whole point. A ping only proves the server machine is awake. The URL test proves the config works end to end: the handshake succeeds, the server accepts your credentials, and real HTTP traffic comes back. When you compare two profiles, you are comparing the experience you will actually get, not the experience of a ping packet.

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

Two results are commonly misread. `Unknown` is not a verdict on the profile at all — it means the test could not conclude, for example because your own network dropped mid-test — so re-run rather than delete. And a blank cell is not a failure either; it only means no test has covered that profile yet.

Latency is not the whole story. A 60 ms server in a country a service blocks is worse, for that service, than a 180 ms server in the right country — which is what the flag and the service check are for. Pick by latency among profiles that exit where you need to exit, not by latency alone.

### Choosing a good config, step by step {#choosing}

1. Right-click the group → `Test` → `URL test`. Wait for it to finish; working profiles also get exit-country flags.
2. Sort or scan by latency. Note the fastest few **and** their flags.
3. If you need a specific service, select those few → `Test` → `Service check` and look for green icons.
4. Start the winner and use it for a minute. If pages feel slow despite a good number, run `Speed test` on it — latency and throughput are different things.
5. Pin the winner (`Pin to top`) so it stays findable after the next subscription update.

<div class="example">

**Example — a config for Gemini.** After a group URL test, the fastest profile is 45 ms but exits in a country Gemini refuses. In the table layout, filter the Exit IP column with `gemini+US`: only profiles where Gemini sees a US exit remain. The best of those is 160 ms. That is the right choice for Gemini, even though it is not the fastest overall. The [recipes](@/guides/recipes.md#service-ready) page walks through this as a full setup.

</div>

Test settings live in `Basic Settings` → `Testing`: the latency URL (default `http://cp.cloudflare.com/`), timeout (5000 ms), concurrency (10), speed test mode and URL, the exit-country lookup service, and which services the service check covers. See [Settings](@/guides/settings.md#testing).

**Common mistakes:**

- **Everything shows `Unavailable` at once.** If every profile in every group fails together, suspect your own connection first. Re-test one known-good profile before deleting anything; a local outage makes good servers look dead.
- **Deleting on an `Unknown`.** `Unknown` means the test was inconclusive, not that the profile is broken.
- **Trusting latency for downloads.** A low number says the path responds quickly, not that it carries bulk traffic quickly. That is what `Speed test` is for.

One test changes the profile itself, so use it knowingly: `Resolve domain` rewrites the profile address in place, replacing the hostname with the resolved IP. It helps when DNS is filtered, but the profile then keeps that IP even if the provider moves the server, so a profile that worked for months can silently go stale after a provider-side move.

## Auto Selector {#auto-selector}

An **Auto Selector** is a profile that health-checks a pool of other profiles and always runs a working, fast one. Instead of you re-testing after every provider change, the selector notices a dead server and moves you to a standby. For subscription users, whose server list changes under them regularly, it is the single biggest quality-of-life feature on this page.

### Set one up {#auto-setup}

1. Press **Ctrl+N** and leave the type as **Auto Selector**. Name it something obvious, like "Auto — fastest", so you recognise it in the list at a glance.
2. In `Profiles from`, tick the group or groups to pool. The summary line tells you how many profiles qualify, so read it before saving.
3. Optionally narrow the pool: `Only names matching` for name patterns, `Only countries` for tested exit countries.
4. Leave `Choose` on `Fastest` unless you have a reason for priority tiers.
5. Save, then start the selector like any profile, with System Proxy or Tun Mode.

**Verify:** the selector connects, and `Settings` → `Tools` → `Auto Selector Stats` shows which member is carrying traffic, which standbys are ready, and why it last switched. That stats view is also where you take manual control: if one config must win for a while — a call, a game — pin it there with `Use this profile`, and release it later with `Back to automatic`.

**If the pool is empty:** some profiles can never join a pool — chains, other selectors, Tailscale, VPN-endpoint and extra-core profiles are excluded. On top of that, `Only countries` skips profiles whose exit country was never tested, because there is no flag to match against. Run a group URL test first so flags exist, then check the editor summary for how many profiles were skipped and why.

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

The defaults are sane, and most people should leave them alone: a check every 300 seconds, three warm standbys, and no switching unless the new profile is better by more than 300 ms, so it does not flap between two similar servers. Lower `Check interval` only if your provider's servers die often; every check is real traffic through each pooled profile, so an aggressive interval on a large pool is a steady stream of test requests.

**Example:** your subscription group holds dozens of servers and the good ones change weekly. Pool the whole group, leave `Choose` on `Fastest`, and start the selector once. From then on, a server dying mid-evening costs you a switch to a warm standby instead of a manual re-test of the group.

## Proxy chains {#chains}

A **Proxy Chain** profile sends traffic through several profiles in order, top to bottom: your traffic enters the first hop and leaves from the last. A group's Front Proxy and Landing Proxy do the same for every profile in the group, wrapping each one with a hop in front and a hop behind.

<div class="example">

**Example — why chain at all?** Your fastest server is in a country a service blocks; your clean-exit server is slow to reach directly. Chain them: fast server first, clean server last. Traffic rides the fast path most of the way and exits where the service wants. The cost is two handshakes and two servers that both must stay up.

</div>

To build one:

1. Press **Ctrl+N**, set the type to **Proxy Chain**, and name it.
2. Add hops with `Select profile`, in order: first hop at the top, exit at the bottom.
3. Click `Test hops`. Each hop is tested alone and through the hops above it, so you can see exactly which hop is broken instead of guessing.
4. Save and start the chain like any profile.

**Verify and diagnose with `Test hops`:** the two failure shapes point at different culprits. **If a hop fails alone,** that profile is broken by itself — fix or replace it before blaming the chain. **If it passes alone but fails through the hops above,** the earlier hop cannot reach it; reorder the hops or pick a different pairing.

**Common mistake:** debugging the chain as a whole when one hop is simply dead. Always read the per-hop results first; a chain is only as reliable as its weakest hop, and every extra hop is another server that must stay up.

## Editing a profile {#editing}

The editor's `Common` section holds type, name, address and port. Each protocol adds its own fields, and server profiles get an `Advanced Settings` button for dial options, TLS tricks, QUIC parameters and endpoint sources such as IP lists. Transport, TLS and multiplex sections are shared where the protocol supports them, so a setting learned on one protocol usually looks the same on another. All fields per protocol are documented in the [protocols reference](@/reference/protocols.md).

Two editing habits save pain:

1. Clone a profile (Ctrl+D) before experimenting with its advanced fields, so the working original survives whatever the experiment does. If the experiment wins, delete the original; if it breaks, you have lost nothing.
2. Remember the type cannot change after creation. To turn a VLESS profile into something else, create a new profile of the right type and delete the old one; there is no convert button hiding in the editor.

**Verify:** after saving an edit, run a URL test on the profile before relying on it. A field changed in the editor only proves itself when real traffic goes through, and the test takes seconds compared with discovering the breakage mid-task.
