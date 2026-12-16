+++
title = "Guides"
description = "Task guides for every part of RebConnect, from subscriptions to backups."
weight = 2
sort_by = "weight"
toc = true
+++

## Start here {#start-here}

Two ideas run the whole app. A **subscription** is a group of configs that updates itself from a link. A **routing profile** decides where each connection goes. Learn those two and the rest is detail.

If you have not connected yet, do not start here: finish [Get Started](@/get_started/_index.md) and the [Quick Start](@/get_started/configuration.md) first, then come back. These guides assume you have at least one working config and know what the connect card does. After that, read in this order — each guide builds on the previous one, and you can stop as soon as your problem is solved:

1. [Subscriptions](@/guides/subscriptions.md) — add, update, filter and read the card. This is where your configs come from and how they stay fresh.
2. [Profiles and testing](@/guides/profiles.md) — add, import, test, share, auto-select. How to tell a good config from a dead one, and let the app keep the fastest.
3. [System Proxy and Tun mode](@/guides/proxy_modes.md) — how traffic gets in, and which door your programs need.
4. [Routing](@/guides/routing.md) — profiles, second configs, WARP, ad blocking. How some traffic goes direct or elsewhere while the rest is proxied.

### Pick by goal instead {#by-goal}

Most people arrive with a goal, not a reading plan. Find yours:

| You want to… | Read |
| --- | --- |
| Add a subscription and keep it updated | [Subscriptions](@/guides/subscriptions.md) |
| Find the fastest config, or check a service works | [Profiles and testing](@/guides/profiles.md) |
| Cover a game or terminal tool that ignores the proxy | [System Proxy and Tun mode](@/guides/proxy_modes.md) |
| Keep local sites direct, send one app elsewhere | [Routing](@/guides/routing.md), then [Recipes](@/guides/recipes.md) |
| Write your own rules, quick lists or raw JSON | [Routing rules](@/guides/routing_rules.md) |
| Fix DNS leaks or use WARP as an exit | [DNS, WARP and IP lists](@/guides/dns_warp.md) |
| Never leak when the tunnel drops | [Kill switch](@/guides/kill_switch.md) |
| See what a program is connecting to | [Connections, logs and traffic](@/guides/connections_logs.md) |
| Move everything to a new computer | [OTP and backup](@/guides/otp_backup.md) |
| Connect automatically when you log in | [Start with the system](@/guides/startup.md) |

<div class="example">

**Example journey:** you connect fine, but local banking sites are slow through the foreign server. That is a routing goal, so you open [Routing](@/guides/routing.md), pick the ready-made profile for your country, and local sites go direct while everything else stays proxied. A week later one streaming service wants a different country than the rest; the second-config recipe in [Recipes](@/guides/recipes.md) covers exactly that. You never needed the DNS or raw JSON guides — and that is normal.

</div>

## Go deeper {#go-deeper}

These are reference-depth guides. Open them when a specific question sends you there, not cover to cover:

- [Routing rules](@/guides/routing_rules.md) — quick lists, the rule editor, DNS tab, raw JSON, route lookup. For when the ready-made profiles are almost right.
- [DNS, WARP and IP lists](@/guides/dns_warp.md) — resolvers, FakeIP, WARP modes, endpoint finder. For DNS questions and WARP exits.
- [Settings](@/guides/settings.md) — every switch and field, explained. Or press **Ctrl+K** in the app and type the option's name.
- [Shortcuts and command palette](@/guides/shortcuts.md) — keyboard control, global hotkeys, rebinding.
- [Connections, logs and traffic](@/guides/connections_logs.md) — live connections per program, logs, traffic statistics. Your first stop when something misbehaves.
- [OTP and backup](@/guides/otp_backup.md) — the built-in authenticator, backups and WebDAV sync.
- [Kill switch](@/guides/kill_switch.md) and [Start with the system](@/guides/startup.md) — always-on protection and automatic connection.

### How the guides are written {#how-written}

Every guide follows the same shape, so you always know where to look: what the feature is and why you would use it, numbered steps with the exact button names, what you should see after each step, a worked example, the common mistakes, and a **Check it worked** box at the end. Interface labels are quoted in English exactly as the app shows them. If a step says click `URL test` and you cannot find it, right-click a config or group first — most actions live in right-click menus.

<div class="mistakes">

**Common guide-reading mistakes:**

- **Starting with raw JSON or DNS.** Almost nobody needs them. Subscriptions, testing and routing solve most real problems.
- **Changing five settings at once.** Change one thing, check it worked, then continue. Otherwise you cannot tell which change helped or hurt.
- **Skipping the verify box.** It takes ten seconds and catches the classic half-finished setup, like a profile running with no mode on.

</div>

<div class="verify">

**Check it worked:** you can name the one guide that matches your current goal from the table above. Start there; the rest of this section will still be here when the next goal shows up.

</div>
