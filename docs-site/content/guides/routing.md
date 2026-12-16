+++
title = "Routing"
description = "Routing profiles, ready-made country profiles, sending traffic through a second config, ad blocking and the WARP exit."
weight = 40
toc = true
+++

A **routing profile** decides which traffic goes through the proxy, which goes direct and which is blocked. Open `Routing` in the sidebar. The active profile can also be switched from the Home connect card, and a group can carry its own routing profile that overrides the global one for its configs.

<figure class="shot">
  <img src="../../images/screens/routing.webp" alt="The Routing page" loading="lazy">
  <figcaption>Routing: profiles, ready-made downloads, second-config rules, options and the exit.</figcaption>
</figure>

## The five exits, in plain words {#five-exits}

Every connection that enters RebConnect leaves through exactly one exit. Rules are checked top to bottom; the first rule that matches picks the exit. If no rule matches, the profile's **Final Exit** applies — `Proxy` unless you change it.

| Exit | What happens | Typical use |
| --- | --- | --- |
| **Proxy** | Out through the config you selected | Foreign or censored sites |
| **Second config** | Out through another specific config you named in a rule | One app or site needs a different country |
| **Direct** | Out of your own network, no proxy | Domestic sites, banking, local services |
| **WARP** | Through the selected config, then out through Cloudflare WARP | Sites that dislike your server's address |
| **Block** | The connection is rejected | Ads, trackers, anything unwanted |

### Three requests, three journeys {#journeys}

<div class="example">

**A domestic bank site** with the Iran ready-made profile active: the request enters RebConnect, a rule-set rule matches the domestic domain, exit **Direct**. The bank sees your real address, which is what it wants, and the connection is as fast as your own line.

**A video site** with the same profile: no domestic rule matches, so the Final Exit applies, exit **Proxy**. The site sees your config's exit country.

**An ad domain** with `Block ads` on: the ad rule-set matches before your other rules, exit **Block**. The request never leaves the computer, so the ad simply does not load.

</div>

The simulator below lets you try this model with sample rules before touching your real profile.

## Profiles {#profiles}

Click a profile to make it active. The pencil edits its rules; `More` duplicates it, copies a `rebconnect://route/…` share link, or deletes it. At least one routing profile must exist. The seeded **Default** profile has no rules and sends everything through the proxy.

<figure class="shot">
  <img src="../../images/screens/routing-annotated.webp" alt="The Routing page, numbered" loading="lazy">
  <figcaption>The Routing page, numbered</figcaption>
</figure>

1. **Profiles**: routing profiles with their rule count; the checked one is **Active**, the pencil edits it.
2. **Download a ready-made profile**: China, Iran and Russia profiles fetched for you.
3. **Through other configs**: rules that send one site or app through a second config, listed above the add row.
4. **Options**: **Block ads**, **Toggle WARP**, **Route lookup** and the DNS/WARP/IP-lists settings.
`New` creates a profile four ways:

| Kind | What it is |
| --- | --- |
| Rule list | The structured editor: quick lists, rules, endpoints, DNS |
| Raw JSON | A hand-written sing-box `route` object |
| From URL (remote) | Rules fetched from a URL and refreshed on schedule |
| Import from clipboard | A shared routing profile from the clipboard, confirmed before import |

<figure class="shot">
  <img src="../../images/screens/routing-profiles.webp" alt="Routing profile list with the active profile marked" loading="lazy">
  <figcaption>The profile list. The check and Active badge mark the one in use.</figcaption>
</figure>

## Ready-made profiles {#ready-made}

`Download a ready-made profile` offers **Iran**, **China** and **Russia**. Each downloads a maintained remote profile whose rule-sets send domestic sites and addresses direct while censored and foreign traffic goes through the proxy. You confirm the import, auto-update is on by default, and the profile then refreshes itself like any remote profile.

This is the fastest sane setup for most people: download your country's profile, make it active, connect.

### Walkthrough: the Iran profile {#iran-walkthrough}

1. Open `Routing` and find `Download a ready-made profile`.
2. Choose **Iran** and confirm the import. A new remote routing profile appears in the list, with auto-update on.
3. Click the Iran profile to make it active. The `Active` badge moves to it.
4. Go to `Home`, start a config, and turn on `System Proxy` or `Tun Mode`.
5. Open a domestic site and a foreign site. The domestic one should load direct and fast; the foreign one through your config.

