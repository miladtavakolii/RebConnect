+++
title = "The window"
description = "A tour of the RebConnect window: sidebar, Home layouts, status area, tray and command palette."
weight = 25
toc = true
+++

RebConnect has no menu bar. Navigation is the sidebar, actions live in right-click menus and page headers, and **Ctrl+K** finds every command and setting by name. This page is a guided tour: read it once with the app open next to it, clicking along, and the window will stop being a wall of switches and start being six places you know.

## Sidebar and header {#sidebar}

The sidebar lists `Home`, `Routing`, `Subscriptions`, `Logs`, `Connections` and `Settings`. On a narrow window it collapses to icons, so do not panic if the labels disappear when you shrink the window — widen it and they return. The header holds the QR scan button, search (card layout), the `+` add button, and the window controls.

<figure class="shot">
  <img src="../images/screens/home-annotated.webp" alt="The RebConnect window, numbered" loading="lazy">
  <figcaption>The RebConnect window, numbered</figcaption>
</figure>

1. **Connect card**: the top switch connects the selected config; **System Proxy** and **Tun Mode** decide how traffic enters; **Routing** shows the active routing profile.
2. **Group header**: group name and config count; the arrow folds the group, the info button opens group actions.
3. **Config rows**: name on top, protocol and transport below; click to select, right-click for the menu.
4. **Status area**: running state, the local mixed proxy address, and live proxy/direct traffic once connected.
5. **+ button**: add configs, a subscription or a new group.
A quick way to learn the sidebar: `Home` is where you connect, `Subscriptions` is where your configs come from, `Routing` decides where traffic goes, `Connections` and `Logs` are for looking at what is happening, and `Settings` is everything else. Day to day you will live on `Home`.

### The status area {#status-area}

At the bottom of the sidebar is the status area. It is the most honest part of the window: whatever the switches say, this is what is actually happening. Learn to read it and most "is it working?" questions answer themselves.

| Line | Meaning | What to do |
| --- | --- | --- |
| Running profile, or `Not Running` | What is connected right now, with its group | `Not Running` means nothing is started; pick a config on `Home` |
| Mode under the profile | `Tun mode`, `System proxy`, or `Local proxy only` | `Local proxy only` means no mode is on; your browser still goes direct |
| `Mixed: 127.0.0.1:2080` | The local mixed SOCKS+HTTP inbound other programs can use | Point a program that wants a proxy address here |
| `Proxy:` / `Direct:` speeds | Live upload and download rates for each path | Load a page and watch which line moves |
| Test progress | While testing: progress, how many passed, and a Stop button | Stop early once you see a good config |

<figure class="shot">
  <img src="../../images/screens/home.webp" alt="The full RebConnect window" loading="lazy">
  <figcaption>Home in the default card layout, with the status area at the bottom left.</figcaption>
</figure>

<figure class="shot">
  <img src="../../images/screens/home-status.webp" alt="The status area at the bottom of the sidebar" loading="lazy">
  <figcaption>The status area: running profile, mode, local inbound and live speeds.</figcaption>
</figure>

## Home: card layout {#cards}

The default layout is a list of group cards. Each card is one group: a subscription, or a local group you made. Click a group header to expand or collapse it; the app remembers which groups were open. Subscription groups show traffic and expiry in the subtitle, a refresh icon to update now, and an info button for provider details; a red dot on it means an unread announcement — open it once and the dot clears.

Each config row shows a flag (the tested exit country, or the flag in its name), the name, its type such as `VLESS / WEBSOCKET / TLS`, and the latency result. A dot marks the running or last-used profile. The gestures are worth memorising, because you will use them constantly:

- **Click** selects a config. Nothing connects yet.
- **Double-click** starts it directly.
- **Right-click** opens the profile menu: test, edit, share, clone, move, delete.
- **Info icon** at the end of the row edits the profile.
- **Ctrl+click / Shift+click** selects several configs, so one right-click tests or deletes them together.

<figure class="shot">
  <img src="../../images/screens/home-profiles.webp" alt="Group cards with config rows, flags and latency" loading="lazy">
  <figcaption>Group cards. Each row: flag, name, type and latency. The dot marks the running profile.</figcaption>
</figure>

The search button filters configs by name, address, type or exit IP as you type; a country code matches exactly, so typing a two-letter code shows only exits from that country. `Esc` closes the search and brings the full list back. If configs seem to have vanished, a forgotten search filter is the usual culprit.

## Home: table layout {#table}

Cards are friendly; the table is for power. Switch in `Settings` → `Appearance` → `Home layout` → `Table`. Groups become tabs you can drag to reorder, and configs become a table with sorting, per-column filters (**Ctrl+F**) and choosable columns. Switch back to `Cards` any time; nothing about your configs changes, only how they are shown.

