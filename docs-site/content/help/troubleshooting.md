+++
title = "Troubleshooting"
description = "Fixes named by the exact message or symptom: Unavailable, Unknown, no internet, subscription reports, Tun and macOS issues."
weight = 20
toc = true
+++

Entries are named by what you see. Start at the [diagnostic ladder](@/help/_index.md#ladder) if you do not know which entry is yours.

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

`happ://crypt…` links are encrypted for Happ only. Ask the provider for a standard subscription link or a `throne://addsub/…` link; any panel can serve those.

## Global hotkeys do nothing {#hotkeys}

They start unbound; set them in Integration Settings → `Global Hotkeys`. On Linux they need X11 or KDE/Wayland; other Wayland sessions may not support them, and the tab says so. A chord without Ctrl, Alt or Meta is rejected unless it is an F-key.
