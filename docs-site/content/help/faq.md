+++
title = "FAQ"
description = "Answers to common questions about RebConnect."
weight = 10
toc = true
+++

## Is RebConnect free? {#free}

Yes. Open-source under GPL-3.0, no account, no analytics. You still need servers from a provider or your own; RebConnect is the client.

## Which panels and providers does it work with? {#panels}

Any that serve standard subscription or share links, including Rebecca. If a provider gives you a link for another app, paste it: wrapper links from Happ, Streisand, Hiddify and sing-box are recognised. Encrypted Happ links are the exception; only Happ can read those.

## Can two configs run at the same time? {#two-configs}

Yes, inside one core. A routing rule sends chosen sites, address ranges or apps through the second config while everything else uses the selected one. See [the recipe](@/guides/recipes.md#second-config).

## System Proxy or Tun Mode? {#which-mode}

System Proxy for browsers and everyday apps, no administrator rights. Tun Mode when games, terminal tools or DNS must be covered, or nothing may leak. Both together is fine. The comparison table is in [System Proxy and Tun mode](@/guides/proxy_modes.md#which).

## Why is there no ping test? {#no-ping}

A server can answer pings and fail every real request. The URL test measures an actual HTTP request through the profile, which is the path your traffic takes. Latency colours: green to 100 ms, amber to 300 ms, red above.

## Why did my HTTP proxy link become a subscription? {#http-link}

A bare `http(s)://` link pasted alone is treated as a subscription. HTTP proxy links import correctly inside a list of links or a file, or add the profile manually with type HTTP.

## Where did my configs go after an update? {#update-removed}

They did not vanish silently: the change report lists added, updated and deleted profiles. If the provider dropped a config, it is deleted on update unless `Keep working profiles` is on for the group. An empty or broken response never wipes the group.

## Does the subscription see my device? {#hwid}

Only if you enable HWID sending, globally or per group. It is off by default. Some panels require it for device limits; RebConnect offers it when a refusal is detected. See [Subscriptions](@/guides/subscriptions.md#request).

## Can I use it on a server or router? {#headless}

Yes: headless mode with API, `rebctl`, a web UI, Docker and systemd services. See [Headless, API and web UI](@/reference/headless.md).

## Why do files and links say RebConnect? {#rebconnect-names}

RebConnect is built on the RebConnect codebase, and operational names were kept for compatibility: `rebconnect://` links, `RebConnect` folders, `REBCONNECT_*` variables, `.thrbackup` backups. The interface and documentation say RebConnect; the plumbing says RebConnect. Both mean this program.

## How do I move to a new computer? {#move}

Create a backup, or upload to your WebDAV, then restore on the new machine. The file is not encrypted, so move it privately. Recipe: [Move to a new computer](@/guides/recipes.md#move).

## Which languages does the interface speak? {#languages}

English, فارسی, العربية, Русский and 简体中文, following your system by default. Change in `Basic Settings` → `General` → `Language`; restart to apply.

## How do I add a subscription? {#add-subscription}

Copy the link, then paste it anywhere in the window, or use `+` → `Add subscription`. A bare subscription link pasted alone becomes a group automatically. Then test the group before connecting. Walkthrough: [Quick start](@/get_started/configuration.md#add-subscription).

## How do I keep local sites direct? {#local-direct}

Use a ready-made routing profile for your country, or add the sites to the Direct quick list. Domestic sites then skip the proxy and stay fast, everything else is proxied. Recipe: [Local sites direct](@/guides/recipes.md#local-direct).

## How do I block ads? {#block-ads}

Turn on `Block ads` in the Routing page options, or add ad domains to the Block quick list in your routing profile. Blocked traffic never leaves the computer at all. See [Routing](@/guides/routing.md#options).

## Can I share the connection with my phone? {#share-phone}

Yes. Allow other devices in Settings, then point the phone at your computer's address and port `2080` as a manual proxy. The computer must stay on and connected. Recipe: [Share with a phone or console](@/guides/recipes.md#share).

## How do I always get the fastest config? {#fastest}

Make an Auto Selector over the group. It tests members, keeps the best ready, and switches when one fails, so you stop re-testing by hand. See [Auto Selector](@/guides/profiles.md#auto-selector) and the [recipe](@/guides/recipes.md#always-fastest).

## Is WARP a free server I can use alone? {#warp-free}

WARP is Cloudflare's free WireGuard/MASQUE service. In RebConnect it works as an exit chained after your selected config, or as a WARP profile you generate. It changes where traffic appears to come from; it is not a substitute for a provider when you need specific countries. See [DNS and WARP](@/guides/dns_warp.md#warp).

## Why does the exit country differ from the config name? {#exit-country}

The name is a label the provider typed. The Exit IP test measures the real exit, and its flag replaces the name's flag in the list. Trust the test, and rename or filter by tested country if names mislead. See [Profiles and testing](@/guides/profiles.md#testing).

## A service still blocks me. What now? {#service-blocked}

Run the service check to see which services accept the exit, then try another config or country. Some services reject datacenter and Cloudflare addresses regardless of country; a Bypass WARP rule or a different provider exit is the fix, not a setting. Recipe: [Find a config that works for a service](@/guides/recipes.md#service-ready).

## Does the speed test use my traffic quota? {#speed-traffic}

Yes, it downloads and uploads real data through the profile, so it counts against provider quotas. The URL test is tiny by comparison. Use speed tests on a few finalists, not the whole group daily.

## Why are there duplicate configs? {#duplicates}

Plain import does not deduplicate, and providers sometimes send the same server twice. Group menu → `Clean up` → remove duplicates, unavailable or invalid profiles. See [Profiles](@/guides/profiles.md#menu).

## Can I have several subscriptions? {#several-subs}

Yes, each becomes its own group with its own update schedule, filters and routing profile. One group holds one subscription URL; add a second group for a second URL. See [Subscriptions](@/guides/subscriptions.md).

## Why did my routing change for one group only? {#per-group-routing}

A group can carry its own routing profile, and it wins over the global one while that group's profile runs. Check the group's edit dialog if rules seem to change when you switch groups. See [Routing](@/guides/routing.md#per-group).

## What is the OTP Manager for? {#otp}

It is a built-in authenticator for TOTP/HOTP codes, so work VPNs that ask for a one-time code can fill it from the profile instead of your phone. Entries live in the same database and travel in backups — which is one more reason backups are sensitive. See [OTP and backup](@/guides/otp_backup.md#otp).

## Is my backup encrypted? {#backup-encrypted}

No. `.thrbackup` files contain credentials and OTP secrets in readable form and there is no backup password. Encrypt the file yourself before shared or cloud storage. See [Data, ports and privacy](@/reference/trust.md#backups).

## Why does closing the window not quit? {#close-tray}

By default the window hides to the tray so the connection keeps running. Quit from the tray menu, or disable the tray in `Basic Settings` → `General` if you want close to mean quit. See [Interface](@/get_started/interface.md#tray).

## How do I start RebConnect with the system? {#start-system}

Turn on `Start with system` in Settings, and `Remember last profile` if it should reconnect by itself. Together they restore the profile and mode after a reboot. See [Startup](@/guides/startup.md).

## Can I import a file or QR code instead of a link? {#import-file}

Yes: `+` → `Import from file` accepts link lists, sing-box/Xray JSON, Clash YAML, WireGuard and OpenVPN files and QR images; `Scan QR code` reads codes from your screen. See [Profiles](@/guides/profiles.md#adding).

## What is a proxy chain? {#chain}

An ordered list of hops: traffic enters the first profile, exits through the next, and so on. It trades speed for a path no single server sees whole. Most users never need one; a second-config routing rule covers the common case. See [Proxy chains](@/guides/profiles.md#chains).

## How do I update RebConnect itself? {#update-app}

`Settings` → `About` → `Check for updates` checks GitHub releases. Download only from the official repository; a proxy client from an unknown mirror is a real risk. See [Downloads](@/get_started/downloads.md#verify).

## Where are my files, and can I delete them? {#files}

In the data folder (`Settings` → `Tools` → `Open config folder`): `rebconnect.db` is everything important, `rebconnect_stats.db` is only traffic history. Deleting the folder resets the app completely, credentials included. See [Data, ports and privacy](@/reference/trust.md#on-device).
