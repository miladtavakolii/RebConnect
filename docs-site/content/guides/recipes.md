+++
title = "Recipes"
description = "Goal-first setups: local sites direct, one app through a second config, service-ready configs, sharing, no leaks, moving machines."
weight = 25
toc = true
+++

Recipes start from the outcome you want, not from a settings page. Each one states the goal, what you need before starting, the exact steps, and a worked example with concrete values — then how to verify it worked, the mistakes people commonly make, and how to undo it. The feature pages linked inside explain every option in full. You do not need to read them first; follow the recipe, and dive deeper only if a step surprises you.

## Local sites direct, everything else proxied {#local-direct}

**Goal:** domestic sites and services load directly at full speed, while everything else goes through your config. This is the setup most people want day to day.

**You need:** one working config, and a country with a ready-made profile (Iran, China or Russia).

1. Open `Routing` → `Download a ready-made profile` → your country. Confirm the import.
2. Click the downloaded profile to make it active, or pick it in the Home connect card's `Routing` row.
3. Start your config and connect with System Proxy or Tun Mode.

<div class="example">

**Example:** with the Iran profile active, a local bank site opens directly — the bank sees your real address, as it expects — while a foreign site exits through your config. Nothing else changes: the same config, the same connection, only the routing decision differs per destination.

</div>

<div class="verify">

**Check it worked:** in `Routing` → `Route lookup`, a local domain says Direct and a foreign one says Proxy. In `Connections`, local sites show the direct outbound.

</div>

<div class="mistakes">

**Common mistakes:** downloading the profile but never making it active — step 2 is what turns it on. And if the bank still complains, it may be seeing the proxy because a per-group routing profile overrides the global one; check the group's `Routing Profile` option in the [subscriptions guide](@/guides/subscriptions.md#group-options).

</div>

**Undo:** pick the `Default` routing profile again. Nothing else changes.

## One app or site through a second config {#second-config}

**Goal:** most traffic uses your fast config, but one app or site uses a different config — a clean exit for a service, a nearby server for a game — at the same time, in the same core.

**You need:** two working configs. The second one does not need to be started separately.

1. Make sure both configs are in your groups and each passes a URL test on its own.
2. Open `Routing` → `Send traffic through another config`.
3. Choose what to match: `App name` for a program, or `Domain and its sub-domains` for a site. Type the value, for example the app's executable name or `example.com`.
4. Choose the second config as the target and save the rule.
5. Start your main config and connect.

<div class="example">

**Example:** your main config carries everyday traffic, and a rule matching `Domain and its sub-domains` = `example.com` sends that site and its sub-domains through the second config. Both run at once; you never start the second config by hand.

</div>

<div class="verify">

**Check it worked:** open the app or site, then look at `Connections`: that traffic shows the second config as its outbound, and hovering shows the rule you just made. Everything else shows the main config.

</div>

<div class="mistakes">

**Common mistake:** matching the app by its display name when the rule wants the executable name. If `Connections` shows the app under a different name than you typed, copy that exact name into the rule.

</div>

**Undo:** remove the rule from the Routing page list. The configs themselves are untouched.

## Find a config that works for a service {#service-ready}

**Goal:** one config that a specific service — Gemini, Netflix, ChatGPT — actually accepts, in the right country.

**You need:** a group with several configs; a subscription group is ideal.

1. Right-click the group → `Test` → `URL test`. Dead configs show `Unavailable`; working ones get latency numbers and exit-country flags.
2. Select the survivors (Ctrl or Shift click) → `Test` → `Service check`. Icons show which services work from each exit, and the tooltip gives regions.
3. In the table layout, filter the Exit IP column to narrow down, for example `gemini+US` for Gemini seeing the US, or `!netflix` for exits Netflix refuses.
4. For the full pipeline in one go, use `Test` → `Compound test`: URL test, then service check, then speed, each step only on survivors.
5. Start the winner and pin it (`Pin to top`) so it survives subscription updates at the top of the list.

<div class="example">

