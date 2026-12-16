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

## Profiles {#profiles}

Click a profile to make it active. The pencil edits its rules; `More` duplicates it, copies a `throne://route/…` share link, or deletes it. At least one routing profile must exist. The seeded **Default** profile has no rules and sends everything through the proxy.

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

## Through other configs {#second-config}

`Send traffic through another config` adds a rule to the active profile: pick what to match, type the value, choose the config. Everything else keeps using the selected one. Both configs run in the same core, so there is no second connection to manage.

| Match | Example value |
| --- | --- |
| Domain and its sub-domains | `example.com` |
| Exact domain | `api.example.com` |
| Domain contains | `video` |
| IP address or range | `203.0.113.0/24` |
| App name | `telegram.exe` |

Existing second-config rules are listed above the button with a remove action. The full rule editor offers the same thing plus ports, processes, rule-sets and more; see [Routing rules](@/guides/routing_rules.md).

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

## Exit through {#exit}

| Choice | Meaning |
| --- | --- |
| Selected profile | Proxied traffic leaves through the config you started. The default |
| Cloudflare WARP | Traffic goes through the selected config, then out through WARP, so sites see a Cloudflare address |

WARP needs a generated identity first: `DNS, WARP and IP lists` → `Exit` → `Generate WARP config`. Modes, endpoint finding and the advanced fields are in [DNS, WARP and IP lists](@/guides/dns_warp.md#warp).

Rules can also use **Bypass WARP**: like Proxy, but skipping WARP while it is on, for sites that dislike Cloudflare addresses.

## Per-group routing {#per-group}

In a group's editor, `Routing Profile` overrides the global profile for every config in that group. Use it when one subscription needs different rules, or let the subscription bring its own routing with `Use the subscription's routing profile`; see [Subscriptions](@/guides/subscriptions.md#subscription-routing).

## Check it worked {#check-it-worked}

<div class="verify"><p><b>Check it worked:</b> Route lookup agrees with your intent for a local and a foreign domain, then Connections shows the same rule and outbound for live traffic. Lookup right but live wrong means a per-group profile or an earlier rule is winning.</p></div>
