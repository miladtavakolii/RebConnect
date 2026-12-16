+++
title = "Start with the system"
description = "Launch RebConnect at sign-in and reconnect to the last profile in the last mode."
weight = 120
toc = true
+++

If RebConnect is part of your daily setup, you should not have to open it and press connect after every restart. Two switches make a restart invisible, and a third keeps the window out of your way. This page explains the combinations, because each switch alone does less than people expect.

## The switches {#switches}

Two switches in `Settings` → `Network` work together:

| Switch | Effect |
| --- | --- |
| Start with system | RebConnect launches when you sign in |
| Remember last profile | On launch, restart the last profile in its last mode: System Proxy, Tun Mode, or both |

A third switch lives in `Basic Settings` → `General`:

| Switch | Effect |
| --- | --- |
| Hide main window at startup | RebConnect starts in the tray, window hidden |

Note what each one does not do. `Start with system` only launches the program; by itself it connects to nothing. `Remember last profile` only acts when RebConnect launches; it does not launch anything by itself. You need both for "restart and I am back online".

## Combinations {#combos}

| Start with system | Remember last profile | Hide at startup | Result |
| --- | --- | --- | --- |
| Off | Off | — | Fully manual. Nothing happens at sign-in |
| On | Off | Off | RebConnect opens at sign-in and waits for you to connect |
| On | Off | On | RebConnect waits in the tray; open it when you want to connect |
| Off | On | — | Nothing at sign-in, but whenever you launch RebConnect yourself it reconnects to the last profile and mode |
| On | On | Off | Launches and reconnects automatically; window visible |
| On | On | On | Launches, reconnects, stays in the tray. The fully invisible setup |

With both main switches on, a restart returns you to the same config in the same mode without touching anything. Subscriptions marked `Update when the app starts` refresh a few seconds after launch, and the remembered profile reconnects with fresh data.

The last row is what most daily users want. The fourth row suits people who launch RebConnect only sometimes but always to the same config.

## Set it up {#setup}

For the fully automatic setup:

1. Connect once the way you like it: start the profile, set System Proxy and/or Tun Mode. This becomes the "last profile, last mode" that will be remembered.
2. Open `Settings` → `Network` and turn on `Remember last profile`.
3. In the same section, turn on `Start with system`.
4. Optional but recommended: open `Basic Settings` → `General` and turn on `Hide main window at startup`, so sign-in stays clean.
5. Restart the computer, or sign out and back in, and watch: RebConnect should appear in the tray and reconnect on its own.

<div class="verify">

**Check it worked:** after signing in, the tray icon shows the connected state and a page loads through your profile, without you opening the window. If RebConnect launched but did not connect, `Remember last profile` is the switch to re-check. If it did not launch at all, re-check `Start with system`.

</div>

One expectation to set: "last profile" means literally the last one that ran. If you experiment with a different config in the evening, that is the one waiting for you in the morning. Connect to your usual profile last before shutting down, or accept the surprise.

## Tray behaviour {#tray}

By default, closing the RebConnect window hides it to the tray instead of quitting. The tunnel keeps running; only the window goes away. This is why `Hide main window at startup` works at all, and why "I closed it but I am still connected" is normal.

- Click the tray icon, or use its menu's show entry, to bring the window back.
- The tray menu also carries the essentials without opening the window: connection status, connect/disconnect, profile and routing selectors, System Proxy and Tun Mode toggles, `OTP codes`, and Quit.
- **Ctrl+H** hides the window from the keyboard.
- A global hotkey for `Trigger main window` shows and hides it from anywhere; see [Shortcuts](@/guides/shortcuts.md#global-hotkeys).
- To really quit, use Quit in the tray menu or `Settings` → `About` → `Quit`. Quitting stops the profile and removes things like the kill-switch block.

If you prefer the close button to mean quit, turn on `Disable tray` in `Basic Settings` → `General`. Closing the window then exits RebConnect. Know the trade-off: with the tray disabled, hiding at startup has nowhere to hide to, and an accidental close drops your tunnel.

<div class="mistakes">

**Common mistakes:**

- Turning on only `Start with system` and wondering why nothing connects. Launching is not connecting; add `Remember last profile`.
- Closing the window and assuming RebConnect quit, then debugging a "mystery proxy". It is in the tray, still running. Quit from the tray menu when you mean it.
- Enabling `Disable tray` and `Hide main window at startup` together and expecting both to work. Pick one behaviour.

</div>

## Privileges at startup {#privileges}

> [!NOTE]
> Tun mode and the kill switch need core privileges. Once granted, startup reconnects without asking again. If privilege requests are disabled in `Basic Settings` → `Security`, Tun cannot start until you grant them another way.

In practice: the first time you enable Tun Mode or the kill switch, approve the administrator/root request. After that, automatic startup reconnects quietly. If automatic reconnect works for System Proxy but Tun Mode silently does not come back, privileges are the first suspect — check `Disable privilege request` in `Basic Settings` → `Security` and make sure it is off.
