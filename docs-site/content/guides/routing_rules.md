+++
title = "Routing rules"
description = "The routing profile editor: quick lists, custom rules and conditions, actions, endpoints, per-profile DNS, raw JSON and route lookup."
weight = 50
toc = true
+++

This page is the editor behind a routing profile. For the everyday page, ready-made profiles and second configs, start with [Routing](@/guides/routing.md).

## The editor {#editor}

Every structured profile has a `Name`, a `Final Exit` for traffic no rule matched (`Proxy` by default, or `Direct`, `Block`, `Bypass WARP`), and tabs: `Quick lists`, `Rules`, `Endpoints` when relevant, and `DNS`. Unsaved changes are confirmed before closing.

<figure class="shot">
  <img src="../../images/screens/routing-editor.webp" alt="The routing profile editor" loading="lazy">
  <figcaption>The editor: Name, Final Exit, and the Quick lists, Rules and DNS tabs. The four quick lists start empty.</figcaption>
</figure>

1. **Name and Final Exit**: the profile name, and where traffic that matches nothing goes — here **Proxy**.
2. **Tabs**: **Quick lists** for simple lists, **Rules** for full rules, **DNS** for this profile's DNS.
3. **Direct list**: entries that bypass the proxy; here `example.ir` and every `.ir` suffix.
4. **Proxy list**: entries forced through the proxy; here `youtube.com`.
5. **Block list**: entries refused outright; here anything matching the keyword `ads`. The fourth list, **Bypass WARP**, skips only the WARP exit.
A **remote profile** adds a URL section: `Preview` fetches without applying, `Fetch now` replaces the rules that came from the URL. Rules you add yourself are kept across updates, and `Auto update` re-fetches when subscriptions auto-update.

## Build a profile from scratch {#build-from-scratch}

Goal for this example: domestic sites direct, one video site through the proxy, ads blocked, everything else through the proxy.

