+++
title = "Routing"
description = "Routing profiles, ready-made country profiles, sending traffic through a second config, ad blocking and the WARP exit."
weight = 40
toc = true
+++

Connecting a config answers one question: *through which server does my traffic leave?* Routing answers the next one: *which traffic should use that server at all?* A domestic bank site usually works better — and sometimes only works — from your real address. A censored site needs the proxy. An ad server needs nothing at all. A **routing profile** is the set of rules that makes that decision for every connection, automatically, so you do not switch the proxy on and off by hand all day.

Open **Routing** in the sidebar. Everything on this page works on the profile marked **Active**; you can also switch the active profile from the routing row on the Home connect card. A group of configs can carry its own routing profile too, which then wins over the global one for that group's configs — see [Per-group routing](#per-group) at the end of this page.

<figure class="shot">
  <img src="../../images/screens/routing.webp" alt="The Routing page" loading="lazy">
  <figcaption>Routing: profiles, ready-made downloads, second-config rules, options and the exit.</figcaption>
</figure>

## The five exits, in plain words {#five-exits}

Every connection that enters RebConnect leaves through exactly one of five exits. The profile's rules are checked from top to bottom, and the **first rule that matches** chooses the exit; later rules never see that connection. If no rule matches, the profile's **Final Exit** applies, which is **Proxy** unless you change it in the editor.

| Exit | What actually happens | When you want it |
| --- | --- | --- |
| **Proxy** | The connection goes out through the config you selected and started. The site sees that server's address and country. | Foreign or censored sites; the normal case. |
| **Second config** | The connection goes out through a different, specific config that you named in a rule. | One app or site needs another country or a steadier server than the rest. |
| **Direct** | The connection leaves through your own network, with no proxy involved. The site sees your real address. | Domestic sites, banking, government services, anything local. |
| **WARP** | The connection goes through your selected config first, and only then out through Cloudflare WARP. The site sees a Cloudflare address. | Sites that refuse or challenge your server's address. |
| **Block** | The connection is rejected on your own computer and never leaves it. | Ads, trackers, and anything else you never want to load. |

Two consequences of "first match wins" are worth remembering, because they explain almost every routing surprise. A broad rule placed high in the list shadows every narrower rule below it, so specific exceptions belong above general lists. And a destination that no rule mentions is not an error — it simply falls through to the Final Exit.

### Three requests, three journeys {#journeys}

<div class="example">

**A domestic bank site**, with the Iran ready-made profile active: the request enters RebConnect, a rule from the downloaded rule-set recognises the domestic domain, and the exit is **Direct**. The bank sees your real address, which is what it expects, and the connection runs at the speed of your own line.

**A foreign video site**, with the same profile: no domestic rule matches, so the Final Exit applies and the exit is **Proxy**. The site sees your config's exit country, and the traffic takes the longer path because it has to.

**An ad domain**, with **Block ads** switched on: the ad rule-set matches before your own rules are even consulted, and the exit is **Block**. The request never leaves the computer, so the ad simply does not load and the page is lighter for it.

</div>

The small simulator further down this page lets you try this model with sample rules before you touch your real profile.

## Profiles {#profiles}

The **Profiles** section lists every routing profile you have, with the number of rules each one contains. Clicking a profile makes it active: the check mark and the **Active** badge move to it, and from that moment its rules decide for new connections. The pencil opens the profile in the editor, where its lists and rules live; the editor has its own page, [Routing rules](@/guides/routing_rules.md). The **…** menu duplicates the profile, copies a share link for it, or deletes it. Share links use the `rebconnect://route/…` form. At least one routing profile must always exist, so the last one cannot be deleted.

The profile you start with, **Default**, contains no rules at all. With no rule to match, everything falls through to the Final Exit, Proxy: every connection uses your selected config. That is a sane starting point, and for many people it is also the finishing point.

<figure class="shot">
  <img src="../../images/screens/routing-annotated.webp" alt="The Routing page, numbered" loading="lazy">
  <figcaption>The Routing page, numbered</figcaption>
</figure>