**Example:** the fastest config overall is 45 ms but exits where Gemini refuses service. Filtering with `gemini+US` leaves three configs; the best is 160 ms with a green Gemini icon. That 160 ms config is the right pick — for this goal, the service's opinion beats raw latency. More on reading results in [Profiles and testing](@/guides/profiles.md#reading-results).

</div>

<div class="verify">

**Check it worked:** the chosen config shows a latency, a flag, and green service icons before you ever connect to it — and the service opens without a region complaint once connected.

</div>

<div class="mistakes">

**Common mistakes:** picking the lowest latency and ignoring the exit country and service icons — a fast exit the service refuses is still refused. And running the service check on everything, including `Unavailable` configs, instead of testing survivors only; `Compound test` already orders the steps that way for you.

</div>

**Undo:** nothing to undo. Tests never change your connection.

## Always the fastest working config {#always-fastest}

**Goal:** stop choosing configs by hand. When a server dies or slows down, you are moved to a good one automatically.

**You need:** a group with several working configs.

1. Click `+` → `Enter manually` (Ctrl+N), and leave the type as **Auto Selector**. Name it "Auto — fastest".
2. Tick the groups to pool in `Profiles from`. The summary line confirms how many profiles qualify.
3. Optionally restrict `Only countries`, for example `DE,NL`, if exits must stay in certain countries. Run a group URL test first so exit countries are known; untested profiles are skipped by this filter.
4. Leave `Choose` on `Fastest` and the other defaults as they are.
5. Save, then start the selector like any profile, with System Proxy or Tun Mode.

<div class="example">

**Example:** a selector named "Auto — fastest" pooling your subscription group, with `Only countries` = `DE,NL` and `Choose` = `Fastest`. It starts on the fastest German or Dutch exit, and when that server dies or slows down, traffic moves to another qualifying profile without you touching the list.

</div>

<div class="verify">

**Check it worked:** `Settings` → `Tools` → `Auto Selector Stats` shows the member carrying traffic, standbys ready, and the last switch reason. If one config must win for a while, pin it there with `Use this profile`, and release it with `Back to automatic`.

</div>

<div class="mistakes">

**Common mistakes:** setting `Only countries` before ever running a URL test — exit countries are then unknown and untested profiles are skipped, so the pool is smaller than you expect. And pinning a profile with `Use this profile`, then wondering why nothing switches: it stays pinned until you choose `Back to automatic`.

</div>

**Undo:** stop the selector and start a normal profile. Delete the selector whenever you like — the pooled profiles are unaffected.

## Share the connection with a phone or console {#share}

**Goal:** devices that cannot run RebConnect — a console, a TV, a phone on the same Wi-Fi — use this computer's tunnel.

**You need:** this computer connected first, and both devices on the same local network.

1. Connect this computer and confirm pages load through the tunnel.
2. Open `Settings` → `Network` and turn on `Allow other devices to connect`.
3. Open `Basic Settings` → `Connection`, turn on `Enable authorization`, and set a username and password. Do not skip this on any network you do not fully control.
4. Find this computer's LAN address; the sidebar status shows it once sharing is on.
5. On the phone or console, set the proxy to that LAN address, port `2080`, with the username and password from step 3.

<div class="example">

**Example values:** if the status area shows the LAN address `192.168.1.50`, the phone's proxy is host `192.168.1.50`, port `2080`, plus your chosen username and password.

</div>

<div class="verify">

**Check it worked:** the sidebar status shows the LAN address instead of `127.0.0.1`, the other device appears as a source in `Connections`, and its traffic exits through your config.

</div>

<div class="mistakes">

**Common mistakes:** skipping `Enable authorization` on a shared network — anyone on it could then use your tunnel. Entering `127.0.0.1` on the phone instead of the computer's LAN address. And if the phone cannot connect at all, check that both devices are really on the same Wi-Fi and that the computer's firewall is not blocking RebConnect.

</div>

**Undo:** turn off `Allow other devices to connect` when you are done, especially on shared networks.

