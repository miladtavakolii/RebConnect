+++
title = "Recipes"
description = "Goal-first setups: local sites direct, one app through a second config, service-ready configs, sharing, no leaks, moving machines."
weight = 25
toc = true
+++

Each recipe is a goal, what you need before starting, the steps, and how to verify it worked — plus how to undo it. The feature pages linked inside explain every option in full. You do not need to read them first; follow the recipe, and dive deeper only if a step surprises you.

## Local sites direct, everything else proxied {#local-direct}

**Goal:** domestic sites and services load directly at full speed, while everything else goes through your config. This is the setup most people want day to day.

**You need:** one working config, and a country with a ready-made profile (Iran, China or Russia).

1. `Routing` → `Download a ready-made profile` → your country. Confirm the import.
2. Click the downloaded profile to make it active, or pick it in the Home connect card's `Routing` row.
3. Start your config and connect with System Proxy or Tun Mode.

<div class="example">

**Example values:** with the Iran profile active, a local bank site opens directly (the bank sees your real address, as it expects), while a foreign site exits through your config. If the bank still complains, it may be seeing the proxy because a per-group routing profile overrides the global one — check the group's `Routing Profile` option in the [subscriptions guide](@/guides/subscriptions.md#group-options).

</div>

<div class="verify">

**Check it worked:** `Routing` → `Route lookup` for a local domain says Direct, for a foreign one Proxy. In `Connections`, local sites show the direct outbound. **Undo:** pick the `Default` routing profile again; nothing else changes.

</div>

## One app or site through a second config {#second-config}

**Goal:** most traffic uses your fast config, but one app or site uses a different config — a clean exit for a service, a nearby server for a game — at the same time, in the same core.

**You need:** two working configs. The second one does not need to be started separately.

1. Make sure both configs are in your groups and each passes a URL test on its own.
2. `Routing` → `Send traffic through another config`.
3. Choose what to match: `App name` for a program, or `Domain and its sub-domains` for a site. Type the value, for example the app's executable name or `example.com`.
4. Choose the second config as the target and save the rule.
5. Start your main config and connect.

<div class="verify">

**Check it worked:** open the app or site, then look at `Connections`: that traffic shows the second config as its outbound, and hovering shows the rule you just made. Everything else shows the main config. **Undo:** remove the rule from the Routing page list; the configs themselves are untouched.

</div>

<div class="mistakes">

**Common mistake:** matching the app by its display name when the rule wants the executable name. If `Connections` shows the app under a different name than you typed, copy that exact name into the rule.

</div>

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

**Check it worked:** the chosen config shows a latency, a flag, and green service icons before you ever connect to it — and the service opens without a region complaint once connected. **Undo:** nothing to undo; tests never change your connection.

</div>

## Always the fastest working config {#always-fastest}

**Goal:** stop choosing configs by hand. When a server dies or slows down, you are moved to a good one automatically.

**You need:** a group with several working configs.

1. `+` → `Enter manually` (Ctrl+N), and leave the type as **Auto Selector**. Name it "Auto — fastest".
2. Tick the groups to pool in `Profiles from`. The summary line confirms how many profiles qualify.
3. Optionally restrict `Only countries`, for example `DE,NL`, if exits must stay in certain countries. Run a group URL test first so exit countries are known; untested profiles are skipped by this filter.
4. Leave `Choose` on `Fastest` and the other defaults as they are.
5. Save, then start the selector like any profile, with System Proxy or Tun Mode.

<div class="verify">

**Check it worked:** `Settings` → `Tools` → `Auto Selector Stats` shows the member carrying traffic, standbys ready, and the last switch reason. If one config must win for a while, pin it there with `Use this profile`, and release it with `Back to automatic`. **Undo:** stop the selector and start a normal profile; delete the selector whenever you like — the pooled profiles are unaffected.

</div>

## Share the connection with a phone or console {#share}

**Goal:** devices that cannot run RebConnect — a console, a TV, a phone on the same Wi-Fi — use this computer's tunnel.

**You need:** this computer connected first, and both devices on the same local network.

1. Connect this computer and confirm pages load through the tunnel.
2. `Settings` → `Network` → turn on `Allow other devices to connect`.
3. `Basic Settings` → `Connection` → turn on `Enable authorization` and set a username and password. Do not skip this on any network you do not fully control.
4. Find this computer's LAN address (the sidebar status shows it once sharing is on).
5. On the phone or console, set the proxy to that LAN address, port `2080`, with the username and password from step 3.

<div class="example">

**Example values:** if the status area shows the LAN address `192.168.1.50`, the phone's proxy is host `192.168.1.50`, port `2080`, plus your chosen username and password. If the phone cannot connect, check that both devices are really on the same Wi-Fi and that the computer's firewall is not blocking RebConnect.

</div>

<div class="verify">

**Check it worked:** the sidebar status shows the LAN address instead of `127.0.0.1`, the other device appears as a source in `Connections`, and its traffic exits through your config. **Undo:** turn off `Allow other devices to connect` when you are done, especially on shared networks.

</div>

## Nothing leaks if the tunnel drops {#no-leaks}

**Goal:** if the tunnel fails, traffic stops instead of silently going direct and exposing your real address.