| Column | Shows | Handy for |
| --- | --- | --- |
| Type | Protocol, optionally with its security | Finding, say, only one protocol |
| Address | Server host and port | Spotting duplicate servers |
| Name | Profile name | Searching by the provider's naming |
| Latency | URL test result, colour-graded | Sorting fastest first |
| Exit IP | Flag, exit address and service-check icons | Picking a country or a working service |
| Speed | Download and upload from the speed test | Choosing for big downloads |
| Traffic | Cumulative upload and download for the profile | Seeing which config you actually use |

Right-click a column header to show or hide columns, reorder them, restore the original order, or run that column's test. Click a header to sort by it; click again to reverse. In the table, double-click edits and `Enter` starts — the opposite of the card layout, and the one thing that trips people up after switching. Pinned profiles stay on top regardless of sorting, which is where your two or three favourites belong.

<div class="example">

**Example:** your subscription has 60 configs and you want the fastest German exit. Switch to `Table`, run `Test` → `URL test` on the group, filter the `Exit IP` column to Germany, and click the `Latency` header to sort. The top row is your answer. Pin it, and it stays on top next time.

</div>

## The connect card {#connect-card}

The card at the top of Home has four rows: the connect switch (which shows the running profile and mode), `System Proxy`, `Tun Mode`, and `Routing`, which opens the list of routing profiles. In the table layout the card stays pinned while configs scroll, so connecting never means scrolling back to the top.

Read the card top to bottom as a sentence: "this profile, entering this way, routed by these rules". The connect switch starts and stops the selected profile. `System Proxy` and `Tun Mode` decide how traffic gets in, and both can be on. `Routing` shows the active routing profile; click it to switch, for example from `Default` (everything proxied) to a ready-made profile that keeps local sites direct.

<figure class="shot">
  <img src="../../images/screens/home-connect.webp" alt="The connect card" loading="lazy">
  <figcaption>Connect, System Proxy, Tun Mode, Routing.</figcaption>
</figure>

## Tray {#tray}

Closing the window hides RebConnect to the tray instead of quitting, unless you turn that off in `Basic Settings` → `General` → `Disable tray`. This surprises people the first time — the window is gone but the connection stays up, which is exactly the point: a proxy client should keep working while you do other things. Click the tray icon to bring the window back.

The tray menu connects and disconnects, switches profile and routing profile, toggles System Proxy and Tun Mode, and opens your OTP codes. Its icon and tooltip reflect the current state, including the kill switch, so a glance at the tray answers "am I connected, and how?" without opening anything. To quit for real, use `Quit` in the tray menu.

## Command palette {#palette}

Press **Ctrl+K** anywhere. Type to search every command and every labelled setting; `Enter` runs it, and a setting opens its dialog with the field highlighted. Prefix with `>` for commands only or `@` for settings only. This is the fastest way to find an option whose home you have forgotten — faster than remembering which dialog owns which switch.

Try it now: press **Ctrl+K**, type `kill`, and watch the kill switch setting appear. Press `Esc` to close without changing anything. Once this is a habit, the Settings page becomes a place you visit rarely, because the palette takes you straight to the one field you want.

## Keyboard basics {#keyboard}

You do not need shortcuts, but these nine cover most of daily use:

| Key | Action | When |
| --- | --- | --- |
| Ctrl+K | Command palette / search settings | Finding any option |
| Ctrl+N | New profile | Adding a config by hand |
| Ctrl+V | Paste and import from clipboard | A link someone sent you |
| Ctrl+O | Import from file | A config file from your provider |
| Ctrl+Shift+Q | Scan QR code from screen | A QR code on your screen |
| Ctrl+U | Update subscription | Configs look stale |
| Enter | Start the selected profile | In the table layout |
| Del | Delete selected profiles | Cleaning up |
| Ctrl+H | Hide window | Sending the app to the tray |

Every shortcut can be rebound, and global hotkeys can be added, in [Shortcuts and command palette](@/guides/shortcuts.md).

<div class="mistakes">

**Common window mistakes:**

- **Closing the window and thinking you disconnected.** You hid it to the tray; the connection is still up. Check the tray icon, or use `Quit` there to really exit.
- **Double-clicking in the table and editing instead of starting.** In `Table`, double-click edits and `Enter` starts. In `Cards`, double-click starts.
- **Thinking configs disappeared.** A search filter or a collapsed group is hiding them. Press `Esc`, expand the group.
- **Hunting through Settings dialogs.** Press **Ctrl+K** and type the option's name instead.

</div>

<div class="verify">

**Check it worked:** without looking, you can point to the connect card, the status area and the `+` button, say what `Local proxy only` means, and open the command palette with **Ctrl+K** and close it with `Esc`. If yes, the window is yours; everything else is detail you can look up.

</div>
