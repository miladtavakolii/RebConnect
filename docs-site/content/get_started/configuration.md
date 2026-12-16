+++
title = "Quick Start"
description = "Add your first subscription or config, test it, and connect."
weight = 20
toc = true
+++

You need a subscription link or a share link from your provider, or the details of your own server. Five minutes from here you are connected.

## Add a subscription {#add-subscription}

A subscription is the normal way in: one link becomes a group of configs that updates itself.

1. Open `Subscriptions` in the sidebar and click `Add`, or use `+` on Home and choose `Add subscription`.
2. Paste the subscription link and confirm.
3. The group appears on `Home` with all its configs. Traffic, expiry and the provider announcement show on the group card.

<figure class="shot">
  <img src="../../images/diagrams/subscription-flow.webp" alt="Diagram: subscription link becomes a group, updates itself, reports changes, then you test and connect" loading="lazy">
  <figcaption>The subscription life cycle. Details and filters are in the <a href="../../guides/subscriptions/">subscriptions guide</a>.</figcaption>
</figure>

## Or add a single config {#add-single}

Click `+` at the top of `Home`:

| Action | What it does |
| --- | --- |
| Paste from clipboard | Imports share links, a subscription link, or JSON from the clipboard (Ctrl+V) |
| Enter manually | Opens the profile editor; pick the protocol and type the details (Ctrl+N) |
| Import from file | Share-link lists, sing-box / Xray JSON, Clash YAML, WireGuard and OpenVPN files, QR images (Ctrl+O) |
| Scan QR code | Hides the window, captures the screen and imports any QR code it finds |
| Add subscription | A new subscription group, as above |
| New group | An empty local group for your own configs |

You can also drag files or links onto the window. Every import format and link scheme is listed in [Profiles and testing](@/guides/profiles.md#adding).

## Test before you connect {#test}

Right-click a group (or select configs and right-click) and choose `Test` → `URL test`. RebConnect measures real latency through each profile, then looks up the exit IP and country, shown as a flag. Green is fast, orange is slow, `Timeout` means unreachable. `Test` → `Service check` also reports whether services like ChatGPT or Netflix work from that exit.

## Connect {#connect}

1. Click a config to select it. In the card list, double-click starts it directly.
2. Turn on the connect switch at the top of `Home`. The row shows the running profile and mode.
3. Choose how traffic gets in:
   - `System Proxy` sets the operating system proxy. Browsers and programs that follow it go through RebConnect. No administrator rights needed.
   - `Tun Mode` carries the whole computer, including games, terminal tools and DNS. It asks for administrator or root rights once.

<figure class="shot">
  <img src="../../images/screens/home-connect.webp" alt="The connect card: profile switch, System Proxy, Tun Mode and Routing" loading="lazy">
  <figcaption>The connect card. The Routing row picks the active routing profile.</figcaption>
</figure>

Both modes can be on together. Which one you want is explained in [System Proxy and Tun mode](@/guides/proxy_modes.md).

## Make it yours {#appearance}

`Settings` → `Appearance` has the theme and the `Home layout`: `Cards`, the default group list, or `Table`, which adds sorting, filters and choosable columns. Two switches in `Settings` → `Network` are worth knowing early: `Start with system` and `Remember last profile` together bring you back to the same config in the same mode after a restart.

## Next steps {#next}

- Send local sites direct and keep the rest proxied: [Routing](@/guides/routing.md)
- Keep the fastest config automatically: [Auto Selector](@/guides/profiles.md#auto-selector)
- Block everything outside the tunnel: [Kill switch](@/guides/kill_switch.md)

## Check it worked {#check-it-worked}

<div class="verify"><p><b>Check it worked:</b> the sidebar status shows <code>[group] profile</code> with <code>Tun mode</code> or <code>System proxy</code> under it, the config row shows a flag and a latency in milliseconds, and a site that was blocked now loads. If the status says <code>Local proxy only</code>, no mode is on yet.</p></div>
