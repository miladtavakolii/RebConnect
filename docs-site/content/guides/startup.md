+++
title = "Start with the system"
description = "Launch RebConnect at sign-in and reconnect to the last profile in the last mode."
weight = 120
toc = true
+++

**Goal:** restart the computer and come back already connected, without opening RebConnect or pressing anything. That takes three separate switches, and the most common disappointment with this feature comes from expecting one of them to do another one's job. This page separates their roles, shows every combination, and walks through the fully automatic setup.

## The switches {#switches}

Two of the switches sit side by side in `Settings` → `Network`, and they are designed to work as a pair:

| Switch | Effect |
| --- | --- |
| Start with system | RebConnect launches when you sign in |
| Remember last profile | On launch, restart the last profile in its last mode: System Proxy, Tun Mode, or both |

The third switch lives elsewhere, in `Basic Settings` → `General`:

| Switch | Effect |
| --- | --- |
| Hide main window at startup | RebConnect starts in the tray, window hidden |

Read those rows as three independent decisions, because that is what they are. `Start with system` only launches the program at sign-in; on its own it connects to nothing. `Remember last profile` only acts at the moment RebConnect launches; on its own it launches nothing, so with `Start with system` off it simply waits until you open RebConnect yourself. `Hide main window at startup` decides nothing about connecting at all — it only decides whether you see the window while the other two do their work. "Restart and I am back online" needs the first two together; the third is about tidiness.

## Combinations {#combos}

Every combination of the three switches, and what you will actually experience:

| Start with system | Remember last profile | Hide at startup | Result |
| --- | --- | --- | --- |
| Off | Off | — | Fully manual. Nothing happens at sign-in |
| On | Off | Off | RebConnect opens at sign-in and waits for you to connect |
| On | Off | On | RebConnect waits in the tray; open it when you want to connect |
| Off | On | — | Nothing at sign-in, but whenever you launch RebConnect yourself it reconnects to the last profile and mode |
| On | On | Off | Launches and reconnects automatically; window visible |
| On | On | On | Launches, reconnects, stays in the tray. The fully invisible setup |

With both main switches on, a restart returns you to the same config in the same mode without touching anything. Subscriptions marked `Update when the app starts` refresh a few seconds after launch, and the remembered profile reconnects with fresh data.

Most daily users want the last row: sign in, and RebConnect is simply there, connected, out of sight. The fourth row suits a different habit — you launch RebConnect only sometimes, but always to the same config, and would like it to remember where you left off.

## Set it up {#setup}

For the fully automatic setup, work in this order:

1. Connect once exactly the way you want to come back to: start the profile and set System Proxy and/or Tun Mode. This becomes the "last profile, last mode" that will be remembered.
2. Open `Settings` → `Network` and turn on `Remember last profile`.
3. In the same section, turn on `Start with system`.
4. Optional but recommended: open `Basic Settings` → `General` and turn on `Hide main window at startup`, so sign-in stays clean.
5. Restart the computer, or sign out and back in, and watch: RebConnect should appear in the tray and reconnect on its own.

<div class="verify">

**Check it worked:** after signing in, the tray icon shows the connected state and a page loads through your profile, without you opening the window. If RebConnect launched but did not connect, `Remember last profile` is the switch to re-check. If it did not launch at all, re-check `Start with system`.

</div>

Set one expectation before you rely on this: "last profile" means literally the last one that ran. If you spend the evening experimenting with a different config, that experiment is what greets you in the morning. Either connect to your usual profile last before shutting down, or accept the surprise.

## Tray behaviour {#tray}

By default, closing the RebConnect window hides it to the tray instead of quitting. The tunnel keeps running; only the window goes away. That behaviour is what makes `Hide main window at startup` possible at all, and it is why "I closed it but I am still connected" is normal rather than a bug.

- Click the tray icon, or use its menu's show entry, to bring the window back.
- The tray menu also carries the essentials without opening the window: connection status, connect/disconnect, profile and routing selectors, System Proxy and Tun Mode toggles, `OTP codes`, and Quit.
- **Ctrl+H** hides the window from the keyboard.
- A global hotkey for `Trigger main window` shows and hides it from anywhere; see [Shortcuts](@/guides/shortcuts.md#global-hotkeys).
- To really quit, use Quit in the tray menu or `Settings` → `About` → `Quit`. Quitting stops the profile and removes things like the kill-switch block.

If you would rather the close button mean quit, turn on `Disable tray` in `Basic Settings` → `General`; closing the window then exits RebConnect. Weigh the trade-off first: with the tray disabled, hiding at startup has nowhere to hide to, and one accidental close drops your tunnel.

<div class="mistakes">

**Common mistakes:**

- Turning on only `Start with system` and wondering why nothing connects. Launching is not connecting; add `Remember last profile`.
- Closing the window, assuming RebConnect quit, and then debugging a "mystery proxy". It is in the tray, still running. Quit from the tray menu when you mean it.
- Enabling `Disable tray` and `Hide main window at startup` together and expecting both to work. Pick one behaviour.

</div>

## Privileges at startup {#privileges}

{% alert_info() %}
Tun mode and the kill switch need core privileges. Once granted, startup reconnects without asking again. If privilege requests are disabled in `Basic Settings` → `Security`, Tun cannot start until you grant them another way.
{% end %}

In practice, this means the first time you enable Tun Mode or the kill switch, you approve the administrator/root request once, and automatic startup reconnects quietly from then on. If automatic reconnect works for System Proxy but Tun Mode silently does not come back, privileges are the first suspect — check `Disable privilege request` in `Basic Settings` → `Security` and make sure it is off.
