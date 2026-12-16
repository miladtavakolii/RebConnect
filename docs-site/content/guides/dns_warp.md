+++
title = "DNS, WARP and IP lists"
description = "Remote and direct DNS, FakeIP, Cloudflare WARP modes and endpoint finder, IP lists and resolver scanning."
weight = 60
toc = true
+++

These settings live behind **Routing** → **DNS, WARP and IP lists**. The window is called Routing Settings and has three tabs: **Routing**, **DNS** and **Exit**. This page walks through what each part is for, what the defaults are, and — just as important — when to leave them alone.

## DNS {#dns}

DNS is the phone book that turns a site name into an address. Two things follow from that, and both matter. Whoever answers your lookups can see which names you ask about. And a wrong answer sends you to the wrong place, however good your proxy is. So *where* names are resolved matters almost as much as where traffic exits, and it deserves the same care.

RebConnect resolves names in two places, matched to the two kinds of traffic. **Remote DNS** answers for proxied traffic, and the question itself travels through the proxy, so your local network never sees what you asked. **Direct DNS** answers for direct traffic, and it has a second job: resolving the addresses of your proxy servers themselves, which obviously cannot be asked through a proxy that has not connected yet.

<figure class="shot">
  <img src="../../images/screens/dns-tab.webp" alt="DNS settings" loading="lazy">
  <figcaption>Routing Settings, DNS tab: remote and direct servers, DNS routing and FakeIP.</figcaption>
</figure>

1. **Tabs**: **Routing**, **DNS** and **Exit** — this is the DNS tab of Routing Settings.
2. **Servers**: the **remote** server used through the proxy and the **direct** server used outside it.
3. **Resolution**: **Enable DNS routing**, hosts-file handling and **FakeIP** options.

The defaults are chosen so that a fresh install behaves sensibly, and for most people they should stay exactly as they are:

| Option | Default | Meaning |
| --- | --- | --- |
| Remote DNS | `https://8.8.8.8/dns-query` | The server list asked, through the proxy, for proxied names. |
| Direct DNS | `localhost` | The server list asked for direct names and for your servers' own addresses. `localhost` means your system's resolver. |
| Disable IPv6 (each list) | Off | Answer IPv6 (AAAA) queries empty on that side, so programs stop trying IPv6 addresses there. |
| Default DNS server | `remote` | Which side answers when no rule decides. |
| Enable DNS routing | On | Domains routed direct also resolve through Direct DNS, so a domestic site is both asked about and reached directly. |
| Enable FakeIP | Off | Hand out placeholder addresses and map them back inside the core. Explained below. |
| Disable IPv6 for FakeIP | Off | Do not hand out fake IPv6 addresses. |
| Resolver for DNS server names | Empty | An IP-based server that resolves other DNS servers' hostnames. Empty means the system resolver does it. |
| Respect hosts file | Off | Answer from the system hosts file before asking any server. |
| Predefined Answers | On | Hosts-style fixed answers kept in the app; the default is `127.0.0.1 localhost`. |

### Choosing servers, in plain words {#choosing-servers}

- **Leave the defaults** unless something is actually broken. Remote `https://8.8.8.8/dns-query` is encrypted DNS-over-HTTPS asked through your proxy, so your local network sees neither the question nor the answer. Direct `localhost` uses your system's resolver for direct traffic and for finding your proxy servers themselves, which is exactly the traffic your network is allowed to see anyway.
- **Add a second Remote server** if name lookups sometimes stall. Each list can hold several servers; they are queried together and the fastest answer wins, so a second resolver is a reliability improvement, not a fallback chain that only wakes up after a timeout. Drag entries to reorder them, double-click to edit.
- **Change Direct DNS** only if your system resolver returns wrong answers for domestic sites. Understand the trade before you do: a plain server address there is asked over your own network, in the open, so your provider sees those questions.
- **Disable IPv6** on a side when sites break trying IPv6 addresses that your network or your config cannot really carry. It is a fix for a specific symptom, not a speed switch, and turning it on without the symptom only removes options.

Server addresses can be written in several forms, and the form chooses the protocol:

| Form | Protocol |
| --- | --- |
| `8.8.8.8` or `dns.example.com` | Plain UDP, unencrypted |
| `udp://…`, `tcp://…` | UDP or TCP explicitly |
| `tls://1.1.1.1` | DNS over TLS, encrypted |
| `quic://…` | DNS over QUIC, encrypted |
| `https://…/dns-query`, `h3://…` | DNS over HTTPS, or HTTP/3 |
| `localhost`, `local` | Your system's resolver |
| `dhcp://auto` | The server your network handed out by DHCP |

For the Remote list, prefer an encrypted form — the default already is one. A plain UDP server in the Remote list would still be asked through the proxy, but the answer's journey beyond your server would be readable and spoofable.

### FakeIP: when and why {#fakeip}

