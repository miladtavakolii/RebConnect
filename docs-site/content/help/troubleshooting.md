+++
title = "Troubleshooting"
description = "Fixes named by the exact message or symptom: Unavailable, Unknown, no internet, subscription reports, Tun and macOS issues."
weight = 20
toc = true
+++

Entries are named by what you see. Start at the [diagnostic ladder](@/help/_index.md#ladder) if you do not know which entry is yours. Newer entries follow one shape — **Symptom** (what you see), **Cause** (why it happens), **Check** (how to confirm), **Fix** (what to change), **Verify** (how to prove it worked) — so you can stop as soon as a check disagrees.

## "Unavailable" or "Timeout" on every config {#unavailable}

The URL test request failed through those profiles. Check in order: your own network works without RebConnect; the subscription is not expired (group name red, expiry badge); update the subscription and retest; try `Basic Settings` → `Testing` with a different Latency Test URL if the default is blocked. If one config works and others do not, those servers are down or filtered; that is provider territory.

## "Unknown" test result {#unknown}

The test itself was inconclusive, usually because your local network dropped during the test. It is not counted as a dead config and auto-clear will not delete it. Retest on a stable connection. Setting a `Direct Test URL` in Testing settings helps RebConnect tell local outages from dead profiles.

## "Connect OK" instead of a latency {#connect-ok}

Normal for OpenVPN, OpenConnect and IKEv2 profiles that connected without a latency figure. The profile works; there is simply no millisecond number to show.

## "Not Running" but the internet works {#not-running}

No profile is started and traffic is direct. Start a profile and turn on System Proxy or Tun Mode. If only the browser is proxied, System Proxy is on and Tun is off; that is expected coverage, not a fault.

## "Local proxy only" {#local-proxy-only}

A profile runs, but neither System Proxy nor Tun Mode is on, so only programs pointed at `127.0.0.1:2080` are proxied. Turn on a mode on the Home connect card.

## No internet with nothing running {#no-internet}

The kill switch is on. It blocks traffic outside RebConnect even with no profile started. Start a profile, or turn it off in `Settings` → `Network`. If RebConnect was killed rather than quit, reopen it and toggle the switch off to clear leftover rules.

## Browser works, game or terminal does not {#partial-coverage}

System Proxy only covers programs that follow it. Turn on Tun Mode for whole-computer coverage. If Tun is on and one app still goes direct, check `Connections` for its outbound and the matched rule; a direct rule or private-range bypass may be sending it out.

## Subscription update left the group unchanged {#sub-unchanged}

That is protection, not failure. The response was empty, an HTML page, all filtered out by your group filters, or refused for HWID. The report says which. For HTML, try the group's `Advanced` request options: TLS 1.2, HTTP/1.1, or a different User Agent. For HWID, decide whether to send it. For filters, loosen `Keep only matching` or country rules.

## Subscription configs disappeared after update {#sub-removed}

The provider stopped sending them and reconcile deleted them; the change report lists them. Turn on `Keep working profiles` in the group's Advanced settings if tested-good configs should survive provider drops.

## A site goes through the wrong config {#wrong-exit}

Check `Route lookup` for the domain first. If lookup is right but live traffic is wrong, open `Connections`, find the app, and read the matched rule on hover. Common causes: a per-group routing profile overriding the global one, an earlier rule matching first, or the app using a different domain than the one you ruled. Reroute from the connection's right-click menu.

## Second-config rule broke the configuration {#missing-target}

The profile a rule points to was deleted. Remove or retarget the rule on the Routing page, or restore the profile from a backup. RebConnect warns about missing targets instead of silently sending that traffic elsewhere.

## Tun Mode fails to start {#tun-fails}

Grant the core privileges when asked; check `Disable privilege request` is off in `Basic Settings` → `Security`. Use `Restart core` in Tun Settings after a failed start. Another VPN or Tun client holding routes is a common conflict; disconnect it and retry. On Linux, check the adapter address ranges do not collide with your LAN.

## macOS will not open the app {#macos-quarantine}

Remove the quarantine flag and move the app to `/Applications` before first launch:

```text
xattr -d com.apple.quarantine /Applications/RebConnect.app
```

If privilege escalation fails, the app is probably still in `~/Downloads`; move it and retry.

## WARP is slow or blocked {#warp-blocked}

Generate the identity if you have not, then try another endpoint: right-click a WARP profile → `Find WARP endpoint`, filter by node, use a low-latency result. If WireGuard is filtered, switch the WARP mode to AmneziaWG or MASQUE; if UDP is blocked, MASQUE with HTTP/2. Sites that reject Cloudflare addresses need a Bypass WARP rule.

## Encrypted Happ link refused {#happ-refused}

`happ://crypt…` links are encrypted for Happ only. Ask the provider for a standard subscription link or a `rebconnect://addsub/…` link; any panel can serve those.

## Global hotkeys do nothing {#hotkeys}

They start unbound; set them in Integration Settings → `Global Hotkeys`. On Linux they need X11 or KDE/Wayland; other Wayland sessions may not support them, and the tab says so. A chord without Ctrl, Alt or Meta is rejected unless it is an F-key.

## Group name is red {#expired-group}

**Symptom:** the group name is red and configs fail tests. **Cause:** the subscription expiry date has passed, or the traffic quota is used up. **Check:** the subscription card shows the expiry badge and used/total. **Fix:** renew with the provider, then update the subscription; if you already renewed, the update is what clears the red. **Verify:** the name returns to normal colour and the URL test answers again.

## Red dot on the group info button {#announcement-dot}

**Symptom:** a red dot sits on the group's info icon. **Cause:** an unread provider announcement, not an error. **Check:** open the details dialog and read it. **Fix:** none needed; opening it marks it read. **Verify:** the dot is gone. If it returns after every update, the provider is still sending the announcement.

## Tests are slow but browsing is fine {#slow-test}

**Symptom:** latency numbers look bad, yet pages load well. **Cause:** the URL test measures one request to the Latency Test URL, which may itself be far away or filtered; it is a comparison tool, not a speedometer. **Check:** run the Exit IP test and load a real page through the profile. **Fix:** if the default test URL is the problem, set another in `Basic Settings` → `Testing`. **Verify:** numbers become consistent between configs, even if the absolute value stays high.

## Exit country is not the one in the name {#exit-mismatch}

**Symptom:** a config named for one country exits in another. **Cause:** names are provider labels; servers move, and some providers route several countries through one exit. **Check:** the Exit IP test flag and country, not the name. **Fix:** filter or rename by tested country, or ask the provider. **Verify:** the flag in the list matches the service you open.

## One service fails its check, others pass {#service-fails}

**Symptom:** the service check is green except, say, one streaming or AI service. **Cause:** that service rejects this exit's address range, often datacenter or Cloudflare ranges. **Check:** try another config and country; check whether WARP exit is on. **Fix:** use a config the service accepts, or a Bypass WARP rule if WARP is the cause. **Verify:** the service check passes and the real service loads.

## Pasting a link does nothing {#paste-nothing}

**Symptom:** Ctrl+V or `Paste from clipboard` adds nothing, or an import report appears. **Cause:** the clipboard held a web page, a link with spaces, an encrypted wrapper link, or an uppercase scheme. **Check:** paste into a text editor first and look at what is actually there. **Fix:** copy the original link again, whole, from the provider message; ask for a standard link if it is `happ://crypt…`. **Verify:** the profile or group appears, and the import report is empty.

## QR scan finds nothing {#qr-nothing}

**Symptom:** `Scan QR code` hides the window, waits, and imports nothing. **Cause:** the code was too small, partly covered, or on a screen that was not captured. **Check:** enlarge the code so it is fully visible, then scan again. **Fix:** or save the QR as an image and use `Import from file`. **Verify:** the imported profile appears in the Default group.

## I cannot change a profile's type {#type-locked}

**Symptom:** the type field is fixed while editing. **Cause:** type is chosen at creation; fields differ too much to convert safely. **Check:** whether a share link exists for the correct type. **Fix:** add a new profile of the right type (or paste the link), copy the values, delete the old one. **Verify:** the new profile passes the URL test before you delete the old.

## Auto Selector keeps switching {#selector-switching}

**Symptom:** the exit country changes often, or sessions drop when it switches. **Cause:** members have similar latency, or the best one is unstable and keeps failing checks. **Check:** Auto Selector Stats — look at checks, failures and last OK per member. **Fix:** raise switch tolerance, restrict the pool to steadier countries, or pin a preferred profile. **Verify:** Stats shows one member holding for a long stretch.

## Connections page is empty {#connections-empty}

**Symptom:** traffic flows but `Connections` shows nothing. **Cause:** connection statistics are disabled, or no profile is running so nothing passes through RebConnect. **Check:** `Basic Settings` → `Core` → connection statistics, and the status area. **Fix:** enable statistics and start a profile. **Verify:** opening a page adds a row within a second.

## Phone cannot use the shared proxy {#lan-phone}

**Symptom:** the phone times out pointing at your computer. **Cause:** other devices are not allowed, the phone has the wrong address or port, or a firewall blocks `2080`. **Check:** `Allow other devices` is on, the computer's LAN address is current, and the phone proxy is that address with port `2080`. **Fix:** correct the address, allow the port in the firewall, and keep the computer awake and connected. **Verify:** the phone loads a page and the connection appears in `Connections`.

## DNS names do not resolve in Tun Mode {#dns-fails}

**Symptom:** sites fail by name but work by address, only in Tun Mode. **Cause:** the routing profile's DNS settings point at a resolver that is unreachable through the tunnel. **Check:** the profile's DNS tab — remote and direct servers, and whether DNS routing is on. **Fix:** return DNS to the global default, or set a resolver you know answers; see [DNS and WARP](@/guides/dns_warp.md#dns). **Verify:** names resolve and pages load with Tun still on.

## Backup restore asks for a restart, or refuses the file {#restore-refused}

**Symptom:** restore finishes but nothing changes until restart, or the file is rejected. **Cause:** restored settings apply on restart by design; rejection means the file is not a `.thrbackup` or is damaged. **Check:** the file extension and that it came from RebConnect backup, not a subscription export. **Fix:** restart when asked; for refusal, re-export the backup from the source machine. **Verify:** groups, routing and settings match the source after restart.

## Web UI or API cannot be reached {#api-unreachable}

**Symptom:** `rebctl web` or a script cannot connect. **Cause:** headless is not running, the API is off or on another port, or the key file path is wrong. **Check:** `RebConnect --health`, then `--print-connection` for the real `REBCONNECT_ADDR` and `REBCONNECT_KEY_FILE`. **Fix:** start headless first, align the environment, and remember the API is loopback-only until you open it. **Verify:** the UI loads on `127.0.0.1:9096` and health returns JSON.
