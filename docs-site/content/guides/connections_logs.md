+++
title = "Connections, logs and traffic"
description = "Live connections with rerouting, log filtering, traffic graph and statistics, and runtime stats."
weight = 90
toc = true
+++

## Connections {#connections}

The `Connections` page lists live connections grouped by program, refreshed every second. Unattributed traffic groups under `System`, and identical connections collapse into one row with a count.

| Column | Shows |
| --- | --- |
| Process / Destination | Program, then destination domain or address with site icon |
| Source | Local, or the LAN client address when sharing is on |
| Protocol | For example `tcp (tls)` |
| Outbound | The profile carrying it; hover to see the matched rule |
| Traffic | Upload and download totals |
| Speed | Current upload and download rates |

Filter per column with the funnel button, sort by clicking headers, and close one connection, all for a program, or everything listed with the header button. Closing respects the active filter.

Right-click a connection to reroute it: `Direct`, `Proxy`, `Block`, or a `Specific profile`. You choose what the new rule matches: the domain and sub-domains, broader suffixes, a keyword, the IP, or the whole process. Entries already routed are pre-checked and annotated, so you can see and undo existing rules from here. This is the fastest way to fix one site or app without opening the rule editor.

The page needs `Enable connection statistics` in `Basic Settings` → `Core`, which is on by default.

## Logs {#logs}

The `Logs` page has three tabs: `Logs`, `Traffic Graph` and `Runtime Stats`.

Log lines from the app, tests, sing-box, Xray, system and API share one stream, with category tabs that appear as lines arrive. The filter toolbar searches text, with match-case and regular-expression toggles, and level chips for Errors, Warnings, Info and Debug with live counts. Matches are highlighted and a counter shows matched over total.

The view follows new lines while you are at the bottom. Scroll up to read history; a `Jump to latest` button shows how many lines arrived meanwhile. Right-click clears the view. To save logs to a file, use `Basic Settings` → `Diagnostics` → `Save logs`. Retention and levels are in `Basic Settings` → `Logs`.

## Traffic graph {#traffic-graph}

A live chart of Proxy and Direct upload/download rates, one point per second. Click legend entries to show or hide lines. Options set the time range (1, 2, 5 or 10 minutes), show other outbounds, smooth lines, clear history, or open Traffic Statistics.

## Traffic statistics {#traffic-statistics}

`Settings` → `Tools` → `Traffic Statistics` shows recorded usage for the last 24 hours, 7, 30 or 90 days: download, upload and total tiles, a stacked bar chart, and breakdowns by profile and by app. History is kept for 90 days. Recording can be turned off in `Basic Settings` → `Core` → `Disable traffic statistics`, which also hides this dialog.

## Runtime stats {#runtime-stats}

The `Runtime Stats` tab shows CPU and memory for RebConnect and the core, the running config and routing profile, exit country and IP, ping and service status with a re-check button, VPN endpoint states, active connection counts, proxy and direct speeds, database size, uptime, and when the next subscription and remote routing updates are due.