## Nothing leaks if the tunnel drops {#no-leaks}

**Goal:** if the tunnel fails, traffic stops instead of silently going direct and exposing your real address.

**You need:** a working config and Tun Mode — the kill switch guards the whole machine, so Tun is the right pairing.

1. Connect with `Tun Mode` and confirm it works normally first.
2. Open `Settings` → `Network` and turn on `Kill switch`.
3. Optionally turn on `Remember last profile` and `Start with system` so a restart returns to the same protected state.

<div class="example">

**Example:** Tun Mode connected, `Kill switch` on. You stop the profile and a harmless test page fails to load instead of loading directly. You start the profile again and the page loads through the tunnel. That failure in the middle is the protection working.

</div>

<div class="verify">

**Check it worked:** stop the profile. Pages should fail to load instead of loading directly. Start the profile again and they load through the tunnel. Do this check with a harmless site, not a sensitive account. Details in the [kill switch guide](@/guides/kill_switch.md).

</div>

<div class="mistakes">

**Common mistakes:** testing the kill switch by unplugging the network — that tests your Wi-Fi, not the kill switch; stopping the profile while the network stays up is the honest test. And turning `Kill switch` on before confirming Tun Mode works normally, which leaves you unable to tell a broken setup from the protection doing its job.

</div>

**Undo:** turn `Kill switch` off — but only while you understand that a dropped tunnel then means direct traffic.

## Block ads everywhere {#block-ads}

**Goal:** ad and tracker domains never connect, in every app, without a browser extension.

**You need:** any working setup; this is one routing option.

1. Open `Routing`.
2. In `Options`, turn on `Block ads`.
3. Connect as usual. The option applies to the active routing profile's traffic immediately.

<div class="example">

**Example:** with `Block ads` on, a page you know carries ads loads with the ad slots empty, and `Connections` shows those ad domains hitting the block outbound instead of connecting.

</div>

<div class="verify">

**Check it worked:** open a page you know carries ads; the ad slots stay empty, and `Connections` shows those domains hitting the block outbound.

</div>

<div class="mistakes">

**Common mistake:** assuming a broken site means a broken config. If a site serves its own content from an ad domain, blocking that domain breaks the site too — that is the trade-off of blocking everywhere at once.

</div>

**Undo:** turn `Block ads` off. Or keep it on and route that one broken site direct with a rule from the [routing rules guide](@/guides/routing_rules.md).

## Exit through WARP instead of your server {#warp-exit}

**Goal:** your traffic still travels through your config, but the final exit the internet sees is Cloudflare WARP. Useful when a service distrusts your server's address range but accepts WARP.

**You need:** a working config. No WARP account or license is involved.

1. Open `Routing` → `Exit through` and choose `Cloudflare WARP`.
2. If RebConnect asks to generate a WARP identity, confirm; it registers an anonymous device with Cloudflare. See [DNS, WARP and IP lists](@/guides/dns_warp.md) for the identity options.
3. Connect with your usual config.

<div class="example">

**Example:** your config exits from your server's address, and a service refuses that address range. With `Exit through` = `Cloudflare WARP`, traffic still travels through your config first, but the service now sees a Cloudflare address as the final exit.

</div>

<div class="verify">

**Check it worked:** an exit-IP check (profile menu → `Test` → `Exit IP`, or any "what is my IP" page while connected) shows a Cloudflare address instead of your server's.

</div>

<div class="mistakes">

**Common mistake:** treating WARP as a replacement server. WARP here is chained **after** your selected profile, so your config must still work — if the config is dead, WARP cannot rescue the connection. It is an exit, not a free standalone server.

</div>

**Undo:** set `Exit through` back to `Selected profile`.

## Send one config to your phone {#send-config}

**Goal:** move a single working config to another device without retyping anything.

**You need:** the config in RebConnect, and the other device able to scan a QR code or receive a link.

