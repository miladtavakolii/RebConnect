+++
title = "Kill switch"
description = "Block all traffic outside RebConnect while it runs, so a dropped tunnel never leaks your real address."
weight = 110
toc = true
+++

**Goal:** make a dropped tunnel fail closed. With the kill switch on, traffic that would leave your computer outside RebConnect is blocked for as long as RebConnect is running — including the moments when no profile is started at all. A reconnect, a crash of the tunnel, or a profile you stopped by hand can then cost you connectivity, but it cannot quietly expose your real network address to a site or service.

The switch is **off by default**, and that default is deliberate: most people would rather stay online than be cut off. Turn it on when the opposite is true for you — when "no connection" is an acceptable price and "direct connection, even briefly" is not.

## Turn it on {#turn-on}

You will find the same switch in two places, and either one controls it:

- `Settings` → `Network` → `Kill switch`
- `Basic Settings` → `Security` → `Protection` → `Kill switch`

Like Tun mode, it needs administrator or root rights for the core, because the block is enforced by the operating system rather than by asking individual programs to cooperate. Expect a privilege prompt the first time you enable it, and approve it; without those rights the block cannot be installed.

For a first run, set things up in an order that cannot strand you:

1. Start from a working connection. Run a profile, turn on Tun Mode (the recommended pairing, explained below), and confirm that ordinary browsing works.
2. Open `Settings` → `Network` and turn on `Kill switch`, granting administrator or root rights when asked.
3. Browse for another minute or so. While the tunnel is up, nothing should feel different.
4. Finish with the safe test in [Check it worked](#check-it-worked) below, so your first encounter with the blocked state is deliberate, on a harmless page, and not a surprise in the middle of something sensitive.

Pair the kill switch with Tun mode if you want full coverage. Tun mode brings all of the computer's traffic into RebConnect, so the tunnel carries it and the block only catches what tries to escape. With System Proxy alone, programs that ignore proxy settings are not proxied — they are blocked. That is still safe, but it can look like breakage: the browser works, a game or a command-line tool does not, and nothing is actually wrong.

## What it does {#behaviour}

The rule is simple, and every consequence follows from it: while RebConnect runs, traffic that would bypass RebConnect is blocked at the OS level.

- **No profile running means no way out.** With the switch on and nothing started, the blocked paths simply have no internet. This is the feature working as designed, and also the single most common source of confusion — if the internet appears dead and no profile is running, check this switch before anything else.
- **Starting a profile restores connectivity, through the tunnel.** Stopping that profile again does not reopen the network; as long as the switch stays on, the block stays with it.
- **There are exactly two ways out of the blocked state:** turn the switch off, or quit RebConnect. Quitting removes the block along with the program, and direct internet returns.

The same states, laid out as a table:

| Kill switch | Profile | What happens |
| --- | --- | --- |
| Off | Off | Normal direct internet, RebConnect does nothing |
| Off | On | Traffic follows your mode and routing rules; if the tunnel drops, traffic can fall back to direct |
| On | On | Traffic goes through the tunnel; anything that would bypass RebConnect is blocked |
| On | Off, or tunnel dropped | Blocked. No leak, and no internet either, until a profile runs again |
| On | You quit RebConnect | The block is removed with the program; direct internet returns |

Spend a moment on the fourth row, because it is the entire point of the feature. The kill switch does not promise to keep you online; it promises to keep you unexposed. If losing connectivity outright would be worse for you than a brief leak, leave the switch off — that is a legitimate choice, and it is why off is the default.

## When to use it {#when}

Reach for the kill switch when any of these describe your situation:

- A service must never see your real address — not even for the second it takes a dropped tunnel to reconnect.
- You are on an untrusted network, where a tunnel failure would expose your traffic to whoever runs or watches that network.
- Your setup follows the rule that no connection at all beats a direct connection.

If none of that applies — you mostly browse, and a momentary leak would cost you nothing — leave it off and save yourself the "why is the internet dead?" moments. There is also a middle path that many people settle on: switch it on only for the sessions that need it, and off again for everyday use. It is one click in `Settings` → `Network`, so toggling it per session is entirely practical.

## If you are blocked and want out {#recover}

Suppose the internet has gone dead and you suspect the kill switch. Work through these steps in order; one of them will either restore you or clear the switch of suspicion.

1. Look at RebConnect first: is a profile actually running? If none is, and the kill switch is on, you have found the cause. Start a profile and you are back online, through the tunnel.
2. If what you want instead is plain direct internet, turn off `Kill switch` in `Settings` → `Network`. The block lifts immediately.
3. If the main window is hidden, bring it back from the tray icon first, then do step 1 or 2.
4. Quitting RebConnect entirely also removes the block. This is the blunt option — use it when you cannot reach the switch for some reason.
5. If the internet is still dead with the kill switch off and RebConnect quit, the kill switch was not the cause. Check your network itself, then see [Troubleshooting](@/help/troubleshooting.md).

<div class="mistakes">

**Common mistakes:**

- Turning the kill switch on, stopping the profile, and concluding that RebConnect broke the internet. It did exactly what it promises; start a profile, or turn the switch off.
- Testing the switch while signed in to the very account you are protecting. Always test with a harmless page, as in the check below.
- Running it with System Proxy alone, then debugging "broken" programs that ignore proxy settings. They are blocked by design; Tun mode plus the kill switch is the coherent combination.
- Forgetting the switch is on after restoring settings from a backup on another machine. After any restore, glance at `Settings` → `Network` before you blame the network.

</div>

## Check it worked {#check-it-worked}

Prove the block works before you rely on it, using a page that does not matter:

1. Turn on the kill switch and start a profile. Open a harmless page — anything that is not a sensitive account — and confirm it loads.
2. Stop the profile and reload the page. It should fail to load rather than load directly.
3. Start the profile again. The page loads once more, this time through the tunnel.
4. Optionally, with the profile stopped, turn the kill switch off: the page now loads directly, which confirms the switch was the thing blocking it.

<div class="verify">

**Check it worked:** with the switch on and the profile stopped, a harmless page fails to load instead of loading directly; start the profile and it loads through the tunnel. Never run this check against a sensitive account.

</div>
