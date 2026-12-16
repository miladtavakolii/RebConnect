+++
title = "The window"
description = "A tour of the RebConnect window: sidebar, Home layouts, status area, tray and command palette."
weight = 25
toc = true
+++

Open RebConnect and keep it beside this page. The tour follows the order in which you will actually use the window: first where things live, then how **Home** presents your configs, then the card that connects you, and finally the tray, the command palette, and the few keys worth remembering. By the end, every part of the window should have a job you can name.

One thing to settle before looking for it: there is no menu bar across the top. Moving between pages is the sidebar's job, actions on a config or a group live in its right-click menu and in the page header, and anything you cannot find by eye can be found by name with **Ctrl+K**. If you ever catch yourself scanning the top edge for a menu, stop and use one of those three routes instead.

## Sidebar and header {#sidebar}

Look at the left edge first. The sidebar holds six destinations, in this order: **Home**, **Routing**, **Subscriptions**, **Logs**, **Connections**, and **Settings**. A useful way to remember them is by the question each one answers. **Home** answers "what do I connect to?" and is where you will spend nearly all of your time. **Subscriptions** answers "where did these configs come from?" **Routing** answers "which traffic goes through the proxy, and which goes direct?" **Connections** and **Logs** answer "what is happening right now?" when you need to look rather than act. **Settings** holds everything else.

If the window is narrow, the sidebar shrinks to icons and the labels vanish. That is not a broken install and nothing has been removed; widen the window and the words come back. This is worth knowing early, because a half-width window next to a browser is exactly how many people first meet the app.

Now look at the header above the page. It carries the QR scan button, the search button in the card layout, the **+** button for adding configs, a subscription, or a new group, and the usual window controls. The **+** button in particular is the front door for new material: when someone sends you a config or a subscription link and you wonder where it goes, it goes in through there.

The screenshot below numbers the parts of **Home** you will touch most. Find each number in your own window before reading on; the list under the figure names them in order.

<figure class="shot">
  <img src="../../images/screens/home-annotated.webp" alt="The RebConnect window, numbered" loading="lazy">
  <figcaption>The RebConnect window, numbered</figcaption>
</figure>

1. **Connect card**: the top switch connects the selected config; **System Proxy** and **Tun Mode** decide how traffic enters; **Routing** shows the active routing profile.
2. **Group header**: group name and config count; the arrow folds the group, the info button opens group actions.
3. **Config rows**: name on top, protocol and transport below; click to select, right-click for the menu.
4. **Status area**: running state, the local mixed proxy address, and live proxy/direct traffic once connected.
5. **+ button**: add configs, a subscription or a new group.

### The status area {#status-area}

Stay at the bottom of the sidebar for a moment, because the status area there deserves its own stop on the tour. Switches elsewhere in the window express intentions; this area reports facts. When you are unsure whether anything is running, which mode is carrying your traffic, or whether a page you just loaded went through the proxy at all, this is where the answer is printed, and it does not flatter you.

Read it from the top. The first line names the running profile together with its group, or says **Not Running** when nothing has been started. Under it, the mode line tells you how traffic is entering: **Tun mode**, **System proxy**, or **Local proxy only**. That last one catches people out, so learn it now: **Local proxy only** means neither mode is switched on, the profile may be running, but your browser is still going direct unless you have pointed it at the local proxy yourself. The **Mixed: 127.0.0.1:2080** line gives that local mixed SOCKS+HTTP inbound address, which is what you hand to any other program that asks for a proxy address. Once connected, the **Proxy:** and **Direct:** lines show live upload and download rates for each path; load a page and watch which line moves, and you have verified with your own eyes which route the traffic took. During a test, the same area shows progress, how many configs have passed so far, and a **Stop** button, so you can end a long test as soon as a good config appears instead of waiting for the whole list.

| Line | Meaning | What to do |
| --- | --- | --- |
| Running profile, or **Not Running** | What is connected right now, with its group | **Not Running** means nothing is started; pick a config on **Home** |
| Mode under the profile | **Tun mode**, **System proxy**, or **Local proxy only** | **Local proxy only** means no mode is on; your browser still goes direct |
| **Mixed: 127.0.0.1:2080** | The local mixed SOCKS+HTTP inbound other programs can use | Point a program that wants a proxy address here |
| **Proxy:** / **Direct:** speeds | Live upload and download rates for each path | Load a page and watch which line moves |
| Test progress | While testing: progress, how many passed, and a **Stop** button | Stop early once you see a good config |

<figure class="shot">
  <img src="../../images/screens/home.webp" alt="The full RebConnect window" loading="lazy">
  <figcaption>Home in the default card layout, with the status area at the bottom left.</figcaption>
</figure>

