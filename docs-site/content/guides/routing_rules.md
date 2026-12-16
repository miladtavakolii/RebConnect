+++
title = "Routing rules"
description = "The routing profile editor: quick lists, custom rules and conditions, actions, endpoints, per-profile DNS, raw JSON and route lookup."
weight = 50
toc = true
+++

This page is the editor behind a routing profile. For the everyday page, ready-made profiles and second configs, start with [Routing](@/guides/routing.md).

## The editor {#editor}

Every structured profile has a `Name`, a `Final Exit` for traffic no rule matched (`Proxy` by default, or `Direct`, `Block`, `Bypass WARP`), and tabs: `Quick lists`, `Rules`, `Endpoints` when relevant, and `DNS`. Unsaved changes are confirmed before closing.

A **remote profile** adds a URL section: `Preview` fetches without applying, `Fetch now` replaces the rules that came from the URL. Rules you add yourself are kept across updates, and `Auto update` re-fetches when subscriptions auto-update.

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

Bulk paste works, including Clash-style `DOMAIN-SUFFIX,` lines and hosts-file lines. `Edit as text` switches a list to one entry per line. A list can be switched off on the Rules tab: entries stay in the profile but leave the generated config. Empty lists are dropped when you save.

## Rules {#rules}

The Rules tab is the ordered list the core evaluates top to bottom; the first match wins, and `Everything else` at the bottom is the Final Exit. Drag rows or use Alt+arrow keys to reorder. The checkbox enables or disables a rule without deleting it. `Filter rules` narrows the list by name, domain or app. Quick lists appear as single collapsible rows in their rule position.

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

Route-like actions can carry **Connection options**: override the destination address or port, fragment the TLS handshake, or spoof the SNI with a chosen method. The editor shows a live read-only preview of the generated sing-box JSON for the rule.

## Endpoints {#endpoints}

OpenVPN, OpenConnect and IKEv2 profiles can start together with a routing profile as **endpoints**. Each adds a movable rule that sends traffic for the networks the endpoint advertises into its tunnel. `Allow routing to inner hops` also routes to VPN hops behind the endpoint. Endpoint rules can be reordered but not edited or disabled; remove the endpoint to remove its rules.

## Per-profile DNS {#dns-tab}

The `DNS` tab either follows the global DNS settings (default) or carries its own: remote and direct server lists, IPv6 switches, the default server, DNS routing and FakeIP. The fields are the same as global DNS and are explained in [DNS, WARP and IP lists](@/guides/dns_warp.md#dns). The resolver for DNS server names, hosts file and predefined answers always come from the global settings.

## Raw JSON profiles {#raw-json}

A raw profile is a hand-written sing-box `route` object, with a `DNS` tab beside it. `Prevent modifications` uses the object exactly as written, without RebConnect's DNS and Xray additions. The editor validates against the sing-box schema, completes outbound names after `"outbound":` and `"final":` (`proxy`, `direct`, `warp-bypass`, or any profile by name), and formats JSON. Saving with schema problems asks first.

## Route lookup {#route-lookup}

`Routing` → `Route lookup` answers "where would this go" without connecting. Give a process, domain or IP, plus port, network and sniffed protocol, and it shows the matched rule, the outbound chain, or that no rule matched and the default applies. While a profile is running it tests the live configuration and says so; otherwise you pick the routing profile to test.

The same lookup runs from a live connection: right-click in [Connections](@/guides/connections_logs.md#connections) to see the matched rule and reroute that destination or program.
