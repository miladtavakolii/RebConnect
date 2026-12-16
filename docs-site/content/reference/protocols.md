+++
title = "Protocols"
description = "All 32 profile types in RebConnect, the fields each editor shows, and shared transport, TLS and multiplex sections."
weight = 10
toc = true
+++

Choosing **Enter manually** gives you 32 profile types to pick from. In practice, most profiles arrive already filled in, either through a subscription or a share link, so this page matters mainly when you create a profile by hand or need to correct one. Whatever the type, every server profile has the same **Name**, **Address** and **Port** fields, plus an **Advanced Settings** button; those shared options are covered at the end of the page.

## Which protocols will you actually meet? {#which}

A list of 32 types looks intimidating, but day-to-day use involves only a few of them. If your provider gave you a subscription, you never make this choice yourself: each config already carries its type. Use the table below to recognise what you are looking at.

| You will meet | What it is, in plain words |
| --- | --- |
| **VLESS** (often with REALITY) | The most common modern arrangement. A UUID identifies you to the server, and REALITY makes the connection look like an ordinary TLS visit to a real website. |
| **Trojan** | A password sent over TLS, designed so the traffic resembles normal HTTPS. |
| **Shadowsocks** | An older, straightforward encrypted proxy. It is still widespread, particularly as a fallback option. |
| **VMess** | The earlier V2Ray protocol. It still works well, although new panels usually offer VLESS instead. |
| **Hysteria 2** | Runs over QUIC/UDP and is often fast on networks that lose packets or throttle traffic. |
| **WireGuard / WARP** | A genuine VPN tunnel. WARP is Cloudflare's free WireGuard service, and RebConnect can also place it after the config you have selected, as an extra hop. |
| **OpenVPN / OpenConnect / IKEv2** | The classic VPNs of workplaces and universities. You encounter them when an employer hands you a file or a gateway address, not through proxy panels. |
| **Socks / HTTP** | Plain local proxies — for instance, another program running on your own computer or on your LAN. |
| **Auto Selector** | Not a protocol at all, but a pool that chooses the fastest working config for you. See [Auto Selector](@/guides/profiles.md#auto-selector). |

The remaining types — TUIC, Naive, AnyTLS, Mieru, Snell, ShadowTLS, TrustTunnel, MASQUE, SSH, Tailscale, the DNS tunnels (DNSTT/VayDNS and MasterDNS), custom JSON and Extra Core — exist for particular providers or unusual networks. When a panel uses one of them, the subscription delivers it ready to use; typing such a profile by hand is rare.

<div class="example">

**Example:** under a config's name, a group shows `VLESS / WEBSOCKET / TLS`. Read the three parts from left to right: the protocol is VLESS, the transport is WebSocket, and the security is TLS. That single line already tells you which sections of the editor will be filled in.

</div>

## Reading a share link {#reading-a-link}

A share link packs an entire profile into one line of text. You never need to decode it — pasting it is enough — but understanding its parts helps when a link turns out to be broken, or when a provider asks what exactly you received.

```text
vless://<uuid>@<server-address>:<port>?security=reality&sni=<site>&pbk=<public-key>&sid=<short-id>&type=tcp&flow=xtls-rprx-vision#<name>
```

| Part | Meaning |
| --- | --- |
| `vless://` | The protocol. The scheme has to be lowercase, otherwise the link is not recognised. |
| `<uuid>` | Your identity on that server — effectively a username and password combined into one value. |
| `<server-address>:<port>` | The destination the client connects to. |
| `security=reality` | The camouflage mode. The other values you commonly see are `tls` and an empty value. |
| `sni=` | The site name presented during the TLS handshake. |
| `pbk=` / `sid=` | The REALITY public key and short ID, both issued by the server. |
| `type=` | The transport: `tcp`, `ws`, `grpc`, `xhttp` and their relatives. |
| `flow=` | A VLESS optimisation mode. It has to match what the server expects. |
| `#<name>` | The display name shown in your list. It is purely cosmetic. |

Other protocols keep the same overall shape and substitute their own fields: Trojan and Shadowsocks put a password where VLESS puts the UUID, Hysteria links carry `sni` together with obfuscation options, and WireGuard usually arrives as a `.conf` file rather than a link.

<div class="mistakes">

**Common mistakes with links:**

- Editing a link by hand and altering a single character of the UUID or `pbk`. The config then fails every test; copy the link again instead of trying to repair it.
- Pasting a link that picked up spaces or line breaks from a chat app. Go back to the original message and copy the whole link afresh.
- Treating the name after `#` as evidence of where the server is. It is only a label — run the Exit IP test to see the real country.

</div>

## Typing a profile by hand {#manual-fields}

**Enter manually** (Ctrl+N) opens the editor inside the current group. Almost every type comes down to four things:

1. **Name** — anything you like. It appears only in your own list.
2. **Address** and **Port** — the server, copied exactly as the provider gave it. A domain name is fine; RebConnect resolves it for you.
3. **Your credential** — a UUID (VLESS, VMess, TUIC), a password (Trojan, Shadowsocks, AnyTLS), or keys (WireGuard). Copy it rather than retyping it.
4. **Transport and security** — the wrapping the connection travels in. These must match the server exactly; there is no auto-detection.

> [!NOTE]
> If any of those four pieces is missing, ask the provider for a share link or a subscription instead of filling the gap yourself. Guessing a transport or an SNI almost never works, and in tests a wrong guess looks exactly like a dead server.

## Types at a glance {#types}

| Type | Core | Notes |
| --- | --- | --- |
| Auto Selector | sing-box | A pool of profiles, choosing the fastest or working through priority tiers |
| Socks | sing-box | SOCKS 5/4/4a, with an optional network gateway |
| HTTP | sing-box | HTTP proxy, with optional TLS |
| Shadowsocks | sing-box | 18 ciphers, plugins, UDP over TCP |
| Trojan | sing-box | Password, transports, TLS |
| VMess | sing-box | UUID, alterId, security |
| VLESS | sing-box | UUID, flow, packet encoding |
| VLESS (Xray) | Xray | XHTTP, Reality, Finalmask, XDRIVE, KCP |
| Hysteria | sing-box | Versions 1 and 2, port hopping, realm |
| TUIC | sing-box | QUIC, congestion control |
| Naive | sing-box | NaïveProxy, with a QUIC option |
| TrustTunnel | sing-box | Anti-DPI options, health check |
| AnyTLS | sing-box | Idle session controls |
| Mieru | sing-box | Traffic pattern presets |
| Snell | sing-box | Versions 4, 5 and 6 |
| ShadowTLS | sing-box | Versions 1–3, SNI handshake target |
| WireGuard | sing-box | AmneziaWG and WARP included |
| MASQUE | sing-box | WARP over HTTP/3 or HTTP/2 |
| OpenVPN | sing-box | Certificates, control-channel wrap, OTP |
| OpenConnect | sing-box | AnyConnect, GlobalProtect, Fortinet, F5, Pulse, NC |
| IKEv2 | sing-box | PSK, EAP and certificate authentication |
| Tailscale | sing-box | Auth key, exit node, advertised routes |
| SSH | sing-box | Password or key, host key pinning |
| DNSTT / VayDNS | sing-box | DNS tunnel with resolver scanning |
| MasterDNS | sing-box | DNS tunnel with many resolver strategies |
| Direct | sing-box | No proxy; bind options live in Advanced |
| Custom (sing-box outbound) | sing-box | Raw outbound JSON, checked against a schema |
| Custom (sing-box config) | sing-box | A whole sing-box config |
| Custom (Xray outbound) | Xray | Raw Xray outbound JSON |
| Custom (Xray config) | Xray | A whole Xray config; RebConnect adds the inbound, Tun and routing |
| Extra Core | external | Any external program that exposes a SOCKS port |
| Proxy Chain | sing-box | Ordered hops through other profiles |

## Shared sections {#shared}

Several editors share the same building blocks. The transport, TLS and multiplex sections below appear, with the same fields, across the sing-box protocols, while VLESS (Xray) has its own stream settings.

### Transport (sing-box) {#transport}

The transport is the wrapping the protocol travels inside. Plain `tcp` is a direct connection. `ws` (WebSocket) and `grpc` ride inside connections that look like web traffic, which helps on networks or CDNs that only let web traffic through; they add a **Path** or **Service Name** that must match the server, along with a **Host** header. `httpupgrade` and `http` are similar web-style wrappings, and `quic` runs over UDP. The choice is never yours to make freely — the server decides, and the share link carries that decision.

For VLESS, VMess and Trojan, **Network** is one of `tcp`, `ws`, `httpupgrade`, `http`, `grpc` or `quic`, accompanied by **Path**, **Host** and **Headers**, a **Method** for http, early-data fields for ws, and a **Service Name** for grpc. XHTTP is not here; it lives in the Xray editor.

### TLS (sing-box) {#tls}

The security setting decides how the connection is encrypted and disguised. Leaving it blank means no TLS wrapping at all, which is rare and normally happens only inside another tunnel. With `tls`, the connection is encrypted and presents a certificate for the **SNI** name, much like a browser visiting that site. **REALITY** goes a step further: the server borrows the handshake of a real site, so anyone probing it sees that site, while your client proves itself with the **Reality Pbk** public key and the **Reality SID**.

> [!WARNING]
> If a public key is present, the profile uses REALITY. Do not also tick **Allow insecure**, and do not change the SNI away from the value the provider set.

**Security** is either blank or `tls`. The settings are **Allow insecure**, **Certificate**, **ALPN**, **SNI** and **Handshake Timeout**. For camouflage there is the **Fragment** mode, the uTLS **Fingerprint** (`chrome`, `firefox`, `edge`, `safari`, `ios`, `android`, `random` and more), **Cipher Suites**, and **Reality Pbk** / **Reality SID**; a non-empty public key is what turns REALITY on. For protocols that require TLS, it is locked on.

### Multiplex {#multiplex}

Multiplexing carries many small connections inside one larger connection. That can help on networks that penalise opening new connections, but it can also hurt: when the single shared connection loses packets, everything inside it stalls together. Leave the setting on **Keep default** unless the provider tells you otherwise, in which case the preset in [Preset Settings](@/guides/settings.md#preset-settings) makes the decision.

For Shadowsocks, Trojan, VLESS and VMess the choices are **Keep default**, **On**, **Off** and **Custom**. A custom setup sets the protocol (`smux`, `yamux` or `h2mux`), the maximum streams or connections, the minimum streams, padding, and TCP Brutal together with its upload and download rates. The defaults come from [Preset Settings](@/guides/settings.md#preset-settings).

### Xray stream {#xray-stream}

VLESS (Xray) has sections of its own. **Network** offers `raw`, `xhttp`, `ws`, `httpupgrade`, `grpc`, `kcp`, `xdrive`, `hysteria` and `masque`. **Security** is blank, `tls` or `reality`, with SNI, fingerprint, ALPN, a pinned certificate SHA256, ECH, cipher suites, TLS version bounds and the Reality spiderX. **Finalmask** edits the raw finalmask JSON directly. Multiplex here adds concurrency, XUDP concurrency and UDP/443 handling.

The XHTTP mode is `auto`, `packet-up`, `stream-up` or `stream-one`, and an extra panel covers padding, where uploads are placed and how they are chunked, session IDs, xmux limits and a separate download server. XDRIVE stores traffic in Google Drive, S3, a template service or local storage, with its own tuning fields. KCP exposes MTU, TTI, capacities and the sending window.

## Fields by protocol {#fields}

Beyond **Name**, **Address** and **Port**, each editor shows the fields listed here.

| Type | Fields beyond name, address, port |
| --- | --- |
| VLESS | UUID, Flow (`xtls-rprx-vision`), Packet Encoding, Traffic (tcp/udp) |
| VLESS (Xray) | UUID, Encryption (default `none`), Flow including `xtls-rprx-vision-udp443` |
| VMess | UUID with a generator, Alter Id, Security, Packet Encoding, Traffic |
| Trojan | Password, Traffic |
| Shadowsocks | Encryption method, Password, Plugin (`obfs-local`, `v2ray-plugin`), Plugin Args, UDP over TCP |
| Hysteria | Protocol Version 1/2, Server Ports, Up/Down Mbps; for v1, the auth type and obfuscation password; for v2, the password, obfuscation (`salamander`, `gecko`) with packet sizes, realm NAT traversal, hop interval and BBR profile |
| TUIC | UUID, Password, congestion control, UDP relay mode, UDP over stream, zero-RTT, heartbeat |
| WireGuard | Private, public and pre-shared keys, Reserved, keepalive, local address, MTU, workers, system interface, Amnezia options, Generate WARP config, Find WARP endpoint |
| MASQUE | Private key, peer public key, local address, MTU, HTTP version, Generate WARP identity, Find WARP endpoint |
| Socks | Username, Password, Version 5/4/4a, network gateway |
| HTTP | Username, Password, optional TLS |
| SSH | User, Password, private key or its path, key password, host key and algorithms, client version |
| AnyTLS | Password, idle session check and timeout, min idle session, client metadata |
| ShadowTLS | Password, Version 1/2/3, TLS with the SNI as the handshake target |
| Naive | Username, Password, QUIC, extra headers, insecure concurrency, UDP over TCP, congestion control |
| Mieru | Username, Password, Transport TCP/UDP, Server Ports, multiplexing, handshake, MTU, traffic pattern |
| Snell | Version 4/5/6, PSK, User Key, Network, obfuscation or the v6 mode, reuse connections |
| TrustTunnel | Username, Password, Custom SNI, Client Random and its key, health check, QUIC, congestion control |
| DNSTT / VayDNS | Mode, Domain, Public Key, record type, client ID size, QNAME length, payload per query, resolvers with a strategy and Find resolvers, backend (SOCKS5/Shadowsocks/SSH), timeouts |
| MasterDNS | Domains, Mode, Encryption and Key, resolvers with nine strategies, duplication, compression, MTU ranges and testing |
| OpenVPN | Network, Username, Password, static challenge, MTU, OTP entry, only advertised routes, Tunnel DNS, CA and client certificate and key, control-channel wrap, advanced JSON |
| OpenConnect | Flavor, Username, Password, Auth Group, Server Path, MTU, OTP entry, Tunnel DNS, TLS, advanced session, token, compliance and transport options |
| IKEv2 | Transport, Remote/Local ID, CA certificate, advertised routes, Tunnel DNS, authentication method, proposals and lifetimes |
| Tailscale | Auth key, Control URL, Hostname, accept routes, ephemeral, exit node options, advertise routes, global DNS |
| Extra Core | SOCKS address and port, core path, args with `%s` standing for the config path, config text, no-logs |
| Proxy Chain | Ordered hop list, Test hops |
| Auto Selector | See [Auto Selector](@/guides/profiles.md#auto-selector) |

The AmneziaWG options inside WireGuard cover the junk packet count and sizes, S1–S4, H1–H4, the signature packets I1–I5 with a QUIC signature generator, the header protection key, padding, the rekey, reject and keepalive timers, random trailers, and disabling cookies.

## Advanced Settings {#advanced}

The button on server profiles opens dial and camouflage options:

- **Server Address**: either the address you typed, or an [IP list](@/guides/dns_warp.md#ip-lists) used as the endpoint source.
- **Dial**: reuse address, TCP Fast Open, TCP multipath, UDP fragment, QUIC opener, connect timeout, bind interface, and IPv4/IPv6 bind addresses.
- **TLS**: disable SNI, ECH with its query name, resolver and config, TLS version bounds, TLS spoof with SNI and method, TLS tricks, fragment fallback delay, certificate and public-key SHA256 pins, and a client certificate and key.
- **QUIC** (Hysteria, TUIC, MASQUE): idle timeout, keep-alive, stream and connection receive windows, max concurrent streams, initial packet size, and path MTU discovery.
- **Interface** (OpenVPN, OpenConnect): system interface, interface name, UDP timeout, mapping, filtering and NAT limits.

## If the provider offers several protocols {#choosing}

Panels often offer the same server in three or four protocols at once. There is no need to crown a winner in advance:

1. Add the subscription and run the URL test across the whole group.
2. Sort by latency, then run the Exit IP and service checks on the best few.
3. Keep two or three types that work. When one protocol is filtered on a particular network, another usually gets through.
4. If you would rather have this handled for you, put the group behind an [Auto Selector](@/guides/profiles.md#auto-selector).

<div class="verify">

**Check it worked:** the profile passes the URL test, the Exit IP test shows the country you expect, and a real page loads while the profile is running. A green latency figure on its own is not proof that the exit is where you think it is.

</div>