You do not need to read its rules to use it. If one site goes the wrong way, add your own rule for it — your rules are kept when the remote profile updates. To check a specific domain before connecting, use [Route lookup](#route-lookup).

<div class="mistakes">

**"I downloaded the profile but nothing changed."** Downloading is not activating: click the profile so the `Active` badge is on it, and make sure a config is actually running.

**"A domestic site is slow or shows the wrong country."** It may be going through the proxy. Test it in Route lookup; if it does not match a direct rule, add it to your own Direct list in the profile editor.

</div>

## Through other configs {#second-config}

`Send traffic through another config` adds a rule to the active profile: pick what to match, type the value, choose the config. Everything else keeps using the selected one. Both configs run in the same core, so there is no second connection to manage.

<figure class="shot">
  <img src="../../images/screens/through-other.webp" alt="Send traffic through another config" loading="lazy">
  <figcaption>Send traffic through another config: choose what to match, the value, and the config it should use.</figcaption>
</figure>

1. **Send traffic through another config**: **Match** chooses what to match (domain, exact domain, keyword, IP or app), **Value** is the site or app, **Config** is the second config it will use; **OK** adds the rule.
| Match | Example value |
| --- | --- |
| Domain and its sub-domains | `example.com` |
| Exact domain | `api.example.com` |
| Domain contains | `video` |
| IP address or range | `203.0.113.0/24` |
| App name | `telegram.exe` |

Existing second-config rules are listed above the button with a remove action. The full rule editor offers the same thing plus ports, processes, rule-sets and more; see [Routing rules](@/guides/routing_rules.md).

### Walkthrough: Telegram through a second config {#second-walkthrough}

Say your main config exits in one country, but you want Telegram to exit through a different config — perhaps a faster or more stable one for messaging.

1. Make sure both configs exist in your groups. The second one does not need to be started separately; RebConnect runs it in the same core when a rule points at it.
2. Open `Routing` and make the profile you use active.
3. Choose `Send traffic through another config`.
4. Set the match to **App name** and the value to `telegram.exe` (use the program's real name on your system).
5. Choose the second config and confirm. The new rule appears in the list above the button.
6. Connect as usual. Telegram's traffic now exits through the second config; your browser and everything else keep using the selected one.

The same pattern works for a site: match **Domain and its sub-domains**, value `example.com`, pick the config, and only that site changes exit.

<div class="verify">

**Check it worked:** open [Connections](@/guides/connections_logs.md#connections) while Telegram is active. Its rows show the second config as the outbound; browser rows show the selected profile.

</div>

> [!WARNING]
> A rule points at a specific profile. If you delete that profile, the rule breaks the configuration until you remove or retarget it. RebConnect warns when a running config references a missing profile.

Rules cannot be added this way to a locked, raw-JSON, auto-updating remote or subscription-owned profile, or while the editor is open; the app explains which.

## Try it: where will this go? {#simulator}

Pick a sample destination and a sample routing profile. This is an illustration with sample rules; use `Route lookup` in the app for your real profile.

<div class="sim" id="routeSim">
<div class="sim-controls"><label>Destination</label><button type="button" data-dest="example.ir" aria-pressed="true">example.ir</button><button type="button" data-dest="youtube.com" aria-pressed="false">youtube.com</button><button type="button" data-dest="telegram.exe" aria-pressed="false">telegram.exe</button><button type="button" data-dest="ads.example.com" aria-pressed="false">ads.example.com</button><button type="button" data-dest="192.168.1.1" aria-pressed="false">192.168.1.1</button></div>
<div class="sim-controls"><label for="simProfile">Routing profile</label><select id="simProfile"><option value="default">Default (everything proxy)</option><option value="iran">Iran ready-made style</option><option value="second">Second config for Telegram</option><option value="warp">Block ads + WARP exit</option></select></div>
<div class="sim-line"></div>
<div class="sim-exits"><div class="sim-exit exit-proxy" data-exit="proxy"><span class="exit-dot exit-proxy"></span>Proxy</div><div class="sim-exit exit-second" data-exit="second"><span class="exit-dot exit-second"></span>Second config</div><div class="sim-exit exit-direct" data-exit="direct"><span class="exit-dot exit-direct"></span>Direct</div><div class="sim-exit exit-warp" data-exit="warp"><span class="exit-dot exit-warp"></span>WARP</div><div class="sim-exit exit-block" data-exit="block"><span class="exit-dot exit-block"></span>Block</div></div>
<p class="sim-result" id="simResult"></p>
<p class="sim-note">Sample rules only. Your profile, rule order and Final Exit decide for real.</p>
</div>
<script>
(function(){var dest="example.ir";var rules={default:{},iran:{"example.ir":["direct","Matched the Iran rule-set: domestic sites go direct."]},second:{"telegram.exe":["second","Matched the app rule: Telegram goes through the second config."]},warp:{"ads.example.com":["block","Matched Block ads before the other rules."]}};function run(){var p=document.getElementById("simProfile").value;var r=(rules[p]||{})[dest];var exit=r?r[0]:(p==="warp"?"warp":"proxy");var why=r?r[1]:(p==="warp"?"No rule matched, so the Final Exit applies: proxy, then out through WARP.":"No rule matched, so the Final Exit applies: Proxy.");document.querySelectorAll("#routeSim .sim-exit").forEach(function(e){e.classList.toggle("on",e.dataset.exit===exit)});document.getElementById("simResult").textContent=dest+" → "+why}document.querySelectorAll("#routeSim [data-dest]").forEach(function(b){b.addEventListener("click",function(){dest=b.dataset.dest;document.querySelectorAll("#routeSim [data-dest]").forEach(function(x){x.setAttribute("aria-pressed",x===b?"true":"false")});run()})});document.getElementById("simProfile").addEventListener("change",run);run()})();
</script>

## Route lookup: ask before you connect {#route-lookup}

`Route lookup` answers "where would this go?" for one destination, without connecting. It is the fastest way to understand — and debug — a routing profile.

<figure class="shot">
  <img src="../../images/screens/route-lookup.webp" alt="Route Lookup" loading="lazy">
  <figcaption>Route Lookup: fill in a process, domain or IP and press Test to see which rule it matches.</figcaption>
</figure>

1. **Routing profile**: the profile whose rules are tested.
2. **Test input**: **Process**, **Domain**, **IP address**, **Port**, **Network** and **Sniffed protocol** — fill what you know.
3. **Test**: runs the lookup without connecting.
4. **Result table**: the matched **Rule**, its **Action** and **Details**.
### Walkthrough {#route-lookup-walkthrough}

1. Open `Routing` → `Route lookup`. While a profile is running it tests the live configuration and says so; otherwise pick the routing profile to test.
2. Type a domain, for example a domestic site you expect to go direct. Leave port `443` and network TCP for a normal website.
3. Press `Test`. The result names the matched rule and the exit, or says no rule matched and the Final Exit applies.
4. Try the same with a foreign domain, then with a process name such as `telegram.exe`.

<div class="example">

**Reading the result:** "matched rule … → Direct" means a rule decided. "No rule matched, Final Exit: Proxy" means nothing in the profile claimed that destination, so the default carried it. If the answer surprises you, an earlier rule is probably matching first — rules are evaluated top to bottom and the first match wins.

</div>

## Options {#options}

<figure class="shot">
  <img src="../../images/screens/routing-options.webp" alt="Routing options: Block ads, Toggle WARP, Route lookup, Update rule-sets, DNS WARP and IP lists" loading="lazy">
  <figcaption>Options and the exit choice.</figcaption>
</figure>

| Option | Meaning |
| --- | --- |
| Block ads | Reject connections matching a maintained ad and tracker rule-set, before your other rules |
| Toggle WARP | Same as Exit through → Cloudflare WARP below |
| Route lookup | Test which rule a domain, IP or process would match, without connecting |
| Update rule-sets | Refresh remote rule-sets in the running core; only while a profile runs |
| DNS, WARP and IP lists | Opens Routing Settings: global DNS, WARP identity, IP lists |

### Block ads {#block-ads}

Turn on `Block ads` and connections matching a maintained ad and tracker rule-set are rejected before your other rules run. Pages load without those requests ever leaving the computer. It is a rule-set, not magic: a new ad domain not in the list still loads, and if a site breaks because something it needs is listed, turn `Block ads` off to confirm that is the cause, then decide.

## Exit through {#exit}

| Choice | Meaning |
| --- | --- |
| Selected profile | Proxied traffic leaves through the config you started. The default |
| Cloudflare WARP | Traffic goes through the selected config, then out through WARP, so sites see a Cloudflare address |

WARP needs a generated identity first: `DNS, WARP and IP lists` → `Exit` → `Generate WARP config`. Modes, endpoint finding and the advanced fields are in [DNS, WARP and IP lists](@/guides/dns_warp.md#warp).

Note what WARP is here: an extra hop *after* your selected config, not a replacement for it and not a free server on its own. Your config still carries the traffic; Cloudflare is only the last step sites see.

Rules can also use **Bypass WARP**: like Proxy, but skipping WARP while it is on, for sites that dislike Cloudflare addresses.

## Per-group routing {#per-group}

In a group's editor, `Routing Profile` overrides the global profile for every config in that group. Use it when one subscription needs different rules, or let the subscription bring its own routing with `Use the subscription's routing profile`; see [Subscriptions](@/guides/subscriptions.md#subscription-routing).

## Check it worked {#check-it-worked}

<div class="verify">

**Check it worked:** Route lookup agrees with your intent for a local and a foreign domain, then Connections shows the same rule and outbound for live traffic. Lookup right but live wrong means a per-group profile or an earlier rule is winning.

</div>
