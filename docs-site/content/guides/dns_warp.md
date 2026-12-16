+++
title = "DNS, WARP and IP lists"
description = "Remote and direct DNS, FakeIP, Cloudflare WARP modes and endpoint finder, IP lists and resolver scanning."
weight = 60
toc = true
+++

Open these from `Routing` → `DNS, WARP and IP lists`. The window is called Routing Settings and has three tabs: `Routing`, `DNS` and `Exit`.

## DNS {#dns}

DNS is the phone book that turns a site name into an address. Whoever answers can see which names you look up, and a wrong answer sends you to the wrong place — so *where* names are resolved matters almost as much as where traffic exits.

<figure class="shot">
  <img src="../../images/screens/dns-tab.webp" alt="DNS settings" loading="lazy">
  <figcaption>Routing Settings, DNS tab: remote and direct servers, DNS routing and FakeIP.</figcaption>
</figure>

1. **Tabs**: **Routing**, **DNS** and **Exit** — this is the DNS tab of Routing Settings.
2. **Servers**: the **remote** server used through the proxy and the **direct** server used outside it.
3. **Resolution**: **Enable DNS routing**, hosts-file handling and **FakeIP** options.
RebConnect resolves names in two places: **Remote DNS** for proxied traffic, queried through the proxy so your network never sees the question, and **Direct DNS** for direct traffic, which also resolves your proxy servers' own addresses.

| Option | Default | Meaning |
| --- | --- | --- |
| Remote DNS | `https://8.8.8.8/dns-query` | Server list for proxied names |
| Direct DNS | `localhost` | Server list for direct names and server addresses |
| Disable IPv6 (each list) | Off | Answer AAAA queries empty on that side |
| Default DNS server | `remote` | Which side answers when no rule decides |
| Enable DNS routing | On | Domains routed direct also resolve through Direct DNS |
| Enable FakeIP | Off | Hand out placeholder addresses and map them back in the core |
| Disable IPv6 for FakeIP | Off | No fake IPv6 addresses |
| Resolver for DNS server names | Empty | IP-based server that resolves other DNS servers' hostnames; empty means the system resolver |
| Respect hosts file | Off | Answer from the system hosts file first |
| Predefined Answers | On | Hosts-style fixed answers, default `127.0.0.1 localhost` |

### Choosing servers, in plain words {#choosing-servers}

- **Leave the defaults** unless something is actually broken. Remote `https://8.8.8.8/dns-query` is encrypted DNS-over-HTTPS asked through your proxy, so your local network sees neither the question nor the answer. Direct `localhost` uses your system's resolver for direct traffic and for finding your proxy servers themselves.
- **Add a second Remote server** if name lookups sometimes stall: both are asked together and the fastest answer wins.
- **Change Direct DNS** only if your system resolver returns wrong answers for domestic sites; a plain address there is asked over your own network, in the open.
- **Disable IPv6** on a side when sites break trying IPv6 addresses your network or config cannot really carry. It is a fix for a symptom, not a speed switch.

Each list can hold several servers. They are queried together and the fastest answer wins, so adding a second resolver is a reliability improvement, not a fallback chain. Drag to reorder, double-click to edit.

Server address forms:

| Form | Protocol |
| --- | --- |
| `8.8.8.8` or `dns.example.com` | Plain UDP |
| `udp://`, `tcp://` | UDP or TCP |
| `tls://1.1.1.1` | DNS over TLS |
| `quic://…` | DNS over QUIC |
| `https://…/dns-query`, `h3://…` | DNS over HTTPS / HTTP3 |
| `localhost`, `local` | The system resolver |
| `dhcp://auto` | The DHCP-provided server |

### FakeIP: when and why {#fakeip}

With `Enable FakeIP` on, RebConnect answers name lookups itself with placeholder addresses from a reserved range and remembers which name each placeholder stands for. When a program then connects to a placeholder, the core knows the original name and can apply domain rules exactly, instead of guessing from the address.

Turn it on when domain rules seem to miss in Tun Mode — for example a site that should go direct keeps going through the proxy because the core only saw an address. Leave it off otherwise: some programs dislike placeholder addresses, and normal routing does not need it.

### Advanced DNS {#advanced-dns}

`Advanced DNS Settings` holds cache capacity (default 65536), query timeout (default 10s), optimistic cache with its timeout, and switches to disable the cache, disable expiry, save the cache to file, and reverse mapping. `Use custom DNS object` replaces the generated DNS with a raw sing-box DNS JSON object; the simple fields then stop applying.

