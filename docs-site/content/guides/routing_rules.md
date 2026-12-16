+++
title = "Routing rules"
description = "The routing profile editor: quick lists, custom rules and conditions, actions, endpoints, per-profile DNS, raw JSON and route lookup."
weight = 50
toc = true
+++

This page is the editor behind a routing profile: the place where the rules themselves are written. If you only want to switch profiles, download a ready-made one, or send one app through a second config, start with [Routing](@/guides/routing.md) instead and come back here when a rule needs to be yours.

## The editor {#editor}

Open the editor with the pencil beside a profile on the Routing page, or by creating a profile with **New** → **Rule list**. At the top sit the two things every structured profile has. **Name** is what you will recognise it by in lists. **Final Exit** is where traffic goes when no rule in the profile matches it: **Proxy** by default, or **Direct**, **Block** or **Bypass WARP**. Choosing the Final Exit is choosing the profile's character — a proxy-by-default profile with direct exceptions, or a direct-by-default profile that only sends named sites through the proxy. Most people want the first; the second suits a mostly-domestic setup with a short list of foreign sites.

Below them are the tabs. **Quick lists** holds four simple lists, one per common action, and is where most rules should live. **Rules** shows the full ordered list exactly as the core will evaluate it, including custom rules with several conditions. **Endpoints** appears when the profile carries VPN endpoints, explained below. **DNS** lets this one profile resolve names differently from the global settings. If you close the editor with unsaved changes, RebConnect asks before discarding them.

<figure class="shot">
  <img src="../../images/screens/routing-editor.webp" alt="The routing profile editor" loading="lazy">
  <figcaption>The editor: Name, Final Exit, and the Quick lists, Rules and DNS tabs. The four quick lists start empty.</figcaption>
</figure>

1. **Name and Final Exit**: the profile name, and where traffic that matches nothing goes — here **Proxy**.
2. **Tabs**: **Quick lists** for simple lists, **Rules** for full rules, **DNS** for this profile's DNS.
3. **Direct list**: entries that bypass the proxy; here `example.ir` and every `.ir` suffix.
4. **Proxy list**: entries forced through the proxy; here `youtube.com`.
5. **Block list**: entries refused outright; here anything matching the keyword `ads`. The fourth list, **Bypass WARP**, skips only the WARP exit.

A **remote profile** — one fetched from a URL, including the ready-made country profiles — adds a URL section to the editor. **Preview** fetches the remote rules and shows them without applying anything, so you can see what an update would bring. **Fetch now** replaces the rules that came from the URL with the current remote version. Rules you added yourself are not part of that replacement and are kept across updates. **Auto update** re-fetches on the same schedule as subscription auto-update, so a maintained profile stays maintained without your attention.

## Build a profile from scratch {#build-from-scratch}

Here is a complete profile built the way most people actually need one. The goal: domestic sites go direct, ads are blocked, and everything else — the foreign video site included — goes through the proxy.