1. **Profiles**: routing profiles with their rule count; the checked one is **Active**, the pencil edits it.
2. **Download a ready-made profile**: China, Iran and Russia profiles fetched for you.
3. **Through other configs**: rules that send one site or app through a second config, listed above the add row.
4. **Options**: **Block ads**, **Toggle WARP**, **Route lookup** and the DNS/WARP/IP-lists settings.

The **New** button at the top creates a profile in one of four ways:

| Kind | What it is | Choose it when |
| --- | --- | --- |
| Rule list | The structured editor: quick lists, custom rules, endpoints and per-profile DNS. | You want to write your own rules with buttons and fields instead of code. |
| Raw JSON | A hand-written sing-box `route` object, edited as text. | You already have a sing-box routing object, or need something the editor cannot express. |
| From URL (remote) | Rules fetched from a URL and refreshed on a schedule. | Someone maintains the rules for you and you want their updates automatically. |
| Import from clipboard | A routing profile someone shared with you, confirmed before it is imported. | A friend or provider sent you a profile to paste in. |

<figure class="shot">
  <img src="../../images/screens/routing-profiles.webp" alt="Routing profile list with the active profile marked" loading="lazy">
  <figcaption>The profile list. The check and Active badge mark the one in use.</figcaption>
</figure>

## Ready-made profiles {#ready-made}

Under **Download a ready-made profile** you will find three maintained profiles: **China**, **Iran** and **Russia**. Choosing one downloads it from the project's rule-profile repository and imports it as a remote profile, after asking you to confirm. Its rule-sets recognise that country's domestic sites and addresses and send them **Direct**, while foreign and censored traffic goes through the proxy. Auto-update is on by default, so the profile refreshes itself as the lists are maintained, and any rules you add yourself are kept across those updates.

