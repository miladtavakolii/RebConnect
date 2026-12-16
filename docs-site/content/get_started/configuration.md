+++
title = "Quick Start"
description = "Add your first subscription or config, test it, and connect."
weight = 20
toc = true
+++

By the end of this page you will have added your configs, measured which of them actually work from your network, started the best one, and routed your traffic through it. Those four moves always happen in that order — add, test, connect, then choose how traffic enters — because each one depends on the answer from the one before it. A config you have not tested is a guess, and a started profile with no traffic mode turned on changes nothing for your browser.

Before you begin, have one of these ready: a subscription link from your provider, a single share link, a config file or QR code, or the server details for entering a profile by hand. You also need a working internet connection, since RebConnect has to fetch the subscription and reach each server during testing. Administrator or root rights are only needed later, and only if you choose **Tun Mode**.

## Add a subscription {#add-subscription}

Most providers hand out one subscription link, and that link is the easiest starting point. RebConnect fetches it and turns its contents into a group of configs on **Home**, so you do not add servers one by one. Each subscription group holds exactly one subscription URL; if you buy from a second provider, that second link gets its own group, and the two are fetched and updated independently.

<figure class="shot">
  <img src="../../images/screens/add-menu.webp" alt="The Add menu on Home" loading="lazy">
  <figcaption>The + menu: paste, enter manually, import, scan QR, add a subscription or a new group.</figcaption>
</figure>

1. **Add menu**: **Paste from clipboard**, **Enter manually**, **Import from file** and **Scan QR code** add configs; **Add subscription** and **New group** add groups.

1. Copy the subscription link from wherever your provider gave it to you — a panel, a bot, or a message. Copy the whole `https://` link exactly as issued, with no words, spaces, or line breaks added at either end.
2. Open the **+** menu at the top of **Home** and choose **Add subscription**. The same dialog is also available from **Subscriptions** in the sidebar, through its **Add** button.
3. Paste the link into the dialog and confirm.
4. Give RebConnect a few seconds to fetch it. When the fetch succeeds, the new group appears on **Home** with the provider's configs inside it.

What you should see now is a group card carrying the subscription's name, its traffic usage and expiry where the provider reports them, and a list of configs below it, each named and labelled with its type, for example `VLESS / WEBSOCKET / TLS`. The provider's announcement, if there is one, lives in the group's details dialog rather than on the card itself.

If the group arrives empty or RebConnect reports an error instead, work through the likely causes in order. First, copy the link again: a missing character from the end is the most common failure, and retyping a long link by hand almost guarantees one. Second, check that you copied the subscription link and not the address of the provider's web panel — the two look similar, but only the subscription link returns configs. Third, if what you were given is a share link for one server rather than a subscription, add it as a single config in the next section instead. Filters, update options, and everything else about groups are covered in [Subscriptions](@/guides/subscriptions.md).