A routing profile can carry its own DNS on its `DNS` tab; see [Routing rules](@/guides/routing_rules.md#dns-tab). Sharing DNS with other devices is separate: `Basic Settings` → `Connection` → DNS server, port 5533.

## WARP {#warp}

The `Exit` tab chooses between `Selected profile` and `Cloudflare WARP`. With WARP, proxied traffic leaves through your selected config first and then through Cloudflare, so sites see a Cloudflare address instead of your server's. Rules can skip it per site with the Bypass WARP action.

<figure class="shot">
  <img src="../../images/screens/exit-tab.webp" alt="Exit through WARP" loading="lazy">
  <figcaption>The Exit tab: traffic leaves through the selected profile, or through Cloudflare WARP chained after it.</figcaption>
</figure>

1. **Exit Through**: **Selected profile** sends traffic out of the config you started; **Cloudflare WARP** chains WARP after it.
2. **WARP**: mode (WireGuard, MASQUE or AmneziaWG), endpoint and interface addresses; **Generate WARP config** creates the account for you.
`Generate WARP config` registers a new anonymous Cloudflare device, after asking you to accept the WARP terms, and fills the endpoint, interface addresses and keys. There is no WARP+ licence field; the built-in WARP is the free tier.

### WARP setup, step by step {#warp-setup}

1. Start a working config first. WARP is chained *after* your selected profile, so the profile must already carry traffic.
2. Open `Routing` → `DNS, WARP and IP lists` → `Exit` tab.
3. Choose `Generate WARP config` and accept the WARP terms. The endpoint, interface addresses and keys fill in by themselves.
4. Set the exit to `Cloudflare WARP` (or use `Toggle WARP` on the Routing page).
5. Browse. Sites now see a Cloudflare address instead of your server's, while your config still carries the traffic to Cloudflare.

<div class="verify">

**Check it worked:** open a site that shows your IP. Before WARP it showed your config's exit address; now it shows a Cloudflare address, usually in a nearby country. Turn the exit back to `Selected profile` and the address returns to your server's — that difference is WARP working.

</div>

### When a site dislikes WARP: Bypass WARP {#bypass-warp}

Some sites block or challenge Cloudflare addresses. Instead of turning WARP off for everything, add a rule for that site with the **Bypass WARP** action: it still goes through your selected config, just without the WARP hop after it. Everything else keeps the WARP exit. See [Then actions](@/guides/routing_rules.md#then-examples).

| Option | Default | Meaning |
| --- | --- | --- |
| Mode | `WireGuard` | `WireGuard`, `MASQUE`, or `AmneziaWG` with junk packets against fingerprinting |
| Endpoint | Generated | WARP server `host:port` |
| Interface Addresses | Generated | Your WARP IPv4/IPv6 addresses |
| Advanced → keys | Generated | WireGuard or MASQUE keys and reserved bytes |
| Advanced → HTTP Version | HTTP/3 with HTTP/2 fallback | MASQUE transport; HTTP/2 helps on UDP-blocked networks |
| Advanced → Registration Domains | Cloudflare defaults | Domains tried when registering the device |
| Advanced → Fragment TLS | Off | Fragment the registration connection's handshake |

### Find WARP endpoint {#warp-endpoint}

When WARP is slow or blocked, a different Cloudflare endpoint often fixes it:

1. Right-click a WARP profile (or use the button in its editor) and choose `Find WARP endpoint`.
2. Let the scan run. RebConnect tests Cloudflare endpoint ranges and lists the ones that answer, with node, latency and loss.
3. Prefer low latency *and* low loss; a fast endpoint that drops packets feels worse than a slightly slower steady one.
4. Filter nodes by code if you want a region, for example `FRA` to keep only that node or `!DME` to exclude one.
5. Select a row and choose `Use endpoint`. It is applied to the profile, keeping the hostname as SNI.
6. Reconnect and check the exit address and a few sites again.

If plain WireGuard is blocked it suggests AmneziaWG junk; if HTTP/3 is blocked, the HTTP/2 fallback.

## IP lists {#ip-lists}

An **IP list** is a named set of addresses, ranges and optional ports. Lists feed profile endpoint sources, DNS-tunnel resolvers, group address sources and the WARP finder. Manage them from Routing Settings → `Routing` → `Manage IP lists`.

Seeded lists include the Cloudflare WARP ranges for WireGuard and MASQUE, an Iran DNS resolver list, and a Russia DNS resolver list. `Import` adds lists from text, file or URL, or restores the defaults. A URL list can auto-update on an interval. Entries accept single IPs, CIDR ranges, `ip:port`, `[ipv6]:port`, ranges like `1.2.3.1-1.2.3.9`, comments and CSV; duplicates are removed.

To use a list as a profile's endpoint source, open the profile's `Advanced Settings` and set `Server Address` to `IP list`. The core then tries addresses from the list instead of the single typed address.

<div class="example">

**Example use:** your provider's server is reachable at several addresses and the one you typed gets blocked. Put the addresses in an IP list, point the profile's `Server Address` at that list, and the core tries them instead of betting everything on the single typed address. The seeded Iran and Russia resolver lists exist for the same reason: many candidate addresses, kept in one named place, reused by DNS-tunnel profiles and scans.

</div>

## Find resolvers {#find-resolvers}

DNS-tunnel profiles (DNSTT, MasterDNS) need working DNS resolvers. In the profile editor, `Find resolvers` scans a base IP list for resolvers that actually answer, with concurrency, a result limit, and latency/loss per result. `Use as resolvers` writes them into the profile; `Save as IP list` keeps them for reuse.

1. Open the DNS-tunnel profile's editor and choose `Find resolvers`.
2. Pick the base IP list to scan — the seeded Iran or Russia resolver list, or one of your own.
3. Set how many results are enough and start the scan. Each result shows address, port, loss and latency.
4. Choose `Use as resolvers` to write the working ones into this profile, or `Save as IP list` to keep them for other profiles too.

## Routing tab extras {#routing-tab}

| Option | Default | Meaning |
| --- | --- | --- |
| Default Domain Strategy | Blank | How server and DNS-server domains resolve: `ipv4_only`, `ipv6_only`, `prefer_ipv4`, `prefer_ipv6` |
| Resolve Domain Strategy | Blank (off) | Same choice for request domains |
| Routing profiles auto update | Off, 1440 min | Refresh remote routing profiles on a schedule |
| Remote Rule-set Mirror | jsDelivr (Cloudflare) | Where remote rule-sets are fetched from: GitHub or a jsDelivr mirror |

## Check it worked {#check-it-worked}

<div class="verify">

**Check it worked:** with a config running, domestic and foreign sites both load, a site that shows your IP reports the expected exit (your server, or Cloudflare with WARP on), and [Connections](@/guides/connections_logs.md#connections) shows DNS going where your settings say. If names fail while addresses work, the problem is DNS; if names resolve but nothing connects, look at the profile and routing instead.

</div>
