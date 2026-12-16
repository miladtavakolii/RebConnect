+++
title = "Protocols"
description = "All 32 profile types in RebConnect, the fields each editor shows, and shared transport, TLS and multiplex sections."
weight = 10
toc = true
+++

`Enter manually` offers 32 profile types. Most arrive ready-made through subscriptions and share links; this page is for when you type or fix one by hand. Every server profile shares `Name`, `Address`, `Port` and an `Advanced Settings` button, described at the end.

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

For VLESS, VMess and Trojan: `Network` is `tcp`, `ws`, `httpupgrade`, `http`, `grpc` or `quic`, with `Path`, `Host`, `Headers`, `Method` for http, early-data fields for ws, and `Service Name` for grpc. XHTTP lives in the Xray editor.

### TLS (sing-box) {#tls}

`Security` blank or `tls`. Settings: `Allow insecure`, `Certificate`, `ALPN`, `SNI`, `Handshake Timeout`. Camouflage: `Fragment` mode, uTLS `Fingerprint` (chrome, firefox, edge, safari, ios, android, random and more), `Cipher Suites`, and `Reality Pbk` / `Reality SID`; a non-empty public key means REALITY. TLS is locked on for protocols that require it.

### Multiplex {#multiplex}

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
