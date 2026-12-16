+++
title = "Get Started"
description = "What RebConnect is, how traffic flows through it, and where to begin."
weight = 1
sort_by = "weight"
toc = true
+++

## What is RebConnect {#what-is-rebconnect}

RebConnect is a free, open-source desktop proxy client for Windows, Linux and macOS. In plain words: it is the program on your computer that takes the connections your browser and apps make, and sends each one out through a server you choose, instead of straight from your own network. That is how a site that is blocked or slow from your network can load normally, and how your real address stays hidden from the sites you visit.

It is powered by two cores, [sing-box](https://github.com/SagerNet/sing-box) and [Xray-core](https://github.com/xtls/xray-core). You do not need to know what a core is to use the app: the core is simply the engine under the hood that speaks the proxy protocols. RebConnect works with subscription links and share links from any provider or panel, including [Rebecca](https://github.com/rebeccapanel/Rebecca). You are not locked to one seller: if a provider gives you a link, RebConnect can almost certainly import it.

You add servers once, as single links or as a subscription that updates itself. A routing profile then decides, for every site and every app, whether traffic goes through the proxy, goes direct, leaves through a second config or WARP, or is blocked. You connect either as a system proxy or in Tun mode, which carries the whole computer.

<figure class="shot">
  <img src="../images/screens/home.webp" alt="The RebConnect home screen" loading="lazy">
  <figcaption>Home: the connect card on top, your groups and configs below, status at the bottom of the sidebar.</figcaption>
</figure>

### What RebConnect is not {#what-it-is-not}

- It is not a VPN service and it sells no servers. It is the client; the servers come from your provider, your panel, or your own machine.
- It needs no account and no sign-up. Nothing about your configs is sent anywhere by the app itself.
- It is a desktop program. There is no phone version in this project; the same subscription link usually works in a mobile client your provider recommends.

<div class="example">

**Example:** your provider sends you one subscription link. You paste it into RebConnect once. A group appears with, say, 20 configs in different countries. You press one test button, the app shows which configs are fast and which country each one exits from, you pick the fastest, turn on `Tun Mode`, and from that moment every program on the computer goes through that server — except the local sites your routing profile keeps direct.

</div>

## How traffic flows {#how-traffic-flows}

Everything you connect runs in **one core**. There is no second process to start when you want two servers at once: a routing rule simply sends the chosen traffic through the second config.

Think of it as a sorting office. Connections arrive from your apps. Before anything leaves the computer, RebConnect looks at the destination — the site name, the address, or the program that asked — and checks your routing rules from top to bottom. The first rule that matches decides the exit. If no rule matches, the connection uses the config you selected, which is the normal case.

<figure class="shot">
  <img src="../images/diagrams/traffic-flow.webp" alt="Diagram: apps enter RebConnect, routing rules send traffic to proxy, second config, direct, WARP or block" loading="lazy">
  <figcaption>The five exits. Routing rules pick one for every connection; everything else uses the selected config.</figcaption>
</figure>

| Exit | Meaning | Typical use |
| --- | --- | --- |
| Proxy | Through the config you selected and started | The default for everything |
| Second config | Chosen sites, address ranges or apps leave through another config in the same core | One app or site needs a different country than the rest |
| Direct | No proxy; the connection leaves from your own network | Local sites that are fast at home and slow or blocked from abroad |
| WARP | Through the selected config first, then out through Cloudflare WARP | A site rejects your server's address but accepts Cloudflare |
| Block | The connection is rejected | Ads, trackers, or anything you list |

You do not have to set any of this up on day one. The built-in `Default` routing profile has no rules, so everything goes through the proxy, which is exactly what most people want first. Routing becomes useful later, when you notice local sites loading slowly through a foreign server, or one service insisting on a specific country. When that day comes, [Routing](@/guides/routing.md) and the ready-made profiles for China, Iran and Russia are waiting.

### Two ways traffic gets in {#two-ways-in}

Before routing can decide anything, traffic has to reach RebConnect. There are two doors, and they can both be open at once:

- `System Proxy` tells the operating system "send proxy-aware programs to RebConnect". Browsers follow it; some games and terminal tools ignore it. It needs no administrator rights, so it is the gentlest first step.
- `Tun Mode` creates a virtual network adapter and carries the whole computer: games, terminal tools, DNS, everything. It asks for administrator or root rights once.

If a program still connects directly while you expected it proxied, the usual reason is that only `System Proxy` is on and that program ignores the system proxy. Turning on `Tun Mode` is the fix. The comparison, with a "which one for me" table, is in [System Proxy and Tun mode](@/guides/proxy_modes.md).

## The window {#window}

The sidebar has six pages. There is no menu bar; everything lives in these pages, in right-click menus, and in the command palette (**Ctrl+K**). If you ever cannot find an option, press **Ctrl+K** and type its name — that searches every command and every labelled setting in the app.

| Page | What it is for | When you open it |
| --- | --- | --- |
| Home | Connect, switch System Proxy and Tun Mode, pick a config, test latency | Every day; this is the main screen |
| Routing | Routing profiles, per-config rules, ad blocking, WARP and the exit | When some sites should go direct, or through another config |
| Subscriptions | Subscription groups, updates, traffic and expiry | When you add or renew a subscription |
| Logs | Core and app logs, traffic graph, runtime stats | When something does not work and you need evidence |
| Connections | Live connections per program, with the rule each one matched | To see what a program is really doing right now |
| Settings | Appearance, network switches, and every detailed option | Once at the start, then rarely |

The full tour, including the status area at the bottom of the sidebar and the tray menu, is in [The window](@/get_started/interface.md).

## What you need {#what-you-need}

- A subscription link or a share link from your provider, or the details of your own server. Without one of these there is nothing to connect to — RebConnect itself provides no servers.
- For Tun mode and the kill switch, administrator (Windows) or root (Linux, macOS) rights, asked for once. If you only use `System Proxy`, you never need them.
- Five minutes. Installing is one download; the first connection is paste, test, connect.

Nothing else. No account, no sign-up, no payment inside the app.

<div class="mistakes">

**Common beginner mistakes:**

- **Expecting servers inside the app.** RebConnect is the client, not the service. You still need a subscription or link from a provider or panel.
- **Turning on the connect switch but no mode.** If the status says `Local proxy only`, the core is running but neither `System Proxy` nor `Tun Mode` is on, so your browser still goes direct.
- **Testing with a ping tool.** There is no separate ping test; `URL test` measures real latency through the config, which is the number that matters.

</div>

## Words we use {#glossary}

The documentation and the app share a small vocabulary. These words cover almost everything:

| Word | Meaning here |
| --- | --- |
| Profile | One config: a server, chain or auto selector. "Config" and "profile" mean the same thing |
| Group | A folder of profiles; a subscription is a self-updating group |
| Subscription | A link that returns configs, stored as a group and refreshed on a schedule |
| Routing profile | The rule list deciding where traffic goes; not a server, just rules |
| Exit | Where a connection leaves: Proxy, Second config, Direct, WARP or Block |
| Inbound | A local door into the core, by default `127.0.0.1:2080`, that other programs can use as a proxy |
| Core | sing-box or Xray, the engine running your profiles |

Screenshots show the desktop app in its dark theme. Interface labels are quoted in English exactly as the app shows them, in both languages of this documentation, so what you read here matches what you click there.

## Next {#next}

Follow the pages in order; each one ends where the next begins.

1. [Install RebConnect](@/get_started/installation.md) — download, install, first launch.
2. [Quick start: add a config and connect](@/get_started/configuration.md) — paste a subscription, test, connect.
3. [The window](@/get_started/interface.md) — what every part of the screen means.
4. [Subscriptions](@/guides/subscriptions.md) and [Routing](@/guides/routing.md) — the two ideas that run the whole app, in depth.

<div class="verify">

**Check it worked:** you can say, in your own words, what a profile, a group and a routing profile are, and you know whether you will start with `System Proxy` or `Tun Mode`. If not, re-read the glossary above — everything after this page builds on those words.

</div>
