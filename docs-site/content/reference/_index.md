+++
title = "Reference"
description = "Protocol fields, headless and API operation, provider integration, and what RebConnect stores and sends."
weight = 4
sort_by = "weight"
toc = true
+++

## In this section {#in-this-section}

Four pages collect the exact details you look up rather than learn step by step:

- [Protocols](@/reference/protocols.md) — every one of the 32 profile types, field by field as the editor shows them
- [Headless, API and web UI](@/reference/headless.md) — running with no window open and driving the program from scripts
- [For providers and panels](@/reference/providers.md) — how subscription metadata, deep links, delivered routing and HWID behave
- [Data, ports and privacy](@/reference/trust.md) — where files sit, which ports listen, what privileges are needed and what traffic leaves the machine

Task-oriented explanations live in the guides; come here when you need a precise name, value or default. The fastest route is **Ctrl+K**: type part of a field or setting name and jump directly to its entry.

## Which page do I need? {#which-page}

| I want to… | Go to |
| --- | --- |
| Make sense of a field in the profile editor, or write a config manually | [Protocols](@/reference/protocols.md) |
| Put RebConnect on a server or router, run it in Docker, or automate it | [Headless, API and web UI](@/reference/headless.md) |
| Run a panel and have traffic, expiry, announcements and routing presented correctly | [For providers and panels](@/reference/providers.md) |
| See which ports are open, where data is stored, or what is sent off the device | [Data, ports and privacy](@/reference/trust.md) |
| Get something done — add a subscription, route a site, share access with a phone | The guides, beginning with [Quick start](@/get_started/configuration.md) |
| Fix something that is not working | [Help](@/help/_index.md) |

## How to read these pages {#how-to-use}

Wording here follows the program itself, so what you read should line up with what is on your screen. A few conventions help:

1. Anything in `code style` is literal — a field name, a filename, a port or a command — and should be typed character for character, capitals included.
2. Names follow the current branding throughout: the binary and folders say RebConnect, links use `rebconnect://`, and variables begin with `REBCONNECT_*`. **Throne** is only the former name — you may still meet it in an old data folder, which is copied or renamed on first start, and in the `.thrbackup` backup extension. Wherever that distinction could trip you up, the page says so.
3. Unfamiliar vocabulary — profile, group, routing profile, exit — is defined in a single line each in the glossary on the [overview](@/get_started/_index.md#glossary).
