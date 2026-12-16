+++
title = "Subscriptions"
description = "Add a subscription, keep it updated, filter its configs, and read traffic, expiry and announcements."
weight = 10
toc = true
+++

A subscription is a link that returns a list of configs. RebConnect stores it as a **group** and refreshes the group from the link, so when your provider changes servers you get the new list without touching anything.

<figure class="shot">
  <img src="../../images/screens/subscriptions.webp" alt="The Subscriptions page" loading="lazy">
  <figcaption>Subscriptions: every group with its type, config count, update state and usage.</figcaption>
</figure>

## Add a subscription {#add}

- `Subscriptions` → `Add` → `Subscription (from a link)`, paste the link, confirm.
- Or on `Home`, `+` → `Add subscription`.
- Or paste the link anywhere with **Ctrl+V**: a bare `http(s)://` link is treated as a subscription and added without asking.
- Or open a `throne://addsub/…` link from your provider; RebConnect asks first, with `Auto update` already on.

The group is named from the link host, or from the name the provider sends. A group has one subscription URL; for a second provider, add a second group.

> [!WARNING]
> Because a bare link is a subscription, a lone `http://user:pass@host:port` proxy link pasted by itself becomes a subscription group, not a profile. HTTP proxy links import correctly inside a list of links or a file.

## The subscriptions page {#page}

Each row shows the group name, whether it is a `Local group` or a `Subscription`, the config count, when it was last updated, traffic used, expiry, and whether auto-update is off. Click a row to see its configs on Home. The buttons update now, edit the group, or open `More` for copying the link, showing configs and deleting.

`Update all` at the top refreshes every subscription group at once. `Subscription settings` opens the global update and request options in Basic Settings.

<figure class="shot">
  <img src="../../images/screens/subscriptions-groups.webp" alt="Group rows with update, edit and more buttons" loading="lazy">
  <figcaption>Group rows: update, edit, and more actions per group.</figcaption>
</figure>

## Updating {#updating}

Update one group with its refresh icon on Home, `Update now` here, or **Ctrl+U**. After a manual update, a window lists what changed: profiles added, updated and deleted. Automatic updates write the same report to the log instead of interrupting you.

RebConnect matches profiles by content, then identity, then name, so test results, pins and the running profile survive an update. The order the provider sends becomes the group order, with pinned profiles kept on top. Auto Selectors you added to the group are never deleted by an update.

If an update returns nothing usable, or your filters would remove everything, the group is left exactly as it was and the report explains why. An expired or empty subscription never wipes your configs.

### Automatic updates {#auto-update}

Global options live in `Basic Settings` → `Subscriptions`:

| Option | Default | Meaning |
| --- | --- | --- |
| Auto Update → Enable | Off | Refresh subscriptions on a schedule |
| Interval (minute) | 30 | How often; values under 30 are invalid |
| Use the update interval sent by the server | Off | Honour the provider's `profile-update-interval` |
| Clear profiles before updating | Off | Replace instead of reconcile; loses test results and pins |
| Show the changes window after a manual update | On | The added/updated/deleted report |
| Allow stopping the active profile | Off | Let an update stop the running profile if it disappeared |

Each group can override the interval, or opt out: in the group editor, `Skip automatic update` excludes it from the schedule (manual update and update-on-start still work), and `Update when the app starts` refreshes it a few seconds after launch. A group interval works even when the global schedule is off.

## Traffic, expiry and announcements {#card}

Above the config list, a subscription group shows a card: a traffic bar with used and total (or ∞), an expiry badge, and the auto-update interval with its source. Buttons open the details, the provider portal and support page, or hide the card (`Hide subscription card` in the group editor hides it for good).

The provider announcement is in the details dialog, not on the card. A red dot on the info button means you have not read it yet; opening the details marks it read. An expired subscription turns the group name red.

## Group options {#group-options}

