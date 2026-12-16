+++
title = "Get Started"
description = "What RebConnect is, how traffic flows through it, and where to begin."
weight = 1
sort_by = "weight"
toc = true
+++

## What is RebConnect {#what-is-rebconnect}

RebConnect is a free, open-source desktop proxy client for Windows, Linux and macOS. It is powered by two cores, [sing-box](https://github.com/SagerNet/sing-box) and [Xray-core](https://github.com/xtls/xray-core), and it works with subscription links and share links from any provider or panel, including [Rebecca](https://github.com/rebeccapanel/Rebecca).

You add servers once, as single links or as a subscription that updates itself. A routing profile then decides, for every site and every app, whether traffic goes through the proxy, goes direct, leaves through a second config or WARP, or is blocked. You connect either as a system proxy or in Tun mode, which carries the whole computer.

<figure class="shot">
  <img src="../images/screens/home.webp" alt="The RebConnect home screen" loading="lazy">
  <figcaption>Home: the connect card on top, your groups and configs below, status at the bottom of the sidebar.</figcaption>
</figure>

## How traffic flows {#how-traffic-flows}

Everything you connect runs in **one core**. There is no second process to start when you want two servers at once: a routing rule simply sends the chosen traffic through the second config.

<figure class="shot">
  <img src="../images/diagrams/traffic-flow.webp" alt="Diagram: apps enter RebConnect, routing rules send traffic to proxy, second config, direct, WARP or block" loading="lazy">
  <figcaption>The five exits. Routing rules pick one for every connection; everything else uses the selected config.</figcaption>
</figure>

| Exit | Meaning |
| --- | --- |
| Proxy | Through the config you selected and started |
| Second config | Chosen sites, address ranges or apps leave through another config in the same core |
| Direct | No proxy; the connection leaves from your own network |
| WARP | Through the selected config first, then out through Cloudflare WARP |
| Block | The connection is rejected, for ads, trackers or anything you list |

## The window {#window}

The sidebar has six pages. There is no menu bar; everything lives in these pages, in right-click menus, and in the command palette (**Ctrl+K**).

| Page | What it is for |
| --- | --- |
| Home | Connect, switch System Proxy and Tun Mode, pick a config, test latency |
| Routing | Routing profiles, per-config rules, ad blocking, WARP and the exit |
| Subscriptions | Subscription groups, updates, traffic and expiry |
| Logs | Core and app logs, traffic graph, runtime stats |
| Connections | Live connections per program, with the rule each one matched |
| Settings | Appearance, network switches, and every detailed option |

The full tour is in [The window](@/get_started/interface.md).

## What you need {#what-you-need}

- A subscription link or a share link from your provider, or the details of your own server.
- For Tun mode and the kill switch, administrator (Windows) or root (Linux, macOS) rights, asked for once.
- Nothing else. No account, no sign-up.

## Words we use {#glossary}

| Word | Meaning here |
| --- | --- |
| Profile | One config: a server, chain or auto selector |
| Group | A folder of profiles; a subscription is a self-updating group |
| Subscription | A link that returns configs, stored as a group |
| Routing profile | The rule list deciding where traffic goes |
| Exit | Where a connection leaves: Proxy, Second config, Direct, WARP or Block |
| Inbound | A local door into the core, by default `127.0.0.1:2080` |
| Core | sing-box or Xray, the engine running your profiles |

Screenshots show the desktop app in its dark theme. Interface labels are quoted in English exactly as the app shows them, in both languages of this documentation.

## Next {#next}

- [Install RebConnect](@/get_started/installation.md)
- [Quick start: add a config and connect](@/get_started/configuration.md)
- [Subscriptions](@/guides/subscriptions.md) and [Routing](@/guides/routing.md) for the two ideas that run the whole app
