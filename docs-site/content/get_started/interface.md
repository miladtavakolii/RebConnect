+++
title = "The window"
description = "A tour of the RebConnect window: sidebar, Home layouts, status area, tray and command palette."
weight = 25
toc = true
+++

RebConnect has no menu bar. Navigation is the sidebar, actions live in right-click menus and page headers, and **Ctrl+K** finds every command and setting by name.

## Sidebar and header {#sidebar}

The sidebar lists `Home`, `Routing`, `Subscriptions`, `Logs`, `Connections` and `Settings`. On a narrow window it collapses to icons. The header holds the QR scan button, search (card layout), the `+` add button, and the window controls.

At the bottom of the sidebar is the status area:

| Line | Meaning |
| --- | --- |
| Running profile, or `Not Running` | What is connected right now, with its group |
| `Mixed: 127.0.0.1:2080` | The local mixed SOCKS+HTTP inbound other programs can use |
| `Proxy:` / `Direct:` speeds | Live upload and download rates for each path |
| Test progress | While testing: progress, how many passed, and a Stop button |

<figure class="shot">
  <img src="../../images/screens/home.webp" alt="The full RebConnect window" loading="lazy">
  <figcaption>Home in the default card layout, with the status area at the bottom left.</figcaption>
</figure>

## Home: card layout {#cards}

The default layout is a list of group cards. Click a group header to expand or collapse it. Subscription groups show traffic and expiry in the subtitle, a refresh icon to update now, and an info button for provider details; a red dot on it means an unread announcement.

Each config row shows a flag (the tested exit country, or the flag in its name), the name, its type such as `VLESS / WEBSOCKET / TLS`, and the latency result. A dot marks the running or last-used profile. Click selects, double-click starts, right-click opens the profile menu, and the info icon edits.

The search button filters configs by name, address, type or exit IP as you type; a country code matches exactly. `Esc` closes the search.

## Home: table layout {#table}

Switch in `Settings` → `Appearance` → `Home layout` → `Table`. Groups become tabs you can drag to reorder, and configs become a table with sorting, per-column filters (**Ctrl+F**) and choosable columns.

| Column | Shows |
| --- | --- |
| Type | Protocol, optionally with its security |
| Address | Server host and port |
| Name | Profile name |
| Latency | URL test result, colour-graded |
| Exit IP | Flag, exit address and service-check icons |
| Speed | Download and upload from the speed test |
| Traffic | Cumulative upload and download for the profile |

Right-click a column header to show or hide columns, reorder them, restore the original order, or run that column's test. In the table, double-click edits and `Enter` starts. Pinned profiles stay on top regardless of sorting.

## The connect card {#connect-card}

The card at the top of Home has four rows: the connect switch (which shows the running profile and mode), `System Proxy`, `Tun Mode`, and `Routing`, which opens the list of routing profiles. In the table layout the card stays pinned while configs scroll.

<figure class="shot">
  <img src="../../images/screens/home-connect.webp" alt="The connect card" loading="lazy">
  <figcaption>Connect, System Proxy, Tun Mode, Routing.</figcaption>
</figure>

## Tray {#tray}

Closing the window hides RebConnect to the tray instead of quitting, unless you turn that off in `Basic Settings` → `General` → `Disable tray`. The tray menu connects and disconnects, switches profile and routing profile, toggles System Proxy and Tun Mode, and opens your OTP codes. Its icon and tooltip reflect the current state, including the kill switch.

## Command palette {#palette}

Press **Ctrl+K** anywhere. Type to search every command and every labelled setting; `Enter` runs it, and a setting opens its dialog with the field highlighted. Prefix with `>` for commands only or `@` for settings only. This is the fastest way to find an option whose home you have forgotten.

## Keyboard basics {#keyboard}

| Key | Action |
| --- | --- |
| Ctrl+K | Command palette / search settings |
| Ctrl+N | New profile |
| Ctrl+V | Paste and import from clipboard |
| Ctrl+O | Import from file |
| Ctrl+Shift+Q | Scan QR code from screen |
| Ctrl+U | Update subscription |
| Enter | Start the selected profile |
| Del | Delete selected profiles |
| Ctrl+H | Hide window |

Every shortcut can be rebound, and global hotkeys can be added, in [Shortcuts and command palette](@/guides/shortcuts.md).
