+++
title = "Quick Start"
description = "Add your first subscription or config, test it, and connect."
weight = 20
toc = true
+++

You need a subscription link or a share link from your provider, or the details of your own server. Five minutes from here you are connected. The order matters, and it is always the same: **add** configs, **test** them, **pick** one, **connect**, then choose how traffic gets in. If you skip the test, you are guessing which server is fast; if you skip the mode, nothing actually goes through the proxy.

## Add a subscription {#add-subscription}

A subscription is the normal way in: one link becomes a group of configs that updates itself. When your provider changes servers, adds countries or your traffic renews, the group follows on its own — you never paste the link again.

<figure class="shot">
  <img src="../images/screens/add-menu.webp" alt="The Add menu on Home" loading="lazy">
  <figcaption>The + menu: paste, enter manually, import, scan QR, add a subscription or a new group.</figcaption>
</figure>

1. **Add menu**: **Paste from clipboard**, **Enter manually**, **Import from file** and **Scan QR code** add configs; **Add subscription** and **New group** add groups.
1. Copy the subscription link from your provider's panel, bot or message. It is one long `https://` link; copy all of it, with nothing before or after.
2. In RebConnect, open `Subscriptions` in the sidebar and click `Add`, or use `+` on Home and choose `Add subscription`. Both open the same dialog.
3. Paste the link and confirm.
4. Wait a few seconds while the app fetches it. The group then appears on `Home` with all its configs. Traffic, expiry and the provider announcement show on the group card.

You should now see a card with your provider's name (or the name from the subscription) and a list of configs under it, each with a name and a type such as `VLESS / WEBSOCKET / TLS`. If the group is empty or an error appears, the link was probably cut short when copying, or it is a share link for one config rather than a subscription — try pasting it again, or add it as a single config below. The full story, including filters and update settings, is in [Subscriptions](@/guides/subscriptions.md).

<figure class="shot">
  <img src="../../images/diagrams/subscription-flow.webp" alt="Diagram: subscription link becomes a group, updates itself, reports changes, then you test and connect" loading="lazy">
  <figcaption>The subscription life cycle. Details and filters are in the <a href="../../guides/subscriptions/">subscriptions guide</a>.</figcaption>
</figure>

## Or add a single config {#add-single}

No subscription? A single share link, a file, or a QR code works too. Click `+` at the top of `Home`:

| Action | What it does | Use it when |
| --- | --- | --- |
| Paste from clipboard | Imports share links, a subscription link, or JSON from the clipboard (Ctrl+V) | Someone sent you one link in a chat |
| Enter manually | Opens the profile editor; pick the protocol and type the details (Ctrl+N) | You have server details, not a link |
| Import from file | Share-link lists, sing-box / Xray JSON, Clash YAML, WireGuard and OpenVPN files, QR images (Ctrl+O) | Your provider gave you a file |
| Scan QR code | Hides the window, captures the screen and imports any QR code it finds | The QR code is on your screen right now |
| Add subscription | A new subscription group, as above | You have a subscription link |
| New group | An empty local group for your own configs | You want to organise configs by hand |

