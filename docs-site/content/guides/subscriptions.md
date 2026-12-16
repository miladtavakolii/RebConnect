+++
title = "Subscriptions"
description = "Add a subscription, keep it updated, filter its configs, and read traffic, expiry and announcements."
weight = 10
toc = true
+++

Most providers do not hand you one server at a time. They hand you a single link — the subscription — and behind that link sits their current list of configs. When they add a server, move one, or retire one, the list behind the link changes; the link itself stays the same. RebConnect stores that link as a **group** and refreshes the group from the link, so the configs you see are the provider's current servers, with nothing copied by hand.

The difference matters. A single config link is one server, frozen at the moment it was copied: if that server moves, the link is simply dead. A subscription is the whole menu, kept up to date by the provider. So if what you were given is a long link starting with `http://` or `https://`, with no individual server details in it, it is almost certainly a subscription, and this page is how you add it, keep it fresh, trim it down, and read what it reports about your traffic and expiry.

<figure class="shot">
  <img src="../../images/screens/subscriptions.webp" alt="The Subscriptions page" loading="lazy">
  <figcaption>Subscriptions: every group with its type, config count, update state and usage.</figcaption>
</figure>

## Add a subscription {#add}

**Goal:** turn the link your provider gave you into a group in RebConnect. There are four ways in, and they all end in exactly the same place: a new group on Home and on the Subscriptions page, fetched from the link straight away. Pick the way that matches how the link reached you — from a panel you copy it from, from a chat message, or from a button or QR code.

<figure class="shot">
  <img src="../../images/screens/subscriptions-annotated.webp" alt="The Subscriptions page, numbered" loading="lazy">
  <figcaption>The Subscriptions page, numbered</figcaption>
</figure>

1. **Groups**: every group with its type and config count; pencil edits, the dots menu holds update and delete.
2. **Subscription settings**: update interval, request options and notifications for all subscription groups.
3. **Update all / + Add**: refresh every subscription now, or add a subscription or an empty group.

### From the Subscriptions page {#add-page}

This is the explicit route, and the one to use when you want to see the group's options as you create it:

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