**You need:** a working config and Tun Mode (the kill switch guards the whole machine, so Tun is the right pairing).

1. Connect with `Tun Mode` and confirm it works normally first.
2. `Settings` → `Network` → turn on `Kill switch`.
3. Optionally turn on `Remember last profile` and `Start with system` so a restart returns to the same protected state.

<div class="verify">

**Check it worked:** stop the profile. Pages should fail to load instead of loading directly. Start the profile again and they load through the tunnel. Do this check with a harmless site, not a sensitive account. **Undo:** turn `Kill switch` off — but only while you understand that a dropped tunnel then means direct traffic. Details in the [kill switch guide](@/guides/kill_switch.md).

</div>

<div class="mistakes">

**Common mistake:** testing the kill switch by unplugging the network. That tests your Wi-Fi, not the kill switch. Stopping the profile while the network stays up is the honest test.

</div>

## Block ads everywhere {#block-ads}

**Goal:** ad and tracker domains never connect, in every app, without a browser extension.

**You need:** any working setup; this is one routing option.

1. Open `Routing`.
2. In `Options`, turn on `Block ads`.
3. Connect as usual. The option applies to the active routing profile's traffic immediately.

<div class="verify">

**Check it worked:** open a page you know carries ads; the ad slots stay empty, and `Connections` shows those domains hitting the block outbound. **Undo:** turn `Block ads` off. If a site breaks because it serves its own content from an ad domain, that is the trade-off — turn it off, or route that one site direct with a rule from the [routing rules guide](@/guides/routing_rules.md).

</div>

## Exit through WARP instead of your server {#warp-exit}

**Goal:** your traffic still travels through your config, but the final exit the internet sees is Cloudflare WARP. Useful when a service distrusts your server's address range but accepts WARP.

**You need:** a working config. No WARP account or license is involved.

1. `Routing` → `Exit through` → choose `Cloudflare WARP`.
2. If RebConnect asks to generate a WARP identity, confirm; it registers an anonymous device with Cloudflare. See [DNS, WARP and IP lists](@/guides/dns_warp.md) for the identity options.
3. Connect with your usual config.

<div class="verify">

**Check it worked:** an exit-IP check (profile menu → `Test` → `Exit IP`, or any "what is my IP" page while connected) shows a Cloudflare address instead of your server's. **Undo:** set `Exit through` back to `Selected profile`. Note the order: WARP is chained **after** your selected profile, so your config must still work — WARP here is an exit, not a replacement server.

</div>

## Send one config to your phone {#send-config}

**Goal:** move a single working config to another device without retyping anything.

**You need:** the config in RebConnect, and the other device able to scan a QR code or receive a link.

1. Right-click the profile → `Share` → `QR code and link`.
2. Scan the QR code with the other device's app, or copy the link and send it to yourself.
3. On the other device, import it the way that app expects. If the other device also runs RebConnect, `Copy deep link` gives a `rebconnect://add/…` link that imports in one click.

<div class="verify">

**Check it worked:** the profile appears on the other device with the same name and passes its own test there. **Undo:** delete it on the other device. Remember a share link is a credential — send it through a channel you trust, and never post it publicly.

</div>

## Tidy a huge group {#tidy-group}

**Goal:** a subscription with hundreds of configs becomes a short list of ones that work, and stays that way.

**You need:** the group, and five minutes.

1. Right-click the group → `Test` → `URL test`, and let it finish.
2. Right-click the group → `Clean up` → `Remove unavailable`, then `Remove duplicates`.
3. Make it permanent with filters instead of repeating cleanup: group editor → `Advanced` → `Filter`. For example `Countries` = `DE,NL` to keep only those exits, or `Remove matching` = `expire|traffic` to drop display-only entries. See [filter examples](@/guides/subscriptions.md#filter).
4. Optionally, in the same Advanced dialog, enable `Run URL test` after each update with sorting by latency, so new servers arrive tested and ranked.
5. Press `Update now` and read the change report to confirm the group shrank the way you intended.

<div class="verify">

**Check it worked:** the group holds only working configs, the fastest is near the top, and the next automatic update keeps it that way. **Undo:** clear the filter fields and update again — the provider's full list comes back, because filters never change what the provider sends.

</div>

## Move to a new computer {#move}

**Goal:** groups, routing, settings and OTP entries arrive on the new machine exactly as they were.

**You need:** RebConnect installed on both machines, and a channel you trust for the backup file.

1. Old machine: `Basic Settings` → `Backup`, tick the parts you want, `Create backup`. Or upload to your WebDAV if you use it.
2. Move the backup file to the new machine through a channel you trust.
3. New machine: `Restore from backup` (or `Restore from WebDAV`) and pick the same parts.
4. Review host-level settings after restore: API key, kill switch and inbound authentication come with the Settings part, and they may not suit the new machine or network.
5. Run a URL test on a known config before relying on the setup.

<div class="verify">

**Check it worked:** groups, routing profiles and OTP entries are present, and a URL test on a known config returns a latency. **Undo:** restore again from an older backup, or delete the imported groups. Remember the backup file is not encrypted; delete stray copies once the move is done. Full detail in [OTP and backup](@/guides/otp_backup.md#backup).

</div>
