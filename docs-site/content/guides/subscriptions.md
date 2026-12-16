+++
title = "Subscriptions"
description = "Add a subscription, keep it updated, filter its configs, and read traffic, expiry and announcements."
weight = 10
toc = true
+++

A subscription is a link your provider gives you. Behind that link is a list of configs, and the provider can change that list whenever servers are added, moved or retired. RebConnect stores the link as a **group** and refreshes the group from the link, so you always have the provider's current servers without copying anything by hand.

Think of it this way: a single config link is one server, frozen in time. A subscription is the whole menu, kept up to date. If you were given a long link that starts with `http://` or `https://` and no individual server details, it is almost certainly a subscription.

<figure class="shot">
  <img src="../../images/screens/subscriptions.webp" alt="The Subscriptions page" loading="lazy">
  <figcaption>Subscriptions: every group with its type, config count, update state and usage.</figcaption>
</figure>

## Add a subscription {#add}

There are four ways in, and they all end in the same place: a new group on Home and on the Subscriptions page. Use whichever matches how the provider handed you the link.

<figure class="shot">
  <img src="../../images/screens/subscriptions-annotated.webp" alt="The Subscriptions page, numbered" loading="lazy">
  <figcaption>The Subscriptions page, numbered</figcaption>
</figure>

1. **Groups**: every group with its type and config count; pencil edits, the dots menu holds update and delete.
2. **Subscription settings**: update interval, request options and notifications for all subscription groups.
3. **Update all / + Add**: refresh every subscription now, or add a subscription or an empty group.
### From the Subscriptions page {#add-page}

1. Open `Subscriptions` in the sidebar.
2. Click `Add`, then `Subscription (from a link)`.
3. Paste the link exactly as the provider gave it, with nothing before or after it.
4. Confirm. RebConnect fetches the link immediately.

<figure class="shot">
  <img src="../../images/screens/add-subscription.webp" alt="Adding a subscription group" loading="lazy">
  <figcaption>Edit Group for a new subscription: name it, paste the link into URL, then Apply.</figcaption>
</figure>

1. **Name**: your label for the group; the provider title can replace it after the first update.
2. **Type / Front Proxy / Landing Proxy / Routing Profile**: group kind, optional chain proxies, and a routing profile pinned to this group.
3. **URL**: paste the subscription link exactly as given; this is the only required field besides a name.
4. **Options**: skip automatic update, use the subscription's routing profile, hide the card, or update when the app starts.
**What you should see:** a new row on the Subscriptions page marked `Subscription`, with a config count greater than zero and a fresh updated time. Click the row and Home shows the configs inside the group.