1. Open `Routing`, choose `New` → `Rule list`.
2. Name it something you will recognise, for example `Mine`.
3. Leave `Final Exit` on `Proxy`. Anything no rule claims will use the proxy — that covers the video site and everything else foreign.
4. In the `Direct list` quick list, add your domestic domains, one entry at a time, for example `example.ir`. Each entry also covers its sub-domains.
5. In the `Block list`, add ad domains you want gone, for example `ads.example.com`.
6. Save, then click the new profile on the Routing page to make it active.
7. Before connecting, test three destinations in [Route lookup](#route-lookup): the domestic domain should say Direct, the ad domain Block, and a foreign domain should fall through to the Final Exit, Proxy.
8. Connect and confirm the same in [Connections](@/guides/connections_logs.md#connections).

That is a complete working profile. Everything below is how to go further: more entry kinds, custom rules with several conditions, and actions beyond the four lists.

## Quick lists {#quick-lists}

Four lists, one per action: `Direct list`, `Proxy list`, `Block list` and `Bypass WARP list`. Type an entry and press `Add`; the kind is detected for you.

| Entry | Matches |
| --- | --- |
| `example.com` or `suffix:example.com` | The domain and its sub-domains |
| `domain:example.com` | Exactly that domain |
| `keyword:video` | Domains containing the text |
| `regex:…` | Domains matching the pattern |
| `ruleset:geosite-ir` | A built-in rule-set by name, or a rule-set URL |
| `203.0.113.0/24` or `ip:…` | An IP address or range |
| `app.exe` or `processName:app.exe` | A program by name |
| `processPath:…` | A program by full path |

### What each entry really matches {#quick-list-examples}

| You type | Matches | Does not match |
| --- | --- | --- |
| `example.com` | `example.com`, `www.example.com`, `api.example.com` | `notexample.com`, `example.org` |
| `domain:example.com` | Only `example.com` itself | `www.example.com` |
| `keyword:video` | `video.example.com`, `myvideo.net` | `example.com` |
| `203.0.113.0/24` | `203.0.113.7`, `203.0.113.200` | `203.0.114.7` |
| `telegram.exe` | That program's connections | Other programs, even to the same site |
| `ruleset:geosite-ir` | Every domain in that maintained rule-set | Domains the rule-set does not list |

When in doubt, the plain domain form is the friendly one: it covers the site and everything under it. Reach for `domain:` only when a sub-domain must go a different way than the main site.

Bulk paste works, including Clash-style `DOMAIN-SUFFIX,` lines and hosts-file lines. `Edit as text` switches a list to one entry per line. A list can be switched off on the Rules tab: entries stay in the profile but leave the generated config. Empty lists are dropped when you save.

## Rules {#rules}

The Rules tab is the ordered list the core evaluates top to bottom; the first match wins, and `Everything else` at the bottom is the Final Exit. Drag rows or use Alt+arrow keys to reorder. The checkbox enables or disables a rule without deleting it. `Filter rules` narrows the list by name, domain or app. Quick lists appear as single collapsible rows in their rule position.

### Order matters: an example {#ordering}

<div class="example">

Suppose your Direct list contains `example.com` and, below it, a custom rule sends `video.example.com` through the proxy. A visit to `video.example.com` matches the Direct list first — the plain entry covers sub-domains — so it goes direct and the custom rule never runs. Drag the custom rule above the Direct list and the same visit goes through the proxy, while the rest of `example.com` still goes direct.

Rule of thumb: specific exceptions go above broad lists.

</div>

## Custom rule conditions {#conditions}

`New rule` opens the condition editor. Conditions combine with AND across groups; destination fields together form an OR group, as in sing-box. `Invert` matches everything the rule would not.

| Group | Conditions |
| --- | --- |
| Destination | Domain, Domain suffix, Domain keyword, Domain regex, IP range, Rule-set, Private IP |
| Ports | Port, Port range, Source port, Source port range |
| Source | Source IP range, Source private IP |
| App | Process name, Process path, Process path regex, with a picker of running programs |
| Connection | Network (TCP/UDP/ICMP), IP version, sniffed Protocol (TLS, HTTP, QUIC, DNS, STUN, BitTorrent, DTLS, SSH, RDP, NTP), Inbound |
| Wi-Fi | Wi-Fi name (SSID), Wi-Fi BSSID; not on macOS |

### A custom rule, built step by step {#custom-rule-example}

Goal: send one program's traffic direct, but only on your home Wi-Fi.

1. On the `Rules` tab choose `New rule`.
2. Add a **Process name** condition and pick the program from the running-programs picker, so the name is exact.
3. Add a **Wi-Fi name (SSID)** condition with your home network's name. Conditions from different groups combine with AND, so both must hold.
4. Set `Then` to `Direct` and save.
5. Drag the rule above any broad list that would claim the same traffic first, then test it in Route lookup with that process name.

At a café the Wi-Fi name differs, the rule does not match, and the program follows the rest of the profile as usual.

There are no separate geosite/geoip fields: use a **Rule-set** entry such as `geosite-google` or `geoip-ir`, or an `http(s)` rule-set URL in `.srs` or `.json` form. Values are chips; paste several at once and each is filed by shape, so an IP typed under Domain moves to IP range. A rule with no conditions cannot be saved, because it would catch all traffic.

## Then: what a rule does {#then}

| Action | Meaning |
| --- | --- |
| Proxy | Through the selected profile |
| Direct | Out of your own network |
| Bypass WARP | Through the selected profile, skipping WARP |
| Block | Reject the connection; `Reject with` chooses Default, Drop or Reply, and `Never switch to drop` keeps replies after repeated rejects |
| A specific profile | Through that config, including chains and custom Xray configs; auto selectors cannot be rule targets |
| Resolve | Resolve the domain first, with a strategy: Default, IPv4/IPv6 only, Prefer IPv4/IPv6. Non-final; evaluation continues |
| Set route options | Apply connection options, then continue evaluating |
| Bypass | Linux only; bypass the core at the OS level |

### Then actions with examples {#then-examples}

- **Proxy** — `video.example.com` → Proxy: that site always uses your selected config, even if a domestic rule below would have sent it direct.
- **Direct** — your bank's domain → Direct: the bank sees your real address and stops complaining about foreign logins.
- **A specific profile** — `telegram.exe` → your second config: only Telegram changes exit; see [Through other configs](@/guides/routing.md#second-config).
- **Block** — `ads.example.com` → Block: the request is rejected on your computer and never reaches the ad server.
- **Bypass WARP** — a site that blocks Cloudflare addresses → Bypass WARP: it still uses your config, just without the WARP hop after it.
- **Resolve / Set route options** — non-final steps: they adjust how the connection is made, then later rules still decide the exit. Most people never need them.

Route-like actions can carry **Connection options**: override the destination address or port, fragment the TLS handshake, or spoof the SNI with a chosen method. The editor shows a live read-only preview of the generated sing-box JSON for the rule.

## Endpoints {#endpoints}

OpenVPN, OpenConnect and IKEv2 profiles can start together with a routing profile as **endpoints**. Each adds a movable rule that sends traffic for the networks the endpoint advertises into its tunnel. `Allow routing to inner hops` also routes to VPN hops behind the endpoint. Endpoint rules can be reordered but not edited or disabled; remove the endpoint to remove its rules.

## Per-profile DNS {#dns-tab}

The `DNS` tab either follows the global DNS settings (default) or carries its own: remote and direct server lists, IPv6 switches, the default server, DNS routing and FakeIP. The fields are the same as global DNS and are explained in [DNS, WARP and IP lists](@/guides/dns_warp.md#dns). The resolver for DNS server names, hosts file and predefined answers always come from the global settings.

In plain words: DNS is the phone book that turns a site name into an address. This tab decides *which phone book* this profile uses. Leave it on the global default unless this profile needs different answers — for example a profile for a network where the usual remote resolver is blocked, while your other profiles keep the normal one. Changing DNS here does not change where traffic exits; it changes who is asked for addresses, and therefore who can see the names you look up.

## Raw JSON profiles {#raw-json}

A raw profile is a hand-written sing-box `route` object, with a `DNS` tab beside it. `Prevent modifications` uses the object exactly as written, without RebConnect's DNS and Xray additions. The editor validates against the sing-box schema, completes outbound names after `"outbound":` and `"final":` (`proxy`, `direct`, `warp-bypass`, or any profile by name), and formats JSON. Saving with schema problems asks first.

## Route lookup {#route-lookup}

`Routing` → `Route lookup` answers "where would this go" without connecting. Give a process, domain or IP, plus port, network and sniffed protocol, and it shows the matched rule, the outbound chain, or that no rule matched and the default applies. While a profile is running it tests the live configuration and says so; otherwise you pick the routing profile to test.

The same lookup runs from a live connection: right-click in [Connections](@/guides/connections_logs.md#connections) to see the matched rule and reroute that destination or program.

<div class="verify">

**Check it worked:** after editing, run Route lookup for one destination per rule you changed, plus one that should fall through to the Final Exit. All four answers matching your intent means the profile does what you think it does.

</div>
