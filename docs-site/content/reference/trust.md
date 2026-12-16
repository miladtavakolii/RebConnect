+++
title = "Data, ports and privacy"
description = "What RebConnect stores, which ports it opens, when it asks for privileges, and what leaves your device."
weight = 40
toc = true
+++

A proxy client sees all your traffic and sometimes asks for administrator rights. This page states plainly what it stores, opens and sends, so you can check it against your own machine.

## On your device {#on-device}

Everything lives in the data folder: profiles, subscriptions, routing profiles, settings and OTP entries in `config/throne.db`, traffic history in `config/throne_stats.db`, icons, logs and temp files beside them. `Settings` → `Tools` → `Open config folder` opens it. Locations per platform are in [Headless, API and web UI](@/reference/headless.md#data-folders).

Operational names still say Throne: binaries `Throne` and `ThroneCore`, `thronectl`, `THRONE_*` variables, `throne://` links, `Throne` folders, `.thrbackup` backups. That is inherited naming, not a second program.

## Ports it opens {#ports}

| Port | Default | When |
| --- | --- | --- |
| `2080` | On, `127.0.0.1` | Local mixed SOCKS+HTTP inbound. LAN-wide only if you allow other devices |
| `5533` | Local | Built-in DNS server; shared with LAN only if you enable it |
| `9095` | Off in GUI, loopback headless | RebConnect API for scripts |
| Clash API / sing-box dashboard | Off | Only when you set a port in Integration Settings |
| `9096` | Headless web UI only | `thronectl web`, loopback by default |

Nothing listens on the network by default in the GUI. Each widening is a switch you flip: allow other devices, share DNS, enable the API on the LAN, or bind the web UI beyond loopback. Authorization for the proxy inbound and the API key exist for exactly those cases; use them.

## Privileges {#privileges}

The program runs as your normal user. Administrator or root rights are requested for the core only, for Tun mode and the kill switch, and granted once. `Disable privilege request` in `Basic Settings` → `Security` turns the asking off entirely, at the cost of those features. On Linux, ambient capabilities can replace root for headless, except the kill switch.

## What leaves your device {#what-leaves}

| Traffic | When |
| --- | --- |
| Subscription fetches | When you add or update, on your schedule; through the proxy only if you enable that |
| Update checks | When you check, against GitHub releases |
| Latency, exit-IP and service tests | When you run them, through the tested profile |
| Exit-country lookup | To the lookup service you chose, through the profile |
| HWID headers | Only if you enable HWID for a subscription |
| WARP registration | Only when you generate a WARP config, to Cloudflare |
| WebDAV backups | Only to the server you configured, when you upload |
| Geo asset and rule-set downloads | From the providers/mirrors in settings |

There is no account, no analytics and no traffic logging by the project. Your provider still sees whatever any proxy server sees; RebConnect cannot change that, and the kill switch plus routing decide what reaches them at all.

## Backups are not encrypted {#backups}

`.thrbackup` files contain server credentials and OTP secrets in readable form. There is no backup password. Encrypt the file yourself before shared storage, and treat WebDAV credentials as separate: they are never written into a backup.
