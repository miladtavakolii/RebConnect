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

Yes: headless mode with API, `thronectl`, a web UI, Docker and systemd services. See [Headless, API and web UI](@/reference/headless.md).

## Why do files and links say Throne? {#throne-names}

RebConnect is built on the Throne codebase, and operational names were kept for compatibility: `throne://` links, `Throne` folders, `THRONE_*` variables, `.thrbackup` backups. The interface and documentation say RebConnect; the plumbing says Throne. Both mean this program.

## How do I move to a new computer? {#move}

Create a backup, or upload to your WebDAV, then restore on the new machine. The file is not encrypted, so move it privately. Recipe: [Move to a new computer](@/guides/recipes.md#move).

## Which languages does the interface speak? {#languages}

English, فارسی, العربية, Русский and 简体中文, following your system by default. Change in `Basic Settings` → `General` → `Language`; restart to apply.
