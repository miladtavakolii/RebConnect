+++
title = "Routing"
description = "Choose which traffic goes through the proxy, send some traffic through another config, and use WARP."
weight = 10
toc = true
+++

A routing profile decides which traffic goes through the proxy, which goes direct and which is blocked. Open it from `Routing` in the sidebar.

## Routing profiles {#profiles}

The `Profiles` card lists your profiles. Click one to make it active. The pencil opens its rules, and `More` duplicates, shares or deletes it. `New` creates a profile from the rule list, raw JSON, a remote URL or the clipboard.

`Download a ready-made profile` offers profiles for China, Iran and Russia.

## Send traffic through another config {#other-configs}

Everything you connect runs in **one** core. You do not need a second core to use two configs at once.

The `Through other configs` card lets traffic that matches a rule leave through a different config than the one you selected. The rest keeps using the selected one.

1. Click `Send traffic through another config`.
2. Choose what to match: a domain with its sub-domains, an exact domain, part of a domain, an IP address or range, or an app name.
3. Type the value, for example `example.com`.
4. Choose the config the traffic should use, then click `OK`.

The rule appears in the card with a button to remove it. For example, with Tun mode on config X, `example.com` can leave through config Z while everything else leaves through X.

Limits:

- A config that uses an extra core, or a custom full config, cannot be a target.
- An Auto Selector profile cannot be a target.
- If a target config is deleted later, the configuration cannot be built until you remove or change the rule.
- The card cannot change a profile that is locked, raw JSON, updated from a URL or updated by a subscription. Duplicate it first.

## Options {#options}

- `Block ads` adds a block rule for ads.
- `Toggle WARP` routes through Cloudflare WARP.
- `Route lookup` shows which rule a host would match.
- `Update rule-sets` refreshes the rule-set files.
- `DNS, WARP and IP lists` opens the advanced window.

## Exit through {#exit}

`Selected profile` leaves through the config you picked on `Home`. `Cloudflare WARP` leaves through WARP instead.
