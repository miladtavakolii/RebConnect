<div align="center">

<img src="docs/logo.webp" width="128" alt="RebConnect logo">

# RebConnect

**Cross-platform Qt desktop proxy client, powered by [sing-box](https://github.com/SagerNet/sing-box) and [Xray-core](https://github.com/xtls/xray-core)**

[![Release](https://img.shields.io/github/v/release/rebeccapanel/RebConnect?style=flat-square&label=release&color=2F80ED)](https://github.com/rebeccapanel/RebConnect/releases/latest)
[![Stars](https://img.shields.io/github/stars/rebeccapanel/RebConnect?style=flat-square&logo=github&label=stars)](https://github.com/rebeccapanel/RebConnect/stargazers)
[![License](https://img.shields.io/github/license/rebeccapanel/RebConnect?style=flat-square&color=6E7781)](LICENSE)

</div>

RebConnect is a cross-platform desktop proxy client. It manages proxy profiles and subscriptions, routes traffic with rule-based routing profiles, and works either as a system proxy or in Tun mode.

## Screenshots

<p align="center">
  <img src="docs/screenshots/home.webp" width="49%" alt="Home">
  <img src="docs/screenshots/routing.webp" width="49%" alt="Routing">
</p>
<p align="center">
  <img src="docs/screenshots/subscriptions.webp" width="49%" alt="Subscriptions">
  <img src="docs/screenshots/settings.webp" width="49%" alt="Settings">
</p>

## Features

- A clean, dark interface: Home, Routing, Subscriptions, Logs, Connections and Settings in one sidebar
- Subscription groups that update themselves, with a change report after each refresh
- Rule-based routing profiles, with ready-made profiles you can download
- Exit IP and country lookup after a latency test, shown with a flag
- Live connections per program, with the icon of each destination site
- Basic Settings with navigation and search
- Xray and sing-box cores, including the XHTTP, Hysteria and MASQUE transports and the full set of TLS options

## Installation

Portable ZIPs and installers are on [GitHub Releases](https://github.com/rebeccapanel/RebConnect/releases).

### macOS
Apple platforms have a very strict security policy and since the app does not have a signed certificate, you will have to remove the quarantine using `xattr -d com.apple.quarantine /path/to/RebConnect.app`. Move the app to `/Applications` before the first launch: the built-in privilege escalation opens `Terminal` to make the core setuid-root, and that step can fail while the app is still inside `~/Downloads`.

## Building

RebConnect needs Qt 6, CMake, Ninja and a C++20 compiler; the Go core is built from `core/`.

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/gcc_64
cmake --build build
```

## Supported protocols

- SOCKS
- HTTP(S)
- Shadowsocks
- Trojan
- VMess
- VLESS
- TUIC
- Hysteria
- Hysteria2
- AnyTLS
- Mieru
- Snell
- Sudoku (v2)
- NaïveProxy
- TrustTunnel
- ShadowTLS
- WireGuard
- AmneziaWG
- MASQUE (Cloudflare WARP)
- MASQUE IP (RFC 9484 CONNECT-IP, e.g. 3x-ui)
- SSH
- DNSTT / VayDNS
- MasterDNS
- Xray VLESS (XHTTP/XDRIVE)
- OpenVPN/OpenConnect
- IKEv2
- SSTP
- NetBird
- Custom Outbound (Both sing-box and Xray)
- Custom Config (Both sing-box and Xray)
- Chaining outbounds
- Extra Core

## Subscription Formats

Various formats are supported, including share links, various JSON representation of sing-box configs, and v2rayN link format as well as limited support for Shadowsocks and Clash formats.

Deep links are also supported.

## Credits

- [SagerNet/sing-box](https://github.com/SagerNet/sing-box)
- [XTLS/Xray-core](https://github.com/xtls/xray-core)
- [Qv2ray](https://github.com/Qv2ray/Qv2ray)
- [Qt](https://www.qt.io/)
- [simple-protobuf](https://github.com/tonda-kriz/simple-protobuf)
- [fkYAML](https://github.com/fktn-k/fkYAML)
- [quirc](https://github.com/dlbeer/quirc)
- [srombauts/sqlitecpp](https://github.com/srombauts/sqlitecpp)
- Service logos: [Simple Icons](https://github.com/simple-icons/simple-icons), [theSVG](https://github.com/glincker/thesvg) and [selfh.st/icons](https://github.com/selfhst/icons) (CC BY 4.0)