Right-click a group, or use `Edit` on the Subscriptions page. The editor is the same for local and subscription groups; the subscription section appears only for subscriptions. A group's type is fixed once created: a local group cannot become a subscription.

| Option | Meaning |
| --- | --- |
| Name | Group name |
| Front Proxy | Every profile in the group first hops through this profile |
| Landing Proxy | Every profile in the group exits through this profile |
| Routing Profile | A routing profile for this group's profiles, overriding the global one |
| Auto clear unavailable profiles | After a URL test, delete profiles that timed out |
| URL | The subscription link; `http`, `https` or `file` |
| Skip automatic update | Exclude from the schedule |
| Update when the app starts | Refresh shortly after launch |
| Use the subscription's routing profile | Import routing the provider ships with the subscription |
| Hide subscription card | Do not show the traffic/expiry card |
| Copy profile share links | Copy every profile as share links, or as deep links |

### The subscription's own routing {#subscription-routing}

With `Use the subscription's routing profile` on, each update also imports routing the provider sends, in Happ format or as a `throne://route/…` link. It is stored as a group-owned routing profile, selected for the group automatically, refreshed in place on every update, and deleted with the group. DNS settings inside it are ignored; your DNS stays yours.

## Advanced group settings {#advanced}

The `Advanced` button in the group editor opens per-group overrides. Anything left empty inherits the global setting.

### Request {#request}

| Option | Meaning |
| --- | --- |
| User Agent | Sent when fetching; empty uses the global value |
| TLS Version | `Auto`, `TLS 1.2` or `TLS 1.3`. TLS 1.2 often gets past blocks that fingerprint the handshake |
| HTTP Version | `Auto` or `HTTP/1.1` |
| Send HWID | Send device id, model and OS with the request |
| HWID / OS / OS Version / Device Model | Override the values sent |

Some panels limit how many devices may use one subscription and refuse the update until HWID is sent. When that happens RebConnect leaves the group unchanged and offers `Send HWID for this subscription`. HWID identifies your device to the provider; only enable it when the provider requires it.

### Filter {#filter}

Filters run while the subscription is parsed. Exclusion wins over inclusion, and if the filters would remove everything, the group is left unchanged.

| Option | Meaning |
| --- | --- |
| Keep only matching | Keep profiles whose name matches this pattern, e.g. `HK\|Hong Kong` |
| Remove matching | Drop profiles whose name matches, e.g. `expire\|traffic` |
| Remove types | Drop whole protocols, e.g. every Shadowsocks |
| Countries | Keep only listed countries (`HK,JP`), or drop them (`!RU`); judged by exit-IP tests, unknown profiles are tested after the update |

### After each update {#after-update}

| Option | Meaning |
| --- | --- |
| Update Interval | This group's own schedule in minutes |
| Server Interval | Use or ignore the provider's interval for this group |
| Keep working profiles | Profiles that tested OK survive being dropped by the provider |
| Remove duplicate / insecure / invalid profiles | Clean the group after every update |
| Run URL test | Test everything after updating, optionally removing unavailable profiles and sorting by latency |

## What a subscription can contain {#formats}

The body may be a share-link list, base64 of one, sing-box or Xray JSON, Clash/mihomo YAML, SIP008, a TrustTunnel subscription, WireGuard or OpenVPN files, or wrapper links from other apps. Metadata comes from response headers or `#key: value` comments: traffic and expiry, update interval, title, portal and support URLs, announcement, refill date and routing. Encrypted Happ and v2raytun links are refused with an explanation, because only those apps can read them.

If the fetch returns an HTML page instead of configs, the report says so and suggests changing the TLS version, HTTP version or User Agent; that is usually a block page or a login wall, and the group is left untouched.

## Check it worked {#check-it-worked}

<div class="verify"><p><b>Check it worked:</b> the group card shows traffic and expiry (or ∞), the Subscriptions page shows a fresh updated time, and a manual update ends with the change report. A red dot on the info button is an unread provider announcement, not an error.</p></div>
