+++
title = "FAQ"
description = "Answers to common questions about RebConnect."
weight = 10
toc = true
+++

## Is RebConnect free? {#free}

Yes, RebConnect is completely free to use. It is open-source software released under the GPL-3.0 licence, it does not require an account, and it contains no analytics.

What RebConnect does not provide is the servers themselves. You still need configs from a provider, or servers of your own, because RebConnect is the client that connects to them.

## Which panels and providers does it work with? {#panels}

It works with any panel or provider that gives you standard subscription links or share links, and that includes Rebecca. You are not tied to one particular service: if the link follows the usual formats, RebConnect can import it.

If your provider gave you a link meant for another app, paste it anyway. Wrapper links from Happ, Streisand, Hiddify and sing-box are recognised and unwrapped. The one exception is an encrypted Happ link, which only Happ itself can read.

## Can two configs run at the same time? {#two-configs}

Yes, they can, and both run inside a single core rather than as two separate connections fighting each other.

You do this with a routing rule: the sites, address ranges or apps you choose are sent through the second config, while everything else continues to use the config you have selected. The step-by-step version is in [the recipe](@/guides/recipes.md#second-config).

## System Proxy or Tun Mode? {#which-mode}

For everyday use, choose **System Proxy**. It covers browsers and ordinary apps, and it needs no administrator rights, so it is the simplest option to live with.

Choose **Tun Mode** when that is not enough: when games or terminal tools must be covered, when DNS has to go through the tunnel as well, or when nothing at all may leak outside it. Running both together is also fine. The full comparison table is in [System Proxy and Tun mode](@/guides/proxy_modes.md#which).

## Why is there no ping test? {#no-ping}

Because a ping can look healthy while the connection is useless. A server can happily answer pings and still fail every real request you send through it, so a ping test would tell you the wrong thing.

Instead, the URL test measures an actual HTTP request made through the profile — the same path your real traffic takes. Its latency colours are simple: green up to 100 ms, amber up to 300 ms, and red above that.

## Why did my HTTP proxy link become a subscription? {#http-link}

Because a bare `http(s)://` link pasted on its own looks exactly like a subscription address, so RebConnect treats it as one. On its own, there is nothing in the link to say "this is a proxy, not a subscription".

HTTP proxy links do import correctly when they arrive inside a list of links or inside a file, where the context makes their type clear. Alternatively, add the profile manually and choose the type **HTTP**.

## Where did my configs go after an update? {#update-removed}

They did not disappear silently. After an update, the change report lists exactly which profiles were added, which were updated, and which were deleted, so you can see what the provider changed.

If the provider has dropped a config from the subscription, that config is deleted on update — unless **Keep working profiles** is switched on for the group, in which case it is kept. One safeguard always applies: an empty or broken response from the provider never wipes the group.

## Does the subscription see my device? {#hwid}

Only if you choose to let it. HWID sending is off by default, and your device is identified to the subscription only if you enable HWID sending yourself, either globally or for that particular group.

Some panels require it in order to enforce device limits. If RebConnect detects that a subscription has refused you for this reason, it offers to turn HWID sending on. See [Subscriptions](@/guides/subscriptions.md#request).

## Can I use it on a server or router? {#headless}

Yes. RebConnect is not limited to a desktop window: it has a headless mode with an API, the `rebctl` command-line tool, a web UI, Docker support and systemd services.

That makes it usable on a server or router where nobody is sitting in front of a screen. The details are in [Headless, API and web UI](@/reference/headless.md).

## Why do backups end in .rcbackup? {#backup-extension}

Backup archives use the `.rcbackup` extension, and the desktop app and the headless instance share the format, so a backup made by one can be restored by the other. Archives made by older builds end in `.thrbackup`; they are the same format and are still listed and restored.

Everything else, including `rebconnect://` links, `RebConnect` folders, `REBCONNECT_*` environment variables, the `RebCore` core and the `rebctl` command-line tool, carries the RebConnect name. There is nothing for you to change.

## How do I move to a new computer? {#move}

Create a backup on the old computer — or upload one to your own WebDAV — and then restore it on the new machine. Your groups, profiles and settings come across with it.

One caution: the backup file is not encrypted, so move it privately rather than through anywhere other people can reach. The walkthrough is in the recipe [Move to a new computer](@/guides/recipes.md#move).

## Which languages does the interface speak? {#languages}

The interface is available in English, فارسی, العربية, Русский and 简体中文. By default it simply follows the language of your system.

To choose a different one, go to **Basic Settings** → **General** → **Language**, and restart RebConnect for the change to apply.

## How do I add a subscription? {#add-subscription}

Copy the subscription link, then paste it anywhere in the RebConnect window. If you prefer menus, use **+** → **Add subscription** instead. Either way, a bare subscription link pasted on its own automatically becomes a group.

Once the group is there, test it before connecting, so you know which of its configs actually work. The full walkthrough is in [Quick start](@/get_started/configuration.md#add-subscription).

## How do I keep local sites direct? {#local-direct}

Use a ready-made routing profile for your country if one fits, or add the sites yourself to the **Direct** quick list in your routing profile.

Domestic sites then skip the proxy entirely and stay fast, while everything else is still proxied as usual. See the recipe [Local sites direct](@/guides/recipes.md#local-direct).

## How do I block ads? {#block-ads}

Turn on **Block ads** in the options of the **Routing** page, or add the ad domains yourself to the **Block** quick list in your routing profile.

Blocked traffic is stopped on your own machine and never leaves the computer at all. See [Routing](@/guides/routing.md#options).

## Can I share the connection with my phone? {#share-phone}

Yes. First allow other devices in **Settings**, then set your phone to use your computer's address and port `2080` as a manual proxy. The phone's traffic then goes through the connection RebConnect has open.

The computer has to stay switched on and connected for as long as the phone is using it. See the recipe [Share with a phone or console](@/guides/recipes.md#share).

## How do I always get the fastest config? {#fastest}

Make an **Auto Selector** over the group instead of picking a config by hand. It tests the group's members, keeps the best one ready, and switches to another when the current one fails.

That way you stop re-testing the group yourself every time a config slows down or dies. See [Auto Selector](@/guides/profiles.md#auto-selector) and the [recipe](@/guides/recipes.md#always-fastest).

## Is WARP a free server I can use alone? {#warp-free}

Not as a standalone replacement for a provider. WARP is Cloudflare's free WireGuard/MASQUE service, and in RebConnect it works as an exit chained after your selected config, or as a WARP profile that you generate.

What it changes is where your traffic appears to come from. That is useful, but it is not a substitute for a provider when you need specific countries. See [DNS and WARP](@/guides/dns_warp.md#warp).

> [!NOTE]
> WARP being free does not make it a provider replacement: when you need a particular country, you still need a config that exits there.

## Why does the exit country differ from the config name? {#exit-country}

Because the name is only a label that the provider typed, and labels can be wrong, outdated or simply optimistic. The name tells you what the provider intended, not necessarily where the traffic really leaves.

The **Exit IP** test measures the real exit, and its flag replaces the name's flag in the list. Trust the test over the name, and if misleading names keep confusing you, rename the profiles or filter by the tested country instead. See [Profiles and testing](@/guides/profiles.md#testing).

## A service still blocks me. What now? {#service-blocked}

Start by running the service check, which shows you which services accept your current exit. Then try another config, or another country, and check again.

Be aware that some services reject datacenter and Cloudflare addresses no matter which country they are in. In that case the fix is a **Bypass WARP** rule or a different provider exit — it is not a setting you have missed. See the recipe [Find a config that works for a service](@/guides/recipes.md#service-ready).

## Does the speed test use my traffic quota? {#speed-traffic}

Yes, it does. A speed test downloads and uploads real data through the profile, so everything it transfers counts against your provider's quota, just like ordinary traffic.

The URL test is tiny by comparison, which is why it is the right tool for checking a whole group. Save speed tests for a few finalists rather than running them on the whole group every day.

## Why are there duplicate configs? {#duplicates}

Because a plain import does not deduplicate what it receives, and providers sometimes send the same server twice in one subscription. Nothing is broken; the duplicates simply arrived that way.

To tidy up, open the group menu and choose **Clean up**, which can remove duplicates as well as unavailable or invalid profiles. See [Profiles](@/guides/profiles.md#menu).

## Can I have several subscriptions? {#several-subs}

Yes, as many as you need. Each subscription becomes its own group, with its own update schedule, its own filters and its own routing profile, so they never interfere with each other.

The one rule to remember is that a single group holds a single subscription URL. For a second URL, add a second group. See [Subscriptions](@/guides/subscriptions.md).

## Why did my routing change for one group only? {#per-group-routing}

Because a group can carry its own routing profile, and while a profile from that group is running, the group's routing wins over the global one. Switching groups can therefore switch your rules at the same time.

If your rules seem to change whenever you switch groups, open that group's edit dialog and check whether it has a routing profile of its own. See [Routing](@/guides/routing.md#per-group).

## What is the OTP Manager for? {#otp}

It is a built-in authenticator for TOTP and HOTP one-time codes. Its main use is with work VPNs that ask for a one-time code: the code can be filled in from the profile itself instead of reaching for your phone.

The entries live in the same database as everything else, and they travel inside backups. That is one more reason to treat backup files as sensitive. See [OTP and backup](@/guides/otp_backup.md#otp).

## Is my backup encrypted? {#backup-encrypted}

No, it is not. A `.rcbackup` file contains your credentials and your OTP secrets in readable form, and there is no backup password you can set to protect it.

So if the file is going anywhere shared or into cloud storage, encrypt it yourself first. See [Data, ports and privacy](@/reference/trust.md#backups).

> [!NOTE]
> Treat a `.rcbackup` file like the credentials inside it: whoever can read the file can read them.

## Why does closing the window not quit? {#close-tray}

Because by default, closing the window only hides RebConnect to the tray, so that your connection keeps running in the background. The window is gone, but the program — and the tunnel — are still there.

To actually quit, use the tray menu. Or, if you would rather closing the window meant quitting, disable the tray in **Basic Settings** → **General**. See [Interface](@/get_started/interface.md#tray).

## How do I start RebConnect with the system? {#start-system}

Turn on **Start with system** in **Settings**. If RebConnect should also reconnect by itself, turn on **Remember last profile** as well.

Together, the two options restore your profile and your mode after a reboot, with nothing for you to click. See [Startup](@/guides/startup.md).

## Can I import a file or QR code instead of a link? {#import-file}

Yes. **+** → **Import from file** accepts lists of links, sing-box and Xray JSON, Clash YAML, WireGuard and OpenVPN files, and QR code images.

And if the code is on your screen rather than in a file, **Scan QR code** reads it directly from there. See [Profiles](@/guides/profiles.md#adding).

## What is a proxy chain? {#chain}

A proxy chain is an ordered list of hops. Your traffic enters the first profile in the list, exits through the next one, and so on down the chain, so no single server sees the whole path.

The price of that is speed, which is why most users never need a chain at all. For the common case — sending some traffic through a second config — a second-config routing rule covers it more simply. See [Proxy chains](@/guides/profiles.md#chains).

## How do I update RebConnect itself? {#update-app}

Go to **Settings** → **About** → **Check for updates**, which checks the GitHub releases for a newer version.

Download updates only from the official repository. A proxy client is exactly the kind of program where a copy from an unknown mirror is a real risk, because it sits in the middle of all your traffic. See [Downloads](@/get_started/downloads.md#verify).

> [!NOTE]
> If a download of RebConnect did not come from the official repository, do not run it — get a fresh copy from the official source instead.

## Where are my files, and can I delete them? {#files}

They live in the data folder, which you can open from **Settings** → **Tools** → **Open config folder**. Inside it, `rebconnect.db` is everything important, while `rebconnect_stats.db` holds only your traffic history.

You can delete the folder, but understand what that means: deleting it resets the app completely, credentials included, as if RebConnect had never been run. See [Data, ports and privacy](@/reference/trust.md#on-device).
