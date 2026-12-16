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

Requests send a `User-Agent` of `RebConnect/<version>` unless the user overrides it. Fetching is a single GET of one URL; there are no multiple-URL subscriptions.

### One complete response, line by line {#example-response}

This is the shape of a good answer. Values are placeholders; the header names and formats are the contract.

```http
HTTP/1.1 200 OK
Content-Type: text/plain; charset=utf-8
Subscription-UserInfo: upload=1073741824; download=5368709120; total=107374182400; expire=1798761600
profile-update-interval: 12
Profile-Title: Example Provider
Profile-Web-Page-Url: https://panel.example.com/account
Support-Url: https://panel.example.com/support
Announce: Maintenance on Sunday 02:00 UTC; expect short drops.
subscription-refill-date: 1798761600
Content-Disposition: attachment; filename="example-provider.txt"

vless://<uuid>@de1.example.com:443?security=reality&sni=<site>&pbk=<public-key>&sid=<short-id>#Germany-1
trojan://<password>@nl1.example.com:443?sni=nl1.example.com#Netherlands-1
```

| Line | What the user sees, and what to get right |
| --- | --- |
| `Subscription-UserInfo` | The traffic bar. `upload` and `download` are bytes used, `total` is the quota in bytes (omit or use `0` for unlimited), `expire` is a Unix timestamp. Wrong units are the classic bug: if your bar shows petabytes, you sent kilobytes. |
| `profile-update-interval` | Hours between automatic updates, honoured when the user enables server intervals. `12` means twice a day; do not send minutes. |
| `Profile-Title` | The group name. Keep it short and stable; renaming it every update does not rename the user's group, it just looks broken in reports. |
| `Profile-Web-Page-Url` / `Support-Url` | The portal and support buttons on the subscription card. Use pages that work without the proxy, since users open them when the proxy is down. |
| `Announce` | Shown in the details dialog with a red dot until read. One short line; it is not a changelog. Remove it when the event passes, or users learn to ignore the dot. |
| `subscription-refill-date` | When traffic resets, as a Unix timestamp. Only send it if you really reset on that date. |
| `Content-Disposition` | Fallback group name when there is no `Profile-Title`. Harmless to send both. |
| Body lines | One share link per line, or the whole list base64-encoded. Keep a stable order: your order becomes the user's group order. |

Two response shapes to avoid: an HTML login or expired-account page with status 200 (RebConnect refuses it and leaves the group unchanged, so the user sees "nothing updated" with no explanation from you), and an empty body for a suspended account (same refusal). If the account is expired, still return the headers with `expire` in the past and an `Announce` saying so; the user then sees exactly what happened.

## Deep links {#deep-links}

Offer these from your user panel. The scheme is `rebconnect://`, exactly; there is no `rebconnect://` scheme.

| Link | Behaviour |
| --- | --- |
| `rebconnect://add/<base64 JSON>` | Import one profile into the Default group, no confirmation |
| `rebconnect://addsub/<url or base64#name>` | Ask, then add the subscription with auto-update on |
| `rebconnect://route/<base64>` | Ask, then import a routing profile |
| `rebconnect://remoteroute/…` | Ask, then add remote routing profiles and fetch them |

In your panel, the buttons look like this. The subscription URL is percent-encoded or base64-carried depending on the form; test the exact link you ship by clicking it with RebConnect installed:

```text
rebconnect://addsub/https%3A%2F%2Fpanel.example.com%2Fsub%2F<token>#Example%20Provider
rebconnect://add/<base64-json-of-one-profile>
rebconnect://route/<base64-routing-profile>
```

`addsub` asks the user first and enables auto-update, so it is safe as a one-click button. `add` imports silently into the Default group, which suits a "send this one config to the app" action but is a poor substitute for a subscription. Never put a raw subscription token in a link you log or share publicly; the deep link carries the same secret as the subscription URL itself.

Wrapper links in Happ, Streisand, Hiddify and sing-box styles are also recognised when pasted, dropped, scanned or imported from a file, and become subscription offers. Encrypted `happ://crypt…` and `v2raytun://crypt…` links are refused, because only those apps hold the keys.

## Delivering routing {#routing-delivery}

Two channels: the `routing` header, or a `<scheme>://routing/…` line in the body. Happ-format routing (`GlobalProxy`, direct/proxy/block sites and IPs, `RouteOrder`) and `rebconnect://route/…` are both accepted. DNS settings inside delivered routing are ignored; the user's DNS stays theirs.

Delivery only applies when the user enables `Use the subscription's routing profile` for the group. The imported profile is group-owned, refreshed in place on every update, auto-selected for the group, and deleted with it. Sanitisation strips anything that would reach outside routing.

## HWID {#hwid}

When the user enables HWID sending, requests carry `x-hwid`, `x-device-os`, `x-ver-os` and `x-device-model`. It is off by default, per-group overridable, and the values can be customised. If your panel refuses an update for missing HWID, RebConnect detects the refusal, leaves the group unchanged, and offers the user one click to send HWID for that subscription. Design refusal responses to be recognisable, and expect some users to decline: HWID identifies their device to you.

## What users see on update {#update-behaviour}

Profiles reconcile by content, identity, then name; your ordering becomes the group order; pins and user-added auto selectors survive. A manual update shows added/updated/deleted; automatic updates log the same. An empty, HTML or all-filtered response leaves the group untouched and tells the user why, so an expired account page will not wipe their configs, but it also will not update them. Serve a clear announcement instead.

## Walking the checklist {#checklist-walkthrough}

Before announcing support, test your own panel the way a user would:

1. Install RebConnect, click your `rebconnect://addsub/…` button, and confirm the prompt names your service.
2. Open the group: traffic bar, expiry badge, portal and support buttons, and your announcement with its red dot should all be present.
3. Run the URL test on the group, connect to one config, and confirm the exit country matches the config name.
4. Change one config on the panel (rename it, or rotate its port), update manually, and read the change report. It should list exactly that change.
5. Expire the test account and update again. The group must explain itself — expired badge, announcement — not silently freeze.
6. If you deliver routing, enable `Use the subscription's routing profile` for the group and check a domestic site goes direct while a foreign one is proxied, using Route lookup.
7. If you enforce HWID, update once with HWID off and confirm the refusal is recognised and offered as one click, not a generic failure.

## Provider checklist {#checklist}

- Traffic, total and expiry in `Subscription-UserInfo`.
- A title, portal URL and support URL.
- An announcement when something changes; users get a red dot until they read it.
- A sane `profile-update-interval`.
- Routing delivered in the header if you want domestic-direct defaults, knowing users opt in per group.
- A one-click `rebconnect://addsub/…` button in your panel, next to the raw link.
- HWID only if you enforce device limits, with a recognisable refusal.

<div class="mistakes">

**Common provider mistakes:**

- Sending `Subscription-UserInfo` in megabytes or kilobytes. The contract is bytes; the traffic bar exposes the error immediately.
- `profile-update-interval` in minutes, causing clients that respect it to hammer your panel or update almost never.
- Returning an HTML page for expired or suspended accounts. Clients refuse it and users report "update does nothing" instead of "my account expired".
- Rotating every config's identity on each fetch (new UUIDs, new names, shuffled order), so every update looks like a full replacement and pins and test results are lost.
- Putting the only support link behind the proxy itself, so users who cannot connect cannot reach support.
- Enforcing HWID with a generic 403 page. Make the refusal recognisable so the client can offer the one-click fix.
- Expecting delivered routing to apply by itself. It is opt-in per group, and DNS inside it is ignored by design.

</div>