<figure class="shot">
  <img src="../../images/screens/home-status.webp" alt="The status area at the bottom of the sidebar" loading="lazy">
  <figcaption>The status area: running profile, mode, local inbound and live speeds.</figcaption>
</figure>

Try this before moving on: glance at the status area and say out loud what is running and in which mode. If the answer is **Not Running**, that is a perfectly good answer; the point is that you now know where the truth is kept.

## Home: card layout {#cards}

**Home** opens in the card layout, which is the default. Each card is one group of configs: either a subscription you added, or a local group you created yourself. Click a group header to fold it shut or open it up, and the app remembers which groups you left open, so the page looks the same when you come back. Subscription groups carry extra information in their subtitle, namely how much traffic you have used and when the subscription expires, plus a refresh icon to update the group immediately and an info button for the provider's details. A red dot on that info button means an unread announcement from the provider; open it once, read it, and the dot clears.

Inside a group, every config is one row. Reading a row from left to right, you get a flag, the config's name, its type in a form such as **VLESS / WEBSOCKET / TLS**, and its latency result. The flag shows the tested exit country, or, before any test, the flag that appears in the config's name. A dot marks the profile that is running now, or the one you used last, so you can always see where you left off.

Five gestures cover almost everything you will do with these rows, and they are worth practising once, deliberately, rather than discovering by accident:

- A single **click** selects a config and nothing more. Selecting never connects you, so click freely while browsing.
- A **double-click** starts that config straight away.
- A **right-click** opens the profile menu, where testing, editing, sharing, cloning, moving, and deleting live.
- The **info icon** at the end of the row opens the profile for editing.
- **Ctrl+click** and **Shift+click** select several configs at once, so a single right-click can test or delete the whole selection together.

<figure class="shot">
  <img src="../../images/screens/home-profiles.webp" alt="Group cards with config rows, flags and latency" loading="lazy">
  <figcaption>Group cards. Each row: flag, name, type and latency. The dot marks the running profile.</figcaption>
</figure>

When a group holds more configs than you want to scroll through, use the search button in the header. It filters as you type, matching against the name, the address, the type, or the exit IP. A two-letter country code is matched exactly, so typing one shows only exits from that country and nothing that merely contains those letters. Press **Esc** to close the search and bring the full list back. Keep this in mind for later: when configs seem to have disappeared, a search filter you forgot about, or a group you folded shut, is almost always the reason. Nothing has been deleted; it is only hidden.

## Home: table layout {#table}

Cards are the friendly face of **Home**; the table is the working face. To switch, go to **Settings** → **Appearance** → **Home layout** and choose **Table** instead of the default **Cards**. The same configs are now rows in a table, and the groups become tabs across the top, which you can drag into whatever order suits you. In return for the denser view you gain sorting by any column, a filter on each column with **Ctrl+F**, and the choice of which columns are shown at all. Switching back to **Cards** is just as safe: the layout is only a way of looking, and nothing about your configs changes when you change it.

Each column earns its place by answering a different question:

| Column | Shows | Handy for |
| --- | --- | --- |
| **Type** | Protocol, optionally with its security | Finding, say, only one protocol |
| **Address** | Server host and port | Spotting duplicate servers |
| **Name** | Profile name | Searching by the provider's naming |
| **Latency** | URL test result, colour-graded | Sorting fastest first |
| **Exit IP** | Flag, exit address and service-check icons | Picking a country or a working service |
| **Speed** | Download and upload from the speed test | Choosing for big downloads |
| **Traffic** | Cumulative upload and download for the profile | Seeing which config you actually use |

Working the table is mostly a matter of its headers. Click a column header to sort by that column, and click it again to reverse the order. Right-click a header for the heavier tools: show or hide columns, reorder them, restore the original order, or run that column's test. Pinned profiles stay at the top no matter how the rest is sorted, which makes pinning the right home for the two or three configs you reach for every day.

One difference from the card layout deserves a warning of its own, because it is the single most common stumble after switching: in the table, a **double-click edits** the profile and **Enter** starts it. That is the opposite of the cards, where a double-click starts. If an editor opens when you meant to connect, you have not broken anything; close it, select the row, and press **Enter**.

{% alert_info() %}
**Example:** your subscription has 60 configs and you want the fastest German exit. Switch to **Table**, run **Test** → **URL test** on the group, filter the **Exit IP** column to Germany, and click the **Latency** header to sort. The top row is your answer. Pin it, and it stays on top next time.
{% end %}

## The connect card {#connect-card}

Above the configs on **Home** sits the connect card, and it is the part of the window you will use every single time. It has four rows: the connect switch at the top, which shows the running profile and its mode; **System Proxy**; **Tun Mode**; and **Routing**, which displays the active routing profile and opens the list of routing profiles when clicked. In the table layout the card stays pinned in place while the configs scroll beneath it, so connecting never means scrolling back to the top of a long list.

