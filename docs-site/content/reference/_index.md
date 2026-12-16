+++
title = "Reference"
description = "Protocol fields, headless and API operation, provider integration, and what RebConnect stores and sends."
weight = 4
sort_by = "weight"
toc = true
+++

## In this section {#in-this-section}

- [Protocols](@/reference/protocols.md) — all 32 profile types and their editor fields
- [Headless, API and web UI](@/reference/headless.md) — run without a window, control by script
- [For providers and panels](@/reference/providers.md) — subscription metadata, deep links, routing delivery, HWID
- [Data, ports and privacy](@/reference/trust.md) — files, ports, privileges, and what leaves your device

Guides explain tasks; this section is for looking things up. Press **Ctrl+K** and type a field or setting name to jump straight to it.

## Which page do I need? {#which-page}

| I want to… | Go to |
| --- | --- |
| Understand a field in the profile editor, or type a config by hand | [Protocols](@/reference/protocols.md) |
| Run RebConnect on a server, router or in Docker, or control it from a script | [Headless, API and web UI](@/reference/headless.md) |
| I run a panel and want traffic, expiry, announcements and routing to show correctly | [For providers and panels](@/reference/providers.md) |
| Check which ports are open, where files live, or what leaves my device | [Data, ports and privacy](@/reference/trust.md) |
| Actually do a task: add a subscription, route a site, share to a phone | The guides, starting from [Quick start](@/get_started/configuration.md) |
| Something is broken | [Help](@/help/_index.md) |

## How to read these pages {#how-to-use}

Reference pages name things exactly as the program does, so you can match them against your screen. Three habits make them easier:

1. Words in `code style` are literal: a field name, a file, a port, a command. Type them exactly, including capital letters.
2. Names that say **RebConnect** are not a mistake. The window says RebConnect, but the binary, folders, `rebconnect://` links and `REBCONNECT_*` variables kept their old names. Each page flags where that matters.
3. If a term is new — profile, group, routing profile, exit — the glossary on the [overview](@/get_started/_index.md#glossary) defines it in one line.
