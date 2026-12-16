+++
title = "For providers and panels"
description = "What RebConnect reads from a subscription, deep links you can offer users, routing delivery, and HWID behaviour."
weight = 30
toc = true
+++

RebConnect is a standalone client: it works with any panel that serves standard subscription links, including [Rebecca](https://github.com/rebeccapanel/Rebecca). This page is the contract from the provider side: what to send so users see traffic, expiry, announcements, updates and routing correctly.

## Subscription response {#response}

The body may be a share-link list, base64 of one, sing-box or Xray JSON, Clash/mihomo YAML, SIP008, TrustTunnel JSON, or WireGuard/OpenVPN files. Metadata is read from response headers first, then `#key: value` comments in the body.

| Metadata | Shown as |
| --- | --- |
| `Subscription-UserInfo` (upload/download/total/expire) | Traffic bar, used/total, expiry badge |
| `profile-update-interval` (hours) | Auto-update interval, when the user respects server intervals |
| `Profile-Title` | Group name |
| `Profile-Web-Page-Url` | Portal button |
| `Support-Url` | Support button |
| `Announce` | Announcement in the details dialog, red dot until read |
| `subscription-refill-date` | Traffic reset date |
| `routing` | Routing profile offered to the group |
| `Content-Disposition` filename | Fallback group name |

Requests send a `User-Agent` of `Throne/<version>` unless the user overrides it. Fetching is a single GET of one URL; there are no multiple-URL subscriptions.

## Deep links {#deep-links}

Offer these from your user panel. The scheme is `throne://`, exactly; there is no `rebconnect://` scheme.

| Link | Behaviour |
| --- | --- |
| `throne://add/<base64 JSON>` | Import one profile into the Default group, no confirmation |
| `throne://addsub/<url or base64#name>` | Ask, then add the subscription with auto-update on |
| `throne://route/<base64>` | Ask, then import a routing profile |
| `throne://remoteroute/…` | Ask, then add remote routing profiles and fetch them |

Wrapper links in Happ, Streisand, Hiddify and sing-box styles are also recognised when pasted, dropped, scanned or imported from a file, and become subscription offers. Encrypted `happ://crypt…` and `v2raytun://crypt…` links are refused, because only those apps hold the keys.

## Delivering routing {#routing-delivery}

Two channels: the `routing` header, or a `<scheme>://routing/…` line in the body. Happ-format routing (`GlobalProxy`, direct/proxy/block sites and IPs, `RouteOrder`) and `throne://route/…` are both accepted. DNS settings inside delivered routing are ignored; the user's DNS stays theirs.

Delivery only applies when the user enables `Use the subscription's routing profile` for the group. The imported profile is group-owned, refreshed in place on every update, auto-selected for the group, and deleted with it. Sanitisation strips anything that would reach outside routing.

## HWID {#hwid}

When the user enables HWID sending, requests carry `x-hwid`, `x-device-os`, `x-ver-os` and `x-device-model`. It is off by default, per-group overridable, and the values can be customised. If your panel refuses an update for missing HWID, RebConnect detects the refusal, leaves the group unchanged, and offers the user one click to send HWID for that subscription. Design refusal responses to be recognisable, and expect some users to decline: HWID identifies their device to you.

## What users see on update {#update-behaviour}

Profiles reconcile by content, identity, then name; your ordering becomes the group order; pins and user-added auto selectors survive. A manual update shows added/updated/deleted; automatic updates log the same. An empty, HTML or all-filtered response leaves the group untouched and tells the user why, so an expired account page will not wipe their configs, but it also will not update them. Serve a clear announcement instead.

## Provider checklist {#checklist}

- Traffic, total and expiry in `Subscription-UserInfo`.
- A title, portal URL and support URL.
- An announcement when something changes; users get a red dot until they read it.
- A sane `profile-update-interval`.
- Routing delivered in the header if you want domestic-direct defaults, knowing users opt in per group.
- A one-click `throne://addsub/…` button in your panel, next to the raw link.
- HWID only if you enforce device limits, with a recognisable refusal.
