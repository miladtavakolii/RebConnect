+++
title = "Data, ports and privacy"
description = "What RebConnect stores, which ports it opens, when it asks for privileges, and what leaves your device."
weight = 40
toc = true
+++

A proxy client sees all your traffic and sometimes asks for administrator rights. This page states plainly what it stores, opens and sends, so you can check it against your own machine.

## On your device {#on-device}

Everything lives in the data folder: profiles, subscriptions, routing profiles, settings and OTP entries in `config/rebconnect.db`, traffic history in `config/rebconnect_stats.db`, icons, logs and temp files beside them. `Settings` → `Tools` → `Open config folder` opens it. Locations per platform are in [Headless, API and web UI](@/reference/headless.md#data-folders).

Operational names still say RebConnect: binaries `RebConnect` and `RebCore`, `rebctl`, `REBCONNECT_*` variables, `rebconnect://` links, `RebConnect` folders, `.thrbackup` backups. That is inherited naming, not a second program.

### Walking the data folder {#data-walkthrough}

Open it from `Settings` → `Tools` → `Open config folder` and you will see roughly this:

```text
RebConnect/
  config/
    rebconnect.db          profiles, subscriptions, routing, settings, OTP entries
    rebconnect_stats.db    traffic history
    api.key            headless/API key, only when the API has run
    icons/             custom icons you chose
    logs/              session logs
    temp/              scratch files, safe to ignore
    tailscale/         Tailscale state, only if you use it
  (geo assets)        routing databases, in the data root
```

Three consequences follow. First, copying the whole folder copies your entire setup — including credentials and OTP secrets — so treat a copy like a backup. Second, deleting `rebconnect_stats.db` only loses traffic history, while deleting `rebconnect.db` loses everything that matters. Third, the portable build keeps this folder next to the program, so deleting the program folder deletes your data with it; take a backup first.

## Ports it opens {#ports}

| Port | Default | When |
| --- | --- | --- |
| `2080` | On, `127.0.0.1` | Local mixed SOCKS+HTTP inbound. LAN-wide only if you allow other devices |
| `5533` | Local | Built-in DNS server; shared with LAN only if you enable it |
| `9095` | Off in GUI, loopback headless | RebConnect API for scripts |
| Clash API / sing-box dashboard | Off | Only when you set a port in Integration Settings |
| `9096` | Headless web UI only | `rebctl web`, loopback by default |

Read the table as "who can reach it". `127.0.0.1` means only programs on this computer. That is the default for every port above, and it is why other devices on your Wi-Fi cannot use your proxy until you allow them. The moment a switch widens a port to the LAN, anyone on that network can try it — which is why proxy authorization and the API key exist, and why the web UI wants a password and TLS off-loopback.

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

### What leaves, scenario by scenario {#scenarios}

- **Browsing with System Proxy on.** Programs that follow the system proxy send their traffic to the selected config's server; programs that ignore it connect directly and your provider never sees them. Routing rules then split the proxied part between proxy, second config, direct, WARP and block.
- **Tun Mode with the kill switch on.** Everything leaves through RebConnect's routing decisions or not at all. If the tunnel drops, connections stop instead of falling back to your real address.
- **Updating a subscription.** One GET to the provider's URL, from your real address by default, carrying the `RebConnect/<version>` user agent and HWID headers only if you enabled them. Enable the through-proxy option if even that request should not reveal your address to the provider.
- **Testing configs.** URL, exit-IP and service tests go through the tested profile, so the test services see the exit address, not yours. The exit-country lookup asks the lookup service you chose, also through the profile.
- **Sharing to your phone.** With other devices allowed, the phone's traffic arrives at your computer first and then follows the same routing. Your computer must stay on and connected for the phone to work.

There is no account, no analytics and no traffic logging by the project. Your provider still sees whatever any proxy server sees; RebConnect cannot change that, and the kill switch plus routing decide what reaches them at all.

## Backups are not encrypted {#backups}

`.thrbackup` files contain server credentials and OTP secrets in readable form. There is no backup password. Encrypt the file yourself before shared storage, and treat WebDAV credentials as separate: they are never written into a backup.

## Check it on your own machine {#check-yourself}

You do not have to take this page on faith:

1. Open the config folder and confirm the files above are the ones present. No account file, no analytics cache.
2. With the GUI running and no sharing switches on, check listening ports (`ss -tlnp` on Linux, Activity Monitor or `netstat` elsewhere). The proxy inbound should be bound to `127.0.0.1`, not `0.0.0.0`.
3. Turn on `Allow other devices` and look again: the bind widens. Turn it off and it narrows back. That switch, and only that switch, made the change.
4. Run an exit-IP test and compare with a site that shows your address, once with a profile running and once stopped. The two addresses tell you exactly which path traffic took.

<div class="verify">

**Check it worked:** ports are loopback-bound by default, the data folder contains only the files described, and widening any switch is visible in the port list the moment you flip it.

</div>