The fastest path for one link: copy it, click anywhere in the RebConnect window, press **Ctrl+V**. The config appears in a group, ready to test. You can also drag files or links onto the window. Every import format and link scheme is listed in [Profiles and testing](@/guides/profiles.md#adding).

<div class="example">

**Example:** a friend sends you one share link in a chat. You copy it, open RebConnect, press **Ctrl+V**, and one config appears. You test it (next section), it answers in 180 ms with a flag, you double-click it and turn on `System Proxy`. Your browser is now going through that server. Total time: under a minute.

</div>

## Test before you connect {#test}

Testing answers two questions before you commit: does this config work at all, and how fast is it from your network? A config can be perfectly valid and still be slow or blocked from where you sit, so the test is not optional decoration.

1. Right-click the group header to test everything in it, or select some configs first (Ctrl+click for several) and right-click one of them.
2. Choose `Test` → `URL test`.
3. Watch the status area at the bottom of the sidebar: it shows progress and how many passed so far. A big group takes a little while; you can stop the test there if you already see a winner.
4. Read the results on each row. A number in milliseconds is the real latency through that profile; green is fast, orange is slow. A flag shows the exit country the app looked up after the test. `Timeout` or `Unavailable` means that config did not answer — pick another one, it is not a problem with your computer.

This is not a ping. There is no separate ping test in RebConnect: `URL test` makes a real request through the config, so the number includes everything your browser will also experience. Lower is better; under about 300 ms feels snappy for browsing, and anything green is a safe pick.

Two more tests are worth knowing. `Test` → `Service check` reports whether services like ChatGPT or Netflix work from that exit, which matters when a service blocks certain countries or server addresses. And if every config in a fresh subscription times out, update the subscription first (the refresh icon on the group card) and test again — providers rotate servers, and your copy may be stale.

## Connect {#connect}

1. Click a config to select it — choose a green, low-latency one from the test. In the card list, double-click starts it directly; a dot marks the running profile.
2. Turn on the connect switch at the top of `Home`. The row changes from `Not Connected` to the profile name, with the mode under it. If it falls back to `Not Connected`, that config failed to start; test again and pick another.
3. Choose how traffic gets in — this is the step people forget:
   - `System Proxy` sets the operating system proxy. Browsers and programs that follow it go through RebConnect. No administrator rights needed. Start here if you mainly browse.
   - `Tun Mode` carries the whole computer, including games, terminal tools and DNS. It asks for administrator or root rights once. Choose this if some program ignores the system proxy, or you want everything covered.

<figure class="shot">
  <img src="../../images/screens/home-connect.webp" alt="The connect card: profile switch, System Proxy, Tun Mode and Routing" loading="lazy">
  <figcaption>The connect card. The Routing row picks the active routing profile.</figcaption>
</figure>

Both modes can be on together, and many people leave both on: `Tun Mode` catches everything, `System Proxy` helps programs that prefer it. Which one you want is explained in [System Proxy and Tun mode](@/guides/proxy_modes.md).

Now open a site that was blocked or slow before. It should load, and the `Proxy:` speed line in the status area should move while it does. If the site still behaves as before, check the status line: `Local proxy only` means neither mode is on yet, and `Not Running` means the profile itself is not started.

## Make it yours {#appearance}

Two small things make daily use nicer. `Settings` → `Appearance` has the theme and the `Home layout`: `Cards`, the default group list, or `Table`, which adds sorting, filters and choosable columns — worth it once a subscription has dozens of configs. And two switches in `Settings` → `Network` are worth knowing early: `Start with system` and `Remember last profile` together bring you back to the same config in the same mode after a restart, so connecting becomes something that just happens when you log in.

## Next steps {#next}

You are connected; these are the natural next moves, in the order most people want them:

- Send local sites direct and keep the rest proxied: [Routing](@/guides/routing.md)
- Keep the fastest config automatically, without re-testing by hand: [Auto Selector](@/guides/profiles.md#auto-selector)
- Block everything outside the tunnel, so a dropped connection never leaks: [Kill switch](@/guides/kill_switch.md)
- Understand every part of the window: [The window](@/get_started/interface.md)

<div class="mistakes">

**Common first-connection mistakes:**

- **Connecting without testing, then blaming the app for slowness.** Test the group and pick a green config; the difference is often ten times the latency.
- **Starting a profile but no mode.** The status says `Local proxy only` and your browser goes direct. Turn on `System Proxy` or `Tun Mode`.
- **Pasting half a subscription link.** If the group comes up empty, copy the link again, completely, with nothing added before or after it.
- **Expecting a game or terminal tool to follow System Proxy.** Many ignore it. That is what `Tun Mode` is for.

</div>

## Check it worked {#check-it-worked}

<div class="verify">

**Check it worked:** the sidebar status shows `[group] profile` with `Tun mode` or `System proxy` under it, the config row shows a flag and a latency in milliseconds, the `Proxy:` speed line moves while a page loads, and a site that was blocked now loads. If the status says `Local proxy only`, no mode is on yet; if it says `Not Running`, the profile is not started.

</div>