1. Open **Routing** and choose **New** → **Rule list**.
2. Give it a name you will recognise in a list, for example `Mine`.
3. Leave **Final Exit** on **Proxy**. Anything no rule claims will use the proxy, which already covers the video site and every other foreign destination; you do not need a rule for them.
4. In the **Direct list** on the Quick lists tab, add your domestic domains one entry at a time, for example `example.ir`. A plain entry also covers its sub-domains, so one line usually covers a whole site.
5. In the **Block list**, add the ad domains you want gone, for example `ads.example.com`.
6. Save, then click the new profile on the Routing page so it becomes the active one. Saving alone does not activate it.
7. Before connecting, test three destinations in [Route lookup](#route-lookup): the domestic domain should answer Direct, the ad domain Block, and a foreign domain should fall through to the Final Exit, Proxy.
8. Connect, browse, and confirm the same answers for live traffic in [Connections](@/guides/connections_logs.md#connections).

That is a finished, working profile, not a sketch. Everything below is how to go further when you need to: more kinds of list entry, custom rules that combine several conditions, and actions beyond the four lists.

## Quick lists {#quick-lists}

The Quick lists tab holds four lists, one per action: **Direct list**, **Proxy list**, **Block list** and **Bypass WARP list**. Type an entry, press **Add**, and the kind of entry is detected for you from its shape. You rarely need to think about the prefixes in the table; they exist for the cases where the plain form is not precise enough.

| Entry | Matches |
| --- | --- |
| `example.com` or `suffix:example.com` | The domain and all its sub-domains |
| `domain:example.com` | Exactly that domain, nothing under it |
| `keyword:video` | Any domain containing that text |
| `regex:…` | Domains matching the regular expression |
| `ruleset:geosite-ir` | A built-in rule-set by name, or a rule-set given by URL |
| `203.0.113.0/24` or `ip:…` | An IP address or range |
| `app.exe` or `processName:app.exe` | A program, by its name |
| `processPath:…` | A program, by its full path on disk |

### What each entry really matches {#quick-list-examples}

The difference between the plain form and `domain:` is the one that bites people, so here it is concretely:

| You type | Matches | Does not match |
| --- | --- | --- |
| `example.com` | `example.com`, `www.example.com`, `api.example.com` | `notexample.com`, `example.org` |
| `domain:example.com` | Only `example.com` itself | `www.example.com` |
| `keyword:video` | `video.example.com`, `myvideo.net` | `example.com` |
| `203.0.113.0/24` | `203.0.113.7`, `203.0.113.200` | `203.0.114.7` |
| `telegram.exe` | That program's connections | Other programs, even to the same site |
| `ruleset:geosite-ir` | Every domain in that maintained rule-set | Domains the rule-set does not list |

When in doubt, the plain domain form is the friendly one: it covers the site and everything under it. Reach for `domain:` only when a sub-domain must deliberately go a different way from the main site — and then remember the ordering lesson below, because the exception has to sit above the list that would otherwise claim it.

You are not limited to typing entries one by one. Pasting several lines at once works, including Clash-style `DOMAIN-SUFFIX,` lines and hosts-file lines; each line is understood and filed. **Edit as text** switches a list to a plain text box with one entry per line, which is the comfortable way to review or rearrange a long list. A whole list can be switched off on the Rules tab: its entries stay in the profile, visible and editable, but leave the generated configuration until you switch it back on. Empty lists are simply dropped when you save, so an untouched Bypass WARP list costs nothing.

## Rules {#rules}

The Rules tab is the truth about a profile: the ordered list the core evaluates from top to bottom, where the first matching rule decides and the rest never see the connection. The bottom row, **Everything else**, is the Final Exit wearing its working clothes. Quick lists appear here too, each as a single collapsible row sitting in its real position in the order — which is how you discover that your Direct list sits above the custom rule you just wrote, or below it.

Drag rows to reorder them, or use Alt with the arrow keys. The checkbox beside a rule enables or disables it without deleting it, which is the right tool for "is this rule the problem?" — disable, test, and either re-enable or delete with knowledge instead of suspicion. **Filter rules** narrows the list by name, domain or app when a profile grows long enough that scrolling stops being a strategy.

### Order matters: an example {#ordering}

<div class="example">

Suppose your Direct list contains `example.com`, and below it you add a custom rule sending `video.example.com` through the proxy. A visit to `video.example.com` matches the Direct list first — remember, the plain entry covers sub-domains — so it goes direct, and your custom rule never runs. Nothing is broken; the list is simply obeying the order you gave it. Drag the custom rule above the Direct list and the same visit goes through the proxy, while the rest of `example.com` still goes direct, because only the video sub-domain matches the higher rule.

The rule of thumb that prevents this whole class of surprise: **specific exceptions go above broad lists.**

</div>

## Custom rule conditions {#conditions}

**New rule** on the Rules tab opens the condition editor, for rules a quick list cannot express: a program only on one Wi-Fi network, a port range only over UDP, a rule-set with an exception carved out. Conditions from different groups combine with **AND** — all of them must hold. Destination fields together form an **OR** group, as in sing-box: listing three domains means any of the three. **Invert** turns the whole rule around, matching everything it would otherwise not match; use it sparingly, because an inverted rule is a broad rule wearing a disguise, and it will shadow whatever sits below it.

| Group | Conditions you can add |
| --- | --- |
| Destination | Domain, Domain suffix, Domain keyword, Domain regex, IP range, Rule-set, Private IP |
| Ports | Port, Port range, Source port, Source port range |
| Source | Source IP range, Source private IP |
| App | Process name, Process path, Process path regex, with a picker of currently running programs |
| Connection | Network (TCP, UDP or ICMP), IP version, sniffed Protocol (TLS, HTTP, QUIC, DNS, STUN, BitTorrent, DTLS, SSH, RDP, NTP), Inbound |
| Wi-Fi | Wi-Fi name (SSID), Wi-Fi BSSID — not available on macOS |

### A custom rule, built step by step {#custom-rule-example}

Goal: one program's traffic goes direct, but only on your home Wi-Fi — at a café it should follow the normal profile like everything else.

1. On the **Rules** tab, choose **New rule**.
2. Add a **Process name** condition and pick the program from the running-programs picker, so the name is exact rather than typed from memory.
3. Add a **Wi-Fi name (SSID)** condition with your home network's name. The two conditions come from different groups, so they combine with AND: both must hold for the rule to match.
4. Set **Then** to **Direct** and save.
5. Drag the rule above any broad list that would claim the same traffic first, then test it in Route lookup using that process name.

At home, the program goes direct. At the café the Wi-Fi name differs, the rule does not match, and the program follows the rest of the profile as usual — which is exactly the behaviour the two conditions were combined to produce.

A few practical notes. There are no separate geosite or geoip fields, because a **Rule-set** condition already covers them: enter a built-in name such as `geosite-google` or `geoip-ir`, or an `http(s)` rule-set URL in `.srs` or `.json` form. Values are entered as chips, and you can paste several at once; each is filed by its shape, so an IP address pasted under Domain quietly moves itself to IP range where it belongs. A rule with no conditions at all cannot be saved, and rightly so: it would match every connection and silently swallow the whole profile below it.

## Then: what a rule does {#then}

Every rule ends with **Then**: the action taken when its conditions match. Four of these are the quick-list actions you already know. The rest are for narrower jobs.

| Action | Meaning |
| --- | --- |
| **Proxy** | Out through the selected profile's config. |
| **Direct** | Out through your own network, no proxy. |
| **Bypass WARP** | Through the selected profile, but skipping the WARP hop after it. |
| **Block** | Reject the connection. **Reject with** chooses how: Default, Drop or Reply; **Never switch to drop** keeps replying even after repeated rejects. |
| **A specific profile** | Out through that config, including chains and custom Xray configs. Auto selectors cannot be rule targets, because a rule must name one definite exit. |
| **Resolve** | Resolve the domain first, with a strategy: Default, IPv4 only, IPv6 only, Prefer IPv4 or Prefer IPv6. Not final — evaluation continues to later rules. |
| **Set route options** | Apply connection options, then continue evaluating. Also not final. |
| **Bypass** | Linux only: bypass the core at the operating-system level. |

### Then actions with examples {#then-examples}

- **Proxy** — `video.example.com` → Proxy: that site always uses your selected config, even though a domestic rule lower down would have sent it direct. The rule sits above that list, so it wins.
- **Direct** — your bank's domain → Direct: the bank sees your real address and stops complaining about foreign logins.
- **A specific profile** — `telegram.exe` → your second config: only Telegram changes exit, everything else is untouched. The shortcut for this lives on the Routing page; see [Through other configs](@/guides/routing.md#second-config).
- **Block** — `ads.example.com` → Block: the request is rejected on your computer and never reaches the ad server.
- **Bypass WARP** — a site that blocks Cloudflare addresses → Bypass WARP: it still uses your config, just without the WARP hop after it, while everything else keeps the WARP exit.
- **Resolve** and **Set route options** — non-final steps: they adjust how the connection is made, and then later rules still decide the exit. Most people never need them, and a profile without them is not missing anything.

Route-like actions can also carry **Connection options**: override the destination address or port, fragment the TLS handshake, or spoof the SNI with a chosen method. These are sharp tools for specific networks; the editor shows a live, read-only preview of the sing-box JSON generated for the rule, so you can see exactly what your choices produced before saving.

## Endpoints {#endpoints}

OpenVPN, OpenConnect and IKEv2 profiles can start together with a routing profile as **endpoints** — full tunnels that sit beside your proxy config rather than replacing it. Each endpoint adds a movable rule that sends traffic for the networks the endpoint advertises into its tunnel: a company VPN's internal ranges go into the company tunnel, while everything else follows your normal rules. **Allow routing to inner hops** additionally routes to VPN hops that sit behind the endpoint. Endpoint rules can be reordered like any others, so you decide their priority, but they cannot be edited or disabled individually — remove the endpoint to remove its rules.

## Per-profile DNS {#dns-tab}

The **DNS** tab either follows the global DNS settings, which is the default, or carries this profile's own: remote and direct server lists, IPv6 switches, the default server, DNS routing and FakeIP. The fields mean the same as they do globally and are explained once, in [DNS, WARP and IP lists](@/guides/dns_warp.md#dns). Three things always come from the global settings regardless: the resolver for DNS server names, the hosts file handling, and predefined answers.

In plain words: DNS is the phone book that turns a site name into an address, and this tab decides *which phone book this profile uses*. Leave it following the global default unless this profile genuinely needs different answers — for example a profile meant for a network where the usual remote resolver is blocked, while your other profiles keep the normal one. And keep the boundary clear in your head: changing DNS here does not change where traffic exits. It changes who is asked for addresses, and therefore who can see the names you look up.

## Raw JSON profiles {#raw-json}

A raw profile is a hand-written sing-box `route` object, edited as text, with a **DNS** tab beside it. It exists for people who already speak sing-box or who need a construct the structured editor cannot express; if that is not you, the rule-list editor is the safer home. **Prevent modifications** uses your object exactly as written, without RebConnect's DNS and Xray additions — powerful, and entirely your responsibility. The editor validates against the sing-box schema as you type, completes outbound names after `"outbound":` and `"final":` (the built-ins `proxy`, `direct` and `warp-bypass`, or any of your profiles by name), and formats the JSON on request. Saving while schema problems remain asks you first, rather than refusing outright or silently saving something broken.

## Route lookup {#route-lookup}

**Routing** → **Route lookup** answers "where would this go?" without connecting. Give it a process, domain or IP, plus port, network and sniffed protocol if they matter, and it shows the rule that matched, the outbound chain that would carry the connection, or plainly that no rule matched and the Final Exit applies. While a profile is running it tests the live configuration and says so; otherwise you pick the routing profile to test. After any edit on this page, this is the thirty-second check that the profile does what you think it does.

The same lookup is reachable from a live connection: right-click a row in [Connections](@/guides/connections_logs.md#connections) to see the rule it matched, and to reroute that destination or program from there.

<div class="verify">

**Check it worked:** after editing, run Route lookup for one destination per rule you changed, plus one destination that should fall through to the Final Exit. All of those answers matching your intention means the profile does what you think it does — and if one disagrees, the lookup has already told you which rule to look at.

</div>