The easiest way to understand the card is to read it top to bottom as one sentence: this profile, entering this way, routed by these rules. The connect switch starts the selected profile and stops it again. **System Proxy** and **Tun Mode** decide how your traffic gets into the app in the first place; both are off by default, and both can be on at the same time, so neither switch is a substitute for reading the mode line in the status area afterwards. **Routing** then decides where traffic goes once it is inside: click the row to switch profiles, for example from **Default**, which sends everything through the proxy, to a ready-made profile that keeps local sites direct.

<figure class="shot">
  <img src="../../images/screens/home-connect.webp" alt="The connect card" loading="lazy">
  <figcaption>Connect, System Proxy, Tun Mode, Routing.</figcaption>
</figure>

A good habit forms here: after changing anything on this card, drop your eyes to the status area at the bottom of the sidebar and confirm that the running profile and mode match what you intended. The card is where you give the order; the status area is where you check that it was carried out.

## Tray {#tray}

Sooner or later you will close the window and expect RebConnect to quit. By default it does not: closing the window hides the app to the system tray and the connection stays up. This is deliberate. A proxy client is supposed to keep working quietly while you get on with other things, and a window you have to leave open forever would be in the way. If you would rather closing meant quitting, turn the behaviour off in **Basic Settings** → **General** → **Disable tray**.

While the window is hidden, the tray icon is your window into the app. Click it to bring the window back. Its menu can connect and disconnect, switch the profile and the routing profile, toggle **System Proxy** and **Tun Mode**, and open your OTP codes, so most quick changes never require reopening the full window. The icon and its tooltip also reflect the current state, including the kill switch, which means a glance at the tray answers "am I connected, and how?" without opening anything. And when you truly want to exit, **Quit** in the tray menu is the real exit; the window's close button is not.

## Command palette {#palette}

The command palette is the answer to every "where was that setting?" moment, and it is worth learning before you need it. Press **Ctrl+K** anywhere in the app and start typing. The palette searches every command and every labelled setting by name as you type. Press **Enter** to run a command, and if what you picked is a setting, its dialog opens with the field itself highlighted, so you land exactly on the switch you were hunting for instead of at the top of a long page. Two prefixes narrow the search when you already know what kind of thing you want: **>** restricts the results to commands only, and **@** restricts them to settings only.

Try it now, while nothing is at stake. Press **Ctrl+K**, type `kill`, and watch the kill switch setting appear in the results. Then press **Esc** to close the palette without changing anything. That small rehearsal is the whole skill. Once it becomes a habit, the **Settings** page turns into a place you visit rarely, because the palette carries you straight to the one field you want, wherever it lives.

## Keyboard basics {#keyboard}

You can use RebConnect entirely with the mouse, and nothing on this page requires a shortcut. Still, nine keys cover most of daily use, and each one removes a small recurring friction: adding a config someone just sent you, refreshing a subscription that looks stale, or sending the window to the tray without reaching for the mouse.

| Key | Action | When |
| --- | --- | --- |
| **Ctrl+K** | Command palette / search settings | Finding any option |
| **Ctrl+N** | New profile | Adding a config by hand |
| **Ctrl+V** | Paste and import from clipboard | A link someone sent you |
| **Ctrl+O** | Import from file | A config file from your provider |
| **Ctrl+Shift+Q** | Scan QR code from screen | A QR code on your screen |
| **Ctrl+U** | Update subscription | Configs look stale |
| **Enter** | Start the selected profile | In the table layout |
| **Del** | Delete selected profiles | Cleaning up |
| **Ctrl+H** | Hide window | Sending the app to the tray |

None of these bindings is fixed. Every shortcut can be rebound, and global hotkeys that work while other programs are in front can be added too; both are covered in [Shortcuts and command palette](@/guides/shortcuts.md).

{% alert_info() %}
**Common window mistakes:**

- **Closing the window and thinking you disconnected.** You hid it to the tray; the connection is still up. Check the tray icon, or use **Quit** there to really exit.
- **Double-clicking in the table and editing instead of starting.** In **Table**, double-click edits and **Enter** starts. In **Cards**, double-click starts.
- **Thinking configs disappeared.** A search filter or a collapsed group is hiding them. Press **Esc**, expand the group.
- **Hunting through Settings dialogs.** Press **Ctrl+K** and type the option's name instead.
{% end %}

{% alert_info() %}
**Check it worked:** without looking, you can point to the connect card, the status area, and the **+** button; you can say what **Local proxy only** means; and you can open the command palette with **Ctrl+K** and close it with **Esc**. If all three are true, the window is yours, and everything else in these docs is detail you can look up as you need it.
{% end %}