**If the count is zero or an error appears:** the link was probably copied with a missing character, or it needs HWID (see [Advanced group settings](#advanced)). Copy it again from the provider panel rather than retyping it, and check the report RebConnect shows — it says what came back instead of configs.

### From Home {#add-home}

1. On `Home`, click the `+` button in the header.
2. Choose `Add subscription`.
3. Paste the link and confirm.

This is the same dialog as above; it is just closer when you are already looking at your configs.

### By pasting the link {#add-paste}

1. Copy the subscription link.
2. In RebConnect, press **Ctrl+V** anywhere on Home.

A bare `http(s)://` link is treated as a subscription and added without asking. **What you should see:** the new group appears in the list straight away. This is the fastest way when a provider sends the link in a chat or email.

> [!WARNING]
> Because a bare link is a subscription, a lone `http://user:pass@host:port` proxy link pasted by itself becomes a subscription group, not a profile. HTTP proxy links import correctly inside a list of links or a file. See [Profiles and testing](@/guides/profiles.md#adding).

### From a provider button or QR code {#add-deep-link}

Many panels have a button like "Add to app". If it opens a `rebconnect://addsub/…` link, RebConnect asks before adding, with `Auto update` already switched on — just confirm. A QR code works too: `+` → `Scan QR code` (**Ctrl+Shift+Q**) hides the window for a moment, captures every screen, and imports each QR code it finds; a subscription QR becomes a subscription group. QR codes saved as image files import through `Import from file` or drag-and-drop.

The group is named from the link host, or from the name the provider sends. You can rename it later in the group editor; renaming never breaks the link. A group has exactly one subscription URL — for a second provider, add a second group, and the two update independently.

<div class="mistakes">

**Common mistakes**

- Pasting the provider's **web page** address instead of the subscription link. The subscription link usually contains a long random token; the panel page does not.
- Trimming the link because it "looks too long". The token at the end is your account; the whole link must stay intact.
- Adding the same subscription twice and then wondering which copy is current. Update the existing group instead of re-adding it.

</div>

## The subscriptions page {#page}

Each row shows the group name, whether it is a `Local group` or a `Subscription`, the config count, when it was last updated, traffic used, expiry, and whether auto-update is off. Click a row to see its configs on Home. The buttons update now, edit the group, or open `More` for copying the link, showing configs and deleting.

`Update all` at the top refreshes every subscription group at once — useful after your network was down or you changed providers. `Subscription settings` opens the global update and request options in Basic Settings.

<figure class="shot">
  <img src="../../images/screens/subscriptions-groups.webp" alt="Group rows with update, edit and more buttons" loading="lazy">
  <figcaption>Group rows: update, edit, and more actions per group.</figcaption>
</figure>

## Updating {#updating}

Update one group with its refresh icon on Home, `Update now` here, or **Ctrl+U**. After a manual update, a window lists what changed: profiles added, updated and deleted. Automatic updates write the same report to the log instead of interrupting you.

<div class="example">

**Example — reading a change report.** Yesterday your group had 40 configs. Today the provider retired two servers and added three. After `Update now`, the report says roughly: 3 added, 1 updated, 2 deleted. "Updated" means a server you already had changed something — a new address or port — and RebConnect edited your existing profile in place, so its pin, test results and traffic counters stayed attached to it. Nothing you arranged by hand was thrown away.

</div>

That preservation is deliberate. RebConnect matches profiles by content, then identity, then name, so test results, pins and the running profile survive an update. The order the provider sends becomes the group order, with pinned profiles kept on top. Auto Selectors you added to the group are never deleted by an update.

If an update returns nothing usable, or your filters would remove everything, the group is left exactly as it was and the report explains why. An expired or empty subscription never wipes your configs — the worst case is that you keep yesterday's list and read why.

### Automatic updates {#auto-update}

You do not have to remember to update. Global options live in `Basic Settings` → `Subscriptions`:

| Option | Default | Meaning |
| --- | --- | --- |
| Auto Update → Enable | Off | Refresh subscriptions on a schedule |
| Interval (minute) | 30 | How often; values under 30 are invalid |
| Use the update interval sent by the server | Off | Honour the provider's `profile-update-interval` |
| Clear profiles before updating | Off | Replace instead of reconcile; loses test results and pins |
| Show the changes window after a manual update | On | The added/updated/deleted report |
| Allow stopping the active profile | Off | Let an update stop the running profile if it disappeared |

A sensible starting point for most people: turn `Enable` on, leave the interval at 30 minutes, and leave everything else as it is. Your groups then stay current on their own, and you only open the Subscriptions page when something feels wrong.

Each group can override the interval, or opt out: in the group editor, `Skip automatic update` excludes it from the schedule (manual update and update-on-start still work), and `Update when the app starts` refreshes it a few seconds after launch. A group interval works even when the global schedule is off, which is handy for one provider that changes servers often while the rest stay quiet.

## Traffic, expiry and announcements {#card}

Above the config list, a subscription group shows a card. It answers the three questions people actually ask about a subscription: how much have I used, when does it end, and is it updating itself?

- **Traffic bar** — used and total, with a percentage; ∞ means the provider reports no limit.
- **Expiry badge** — the date the subscription ends. An expired subscription also turns the group name red, on Home and here.
- **Auto-update badge** — the interval and where it came from: your global setting, this group's own interval, or the provider's server interval.

Buttons open the details, the provider portal and support page, or hide the card (`Hide subscription card` in the group editor hides it for good, if you prefer a clean list).

The provider announcement is in the details dialog, not on the card. A red dot on the info button means you have not read it yet; opening the details marks it read. Providers use announcements for maintenance windows and server moves, so a red dot is worth one click before you start troubleshooting a "broken" server.

<div class="example">

**Example — is my subscription healthy?** The card shows 18.4 GB of 100 GB used, expiry three weeks away, auto-update every 30 minutes, and the Subscriptions page shows it updated four minutes ago. That subscription needs nothing from you. If instead the updated time is two days old and the name is red, the subscription has expired or the link stopped working — renew with the provider first, then press `Update now`.

</div>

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

Two of these deserve a plain explanation. `Front Proxy` and `Landing Proxy` wrap every config in the group: with a Front Proxy, traffic first hops through that profile and only then reaches the group's server; with a Landing Proxy, the group's server hands traffic to that profile for the final exit. Most people never need either — they are for chaining a whole provider behind, or in front of, one trusted config.

`Routing Profile` is more everyday: it lets one provider's configs use different routing rules from everything else, overriding the global choice on the Routing page.

### The subscription's own routing {#subscription-routing}

With `Use the subscription's routing profile` on, each update also imports routing the provider sends, in Happ format or as a `rebconnect://route/…` link. It is stored as a group-owned routing profile, selected for the group automatically, refreshed in place on every update, and deleted with the group. DNS settings inside it are ignored; your DNS stays yours.

## Advanced group settings {#advanced}

The `Advanced` button in the group editor opens per-group overrides. Anything left empty inherits the global setting, so you only fill in what makes this provider different.

### Request {#request}

| Option | Meaning |
| --- | --- |
| User Agent | Sent when fetching; empty uses the global value |
| TLS Version | `Auto`, `TLS 1.2` or `TLS 1.3`. TLS 1.2 often gets past blocks that fingerprint the handshake |
| HTTP Version | `Auto` or `HTTP/1.1` |
| Send HWID | Send device id, model and OS with the request |
| HWID / OS / OS Version / Device Model | Override the values sent |

**HWID, in plain words:** some panels sell one subscription for a limited number of devices — say, three. To count devices, the panel asks each app to send a device identifier (the HWID) with every update. If your panel works that way and RebConnect does not send one, the update is refused and the group is left unchanged; RebConnect then offers `Send HWID for this subscription`, and one click fixes it. The trade-off is privacy: HWID tells the provider which device is asking. Only enable it when the provider requires it, and expect that moving to a new computer may count as a new device until the provider resets the list.

If updates suddenly start returning a block page or a login wall, try `TLS Version` → `TLS 1.2` or `HTTP Version` → `HTTP/1.1` here before changing anything else; some networks fingerprint the default handshake.

### Filter {#filter}

Big subscriptions can carry hundreds of configs you will never use. Filters trim the group while the subscription is parsed, on every update, so the trimming survives provider changes. Exclusion wins over inclusion, and if the filters would remove everything, the group is left unchanged — a typo can never empty your group.

| Option | Meaning |
| --- | --- |
| Keep only matching | Keep profiles whose name matches this pattern, e.g. `HK\|Hong Kong` |
| Remove matching | Drop profiles whose name matches, e.g. `expire\|traffic` |
| Remove types | Drop whole protocols, e.g. every Shadowsocks |
| Countries | Keep only listed countries (`HK,JP`), or drop them (`!RU`); judged by exit-IP tests, unknown profiles are tested after the update |

<div class="example">

**Example — keep only nearby, fast countries.** Your provider lists 300 configs; you only ever use Germany and the Netherlands. In `Countries`, enter `DE,NL`. After the next update the group holds only configs whose tested exit is in those countries, and any brand-new config is exit-tested right after the update so it can be judged too. To do the opposite — everything except one country — enter `!RU`.

**Example — name patterns.** `Keep only matching` uses a regular expression over profile names. `Germany|Netherlands` keeps names containing either word; the `|` means "or". `Remove matching` with `expire|traffic|remaining` drops the fake "configs" some providers insert just to display your remaining traffic in other apps. Matching is not case-sensitive about the words you type, but the spelling must match what the provider puts in names — check one profile name first.

</div>

Start with one filter at a time and press `Update now` to see the result in the change report. If the group becomes much smaller than expected, the pattern matched less than you thought; loosen it and update again. Nothing is lost permanently, because the next update re-reads the full list from the provider.

### After each update {#after-update}

| Option | Meaning |
| --- | --- |
| Update Interval | This group's own schedule in minutes |
| Server Interval | Use or ignore the provider's interval for this group |
| Keep working profiles | Profiles that tested OK survive being dropped by the provider |
| Remove duplicate / insecure / invalid profiles | Clean the group after every update |
| Run URL test | Test everything after updating, optionally removing unavailable profiles and sorting by latency |

`Run URL test` after each update, with sorting by latency, is the closest thing to a self-maintaining group: new servers arrive, get tested, and the fastest floats to the top. Pair it with an [Auto Selector](@/guides/profiles.md#auto-selector) and you rarely need to look at the group at all.

## What a subscription can contain {#formats}

The body may be a share-link list, base64 of one, sing-box or Xray JSON, Clash/mihomo YAML, SIP008, a TrustTunnel subscription, WireGuard or OpenVPN files, or wrapper links from other apps. Metadata comes from response headers or `#key: value` comments: traffic and expiry, update interval, title, portal and support URLs, announcement, refill date and routing. Encrypted Happ and v2raytun links are refused with an explanation, because only those apps can read them.

If the fetch returns an HTML page instead of configs, the report says so and suggests changing the TLS version, HTTP version or User Agent; that is usually a block page or a login wall, and the group is left untouched.

## Check it worked {#check-it-worked}

<div class="verify">

**Check it worked:** the group card shows traffic and expiry (or ∞), the Subscriptions page shows a fresh updated time, and a manual update ends with the change report. A red dot on the info button is an unread provider announcement, not an error.

</div>