**Verify:** a new row appears on the Subscriptions page marked `Subscription`, with a config count greater than zero and a fresh updated time. Click the row and Home shows the configs inside the group. If the count is zero or an error appears, the link was probably copied with a character missing, or the subscription needs HWID (see [Advanced group settings](#advanced)). Copy the link again from the provider panel rather than retyping it, and read the report RebConnect shows — it says what came back instead of configs, which usually tells you whether the link itself or the request is the problem.

### From Home {#add-home}

If you are already looking at your configs, you do not need to leave Home:

1. On `Home`, click the `+` button in the header.
2. Choose `Add subscription`.
3. Paste the link and confirm.

This opens the same dialog as the Subscriptions page route; it is simply closer to where you already are. The result is identical, and the same check applies: the new group should show a config count above zero.

### By pasting the link {#add-paste}

The fastest route when a provider sends the link in a chat or an email:

1. Copy the subscription link.
2. In RebConnect, press **Ctrl+V** anywhere on Home.

A bare `http(s)://` link is treated as a subscription and added without asking. **Verify:** the new group appears in the list straight away, already fetched.

> [!WARNING]
> Because a bare link is a subscription, a lone `http://user:pass@host:port` proxy link pasted by itself becomes a subscription group, not a profile. HTTP proxy links import correctly inside a list of links or a file. See [Profiles and testing](@/guides/profiles.md#adding).

### From a provider button or QR code {#add-deep-link}

Many provider panels have a button like "Add to app". If that button opens a `rebconnect://addsub/…` link, RebConnect asks before adding anything, with `Auto update` already switched on — you only confirm. A QR code works too, in two forms:

1. On screen: `+` → `Scan QR code` (**Ctrl+Shift+Q**) hides the window for a moment, captures every screen, and imports each QR code it finds. A subscription QR code becomes a subscription group.
2. In an image file: bring the file in through `Import from file`, or drag and drop it onto RebConnect.

Whichever route you used, the group is named from the link's host, or from the name the provider sends with the subscription. You can rename it later in the group editor; renaming never breaks the link, because the name is only your label. One group holds exactly one subscription URL. For a second provider, add a second group; the two then update independently, each on its own schedule and with its own options.

<div class="mistakes">

**Common mistakes**

- Pasting the provider's **web page** address instead of the subscription link. The subscription link usually contains a long random token; the panel page does not. If the address looks like a page you would log in to, it is the wrong one.
- Trimming the link because it "looks too long". The token at the end is your account; the whole link must stay intact, character for character.
- Adding the same subscription twice and then wondering which copy is current. RebConnect imports what you give it as given, so a second copy is just a second group. Update the existing group instead of re-adding it.

</div>

## The subscriptions page {#page}

**Goal:** see every group you have — subscription and local alike — and judge at a glance whether each subscription is current and healthy. Each row shows the group name, whether it is a `Local group` or a `Subscription`, the config count, when it was last updated, the traffic used, the expiry, and whether auto-update is off for that group.

To work with a row:

1. Click the row itself to see the group's configs on Home.
2. Use the row's buttons to update the group now or to edit it.
3. Open `More` for the less frequent actions: copying the link, showing the configs, and deleting the group.

Two controls sit above the rows. `Update all` refreshes every subscription group at once — the right move after your network was down for a while, or after you changed providers and want everything re-read in one go. `Subscription settings` opens the global update and request options in Basic Settings, the ones that apply to every subscription group unless a group overrides them.

**Example — reading the page.** You have two subscription groups. The first shows 42 configs, updated a few minutes ago, with traffic and expiry filled in: it is healthy and needs nothing. The second shows an updated time from two days ago. Nothing about its configs is necessarily broken — they are simply two days old — but it is the one to press update on, and if the update fails, the report will say why.

<figure class="shot">
  <img src="../../images/screens/subscriptions-groups.webp" alt="Group rows with update, edit and more buttons" loading="lazy">
  <figcaption>Group rows: update, edit, and more actions per group.</figcaption>
</figure>

## Updating {#updating}

**Goal:** replace the group's configs with the provider's current list, without losing anything you arranged yourself. To update one group, use its refresh icon on Home, `Update now` on the Subscriptions page, or **Ctrl+U**. After a manual update, a window lists what changed: profiles added, updated, and deleted. Automatic updates write the same report to the log instead of interrupting you, so the record exists either way; only the interruption differs.

<div class="example">

**Example — reading a change report.** Yesterday your group had 40 configs. Today the provider retired two servers and added three. After `Update now`, the report says roughly: 3 added, 1 updated, 2 deleted. "Updated" means a server you already had changed something — a new address or port — and RebConnect edited your existing profile in place, so its pin, test results, and traffic counters stayed attached to it. Nothing you arranged by hand was thrown away.

</div>

That preservation is deliberate, and it is how updating differs from deleting the group and adding it again. RebConnect matches the incoming profiles to your existing ones by content first, then identity, then name, so test results, pins, and the profile currently running survive an update. The order the provider sends becomes the group order, with pinned profiles kept on top. Auto Selectors you added to the group yourself are never deleted by an update, because they are yours, not the provider's.

Updating is also safe when it fails. If an update returns nothing usable, or your filters would remove everything, the group is left exactly as it was and the report explains why. An expired or empty subscription never wipes your configs: the worst case is that you keep yesterday's list and read the reason, then fix the cause — renew, correct the link, loosen a filter — and update again.

### Automatic updates {#auto-update}

You do not have to remember any of this. The global options live in `Basic Settings` → `Subscriptions`:

| Option | Default | Meaning |
| --- | --- | --- |
| Auto Update → Enable | Off | Refresh subscriptions on a schedule |
| Interval (minute) | 30 | How often; values under 30 are invalid |
| Use the update interval sent by the server | Off | Honour the provider's `profile-update-interval` |
| Clear profiles before updating | Off | Replace instead of reconcile; loses test results and pins |
| Show the changes window after a manual update | On | The added/updated/deleted report |
| Allow stopping the active profile | Off | Let an update stop the running profile if it disappeared |

To set it up:

1. Open `Basic Settings` → `Subscriptions`.
2. Turn `Enable` under Auto Update on.
3. Leave `Interval (minute)` at 30 unless you have a reason to change it, and leave everything else as it is.

That is a sensible starting point for most people: groups stay current on their own, and you only open the Subscriptions page when something feels wrong. Two options deserve a second look before you touch them. `Clear profiles before updating` throws away the careful matching described above and replaces the group wholesale, losing test results and pins — leave it off unless you specifically want a clean slate every time. `Use the update interval sent by the server` lets the provider's own `profile-update-interval` set the pace instead of your interval.

Each group can also override the schedule, or opt out of it entirely, in the group editor. `Skip automatic update` excludes the group from the schedule — manual update and update-on-start still work, so you stay in control of when it refreshes. `Update when the app starts` refreshes the group a few seconds after launch. And a group's own interval works even when the global schedule is off, which is handy for one provider that changes servers often while the rest stay quiet: give that group its interval, and leave the global schedule off.

**Verify:** after enabling auto-update, the group's updated time on the Subscriptions page advances on its own, roughly every interval, without you pressing anything.

## Traffic, expiry and announcements {#card}

**Goal:** answer the three questions people actually ask about a subscription — how much have I used, when does it end, and is it updating itself? Above the config list, a subscription group shows a card that answers all three:

- **Traffic bar** — used and total, with a percentage. ∞ means the provider reports no limit, not that something failed to load.
- **Expiry badge** — the date the subscription ends. An expired subscription also turns the group name red, on Home and on the Subscriptions page, so expiry is visible even when you are not looking at the card.
- **Auto-update badge** — the interval and where it came from: your global setting, this group's own interval, or the provider's server interval. If the badge surprises you, that origin is the first thing to check.

The card's buttons open the details, the provider portal, and the provider support page, or hide the card. If you prefer a clean list, `Hide subscription card` in the group editor hides it for good; the subscription itself keeps working exactly as before.

The provider announcement lives in the details dialog, not on the card. A red dot on the info button means you have not read it yet; opening the details marks it read. Providers use announcements for maintenance windows and server moves, so a red dot is worth one click before you start troubleshooting a "broken" server — the provider may already have told you it moved.

<div class="example">

**Example — is my subscription healthy?** The card shows 18.4 GB of 100 GB used, expiry three weeks away, auto-update every 30 minutes, and the Subscriptions page shows it updated four minutes ago. That subscription needs nothing from you. If instead the updated time is two days old and the name is red, the subscription has expired or the link stopped working: renew with the provider first, then press `Update now`.

</div>

## Group options {#group-options}

**Goal:** adjust how one group behaves — its name, what its traffic passes through, which routing it uses, and the subscription-specific switches. Right-click a group, or use `Edit` on the Subscriptions page. The editor is the same for local and subscription groups; the subscription section appears only for subscriptions. One thing cannot be changed after the fact: a group's type is fixed once created, so a local group cannot become a subscription. If you created the wrong kind, add a new group of the right kind instead.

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

Two of these deserve a plain explanation, because their names do not give them away. `Front Proxy` and `Landing Proxy` wrap every config in the group. With a Front Proxy, traffic first hops through that profile and only then reaches the group's server: the group sits behind the front profile. With a Landing Proxy, the group's server hands traffic to that profile for the final exit: the group sits in front of it. Most people never need either — they exist for chaining a whole provider behind, or in front of, one trusted config, rather than setting that up profile by profile.

`Routing Profile` is more everyday. It lets one provider's configs use different routing rules from everything else, overriding the global choice on the Routing page, so you do not have to switch routing back and forth depending on which provider you connected through.

### The subscription's own routing {#subscription-routing}

Some providers ship routing rules together with the subscription. With `Use the subscription's routing profile` switched on in the group editor, each update also imports that routing, whether it arrives in Happ format or as a `rebconnect://route/…` link. The imported routing is stored as a routing profile owned by the group, selected for the group automatically, refreshed in place on every update, and deleted together with the group — it never becomes a loose profile you have to tidy up yourself. One boundary is kept: DNS settings inside the provider's routing are ignored. Your DNS stays yours.

**Verify:** after an update with the option on, the group uses its own routing profile, and updating again refreshes that same profile rather than piling up copies.

## Advanced group settings {#advanced}

**Goal:** make one provider different from the rest — how its subscription is requested, which of its configs are kept, and what happens after each update — without changing the global settings for everyone else. The `Advanced` button in the group editor opens these per-group overrides. Anything left empty inherits the global setting, so the rule is simple: only fill in what makes this provider different, and leave the rest alone.

### Request {#request}

These options shape the request RebConnect sends when it fetches the subscription link:

| Option | Meaning |
| --- | --- |
| User Agent | Sent when fetching; empty uses the global value |
| TLS Version | `Auto`, `TLS 1.2` or `TLS 1.3`. TLS 1.2 often gets past blocks that fingerprint the handshake |
| HTTP Version | `Auto` or `HTTP/1.1` |
| Send HWID | Send device id, model and OS with the request |
| HWID / OS / OS Version / Device Model | Override the values sent |

**HWID, in plain words:** some panels sell one subscription for a limited number of devices — say, three. To count devices, the panel asks each app to send a device identifier, the HWID, with every update. If your panel works that way and RebConnect does not send one, the update is refused and the group is left unchanged; RebConnect then offers `Send HWID for this subscription`, and one click fixes it. The trade-off is privacy: the HWID tells the provider which device is asking. Only enable it when the provider requires it, and expect that moving to a new computer may count as a new device until the provider resets the list.

The other options are for networks and panels that object to how the request looks. If updates suddenly start returning a block page or a login wall, try `TLS Version` → `TLS 1.2`, or `HTTP Version` → `HTTP/1.1`, here before changing anything else: some networks fingerprint the default handshake and block it, and an older-looking request passes. Change one thing at a time and press `Update now` after each change, so you know which change did the work.

### Filter {#filter}

**Goal:** keep only the configs you will actually use. Big subscriptions can carry hundreds of configs, most of which you will never touch. Filters trim the group while the subscription is parsed, on every update, so the trimming survives provider changes — you set the rule once, not the list. Two safety properties hold throughout: exclusion wins over inclusion, and if the filters would remove everything, the group is left unchanged. A typo can never empty your group.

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

Work one filter at a time:

1. Set a single filter.
2. Press `Update now` and read the change report to see what it removed.
3. If the group became much smaller than expected, the pattern matched less than you thought; loosen it and update again.

Nothing is lost permanently while you experiment, because the next update re-reads the full list from the provider and applies the current filters to it.

### After each update {#after-update}

These options decide what RebConnect does with the group immediately after an update lands:

| Option | Meaning |
| --- | --- |
| Update Interval | This group's own schedule in minutes |
| Server Interval | Use or ignore the provider's interval for this group |
| Keep working profiles | Profiles that tested OK survive being dropped by the provider |
| Remove duplicate / insecure / invalid profiles | Clean the group after every update |
| Run URL test | Test everything after updating, optionally removing unavailable profiles and sorting by latency |

`Run URL test` after each update, with sorting by latency, is the closest thing to a self-maintaining group: new servers arrive, get tested, and the fastest floats to the top, while unavailable ones can be removed in the same pass. Pair it with an [Auto Selector](@/guides/profiles.md#auto-selector) and you rarely need to look at the group at all — the provider keeps the list current, the test keeps it honest, and the selector picks from what works.

<div class="mistakes">

**Common mistakes**

- Setting every filter at once, then not knowing which one removed too much. One filter, one update, one look at the report.
- Writing a name pattern from memory instead of from a real profile name. The spelling has to match the provider's names, so copy a word from an actual config.
- Turning on `Send HWID` "just in case". It identifies your device to the provider; enable it when the provider requires it, not by default.

</div>

## What a subscription can contain {#formats}

**Goal:** know what RebConnect can read behind a subscription link, so a provider's format is never a mystery. The body may be a share-link list, base64 of one, sing-box or Xray JSON, Clash/mihomo YAML, SIP008, a TrustTunnel subscription, WireGuard or OpenVPN files, or wrapper links from other apps. You do not choose among these; RebConnect reads what the link returns.

The metadata on the card comes along with the configs. It arrives either in response headers or in `#key: value` comments inside the body, and it covers traffic and expiry, the update interval, the title, portal and support URLs, the announcement, the refill date, and routing. If a provider sends none of it, the configs still import; the card simply has less to show.

Two cases are refused or reported rather than imported. Encrypted Happ and v2raytun links are refused with an explanation, because only those apps can read them — there is nothing to fix on your side; ask the provider for a standard subscription link instead. And if the fetch returns an HTML page instead of configs, the report says so and suggests changing the TLS version, HTTP version, or User Agent: that is usually a block page or a login wall, and the group is left untouched while you adjust the request options under [Advanced group settings](#advanced).

## Check it worked {#check-it-worked}

<div class="verify">

**Check it worked:**

1. The group card shows traffic and expiry (or ∞ for no reported limit).
2. The Subscriptions page shows a fresh updated time and a config count above zero.
3. A manual update ends with the change report — added, updated, deleted — rather than an error.

A red dot on the info button is an unread provider announcement, not an error; open the details to read it. A red group name, on the other hand, means the subscription has expired.

</div>