The exact contents of these profiles live in the downloaded rule-sets, not in the app, so this page deliberately does not list them: what matters for using one is the behaviour above, and for checking a specific site there is [Route lookup](#route-lookup), which tests your real, downloaded profile rather than a description of it.

For most people in those three countries this is the fastest sane setup there is: download your country's profile, make it active, connect, and stop thinking about routing.

### Walkthrough: the Iran profile {#iran-walkthrough}

1. Open **Routing** and find the **Download a ready-made profile** section.
2. Choose **Iran** and confirm the import. A new profile appears in the list; it is a remote profile, so it will keep itself up to date.
3. Click the Iran profile. The check mark and **Active** badge move to it — downloading alone changes nothing until the profile is active.
4. Go to **Home**, start a config, and turn on **System Proxy** or **Tun Mode** so traffic actually enters RebConnect.
5. Open a domestic site and a foreign site. The domestic one should load directly and quickly; the foreign one should arrive through your config.

You never need to read the profile's rules to use it. If one particular site goes the wrong way, add your own rule for it in the editor; your additions survive the profile's automatic updates.

<div class="mistakes">

**"I downloaded the profile but nothing changed."** Downloading is not activating. Click the profile so the **Active** badge sits on it, and check that a config is genuinely running and that System Proxy or Tun Mode is on — routing only decides for traffic that reaches RebConnect.

**"A domestic site is slow, or it thinks I am abroad."** It is probably going through the proxy. Test the domain in Route lookup below; if no direct rule matches it, add it to the Direct list in the profile editor.

**"A foreign site loads as if I were home."** The mirror problem: a direct rule is catching it. Route lookup will name the rule that matched, and you can then add a Proxy rule for that domain above it.

</div>

## Through other configs {#second-config}

Sometimes one app or site deserves a different exit from everything else: Telegram through a steadier server, one service through a specific country, while the browser keeps using your main config. **Send traffic through another config** is the shortcut for exactly that. It adds one rule to the active profile: you say what to match, type the value, and choose the config that traffic should use. Everything that does not match keeps using the config you selected, untouched. Both configs run inside the same core, so there is no second connection to start, stop or babysit — the second config simply exists, and the rule points at it.

<figure class="shot">
  <img src="../../images/screens/through-other.webp" alt="Send traffic through another config" loading="lazy">
  <figcaption>Send traffic through another config: choose what to match, the value, and the config it should use.</figcaption>
</figure>

1. **Send traffic through another config**: **Match** chooses what to match (domain, exact domain, keyword, IP or app), **Value** is the site or app, **Config** is the second config it will use; **OK** adds the rule.

What you can match, and what a value looks like for each choice:

| Match | Example value | Matches |
| --- | --- | --- |
| Domain and its sub-domains | `example.com` | `example.com`, `www.example.com`, `api.example.com` |
| Exact domain | `api.example.com` | Only that one host name |
| Domain contains | `video` | Any domain containing that text |
| IP address or range | `203.0.113.0/24` | Addresses inside that range |
| App name | `telegram.exe` | Connections made by that program |

Rules you have already added this way are listed above the button, each with a way to remove it. This shortcut covers the common cases; the full editor additionally matches ports, process paths, rule-sets and more, and is documented in [Routing rules](@/guides/routing_rules.md#conditions).

### Walkthrough: Telegram through a second config {#second-walkthrough}

Suppose your main config exits in one country, but Telegram works better through another config you have — faster, steadier, or simply in a country where it is not throttled.

1. Make sure both configs exist in your groups. The second one does not need to be started separately; RebConnect runs it in the same core when a rule points at it.
2. Open **Routing** and click the profile you actually use, so it is the active one. The rule is added to the active profile.
3. Choose **Send traffic through another config**.
4. Set **Match** to **App name** and **Value** to `telegram.exe`, using the program's real name on your system.
5. Choose the second config and confirm with **OK**. The new rule appears in the list above the button.
6. Connect as usual. Telegram's traffic now exits through the second config; your browser and everything else keep using the selected one.

The same pattern works for a single site: match **Domain and its sub-domains**, value `example.com`, pick the config, and only that site changes its exit.

<div class="verify">

**Check it worked:** open [Connections](@/guides/connections_logs.md#connections) while Telegram is active. Its rows should show the second config as the outbound, while your browser's rows show the selected profile. If Telegram's rows show the main config instead, the app name in the rule does not match the running program's real name.

</div>

> [!WARNING]
> A second-config rule points at one specific profile. If you delete that profile, the rule is left pointing at nothing and the configuration breaks until you remove the rule or point it at another config. RebConnect warns you when a running config references a missing profile, but it cannot guess which config you meant instead.

There are profiles this shortcut cannot edit: a locked profile, a raw-JSON profile, an auto-updating remote profile, or a profile owned by a subscription. It also cannot add a rule while that profile's editor is open. In each case the app tells you which of these is in the way, rather than failing silently.

## Try it: where will this go? {#simulator}

Pick a sample destination and a sample routing profile, and watch which exit lights up and why. This is an illustration built from sample rules, meant to make the model above concrete; it does not read your real profile. For a real answer about your own rules, use Route lookup in the app, described next.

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

**Route lookup** answers "where would this go?" for one destination, without connecting to anything. It is the fastest way to understand a profile, and the first tool to reach for when a site takes an exit you did not expect: instead of guessing which rule fired, you ask, and it names the rule.

<figure class="shot">
  <img src="../../images/screens/route-lookup.webp" alt="Route Lookup" loading="lazy">
  <figcaption>Route Lookup: fill in a process, domain or IP and press Test to see which rule it matches.</figcaption>
</figure>

1. **Routing profile**: the profile whose rules are tested.
2. **Test input**: **Process**, **Domain**, **IP address**, **Port**, **Network** and **Sniffed protocol** — fill what you know.
3. **Test**: runs the lookup without connecting.
4. **Result table**: the matched **Rule**, its **Action** and **Details**.

### Walkthrough {#route-lookup-walkthrough}

1. Open **Routing** → **Route lookup**. If a profile is currently running, the lookup tests the live configuration and says so; otherwise, choose the routing profile you want to test.
2. Type a domain — for example a domestic site you expect to go direct. For an ordinary website, leave the port at `443` and the network on TCP.
3. Press **Test**. The result names the rule that matched and the exit it chose, or states plainly that no rule matched and the Final Exit applies.
4. Repeat with a foreign domain, and then with a process name such as `telegram.exe`, to see each kind of rule answer for itself.

<div class="example">

**Reading the result.** "Matched rule … → Direct" means a rule made the decision, and the result tells you which one. "No rule matched, Final Exit: Proxy" means nothing in the profile claimed that destination, so the default carried it. If an answer surprises you, an earlier rule is almost certainly matching first — remember that rules are evaluated top to bottom and the first match wins, so a broad list above your careful exception will quietly overrule it.

</div>

## Options {#options}

Below the profiles, the **Options** section gathers the switches and tools that belong to routing as a whole rather than to one profile.

<figure class="shot">
  <img src="../../images/screens/routing-options.webp" alt="Routing options: Block ads, Toggle WARP, Route lookup, Update rule-sets, DNS WARP and IP lists" loading="lazy">
  <figcaption>Options and the exit choice.</figcaption>
</figure>

| Option | What it does |
| --- | --- |
| **Block ads** | Rejects connections matching a maintained ad and tracker rule-set, before your own rules run. |
| **Toggle WARP** | The same switch as **Exit through → Cloudflare WARP** below, placed here for quick access. |
| **Route lookup** | Tests which rule a domain, IP or process would match, without connecting. |
| **Update rule-sets** | Refreshes the remote rule-sets in the running core. Available only while a profile is running, because that is when a core exists to refresh. |
| **DNS, WARP and IP lists** | Opens Routing Settings: global DNS, the WARP identity, and IP lists. Documented in [DNS, WARP and IP lists](@/guides/dns_warp.md). |

### Block ads {#block-ads}

Turn on **Block ads** and any connection matching a maintained ad and tracker rule-set is rejected before your other rules are consulted, so pages load without those requests ever leaving the computer. Be clear about what it is: a list, kept up to date, not a judgement about every request. A new ad domain that is not in the list yet will still load, and occasionally a site breaks because something it genuinely needs is listed. If that happens, turn **Block ads** off and reload: if the site works again, you have found the cause, and you can decide whether the trade is worth it or add a Proxy or Direct rule for that one domain above the rest.

## Exit through {#exit}

**Exit through** decides the last step for proxied traffic, and it has exactly two choices:

| Choice | What happens |
| --- | --- |
| **Selected profile** | Proxied traffic leaves through the config you started, and sites see that server's address. This is the default. |
| **Cloudflare WARP** | Traffic goes through your selected config first, and then out through Cloudflare WARP, so sites see a Cloudflare address instead of your server's. |

WARP needs an identity before it can be used: open **DNS, WARP and IP lists**, go to the **Exit** tab, and choose **Generate WARP config**. The modes, the endpoint finder and the advanced fields are covered in [DNS, WARP and IP lists](@/guides/dns_warp.md#warp).

Be precise about what WARP is here, because it is commonly misunderstood. It is an extra hop *after* your selected config — not a replacement for it, and not a free standalone server you can use instead of a config. Your config still carries the traffic across the censored or distant part of the journey; Cloudflare is only the final step that sites see. That is also why WARP cannot rescue a config that does not work: if nothing reaches Cloudflare, there is nothing for WARP to carry. There is no WARP+ licence field anywhere in the app; the built-in WARP is the free tier, generated for you as an anonymous device.

Individual rules can opt out of WARP with the **Bypass WARP** action: like Proxy, but skipping the WARP hop while it is on, for the sites that dislike Cloudflare addresses more than they dislike your server's.

## Per-group routing {#per-group}

The active profile is global, but a group can override it. In a group's editor, the **Routing Profile** choice applies to every config in that group, whatever the global profile says. Use it when one subscription needs different rules from the rest — a provider whose servers should always carry everything, say, while your other configs use the Iran profile. A subscription can also bring its own routing, with **Use the subscription's routing profile**; that is covered in [Subscriptions](@/guides/subscriptions.md#subscription-routing).

When live behaviour disagrees with Route lookup, a per-group profile is one of the first suspects: the lookup tested the global profile, while the running config belongs to a group with its own.

## Check it worked {#check-it-worked}

<div class="verify">

**Check it worked:** Route lookup agrees with your intention for one domestic and one foreign domain, and then [Connections](@/guides/connections_logs.md#connections) shows the same rule and outbound for real traffic. If the lookup is right but live traffic is wrong, an earlier rule or a per-group profile is winning — check those two before changing anything else.

</div>
