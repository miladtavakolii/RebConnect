+++
title = "Troubleshooting"
description = "Fixes named by the exact message or symptom: Unavailable, Unknown, no internet, subscription reports, Tun and macOS issues."
weight = 20
toc = true
+++

Every entry below is named by what you actually see on screen, so you can find yours by matching the message rather than by guessing at the mechanism. If you do not know which entry is yours, start at the [diagnostic ladder](@/help/_index.md#ladder) and work down it first. Each entry follows the same shape — **Symptom** (what you see), **Cause** (why it happens), **Check** (how to confirm that cause), **Fix** (what to change), and **Verify** (how to prove it worked). Read them in that order and stop as soon as a check disagrees with the cause: the entry you are in is then the wrong one, and the check that disagreed tells you where to go next.

## "Unavailable" or "Timeout" on every config {#unavailable}

**Symptom:** every config you test reports `Unavailable` or `Timeout`, with no latency figure for any of them.

**Cause:** the URL test request failed through those profiles. That can mean your own network is down, the subscription behind the configs has expired, the configs are stale, or the default test address itself is blocked — the test cannot distinguish these on its own.

**Check:** work through the possibilities in order. First confirm your own network works without RebConnect. Then look for an expired subscription: a red group name and an expiry badge. Then update the subscription and retest. If the default test address may be blocked, open **Basic Settings** → **Testing** and try a different **Latency Test URL**.

**Fix:** fix whichever check failed — restore your network, renew or update the subscription, or keep the alternative **Latency Test URL**. If one config works and the others do not, those servers are down or filtered; that is provider territory, and no local setting will revive them.

**Verify:** rerun the URL test. At least the configs whose cause you fixed should now answer with a latency figure instead of `Unavailable` or `Timeout`.

## "Unknown" test result {#unknown}

**Symptom:** a config's test result reads `Unknown` rather than a latency, `Unavailable`, or `Timeout`.

**Cause:** the test itself was inconclusive, usually because your local network dropped during the test. `Unknown` is not counted as a dead config, and auto-clear will not delete it.

**Check:** note whether your connection was stable while the test ran, then retest the same config on a stable connection.

**Fix:** usually nothing needs fixing beyond retesting. Setting a **Direct Test URL** in the Testing settings helps RebConnect tell local outages apart from dead profiles in future tests.

**Verify:** on a stable connection the same config produces a definite result — a latency if it works, or `Unavailable` if it genuinely does not.

## "Connect OK" instead of a latency {#connect-ok}

**Symptom:** the test result reads `Connect OK` where other configs show a number of milliseconds.

**Cause:** this is normal for OpenVPN, OpenConnect and IKEv2 profiles that connected without a latency figure. The profile works; there is simply no millisecond number to show.

**Check:** confirm the profile is one of those types and that traffic actually passes when you start it.

**Fix:** none. `Connect OK` is a success result, not a degraded one.

**Verify:** start the profile and load a page through it; it should work exactly as a config with a latency figure does.

## "Not Running" but the internet works {#not-running}

**Symptom:** the status reads `Not Running`, yet browsing and everything else still work.

**Cause:** no profile is started, so traffic is going direct, outside RebConnect. A working internet connection in this state is expected — it is simply not proxied.

**Check:** look at the status area and confirm no profile is started. Note also the related case: if only the browser is proxied, **System Proxy** is on and Tun is off; that is expected coverage, not a fault.

**Fix:** start a profile, then turn on **System Proxy** or **Tun Mode**, depending on how much of the computer you want covered.

**Verify:** the status no longer reads `Not Running`, and the traffic you meant to proxy now goes through the started profile.

## "Local proxy only" {#local-proxy-only}

**Symptom:** the status reads `Local proxy only` even though a profile is running.

**Cause:** a profile runs, but neither **System Proxy** nor **Tun Mode** is on, so only programs explicitly pointed at `127.0.0.1:2080` are proxied. Everything else goes direct.

**Check:** confirm on the Home connect card that both modes are off while the profile itself is started.

**Fix:** turn on a mode on the Home connect card — **System Proxy** for programs that follow it, **Tun Mode** for the whole computer.

**Verify:** the `Local proxy only` status clears, and a program that was previously going direct now goes through the profile.

## No internet with nothing running {#no-internet}

**Symptom:** the internet stops working entirely, even though no profile is started.

**Cause:** the kill switch is on. It blocks traffic outside RebConnect even with no profile started, by design.

**Check:** open **Settings** → **Network** and see whether the kill switch is enabled. Also recall how RebConnect was last closed: if it was killed rather than quit, leftover rules may still be in place.

**Fix:** either start a profile, so traffic has its intended path, or turn the kill switch off in **Settings** → **Network**. If RebConnect was killed rather than quit, reopen it and toggle the switch off to clear the leftover rules.

**Verify:** with a profile started, traffic flows through it; with the switch off and nothing running, direct traffic works again.

> [!WARNING]
> The kill switch keeps blocking outside traffic while it is on, including when no profile is running. Turning it off restores direct access — and removes that protection.

## Browser works, game or terminal does not {#partial-coverage}

**Symptom:** the browser is proxied correctly, but a game, a terminal, or another program is not.

**Cause:** **System Proxy** only covers programs that follow it; programs that ignore it go direct. If **Tun Mode** is already on and one app still goes direct, a direct rule or a private-range bypass may be sending it out.

**Check:** confirm which mode is on. If Tun is on, open **Connections**, find the app, and read its outbound and the matched rule.

**Fix:** turn on **Tun Mode** for whole-computer coverage. If a rule is the cause, adjust that rule so the app no longer matches the direct or bypass path.

**Verify:** the app now appears in **Connections** with the expected outbound, and it behaves as proxied rather than direct.

## Subscription update left the group unchanged {#sub-unchanged}

**Symptom:** you update a subscription and the group comes back exactly as it was.

**Cause:** that is protection, not failure. The response was empty, an HTML page, all filtered out by your group filters, or refused for HWID — and in each case RebConnect kept the existing configs rather than replacing them with nothing.

**Check:** read the update report; it says which of those happened.

**Fix:** match the fix to the report. For an HTML response, try the group's **Advanced** request options: TLS 1.2, HTTP/1.1, or a different User Agent. For HWID, decide whether to send it. For filters, loosen **Keep only matching** or the country rules.

**Verify:** update again; this time the report shows configs actually arriving and the group changing to match the provider's current list.

> [!NOTE]
> An unchanged group after an update means the old configs were deliberately preserved. Treat the report as the diagnosis, not as an error to dismiss.

## Subscription configs disappeared after update {#sub-removed}

**Symptom:** configs that were in the group before an update are gone afterwards.

**Cause:** the provider stopped sending them, and reconcile deleted them to match the provider's current list. The change report lists exactly which ones were removed.

**Check:** open the change report from the update and confirm the missing configs are the ones listed as removed.

**Fix:** if tested-good configs should survive provider drops, turn on **Keep working profiles** in the group's Advanced settings, so future updates retain them.

**Verify:** on the next update, a config the provider drops but that tests good is kept instead of deleted.

## A site goes through the wrong config {#wrong-exit}

**Symptom:** a site exits through a different config — or a different country — than the one your rules intend.

**Cause:** common causes are a per-group routing profile overriding the global one, an earlier rule matching before the rule you expected, or the app using a different domain than the one you ruled.

**Check:** run **Route lookup** for the domain first. If the lookup is right but live traffic is wrong, open **Connections**, find the app, and read the matched rule on hover.

**Fix:** correct whichever cause the check exposed — the overriding group profile, the earlier rule, or the domain in your rule. You can also reroute directly from the connection's right-click menu.

**Verify:** reload the site and watch **Connections**: the matched rule and outbound are now the ones you intended.

## Second-config rule broke the configuration {#missing-target}

**Symptom:** RebConnect warns that a routing rule points at a profile that no longer exists, and the configuration is broken.

**Cause:** the profile a second-config rule points to was deleted, leaving the rule with a missing target.

**Check:** open the Routing page and find the rule whose target is reported missing.

**Fix:** remove the rule, retarget it to an existing profile, or restore the deleted profile from a backup. RebConnect warns about missing targets instead of silently sending that traffic elsewhere, so the warning itself is the safeguard working.

**Verify:** the warning is gone and the configuration applies cleanly, with the rule pointing at a profile that exists.

## Tun Mode fails to start {#tun-fails}

**Symptom:** **Tun Mode** refuses to start, or fails as soon as you turn it on.

**Cause:** the core may lack the privileges it asked for, another VPN or Tun client may be holding the routes, or — on Linux — the adapter address ranges may collide with your LAN.

**Check:** confirm **Disable privilege request** is off in **Basic Settings** → **Security**, so the core is allowed to ask. Check whether another VPN or Tun client is connected. On Linux, compare the adapter address ranges with your LAN's range.

**Fix:** grant the core privileges when asked. Disconnect the conflicting VPN or Tun client and retry. Use **Restart core** in **Tun Settings** after a failed start. On Linux, resolve any address-range collision with your LAN.

**Verify:** **Tun Mode** starts and stays on, and whole-computer traffic goes through the profile.

## macOS will not open the app {#macos-quarantine}

**Symptom:** macOS refuses to open RebConnect, or privilege escalation fails when it does open.

**Cause:** the quarantine flag is still on the app, or the app is being run from `~/Downloads` instead of `/Applications`.

**Check:** confirm where the app lives. If privilege escalation fails, it is probably still in `~/Downloads`.

**Fix:** move the app to `/Applications` before first launch, and remove the quarantine flag:

```text
xattr -d com.apple.quarantine /Applications/RebConnect.app
```

**Verify:** the app opens from `/Applications`, and privilege escalation succeeds when a mode asks for it.

## WARP is slow or blocked {#warp-blocked}

**Symptom:** WARP profiles are slow, or WARP traffic is blocked outright, and some sites reject the connection.

**Cause:** the WARP identity may not be generated yet, the current endpoint may be a poor or filtered one, WireGuard or UDP may be filtered on your network, or the site may reject Cloudflare addresses.

**Check:** confirm the identity exists. Then right-click a WARP profile, choose **Find WARP endpoint**, filter by node, and compare the latency of the results.

**Fix:** generate the identity if you have not, then switch to a low-latency endpoint from the finder. If WireGuard is filtered, switch the WARP mode to AmneziaWG or MASQUE; if UDP is blocked, use MASQUE with HTTP/2. Sites that reject Cloudflare addresses need a **Bypass WARP** rule.

**Verify:** the WARP profile tests at a usable latency, and the sites that failed either load through WARP or bypass it under the new rule.

## Encrypted Happ link refused {#happ-refused}

**Symptom:** importing a `happ://crypt…` link is refused.

**Cause:** `happ://crypt…` links are encrypted for Happ only; no other client can read them.

**Check:** look at the link's scheme. If it begins `happ://crypt`, this entry is the whole story — the link itself is the problem, not your setup.

**Fix:** ask the provider for a standard subscription link or a `rebconnect://addsub/…` link; any panel can serve those.

**Verify:** the standard or `rebconnect://addsub/…` link imports and the subscription group appears.

## Global hotkeys do nothing {#hotkeys}

**Symptom:** pressing your global hotkeys has no effect.

**Cause:** hotkeys start unbound, so nothing is assigned until you set them. On Linux they need X11 or KDE/Wayland; other Wayland sessions may not support them. A chord without Ctrl, Alt or Meta is also rejected unless it is an F-key.

**Check:** open **Integration Settings** → **Global Hotkeys** and see what is actually bound; on Linux, the tab itself says whether your session supports them.

**Fix:** bind the hotkeys there, using a chord that includes Ctrl, Alt or Meta, or an F-key. On an unsupported Wayland session, there is nothing to fix inside RebConnect.

**Verify:** each bound chord triggers its action while another program has focus.

## Group name is red {#expired-group}

**Symptom:** the group name is red and its configs fail tests.

**Cause:** the subscription expiry date has passed, or the traffic quota is used up.

**Check:** the subscription card shows the expiry badge and the used/total traffic; one of the two will explain the red name.

**Fix:** renew with the provider, then update the subscription. If you have already renewed, the update is what clears the red — renewing alone does not change what RebConnect last fetched.

**Verify:** the group name returns to its normal colour and the URL test answers again.

## Red dot on the group info button {#announcement-dot}

**Symptom:** a red dot sits on the group's info icon.

**Cause:** an unread provider announcement. It is not an error, and nothing is broken.

**Check:** open the group's details dialog and read the announcement.

**Fix:** none needed; opening the dialog marks the announcement read.

**Verify:** the dot is gone. If it returns after every update, the provider is still sending the announcement, and it will keep reappearing until they stop.

## Tests are slow but browsing is fine {#slow-test}

**Symptom:** latency numbers look bad, yet pages load well through the same configs.

**Cause:** the URL test measures one request to the **Latency Test URL**, which may itself be far away or filtered. It is a comparison tool between configs, not a speedometer for your browsing.

**Check:** run the **Exit IP** test and load a real page through the profile; if both are fine, the config is fine and the test address is the problem.

**Fix:** if the default test URL is the cause, set another in **Basic Settings** → **Testing**.

**Verify:** the numbers become consistent between configs, even if the absolute value stays high.

## Exit country is not the one in the name {#exit-mismatch}

**Symptom:** a config named for one country exits in another.

**Cause:** names are provider labels, not measurements. Servers move, and some providers route several countries through one exit.

**Check:** trust the **Exit IP** test's flag and country, not the name in the list.

**Fix:** filter or rename by the tested country, or ask the provider to correct the label.

**Verify:** the flag in the list matches the country the service you open actually sees.

## One service fails its check, others pass {#service-fails}

**Symptom:** the service check is green except for one service — say, a streaming or AI service.

**Cause:** that service rejects this exit's address range, often datacenter or Cloudflare ranges. The config itself is working; the service is refusing the address it arrives from.

**Check:** try another config and another country, and check whether WARP exit is on, since a Cloudflare range is a common trigger.

**Fix:** use a config the service accepts, or add a **Bypass WARP** rule if WARP is the cause.

**Verify:** the service check passes and the real service loads, not just the check.

## Pasting a link does nothing {#paste-nothing}

**Symptom:** Ctrl+V or **Paste from clipboard** adds nothing, or an import report appears instead of a profile.

**Cause:** the clipboard held a web page, a link with spaces in it, an encrypted wrapper link, or an uppercase scheme — none of which is an importable link as pasted.

**Check:** paste into a text editor first and look at what is actually there, character for character.

**Fix:** copy the original link again, whole, from the provider message. If it is a `happ://crypt…` link, ask for a standard link instead.

**Verify:** the profile or group appears, and the import report is empty.

## QR scan finds nothing {#qr-nothing}

**Symptom:** **Scan QR code** hides the window, waits, and imports nothing.

**Cause:** the code was too small, partly covered, or on a screen that was not captured.

**Check:** make sure the whole code is visible on the captured screen, large enough to read, with nothing overlapping it.

**Fix:** enlarge the code so it is fully visible, then scan again. Or save the QR as an image and use **Import from file** instead.

**Verify:** the imported profile appears in the **Default** group.

## I cannot change a profile's type {#type-locked}

**Symptom:** the type field is fixed while you edit a profile; it cannot be changed.

**Cause:** type is chosen at creation. The fields differ too much between types to convert one into another safely, so editing keeps the original type.

**Check:** see whether a share link exists for the correct type — pasting it is the fastest way to get a correctly typed profile.

**Fix:** add a new profile of the right type, or paste the share link, copy the values across, and delete the old profile.

**Verify:** the new profile passes the URL test before you delete the old one, so you are never left without a working copy.

## Auto Selector keeps switching {#selector-switching}

**Symptom:** the exit country changes often, or sessions drop each time Auto Selector switches.

**Cause:** the members have similar latency, so the lead keeps changing hands, or the best member is unstable and keeps failing its checks.

**Check:** open **Auto Selector Stats** and look at checks, failures and last OK per member; the pattern there shows whether the pool is too evenly matched or one member is flapping.

**Fix:** raise the switch tolerance, restrict the pool to steadier countries, or pin a preferred profile.

**Verify:** Stats shows one member holding for a long stretch instead of the lead rotating.

## Connections page is empty {#connections-empty}

**Symptom:** traffic flows, but **Connections** shows nothing at all.

**Cause:** connection statistics are disabled, or no profile is running, so nothing passes through RebConnect to be listed.

**Check:** look at **Basic Settings** → **Core** for the connection statistics setting, and at the status area to confirm a profile is actually running.

**Fix:** enable connection statistics and start a profile.

**Verify:** opening a page adds a row to **Connections** within a second.

## Phone cannot use the shared proxy {#lan-phone}

**Symptom:** the phone times out when pointed at your computer's proxy.

**Cause:** other devices are not allowed, the phone has the wrong address or port, or a firewall blocks `2080`.

**Check:** confirm **Allow other devices** is on, the computer's LAN address is current, and the phone's proxy is that address with port `2080`.

**Fix:** correct the address on the phone, allow the port through the firewall, and keep the computer awake and connected while the phone uses it.

**Verify:** the phone loads a page through the proxy, and its connection appears in **Connections** on the computer.

## DNS names do not resolve in Tun Mode {#dns-fails}

**Symptom:** sites fail by name but work by address, and only in **Tun Mode**.

**Cause:** the routing profile's DNS settings point at a resolver that is unreachable through the tunnel, so names never resolve even though the tunnel itself carries traffic.

**Check:** open the profile's DNS tab and inspect the remote and direct servers, and whether DNS routing is on.

**Fix:** return DNS to the global default, or set a resolver you know answers. See [DNS and WARP](@/guides/dns_warp.md#dns) for how the pieces fit together.

**Verify:** names resolve and pages load with Tun still on — turning Tun off to make it work is not the fix, only a confirmation of the cause.

## Backup restore asks for a restart, or refuses the file {#restore-refused}

**Symptom:** a restore finishes but nothing changes until you restart, or the backup file is rejected outright.

**Cause:** restored settings apply on restart by design, so the delay is expected. Rejection means the file is not a `.thrbackup` or is damaged.

**Check:** check the file extension, and that the file came from a RebConnect backup rather than a subscription export.

**Fix:** restart when asked. For a refused file, re-export the backup from the source machine and restore the fresh copy.

**Verify:** after the restart, groups, routing and settings match the source machine.

## Web UI or API cannot be reached {#api-unreachable}

**Symptom:** `rebctl web` or a script cannot connect to the Web UI or API.

**Cause:** headless is not running, the API is off or on another port, or the key file path is wrong.

**Check:** run `RebConnect --health` first, then `--print-connection` to see the real `REBCONNECT_ADDR` and `REBCONNECT_KEY_FILE` values instead of assuming them.

**Fix:** start headless first, align the environment with what `--print-connection` reports, and remember the API is loopback-only until you open it.

**Verify:** the UI loads on `127.0.0.1:9096` and the health check returns JSON.
