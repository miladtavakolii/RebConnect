+++
title = "Kill switch"
description = "Block all traffic outside RebConnect while it runs, so a dropped tunnel never leaks your real address."
weight = 110
toc = true
+++

The kill switch blocks all traffic that does not go through RebConnect while it runs, even when no profile is on. If the connection drops, nothing leaks out of your real network. Use it for sensitive sites and services.

In one sentence: with the kill switch on, your computer has two states — connected through the tunnel, or not connected at all. There is no quiet fallback to your real connection. That is exactly what you want for sensitive accounts, and exactly what confuses people the first time the internet "dies" because they stopped the profile.

## Turn it on {#turn-on}

`Settings` → `Network` → `Kill switch`. The same switch is in `Basic Settings` → `Security` → `Protection`. It needs administrator or root rights for the core, like Tun mode.

Set it up in a safe order the first time:

1. First connect normally: start a profile, turn on Tun Mode (recommended, see below), and confirm browsing works.
2. Open `Settings` → `Network` and turn on `Kill switch`. Grant administrator or root rights when asked.
3. Keep browsing for a minute. Nothing should change while the tunnel is up.
4. Now run the safe test below, so you see the blocked state on purpose, with a harmless page, before it ever surprises you.

Pair it with Tun mode for full coverage. With only the system proxy, programs that ignore proxy settings are blocked rather than proxied, which is safe but may surprise you: the browser works, a game or tool does not, and nothing is actually broken.

## What it does {#behaviour}

- While RebConnect runs, traffic that would bypass it is blocked at the OS level.
- With no profile started, you have no internet through the blocked paths. That is the point, and also the most common confusion: if the internet is dead and nothing is running, check this switch first.
- Starting a profile restores connectivity through the tunnel. Stopping the profile does not open the network while the switch stays on.
- Turning the switch off, or quitting RebConnect, removes the block.

Every state, in one table:

| Kill switch | Profile | What happens |
| --- | --- | --- |
| Off | Off | Normal direct internet, RebConnect does nothing |
| Off | On | Traffic follows your mode and routing rules; if the tunnel drops, traffic can fall back to direct |
| On | On | Traffic goes through the tunnel; anything that would bypass RebConnect is blocked |
| On | Off, or tunnel dropped | Blocked. No leak, and no internet either, until a profile runs again |
| On | You quit RebConnect | The block is removed with the program; direct internet returns |

Read the fourth row again, because it is the whole feature: the kill switch does not keep you online, it keeps you unexposed. If being offline is worse for you than a brief leak, this switch is not for you, and that is a legitimate choice.

## When to use it {#when}

- Services that must never see your real address, even for a second during a reconnect.
- Untrusted networks where a dropped tunnel would expose traffic.
- Any setup where "no connection" is better than "direct connection".

If you only browse and a leak costs nothing, leave it off; you will have fewer "why is the internet dead" moments. A middle path many people use: kill switch on only for the sessions that need it, off for everyday use. The switch is one click in `Settings` → `Network`, so toggling per session is realistic.

## If you are blocked and want out {#recover}

So the internet is dead and you suspect the kill switch. Recover in this order:

1. Look at RebConnect: is a profile running? If not, and the kill switch is on, you have found it. Start a profile to get back online through the tunnel.
2. If you want plain direct internet instead, turn off `Kill switch` in `Settings` → `Network`. The block lifts immediately.
3. If the window is hidden, bring it back from the tray icon, then do step 1 or 2.
4. Quitting RebConnect entirely also removes the block. This is the blunt option; use it when you cannot reach the switch for some reason.
5. If the internet is still dead with the kill switch off and RebConnect quit, the kill switch was not the cause. Check your network, then see [Troubleshooting](@/help/troubleshooting.md).

<div class="mistakes">

**Common mistakes:**

- Turning the kill switch on, stopping the profile, and concluding RebConnect broke the internet. It did what it promises; start a profile or turn the switch off.
- Testing it while logged into the sensitive account you are protecting. Test with a harmless page, as below.
- Using it with only System Proxy and then debugging "broken" programs that ignore proxy settings. They are blocked, by design. Tun mode plus kill switch is the coherent combination.
- Forgetting it is on after restoring settings from a backup on another machine. Check `Settings` → `Network` after a restore.

</div>

## Check it worked {#check-it-worked}

A safe test, in order:

1. Turn on the kill switch and start a profile. Open a harmless page — anything that is not a sensitive account — and confirm it loads.
2. Stop the profile. Reload the page. It should fail to load, not load directly.
3. Start the profile again. The page loads, through the tunnel.
4. Optionally, turn the kill switch off with the profile stopped: the page loads directly again, proving the switch was the blocker.

<div class="verify">

**Check it worked:** with the switch on and the profile stopped, a harmless page fails to load instead of loading directly; start the profile and it loads through the tunnel. Never make this check with a sensitive account.

</div>