With **Enable FakeIP** on, RebConnect answers name lookups itself, handing out placeholder addresses from a reserved range and remembering which name each placeholder stands for. When a program then connects to a placeholder, the core recognises it, recovers the original name, and can apply your domain rules exactly — instead of seeing only a bare address and having to guess which site it belongs to.

Turn it on when domain rules seem to miss in Tun Mode: for example a site that should go direct keeps going through the proxy, because by the time the core saw the connection it held an address, not a name, and no domain rule could match. Leave it off otherwise. Some programs dislike placeholder addresses, and ordinary routing does not need the trick. FakeIP is a remedy for a diagnosed problem, not a general improvement to switch on hopefully.

### Advanced DNS {#advanced-dns}

**Advanced DNS Settings** holds the cache and its behaviour: cache capacity (default 65536 entries), query timeout (default 10 seconds), an optimistic cache with its own timeout, and switches to disable the cache, disable expiry, save the cache to a file, and reverse mapping. **Use custom DNS object** replaces the generated DNS configuration with a raw sing-box DNS JSON object of your own; the simple fields on this tab then stop applying, because your object *is* the configuration.

Two neighbours are worth knowing about so you do not look for them here. A routing profile can carry its own DNS on its **DNS** tab, overriding these global settings for that profile only; see [Routing rules](@/guides/routing_rules.md#dns-tab). And sharing DNS with other devices on your network is a separate feature, under **Basic Settings** → **Connection** → DNS server, on port 5533 by default.

## WARP {#warp}

The **Exit** tab chooses how proxied traffic makes its final step: **Selected profile**, meaning out through the config you started, or **Cloudflare WARP**, meaning through your selected config first and then out through Cloudflare, so sites see a Cloudflare address instead of your server's. Individual rules can skip the WARP hop for specific sites with the Bypass WARP action, covered below.

Say this part plainly, because WARP is widely misunderstood: it is an extra hop *after* your selected config, not a replacement for it and not a free standalone server. Your config still carries the traffic; Cloudflare is only the last step sites see. A config that does not work cannot be rescued by WARP, because nothing would reach Cloudflare for WARP to carry.

<figure class="shot">
  <img src="../../images/screens/exit-tab.webp" alt="Exit through WARP" loading="lazy">
  <figcaption>The Exit tab: traffic leaves through the selected profile, or through Cloudflare WARP chained after it.</figcaption>
</figure>

1. **Exit Through**: **Selected profile** sends traffic out of the config you started; **Cloudflare WARP** chains WARP after it.
2. **WARP**: mode (WireGuard, MASQUE or AmneziaWG), endpoint and interface addresses; **Generate WARP config** creates the account for you.

**Generate WARP config** registers a new anonymous Cloudflare device for you — after asking you to accept the WARP terms — and fills in the endpoint, interface addresses and keys by itself. There is no WARP+ licence field anywhere in the app; the built-in WARP is the free tier, and no licence key you may own can be entered.

### WARP setup, step by step {#warp-setup}

1. Start a working config first, and confirm ordinary browsing through it works. WARP is chained after your selected profile, so the profile must already carry traffic before WARP has anything to do.
2. Open **Routing** → **DNS, WARP and IP lists** and go to the **Exit** tab.
3. Choose **Generate WARP config** and accept the WARP terms. The endpoint, interface addresses and keys fill in by themselves; you do not type any of them.
4. Set the exit to **Cloudflare WARP** — or use **Toggle WARP** on the Routing page, which is the same switch.
5. Browse. Sites now see a Cloudflare address instead of your server's, while your config still carries the traffic to Cloudflare.

<div class="verify">

**Check it worked:** open a site that shows your IP address. Before WARP it showed your config's exit address; now it shows a Cloudflare address, usually in a nearby country. Turn the exit back to **Selected profile** and the address returns to your server's. That difference, appearing and disappearing with the switch, is WARP working.

</div>

### When a site dislikes WARP: Bypass WARP {#bypass-warp}

Some sites block or challenge Cloudflare addresses, just as others block datacentre addresses. Instead of turning WARP off for everything because of one site, add a rule for that site with the **Bypass WARP** action: its traffic still goes through your selected config, just without the WARP hop after it, while everything else keeps the WARP exit. The action is documented with the others in [Then actions](@/guides/routing_rules.md#then-examples).

| Option | Default | Meaning |
| --- | --- | --- |
| Mode | `WireGuard` | `WireGuard`, `MASQUE`, or `AmneziaWG`, which adds junk packets against fingerprinting. |
| Endpoint | Generated | The WARP server, as `host:port`. |
| Interface Addresses | Generated | Your WARP IPv4 and IPv6 addresses. |
| Advanced → keys | Generated | The WireGuard or MASQUE keys and reserved bytes. |
| Advanced → HTTP Version | HTTP/3, with HTTP/2 fallback | The MASQUE transport. HTTP/2 helps on networks that block UDP. |
| Advanced → Registration Domains | Cloudflare defaults | Domains tried when registering the device. |
| Advanced → Fragment TLS | Off | Fragment the registration connection's handshake, for networks that inspect it. |

### Find WARP endpoint {#warp-endpoint}

When WARP is slow or blocked, the generated endpoint is often the reason, and a different Cloudflare endpoint fixes it:

1. Right-click a WARP profile — or use the button in its editor — and choose **Find WARP endpoint**.
2. Let the scan run. RebConnect tests Cloudflare endpoint ranges and lists the ones that answer, with their node, latency and loss.
3. Prefer low latency *and* low loss together. A fast endpoint that drops packets feels worse in real use than a slightly slower, steady one.
4. Filter nodes by code if you want a particular region: `FRA` keeps only that node, `!DME` excludes one.
5. Select a row and choose **Use endpoint**. It is applied to the profile, keeping the hostname as SNI.
6. Reconnect, then check the exit address and a few real sites again before declaring it fixed.

If plain WireGuard turns out to be blocked on your network, the finder suggests AmneziaWG junk packets; if HTTP/3 is blocked, it suggests the HTTP/2 fallback. Those suggestions are the scan telling you what your network actually did, which is worth more than guessing.

## IP lists {#ip-lists}

An **IP list** is a named set of addresses, ranges and optional ports, kept in one place so several features can share it. Lists feed profile endpoint sources, DNS-tunnel resolvers, group address sources and the WARP endpoint finder. Manage them from Routing Settings → **Routing** → **Manage IP lists**.

The app seeds a few lists so the features that need them work out of the box: the Cloudflare WARP ranges for WireGuard and for MASQUE, an Iran DNS resolver list, and a Russia DNS resolver list. **Import** adds lists from pasted text, a file or a URL, or restores the seeded defaults if you have edited them away. A list imported from a URL can auto-update on an interval, so a maintained list stays current. Entries accept single IPs, CIDR ranges, `ip:port`, `[ipv6]:port`, hyphen ranges such as `1.2.3.1-1.2.3.9`, comments and CSV; duplicates are removed for you.

To use a list as a profile's endpoint source, open the profile's **Advanced Settings** and set **Server Address** to **IP list**. The core then tries addresses from the list instead of the single typed address.

<div class="example">

**Example use:** your provider's server is reachable at several addresses, and the one you typed keeps getting blocked. Put the addresses in an IP list, point the profile's **Server Address** at that list, and the core tries them in turn instead of betting everything on the single typed address. The seeded Iran and Russia resolver lists exist for the same reason: many candidate addresses, kept in one named place, reused by DNS-tunnel profiles and by scans, instead of being pasted into each place separately and drifting apart.

</div>

## Find resolvers {#find-resolvers}

DNS-tunnel profiles — DNSTT and MasterDNS — live or die by finding DNS resolvers that actually answer tunnel queries on your network; a list of candidates is not the same as a list of working ones. In such a profile's editor, **Find resolvers** scans a base IP list and tests the resolvers on it, with settings for concurrency and a result limit, reporting latency and loss for each result. **Use as resolvers** writes the working ones into the profile; **Save as IP list** keeps them as a named list for reuse elsewhere.

1. Open the DNS-tunnel profile's editor and choose **Find resolvers**.
2. Pick the base IP list to scan: the seeded Iran or Russia resolver list, or one of your own.
3. Set how many results are enough — more is not always better, since the profile will try them — and start the scan. Each result shows its address, port, loss and latency.
4. Choose **Use as resolvers** to write the working ones into this profile, or **Save as IP list** to keep them for other profiles too.

## Routing tab extras {#routing-tab}

The **Routing** tab of Routing Settings holds a handful of global behaviours that belong to routing as a whole:

| Option | Default | Meaning |
| --- | --- | --- |
| Default Domain Strategy | Blank | How server and DNS-server domains resolve: `ipv4_only`, `ipv6_only`, `prefer_ipv4` or `prefer_ipv6`. |
| Resolve Domain Strategy | Blank (off) | The same choice, applied to request domains. |
| Routing profiles auto update | Off, 1440 min | Refresh remote routing profiles on a schedule, at this interval. |
| Remote Rule-set Mirror | jsDelivr (Cloudflare) | Where remote rule-sets are fetched from: GitHub directly, or a jsDelivr mirror — useful where GitHub itself is hard to reach. |

## Check it worked {#check-it-worked}

<div class="verify">

**Check it worked:** with a config running, domestic and foreign sites both load; a site that shows your IP reports the exit you expect — your server's address, or a Cloudflare address with WARP on; and [Connections](@/guides/connections_logs.md#connections) shows DNS going where your settings say. When something is wrong, the shape of the failure points at the culprit: if names fail while direct addresses work, the problem is DNS; if names resolve but nothing connects, look at the profile and the routing instead.

</div>