{% alert_info() %}
Adding a subscription does not switch on automatic updates: auto-update is off by default. Until you enable it, refresh the group yourself — with its refresh icon on **Home**, or **Update now** on **Subscriptions** — when the provider changes servers. How scheduling works is explained in [Subscriptions](@/guides/subscriptions.md#auto-update).
{% end %}

<figure class="shot">
  <img src="../../images/diagrams/subscription-flow.webp" alt="Diagram: subscription link becomes a group, updates itself, reports changes, then you test and connect" loading="lazy">
  <figcaption>The subscription life cycle. Details and filters are in the <a href="../../guides/subscriptions/">subscriptions guide</a>.</figcaption>
</figure>

## Or add a single config {#add-single}

A subscription is not the only way in. If all you have is one share link, a file, a QR code, or a set of server details, the **+** menu on **Home** accepts each of those directly. Its entries, in menu order, are:

| Menu entry | What it accepts | Reach for it when |
| --- | --- | --- |
| **Paste from clipboard** | Share links, a subscription link, or JSON already on your clipboard (**Ctrl+V**) | Someone sent you a link in a chat |
| **Enter manually** | Details you type into the profile editor, after choosing a protocol (**Ctrl+N**) | You know the server, port, and credentials, but have no link |
| **Import from file** | Share-link lists, sing-box or Xray JSON, Clash YAML, WireGuard and OpenVPN files, and QR images (**Ctrl+O**) | Your provider gave you a file to import |
| **Scan QR code** | A QR code visible on your screen; the window hides, the screen is captured, and any code found is imported | The code is on screen right now |
| **Add subscription** | One subscription URL, as in the previous section | You have a subscription link |
| **New group** | Nothing yet — an empty local group | You want to organise configs yourself |

For a single link, the menu is more than you need:

1. Copy the share link.
2. Click anywhere in the RebConnect window so it has focus, then press **Ctrl+V**.
3. Check that the new config has appeared in a group on **Home**. It is now ready for the test in the next section.

Files and links can also be dragged onto the window. Every accepted format and link scheme is listed under [Profiles and testing](@/guides/profiles.md#adding).

<div class="example">

**Example:** a colleague sends you one share link before a trip. You copy it, press **Ctrl+V** in RebConnect, and a single config lands in a group. There is nothing to configure yet — the next question is simply whether that server answers from your network, which is what testing settles.

</div>

## Test before you connect {#test}

A config can be perfectly well formed and still be useless to you: the server may be down, blocked from your network, or simply far away. Testing separates the configs that work here and now from the ones that only look right, and ranks the working ones by speed, so the choice you make in the next section is based on measurements instead of names.

1. Right-click the group header to test every config in the group, or select a few configs first with **Ctrl+click** and right-click one of the selected rows.
2. Choose **Test** → **URL test**.
3. Follow the progress in the status area at the bottom of the sidebar, which reports how many configs have passed so far. Large groups take a while; if a clear winner has already appeared, **Stop testing** ends the run and keeps the results collected up to that point.
4. Read each row's result. A figure in milliseconds is the measured latency through that profile: green (up to 100 ms) is fast, amber (up to 300 ms) is usable, and red (above 300 ms) is slow. Working profiles also gain a flag showing the exit country. **Unavailable** means the request through that profile failed — set that config aside and choose another; it says nothing about your computer.

{% alert_info() %}
The **URL test** is not a ping, and RebConnect has no ping test. It sends a real HTTP GET request through the profile to `http://cp.cloudflare.com/`, with a 5000 ms timeout, testing 10 profiles at a time. Each profile is measured twice and the lower of the two times is kept, so one momentary hiccup does not condemn a good server. The number therefore covers the same path your browser traffic will take.
{% end %}

Latency is not the only thing worth checking. **Test** → **Service check** reports whether services such as ChatGPT or Netflix accept connections from that exit, which matters when a service refuses particular countries or server addresses; the fastest config is the wrong pick if it exits somewhere your service blocks. And if every config in a newly added subscription comes back **Unavailable**, update the subscription first and test again — providers rotate servers, and a stale copy of the list points at addresses that no longer answer. If configs in every group fail at once, suspect your own connection before deleting anything.

## Connect {#connect}

1. Select a config that tested well — green and low-latency is the usual choice, keeping its exit country in mind. In the card list, double-clicking a config starts it directly, and a dot marks the profile that is running.
2. Turn on the **Connect** switch at the top of the connect card on **Home**. The card now names the running profile instead of showing **Not Connected**. If it drops back to **Not Connected**, that profile failed to start; go back to the test results and pick another config.
3. Decide how your traffic enters RebConnect. Both switches below are off by default, so this step is yours to make:
   - **System Proxy** points the operating system's proxy setting at RebConnect. Browsers and programs that honour that setting go through your profile; no administrator rights are needed. For ordinary browsing, start here.
   - **Tun Mode** routes the whole computer — games, terminal tools, and DNS included — through RebConnect. It asks for administrator or root rights once. Choose it when a program ignores the system proxy, or when you want nothing left outside.
4. Leave the **Routing** row as it is for now. It shows the active routing profile, which decides what goes through the proxy, what goes direct, and what is blocked; the default is fine for a first connection.

<figure class="shot">
  <img src="../../images/screens/home-connect.webp" alt="The connect card: profile switch, System Proxy, Tun Mode and Routing" loading="lazy">
  <figcaption>The connect card. The Routing row picks the active routing profile.</figcaption>
</figure>

The two modes are independent and can run together: **Tun Mode** catches everything, while **System Proxy** serves the programs that prefer an explicit proxy. Many people simply leave both on. The trade-offs, and what each mode covers, are set out in [System Proxy and Tun mode](@/guides/proxy_modes.md).

To confirm the connection is carrying traffic, open a site that was blocked or slow before. It should load, and the **Proxy:** speed line in the sidebar status area should move while it does. If the site behaves exactly as before, read the status line before changing anything: **Local proxy only** means the profile is running but neither mode is on, so your browser is still going direct; **Not Running** means no profile has started at all.

## Make it yours {#appearance}

Two short detours now save friction every day after. Work through them in order:

1. Open **Settings** → **Appearance** and pick a theme. In the same place, **Home layout** chooses between **Cards**, the default group list, and **Table**, which adds sorting, filters, and choosable columns — the better view once a subscription holds dozens of configs and you want them ordered by latency.
2. Open **Settings** → **Network** and turn on **Start with system** and **Remember last profile**. Together they launch RebConnect when you sign in and restore the last profile in the same mode, so a restart no longer means reconnecting by hand. Neither switch does the other's job: one only launches the program, the other only acts once it is running.

## Next steps {#next}

You are connected. From here, most people want one of these, roughly in this order:

- Keep domestic sites direct while the rest uses the proxy: [Routing](@/guides/routing.md)
- Let RebConnect keep a fast, working config selected for you: [Auto Selector](@/guides/profiles.md#auto-selector)
- Make sure nothing leaks outside the tunnel if the connection drops: [Kill switch](@/guides/kill_switch.md)
- Learn what every part of the window does: [The window](@/get_started/interface.md)

<div class="mistakes">

**Common first-connection mistakes:**

- **Connecting to an untested config, then blaming the app for the slowness.** Test the group first and start a green config; the gap between the best and worst server is often the whole problem.
- **Starting a profile and stopping there.** With **System Proxy** and **Tun Mode** both off — their default — the status reads **Local proxy only** and your browser never touches the proxy. Turn one of them on.
- **Pasting a shortened subscription link, or the panel address instead of the link.** An empty group or an error usually means the link arrived incomplete; copy it again, in full, from the provider.
- **Assuming the subscription refreshes itself.** Auto-update is off by default, so a group you never update slowly goes stale as the provider rotates servers.
- **Expecting a game or terminal tool to follow System Proxy.** Many programs ignore the system setting entirely. That is the case **Tun Mode** exists for.

</div>

## Check it worked {#check-it-worked}

<div class="verify">

**Check it worked:** the sidebar status names your running profile with its group, with **Tun mode** or **System proxy** underneath; the config's row shows an exit-country flag and a latency in milliseconds; the **Proxy:** speed line moves while a page loads; and a site that was blocked before now opens. If the status instead reads **Local proxy only**, no traffic mode is on yet; if it reads **Not Running**, the profile itself has not started.

</div>