1. Right-click the profile → `Share` → `QR code and link`.
2. Scan the QR code with the other device's app, or copy the link and send it to yourself.
3. On the other device, import it the way that app expects. If the other device also runs RebConnect, `Copy deep link` gives a `rebconnect://add/…` link that imports in one click.

<div class="example">

**Example:** a profile named "DE — main" on this computer. You open `Share` → `QR code and link`, scan the code with the phone's app, and "DE — main" appears there ready to test — no server address, port or password typed by hand.

</div>

<div class="verify">

**Check it worked:** the profile appears on the other device with the same name and passes its own test there.

</div>

<div class="mistakes">

**Common mistakes:** posting the share link publicly or sending it through a channel you do not trust — a share link is a credential. And using the `rebconnect://add/…` deep link for an app that is not RebConnect; other apps take the QR code or link, imported the way that app expects.

</div>

**Undo:** delete the profile on the other device.

## Tidy a huge group {#tidy-group}

**Goal:** a subscription with hundreds of configs becomes a short list of ones that work, and stays that way.

**You need:** the group, and five minutes.

1. Right-click the group → `Test` → `URL test`, and let it finish.
2. Right-click the group → `Clean up` → `Remove unavailable`, then `Remove duplicates`.
3. Make it permanent with filters instead of repeating cleanup: group editor → `Advanced` → `Filter`. For example `Countries` = `DE,NL` to keep only those exits, or `Remove matching` = `expire|traffic` to drop display-only entries. See [filter examples](@/guides/subscriptions.md#filter).
4. Optionally, in the same Advanced dialog, enable `Run URL test` after each update with sorting by latency, so new servers arrive tested and ranked.
5. Press `Update now` and read the change report to confirm the group shrank the way you intended.

<div class="example">

**Example values:** `Countries` = `DE,NL` keeps only German and Dutch exits, and `Remove matching` = `expire|traffic` drops the provider's display-only entries. With `Run URL test` after each update and sorting by latency, the group stays short, tested and ranked on its own.

</div>

<div class="verify">

**Check it worked:** the group holds only working configs, the fastest is near the top, and the next automatic update keeps it that way.

</div>

<div class="mistakes">

**Common mistakes:** relying on one-off cleanup alone — `Remove unavailable` fixes today's list, but without filters you will be repeating it after updates. And setting filters without pressing `Update now` and reading the change report, so you never confirm the group shrank the way you intended.

</div>

**Undo:** clear the filter fields and update again — the provider's full list comes back, because filters never change what the provider sends.

## Move to a new computer {#move}

**Goal:** groups, routing, settings and OTP entries arrive on the new machine exactly as they were.

**You need:** RebConnect installed on both machines, and a channel you trust for the backup file.

1. On the old machine: `Basic Settings` → `Backup`, tick the parts you want, then `Create backup`. Or upload to your WebDAV if you use it.
2. Move the backup file to the new machine through a channel you trust.
3. On the new machine: `Restore from backup` (or `Restore from WebDAV`) and pick the same parts.
4. Review host-level settings after restore: API key, kill switch and inbound authentication come with the Settings part, and they may not suit the new machine or network.
5. Run a URL test on a known config before relying on the setup.

<div class="example">

**Example:** you tick the parts you want — including Settings, so API key, kill switch and inbound authentication travel too — create the backup on the old machine, carry the file over a channel you trust, and restore the same parts on the new machine. Groups, routing profiles and OTP entries are then present, and a URL test on a known config returns a latency.

</div>

<div class="verify">

**Check it worked:** groups, routing profiles and OTP entries are present, and a URL test on a known config returns a latency. Full detail in [OTP and backup](@/guides/otp_backup.md#backup).

</div>

<div class="mistakes">

**Common mistakes:** treating the backup file as protected — it is **not encrypted**, so move it only through a channel you trust and delete stray copies once the move is done. Skipping the host-level review after restore, even though API key, kill switch and inbound authentication may not suit the new machine or network. And relying on the setup before a URL test on a known config proves it works here.

</div>

**Undo:** restore again from an older backup, or delete the imported groups.
