+++
title = "Protocols"
description = "All 32 profile types in RebConnect, the fields each editor shows, and shared transport, TLS and multiplex sections."
weight = 10
toc = true
+++

`Enter manually` offers 32 profile types. Most arrive ready-made through subscriptions and share links; this page is for when you type or fix one by hand. Every server profile shares `Name`, `Address`, `Port` and an `Advanced Settings` button, described at the end.


## Which protocols will you actually meet? {#which}

Thirty-two types sounds like a lot, but everyday use touches only a handful. If a provider sent you a subscription, you never choose: the type arrives inside each config. This list is for recognising what you have.

| You will meet | What it is, in plain words |
| --- | --- |
| **VLESS** (often with REALITY) | The most common modern setup. A UUID identifies you; REALITY camouflages the connection as an ordinary TLS visit to a real site. |
| **Trojan** | A password over TLS, designed to look like normal HTTPS traffic. |
| **Shadowsocks** | An older, simple encrypted proxy. Still common, especially as a fallback. |
| **VMess** | The older V2Ray protocol. Works fine; new panels usually prefer VLESS. |
| **Hysteria 2** | Built on QUIC/UDP; often fast on lossy or throttled networks. |
| **WireGuard / WARP** | A real VPN tunnel. WARP is Cloudflare's free WireGuard service; RebConnect can also chain it after your selected config. |
| **OpenVPN / OpenConnect / IKEv2** | Classic work and university VPNs. You meet these when an employer gives you a file or a gateway address, not from proxy panels. |
| **Socks / HTTP** | Plain local proxies, for example another program on your own machine or LAN. |
| **Auto Selector** | Not a protocol at all: a pool that picks the fastest working config for you. See [Auto Selector](@/guides/profiles.md#auto-selector). |

Everything else — TUIC, Naive, AnyTLS, Mieru, Snell, ShadowTLS, TrustTunnel, MASQUE, SSH, Tailscale, the DNS tunnels (DNSTT/VayDNS, MasterDNS), custom JSON and Extra Core — is for specific providers or special networks. If your panel uses one, the subscription delivers it ready-made; you rarely type it by hand.

<div class="example">

**Example:** a group shows `VLESS / WEBSOCKET / TLS` under a config name. Read it left to right: protocol VLESS, transport WebSocket, security TLS. That one line already tells you which editor sections will be filled in.

</div>

## Reading a share link {#reading-a-link}

A share link packs one whole profile into a single line. You do not need to decode it — pasting is enough — but knowing the parts helps when a link is broken or a provider asks what you received.

```text
vless://<uuid>@<server-address>:<port>?security=reality&sni=<site>&pbk=<public-key>&sid=<short-id>&type=tcp&flow=xtls-rprx-vision#<name>
```

| Part | Meaning |
| --- | --- |
| `vless://` | The protocol. The scheme must be lowercase, or the link is not recognised. |
| `<uuid>` | Your identity on that server, like a username and password combined. |
| `<server-address>:<port>` | Where to connect. |
| `security=reality` | Camouflage mode; `tls` and blank are the other common values. |
| `sni=` | The site name presented during the TLS handshake. |
| `pbk=` / `sid=` | REALITY public key and short ID, issued by the server. |
| `type=` | Transport: `tcp`, `ws`, `grpc`, `xhttp` and friends. |
| `flow=` | A VLESS optimisation mode; must match the server. |
| `#<name>` | The display name you see in the list. Cosmetic only. |

Other protocols follow the same shape with their own fields: Trojan and Shadowsocks put a password where the UUID is, Hysteria links carry `sni` and obfuscation options, and WireGuard usually arrives as a `.conf` file instead of a link.

<div class="mistakes">

**Common mistakes with links:**

- Editing a link by hand and breaking one character of the UUID or `pbk` — the config then fails every test. Re-copy instead of repairing.
- Pasting a link with spaces or line breaks from a chat app. Paste the whole thing again from the original message.
- Treating the name after `#` as proof of location. It is just a label; run the Exit IP test to see the real country.

</div>

## Typing a profile by hand {#manual-fields}

`Enter manually` (Ctrl+N) opens the editor in the current group. Four ideas cover almost every type:

1. **Name** — anything you like. It is only shown in your list.
2. **Address and Port** — the server, exactly as the provider gave it. A domain is fine; RebConnect resolves it.
3. **Your credential** — a UUID (VLESS/VMess/TUIC), a password (Trojan/Shadowsocks/AnyTLS), or keys (WireGuard). Copy it; do not retype it.
4. **Transport and security** — how the connection is wrapped. These must match the server exactly; there is no auto-detect.

If any of the four is missing, ask the provider for a share link or subscription instead. Guessing a transport or SNI almost never works, and a wrong guess looks exactly like a dead server in tests.

## Types at a glance {#types}

| Type | Core | Notes |
| --- | --- | --- |
| Auto Selector | sing-box | Pool of profiles, fastest or priority tiers |
| Socks | sing-box | SOCKS 5/4/4a, optional network gateway |
| HTTP | sing-box | HTTP proxy, optional TLS |
| Shadowsocks | sing-box | 18 ciphers, plugins, UDP over TCP |
| Trojan | sing-box | Password, transports, TLS |
| VMess | sing-box | UUID, alterId, security |
| VLESS | sing-box | UUID, flow, packet encoding |
| VLESS (Xray) | Xray | XHTTP, Reality, Finalmask, XDRIVE, KCP |
| Hysteria | sing-box | Version 1 and 2, port hopping, realm |
| TUIC | sing-box | QUIC, congestion control |
| Naive | sing-box | NaïveProxy, QUIC option |
| TrustTunnel | sing-box | Anti-DPI options, health check |
| AnyTLS | sing-box | Idle session controls |
| Mieru | sing-box | Traffic pattern presets |
| Snell | sing-box | Versions 4, 5, 6 |
| ShadowTLS | sing-box | Versions 1–3, SNI handshake target |
| WireGuard | sing-box | AmneziaWG and WARP included |
| MASQUE | sing-box | WARP over HTTP/3 or HTTP/2 |
| OpenVPN | sing-box | Certificates, control-channel wrap, OTP |
| OpenConnect | sing-box | AnyConnect, GlobalProtect, Fortinet, F5, Pulse, NC |
| IKEv2 | sing-box | PSK, EAP, certificate authentication |
| Tailscale | sing-box | Auth key, exit node, advertised routes |
| SSH | sing-box | Password or key, host key pinning |
| DNSTT / VayDNS | sing-box | DNS tunnel with resolver scanning |
| MasterDNS | sing-box | DNS tunnel, many resolver strategies |
| Direct | sing-box | No proxy; bind options in Advanced |
| Custom (sing-box outbound) | sing-box | Raw outbound JSON with schema validation |
| Custom (sing-box config) | sing-box | Whole sing-box config |
| Custom (Xray outbound) | Xray | Raw Xray outbound JSON |
| Custom (Xray config) | Xray | Whole Xray config; RebConnect adds inbound, Tun and routing |
| Extra Core | external | Any external program exposing a SOCKS port |
| Proxy Chain | sing-box | Ordered hops through other profiles |

## Shared sections {#shared}

### Transport (sing-box) {#transport}

The transport is the wrapping the protocol travels inside. Plain `tcp` is a direct connection. `ws` (WebSocket) and `grpc` ride inside web-like connections, which helps when a network or CDN only allows web traffic; they add a `Path` or `Service Name` that must match the server, plus a `Host` header. `httpupgrade` and `http` are similar web wrappings, and `quic` runs over UDP. You never choose freely: the server decides, and the share link carries the choice.

For VLESS, VMess and Trojan: `Network` is `tcp`, `ws`, `httpupgrade`, `http`, `grpc` or `quic`, with `Path`, `Host`, `Headers`, `Method` for http, early-data fields for ws, and `Service Name` for grpc. XHTTP lives in the Xray editor.

### TLS (sing-box) {#tls}

Security decides how the connection is disguised and encrypted. Blank means no TLS wrapping (rare, and usually only inside another tunnel). `tls` encrypts and presents a certificate for the `SNI` name, like a browser visiting that site. **REALITY** goes one step further: the server borrows the handshake of a real site, so probes see that site, while your client proves itself with the `Reality Pbk` public key and `Reality SID`. If `pbk` is present, it is REALITY — do not also tick `Allow insecure`, and do not change the SNI away from what the provider set.

`Security` blank or `tls`. Settings: `Allow insecure`, `Certificate`, `ALPN`, `SNI`, `Handshake Timeout`. Camouflage: `Fragment` mode, uTLS `Fingerprint` (chrome, firefox, edge, safari, ios, android, random and more), `Cipher Suites`, and `Reality Pbk` / `Reality SID`; a non-empty public key means REALITY. TLS is locked on for protocols that require it.

### Multiplex {#multiplex}

Multiplexing carries many small connections inside one bigger one. It can help on networks that penalise new connections, and hurt when one lossy connection stalls everything. Leave it on `Keep default` unless the provider tells you otherwise; the preset in [Preset Settings](@/guides/settings.md#preset-settings) then decides.

For Shadowsocks, Trojan, VLESS and VMess: `Keep default`, `On`, `Off` or `Custom`. Custom sets protocol (`smux`, `yamux`, `h2mux`), max streams or connections, min streams, padding, and TCP Brutal with upload/download rates. Defaults come from [Preset Settings](@/guides/settings.md#preset-settings).

### Xray stream {#xray-stream}

VLESS (Xray) has its own sections. `Network`: `raw`, `xhttp`, `ws`, `httpupgrade`, `grpc`, `kcp`, `xdrive`, `hysteria`, `masque`. `Security`: blank, `tls` or `reality`, with SNI, fingerprint, ALPN, pinned certificate SHA256, ECH, cipher suites, TLS version bounds and Reality spiderX. `Finalmask` edits the raw finalmask JSON. Multiplex adds concurrency, XUDP concurrency and UDP/443 handling.

XHTTP mode is `auto`, `packet-up`, `stream-up` or `stream-one`, with an extra panel for padding, upload placement and chunking, session IDs, xmux limits and a separate download server. XDRIVE stores traffic in Google Drive, S3, a template service or local storage, with tuning fields. KCP exposes MTU, TTI, capacities and sending window.

## Fields by protocol {#fields}

| Type | Fields beyond name, address, port |
| --- | --- |
| VLESS | UUID, Flow (`xtls-rprx-vision`), Packet Encoding, Traffic (tcp/udp) |
| VLESS (Xray) | UUID, Encryption (default `none`), Flow including `xtls-rprx-vision-udp443` |
| VMess | UUID with generator, Alter Id, Security, Packet Encoding, Traffic |
| Trojan | Password, Traffic |
| Shadowsocks | Encryption method, Password, Plugin (`obfs-local`, `v2ray-plugin`), Plugin Args, UDP over TCP |
| Hysteria | Protocol Version 1/2, Server Ports, Up/Down Mbps; v1 auth type and obfuscation password; v2 password, obfuscation (`salamander`, `gecko`) with packet sizes, realm NAT traversal, hop interval, BBR profile |
| TUIC | UUID, Password, congestion control, UDP relay mode, UDP over stream, zero-RTT, heartbeat |
| WireGuard | Private/Public/Pre-shared keys, Reserved, keepalive, local address, MTU, workers, system interface, Amnezia options, Generate WARP config, Find WARP endpoint |
| MASQUE | Private key, peer public key, local address, MTU, HTTP version, Generate WARP identity, Find WARP endpoint |
| Socks | Username, Password, Version 5/4/4a, network gateway |
| HTTP | Username, Password, optional TLS |
| SSH | User, Password, private key or path, key password, host key and algorithms, client version |
| AnyTLS | Password, idle session check/timeout, min idle session, client metadata |
| ShadowTLS | Password, Version 1/2/3, TLS with SNI as handshake target |
| Naive | Username, Password, QUIC, extra headers, insecure concurrency, UDP over TCP, congestion control |
| Mieru | Username, Password, Transport TCP/UDP, Server Ports, multiplexing, handshake, MTU, traffic pattern |
| Snell | Version 4/5/6, PSK, User Key, Network, obfuscation or v6 mode, reuse connections |
| TrustTunnel | Username, Password, Custom SNI, Client Random and key, health check, QUIC, congestion control |
| DNSTT / VayDNS | Mode, Domain, Public Key, record type, client ID size, QNAME length, payload per query, resolvers with strategy and Find resolvers, backend (SOCKS5/Shadowsocks/SSH), timeouts |
| MasterDNS | Domains, Mode, Encryption and Key, resolvers with nine strategies, duplication, compression, MTU ranges and testing |
| OpenVPN | Network, Username, Password, static challenge, MTU, OTP entry, only advertised routes, Tunnel DNS, CA/client certificate and key, control-channel wrap, advanced JSON |
| OpenConnect | Flavor, Username, Password, Auth Group, Server Path, MTU, OTP entry, Tunnel DNS, TLS, advanced session/token/compliance/transport options |
| IKEv2 | Transport, Remote/Local ID, CA certificate, advertised routes, Tunnel DNS, authentication method, proposals and lifetimes |
| Tailscale | Auth key, Control URL, Hostname, accept routes, ephemeral, exit node options, advertise routes, global DNS |
| Extra Core | SOCKS address and port, core path, args with `%s` for the config path, config text, no-logs |
| Proxy Chain | Ordered hop list, Test hops |
| Auto Selector | See [Auto Selector](@/guides/profiles.md#auto-selector) |

AmneziaWG options inside WireGuard cover junk packet count and sizes, S1–S4, H1–H4, signature packets I1–I5 with a QUIC signature generator, header protection key, padding, rekey/reject/keepalive timers, random trailers and cookie disabling.

## Advanced Settings {#advanced}

The button on server profiles opens dial and camouflage options:

- **Server Address**: the typed address, or an [IP list](@/guides/dns_warp.md#ip-lists) as endpoint source.
- **Dial**: reuse address, TCP Fast Open, TCP multipath, UDP fragment, QUIC opener, connect timeout, bind interface, IPv4/IPv6 bind addresses.
- **TLS**: disable SNI, ECH with query name/resolver/config, TLS version bounds, TLS spoof with SNI and method, TLS tricks, fragment fallback delay, certificate and public-key SHA256 pins, client certificate and key.
- **QUIC** (Hysteria, TUIC, MASQUE): idle timeout, keep-alive, stream and connection receive windows, max concurrent streams, initial packet size, path MTU discovery.
- **Interface** (OpenVPN, OpenConnect): system interface, interface name, UDP timeout, mapping, filtering and NAT limits.

## If the provider offers several protocols {#choosing}

Panels often give the same server in three or four protocols. You do not need to pick a winner in advance:

1. Add the subscription and run the URL test on the whole group.
2. Sort by latency, then run the Exit IP and service checks on the best few.
3. Keep two or three working types. When one protocol is filtered on a given network, another usually passes.
4. If you want this done for you, put the group behind an [Auto Selector](@/guides/profiles.md#auto-selector).

<div class="verify">

**Check it worked:** the profile passes the URL test, the Exit IP test shows the expected country, and a real page loads with the profile running. A green latency alone is not proof the exit is where you think it is.

</div>
