+++
title = "Get Started"
description = "What RebConnect is, how traffic flows through it, and where to begin."
weight = 1
sort_by = "weight"
toc = true
+++

## What is RebConnect {#what-is-rebconnect}

**Goal of this page:** by the end of it you will know what RebConnect does, what it deliberately does not do, how a connection travels through it, and which words the rest of the documentation uses. No settings are changed here; this is the map you read before the first journey.

RebConnect is a free, open-source desktop proxy client for Windows, Linux and macOS, built with Qt. It is a fork of Throne, and it runs two proxy cores, [sing-box](https://github.com/SagerNet/sing-box) and [Xray-core](https://github.com/xtls/xray-core). A core is the engine underneath the window: it is the part that actually speaks the proxy protocols and moves your traffic. You choose servers and rules in the interface; the core carries them out.

In everyday terms, RebConnect sits between your programs and the network. When your browser, a game or a terminal tool opens a connection, RebConnect can take that connection and send it out through a server you have chosen, instead of letting it leave directly from your own network. The site at the other end then sees the server's address rather than yours, and a site that is blocked or painfully slow from your network may load normally through the server.

The servers themselves come from outside the app. A provider or a panel gives you either a single share link for one server, or a subscription link that returns a whole list of servers and can be refreshed later. RebConnect accepts links from any provider or panel, including [Rebecca](https://github.com/rebeccapanel/Rebecca), so you are not tied to one seller. You add the link once; after that, your job is only to pick a working server, decide how traffic reaches the app, and — when you want finer control — write routing rules that treat different sites and programs differently.

<figure class="shot">
  <img src="../images/screens/home.webp" alt="The RebConnect home screen" loading="lazy">
  <figcaption>Home: the connect card on top, your groups and configs below, status at the bottom of the sidebar.</figcaption>
</figure>

### What RebConnect is not {#what-it-is-not}

Knowing the boundaries saves the most common disappointments:

- **It is not a server or a subscription service.** RebConnect sells nothing and provides no servers of its own. Without a link from a provider, a panel, or a server you run yourself, there is nothing for it to connect to.
- **It needs no account.** There is no sign-up inside the app, and your configs are not uploaded anywhere by RebConnect itself. Your provider still knows the servers it gave you, of course, because they are theirs.
- **It is not a phone app.** This project is for desktop computers. The same subscription link will usually work in a mobile client, but that client is a different program, often the one your provider recommends.
- **It does not decide for you which server is "best" in the abstract.** It can measure your servers from your network and show the results; the final choice — fastest, a particular country, a particular provider — stays yours.

{% alert_info() %}
**Example:** your provider sends one subscription link. You paste it into RebConnect once, and a group appears containing, say, twenty configs in different countries. You run a test, see which configs answer quickly and which country each one exits from, select the fastest, switch on **Tun Mode**, and from that moment every program on the computer goes through that server — except anything your routing rules deliberately keep direct. The rest of this page explains each piece of that sentence.
{% end %}

## How traffic flows {#how-traffic-flows}

Everything you connect runs in **one core**. Even when two different servers are involved at the same time, there is no second process to start and babysit: one core holds the selected profile and the second config together, and routing decides which connections use which.

Picture a sorting office with a single clerk and a written instruction sheet. The model has four steps:

1. **A connection arrives.** One of your programs wants to reach a site or a service, and the connection is handed to RebConnect (the next subsection explains the two doors it can arrive through).
2. **The rules are read from top to bottom.** RebConnect compares the destination — the site name, the address range, or the program that asked — against your routing rules in order.
3. **The first matching rule chooses the exit.** Later rules are not consulted for that connection, which is why rule order matters.
4. **If nothing matches, the selected profile is used.** This is the normal, everyday case: most connections match no special rule and simply leave through the server you picked.

<figure class="shot">
  <img src="../images/diagrams/traffic-flow.webp" alt="Diagram: apps enter RebConnect, routing rules send traffic to proxy, second config, direct, WARP or block" loading="lazy">
  <figcaption>The five exits. Routing rules pick one for every connection; everything else uses the selected config.</figcaption>
</figure>

There are exactly five exits, and every connection leaves through one of them:

| Exit | Meaning | Typical use |
| --- | --- | --- |
| **Proxy** | Out through the profile you selected and started | The default for everything that matches no rule |
| **Second config** | Out through a different config, inside the same core | One site or program needs another country while the rest stay put |
| **Direct** | No proxy at all; out through your own network | Local sites that are fast at home but slow or blocked from abroad |
| **WARP** | First through the selected profile, then onward through Cloudflare WARP | A site rejects your server's address but accepts Cloudflare's |
| **Block** | The connection is refused and goes nowhere | Ads, trackers, or anything else you choose to list |

Two of these exits are easy to misunderstand. **Second config** is not a second copy of the app: both configs live in the same core, so a rule can send, for example, one program through a server in one country while everything else uses your main server in another. **WARP** is not a free standalone connection and it is not a way around your server: it is chained *after* the selected profile, so traffic travels through your chosen server first and only then enters WARP. If the selected profile is down, the WARP exit has nothing to chain from.

You do not need any of this on day one. The built-in **Default** routing profile contains no rules, so every connection takes the **Proxy** exit through your selected profile — exactly what most people want for their first connection. Routing earns its place later, the first time a local site crawls through a foreign server, or one service insists on a specific country. When that day comes, [Routing](@/guides/routing.md) explains the rules in depth, including ready-made profiles for China, Iran and Russia.

### Two ways traffic gets in {#two-ways-in}

Routing can only judge connections that actually reach RebConnect, and there are two doors in. They are independent switches, and both may be open at the same time:

- **System Proxy** tells the operating system: "programs that respect the system proxy setting should send their traffic to RebConnect." Browsers follow this instruction; some games and terminal tools ignore it completely. It needs no administrator rights, which makes it the gentlest first step and a good way to confirm that a config works at all.
- **Tun Mode** creates a virtual network adapter and takes over the whole computer's traffic: browsers, games, terminal tools, DNS lookups, everything. Because it changes how the machine routes traffic, it asks for administrator or root rights once.

This distinction explains the most confusing beginner symptom: "the proxy is on, but this one program still connects directly." Almost always, only **System Proxy** is on and that program ignores the system proxy. The fix is **Tun Mode**, not a different server. The full comparison, with a "which one for me" table, is in [System Proxy and Tun mode](@/guides/proxy_modes.md).

## The window {#window}

The window is organised around a sidebar with six pages: **Home**, **Routing**, **Subscriptions**, **Logs**, **Connections** and **Settings**. There is no top menu bar. Everything lives in these six pages, in right-click menus on the items themselves, and in the command palette, which you open with **Ctrl+K**. The command palette is worth remembering from the first minute: if you cannot find an option, press **Ctrl+K**, type part of its name, and jump straight to it instead of hunting through pages.

| Page | What it is for | When you open it |
| --- | --- | --- |
| **Home** | Connect and disconnect, switch **System Proxy** and **Tun Mode**, pick a config, test latency | Every day; this is the main screen |
| **Routing** | Routing profiles, per-config rules, ad blocking, WARP and the exit settings | When some sites should go direct, or through another config |
| **Subscriptions** | Subscription groups, updates, remaining traffic and expiry | When you add a subscription or check whether it is still valid |
| **Logs** | Core and app logs, the traffic graph and runtime statistics | When something does not work and you need evidence, not guesses |
| **Connections** | Live connections per program, with the rule each one matched | To see what a program is really doing right now |
| **Settings** | Appearance, network switches and every detailed option | Once at the start, then only rarely |

A useful habit: start on **Home**, and only leave it when you have a specific question. "Which rule did that connection match?" is a **Connections** question. "Why did the core refuse to start?" is a **Logs** question. "Is my subscription about to expire?" belongs to **Subscriptions**. The full tour, including the status area at the bottom of the sidebar and the tray menu, is in [The window](@/get_started/interface.md).

## What you need {#what-you-need}

Before installing, gather three things:

- **A way in:** a subscription link or a share link from your provider, or the details of a server you run yourself. This is the one item RebConnect cannot supply for you.
- **Permission, if you want the whole computer covered:** administrator rights on Windows, or root on Linux and macOS, asked for once, for **Tun Mode** and the kill switch. If you only ever use **System Proxy**, you never need them.
- **A few minutes:** installing is a single download, and the first connection is paste, test, connect.

Nothing else is required — no account, no sign-up, and no payment inside the app.

{% alert_warning() %}
**Common beginner mistakes:**

- **Expecting servers inside the app.** RebConnect is the client, not the service. A subscription or link from a provider or panel is still required.
- **Starting the core but opening no door.** If the status reads **Local proxy only**, the core is running but neither **System Proxy** nor **Tun Mode** is on, so your browser still goes direct. The core being alive is not the same as your traffic using it.
- **Judging a server by ping.** There is no separate ping test, and a ping would only measure the road to the server, not through it. **URL test** measures real latency through the profile, which is the number that predicts how pages will feel.
- **Treating WARP as a free extra server.** WARP is chained after the selected profile; it changes the final exit, but your traffic still passes through your chosen server first.
{% end %}

## Words we use {#glossary}

The app and this documentation share a small vocabulary. Learn these seven words and almost every page becomes easy to read:

| Word | Meaning here |
| --- | --- |
| **Profile** | One config: a server, a chain, or an auto selector. "Config" and "profile" mean the same thing |
| **Group** | A folder of profiles. A subscription is stored as a group that updates itself |
| **Subscription** | A link that returns a list of configs, kept as a group and refreshed on a schedule |
| **Routing profile** | The ordered rule list that decides where traffic goes. It is not a server, only rules |
| **Exit** | Where a connection leaves: **Proxy**, **Second config**, **Direct**, **WARP** or **Block** |
| **Inbound** | A local door into the core — by default `127.0.0.1:2080` — that other programs can use as a proxy address |
| **Core** | sing-box or Xray, the engine that runs your profiles |

Two naming notes prevent needless confusion later. First, interface labels are quoted in English, exactly as the app shows them and in bold, in both languages of this documentation, so the word you read here is the word you click there. Screenshots show the desktop app in its dark theme. Second, because RebConnect is a fork of Throne, the operational names match the app name: the process and core names RebConnect and RebCore, the `rebctl` command, `REBCONNECT_*` environment variables, `rebconnect://` links and the `rebconnect.db` database file. Earlier versions used the Throne name for these; the current names above are the ones the software actually uses, so the documentation uses them too.

## Next {#next}

Follow the pages in order; each one ends where the next begins.

1. [Install RebConnect](@/get_started/installation.md) — download it for your system, install it, and launch it for the first time.
2. [Quick start: add a config and connect](@/get_started/configuration.md) — paste a subscription, run **URL test**, and make your first connection.
3. [The window](@/get_started/interface.md) — a guided tour of every part of the screen.
4. [Subscriptions](@/guides/subscriptions.md) and [Routing](@/guides/routing.md) — the two ideas that run the whole app, explained in depth.

{% alert_info() %}
**Check it worked:** you can say, in your own words, what a profile, a group and a routing profile are; you can name the five exits; and you know whether you will start with **System Proxy** or **Tun Mode**. If any of those is fuzzy, re-read the glossary above — every following page builds on those words.
{% end %}
