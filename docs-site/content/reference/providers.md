+++
title = "For providers and panels"
description = "What RebConnect reads from a subscription, deep links you can offer users, routing delivery, and HWID behaviour."
weight = 30
toc = true
+++

RebConnect does not belong to any one panel. It is a standalone client, and it works with any panel that serves standard subscription links — [Rebecca](https://github.com/rebeccapanel/Rebecca) included. This page describes the arrangement from your side of the wire: what your panel should send so that your users see their traffic usage, expiry date, announcements, updates, and routing exactly as you intend.

## Subscription response {#response}

The body of a subscription response can take several forms: a list of share links, that same list encoded in base64, sing-box or Xray JSON, Clash/mihomo YAML, SIP008, TrustTunnel JSON, or WireGuard/OpenVPN files. Whichever form you choose, RebConnect looks for metadata in the response headers first; only if a value is missing there does it fall back to `#key: value` comments inside the body.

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

Unless the user has overridden it, every request identifies itself with a `User-Agent` of `RebConnect/<version>`. Fetching is deliberately simple: one GET request to one URL. There are no multiple-URL subscriptions, so the single URL you hand out has to carry everything.

> [!NOTE]
> A subscription is exactly one URL, fetched with a single GET. If your panel issues several links for one account, the user adds each one as its own subscription.

### One complete response, line by line {#example-response}

The example below shows the shape of a good response. The values are placeholders; the header names and their formats are the actual contract.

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
| `Subscription-UserInfo` | This drives the traffic bar. `upload` and `download` are the bytes already used, `total` is the quota in bytes (leave it out, or send `0`, for an unlimited plan), and `expire` is a Unix timestamp. Getting the units wrong is the classic mistake here: if the bar shows petabytes, you sent kilobytes. |
| `profile-update-interval` | The number of hours between automatic updates, honoured when the user has chosen to respect server intervals. `12` means twice a day — do not send minutes. |
| `Profile-Title` | This becomes the group name. Keep it short and stable. Changing it on every update does not rename the user's group; it only makes the result look broken when users report problems. |
| `Profile-Web-Page-Url` / `Support-Url` | These become the portal and support buttons on the subscription card. Point them at pages that work without the proxy, because users typically open them precisely when the proxy is down. |
| `Announce` | Shown in the details dialog, with a red dot that stays until the user reads it. Keep it to one short line; it is not a changelog. Remove it once the event has passed, or users will learn to ignore the dot. |
| `subscription-refill-date` | The moment traffic resets, as a Unix timestamp. Only send it if you really do reset traffic on that date. |
| `Content-Disposition` | Supplies a fallback group name when there is no `Profile-Title`. Sending both is harmless. |
| Body lines | One share link per line, or the whole list base64-encoded. Keep the order stable: the order you send becomes the order of the user's group. |

Two response shapes are worth avoiding. The first is an HTML login or expired-account page returned with status 200: RebConnect refuses it and leaves the group unchanged, so from the user's side it looks like "nothing updated", with no explanation from you. The second is an empty body for a suspended account, which is refused in the same way. If an account has expired, keep returning the headers — with `expire` in the past and an `Announce` that says so — and the user will see exactly what happened.

## Deep links {#deep-links}

Your user panel can offer one-click buttons built on deep links. The scheme is `rebconnect://`, exactly that.

| Link | Behaviour |
| --- | --- |
| `rebconnect://add/<base64 JSON>` | Import one profile into the **Default** group, no confirmation |
| `rebconnect://addsub/<url or base64#name>` | Ask, then add the subscription with auto-update on |
| `rebconnect://route/<base64>` | Ask, then import a routing profile |
| `rebconnect://remoteroute/…` | Ask, then add remote routing profiles and fetch them |

In a panel, the buttons behind those links look like this. Depending on the form, the subscription URL travels either percent-encoded or carried in base64; whichever you ship, test the exact link by clicking it with RebConnect installed:

```text
rebconnect://addsub/https%3A%2F%2Fpanel.example.com%2Fsub%2F<token>#Example%20Provider
rebconnect://add/<base64-json-of-one-profile>
rebconnect://route/<base64-routing-profile>
```

The two import links behave differently, and the difference matters. `addsub` asks the user first and switches auto-update on, which makes it safe as a one-click button. `add`, by contrast, imports silently into the **Default** group; that suits a "send this one config to the app" action, but it is a poor substitute for a subscription. One warning applies to both: never put a raw subscription token in a link you log or share publicly, because the deep link carries the same secret as the subscription URL itself.

Wrapper links in the Happ, Streisand, Hiddify, and sing-box styles are also recognised when a user pastes, drops, scans, or imports them from a file, and they turn into subscription offers. Encrypted `happ://crypt…` and `v2raytun://crypt…` links are refused, since only those apps hold the keys needed to open them.

## Delivering routing {#routing-delivery}

Routing can reach the client through two channels: the `routing` header, or a `<scheme>://routing/…` line in the body. Both Happ-format routing — `GlobalProxy`, direct/proxy/block sites and IPs, and `RouteOrder` — and `rebconnect://route/…` are accepted. DNS settings inside delivered routing are ignored; the user's DNS configuration stays theirs.

Delivery is not automatic. It only takes effect when the user enables **Use the subscription's routing profile** for the group. The imported profile belongs to that group: it is refreshed in place on every update, selected automatically for the group, and deleted together with it. Before any of that happens, sanitisation strips out anything that would reach beyond routing itself.

## HWID {#hwid}

HWID sending is off by default. When a user turns it on, requests carry `x-hwid`, `x-device-os`, `x-ver-os`, and `x-device-model`; the setting can be overridden per group, and the values themselves can be customised. If your panel refuses an update because HWID is missing, RebConnect recognises the refusal, leaves the group unchanged, and offers the user a single click to start sending HWID for that subscription. So design your refusal response to be recognisable — and expect some users to decline, because HWID identifies their device to you.

## What users see on update {#update-behaviour}

When a subscription updates, profiles are reconciled by content first, then identity, then name. Your ordering becomes the group's order, and things the user arranged themselves — pins and user-added auto selectors — survive the update. A manual update reports what was added, updated, and deleted; automatic updates write the same report to the log. If a response comes back empty, as HTML, or with everything filtered out, the group is left untouched and the user is told why. That protects an expired account's configs from being wiped by an error page, but it also means they will not update — so serve a clear announcement instead.

## Walking the checklist {#checklist-walkthrough}

Before you announce support, walk through your own panel the way a user would:

1. Install RebConnect, click your `rebconnect://addsub/…` button, and confirm the prompt names your service.
2. Open the group and check that everything is present: the traffic bar, the expiry badge, the portal and support buttons, and your announcement with its red dot.
3. Run the URL test on the group, connect to one config, and confirm the exit country matches the config's name.
4. Change one config on the panel — rename it, or rotate its port — then update manually and read the change report. It should list exactly that one change.
5. Expire the test account and update again. The group should explain itself, with an expired badge and an announcement, rather than silently freezing.
6. If you deliver routing, enable **Use the subscription's routing profile** for the group and use Route lookup to check that a domestic site goes direct while a foreign one is proxied.
7. If you enforce HWID, update once with HWID off and confirm the refusal is recognised and offered as a one-click fix, not reported as a generic failure.

## Provider checklist {#checklist}

- Traffic, total, and expiry in `Subscription-UserInfo`.
- A title, a portal URL, and a support URL.
- An announcement whenever something changes; users get a red dot until they read it.
- A sane `profile-update-interval`.
- Routing delivered in the header if you want domestic-direct defaults, knowing users opt in per group.
- A one-click `rebconnect://addsub/…` button in your panel, next to the raw link.
- HWID only if you enforce device limits, with a recognisable refusal.

<div class="mistakes">

**Common provider mistakes:**

- Sending `Subscription-UserInfo` in megabytes or kilobytes. The contract is bytes, and the traffic bar exposes the error immediately.
- Expressing `profile-update-interval` in minutes, which makes clients that respect it either hammer your panel or update almost never.
- Returning an HTML page for expired or suspended accounts. Clients refuse it, and users report "update does nothing" instead of "my account expired".
- Rotating every config's identity on each fetch — new UUIDs, new names, shuffled order — so every update looks like a full replacement and pins and test results are lost.
- Putting the only support link behind the proxy itself, so users who cannot connect cannot reach support either.
- Enforcing HWID with a generic 403 page. Make the refusal recognisable so the client can offer the one-click fix.
- Expecting delivered routing to apply by itself. It is opt-in per group, and the DNS inside it is ignored by design.

</div>
