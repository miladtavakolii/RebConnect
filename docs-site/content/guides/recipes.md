+++
title = "Recipes"
description = "Goal-first setups: local sites direct, one app through a second config, service-ready configs, sharing, no leaks, moving machines."
weight = 25
toc = true
+++

Each recipe is a goal, the steps, and how to verify it worked. The feature pages linked inside explain every option.

## Local sites direct, everything else proxied {#local-direct}

1. `Routing` → `Download a ready-made profile` → your country (Iran, China or Russia). Confirm the import.
2. Click the downloaded profile to make it active, or pick it in the Home connect card's `Routing` row.
3. Connect with System Proxy or Tun Mode.

**Check it worked:** `Routing` → `Route lookup` for a local domain says Direct, for a foreign one Proxy. In `Connections`, local sites show the direct outbound.

## One app or site through a second config {#second-config}

You have a fast config for browsing and a clean one for a specific service or game.

1. Make sure both configs are in your groups; the second one does not need to be started separately.
2. `Routing` → `Send traffic through another config`. Match `App name` or `Domain and its sub-domains`, type the value, choose the second config.
3. Start your main config and connect.

**Check it worked:** in `Connections`, that app or site shows the second config as its outbound and the rule you just made when you hover. Everything else shows the main config. To undo, remove the rule from the Routing page list.

## Find a config that works for a service {#service-ready}

1. Right-click the group → `Test` → `URL test`. Dead configs show `Timeout`.
2. Select the survivors → `Test` → `Service check`. Icons show which services work from each exit, and the tooltip gives regions.
3. In the table layout, filter the Exit IP column, for example `gemini+US` for Gemini seeing the US, or `!netflix` for exits Netflix refuses.
4. For a full pipeline, `Test` → `Compound test`: URL test, then service check, then speed, each step only on survivors.

**Check it worked:** the chosen config shows a latency, a flag, and green service icons before you ever connect to it.

## Always the fastest working config {#always-fastest}

1. `+` → `Enter manually`, type **Auto Selector**.
2. Tick the groups to pool, optionally restrict `Only countries`, and leave `Choose` on `Fastest`.
3. Start the selector like any profile, with System Proxy or Tun Mode.

**Check it worked:** `Settings` → `Tools` → `Auto Selector Stats` shows the member carrying traffic, standbys ready, and the last switch reason. If one config must win for a while, pin it there with `Use this profile`.

## Share the connection with a phone or console {#share}

1. Connect this computer first.
2. `Settings` → `Network` → `Allow other devices to connect`.
3. `Basic Settings` → `Connection` → turn on `Enable authorization` and set a username and password.
4. On the phone or console, set the proxy to this computer's LAN address, port `2080`, with those credentials.

**Check it worked:** the sidebar status shows the LAN address instead of `127.0.0.1`, and the other device appears as a source in `Connections`. Turn sharing off when you are done, especially on shared networks.

## Nothing leaks if the tunnel drops {#no-leaks}

1. Connect with `Tun Mode`.
2. `Settings` → `Network` → turn on `Kill switch`.
3. Optionally turn on `Remember last profile` and `Start with system` so a restart returns to the same state.

**Check it worked:** stop the profile. Pages should fail to load instead of loading directly. Start the profile again and they load through the tunnel. Do this check with a harmless site, not a sensitive account.

## Move to a new computer {#move}

1. Old machine: `Basic Settings` → `Backup`, tick the parts you want, `Create backup`. Or upload to your WebDAV.
2. New machine: install RebConnect, then `Restore from backup` or `Restore from WebDAV` and pick the same parts.
3. Review host-level settings after restore: API key, kill switch and inbound authentication come with the Settings part.

**Check it worked:** groups, routing profiles and OTP entries are present, and a URL test on a known config returns a latency. Remember the backup file is not encrypted; move it through a channel you trust and delete stray copies.
