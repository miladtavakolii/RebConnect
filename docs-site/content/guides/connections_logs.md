+++
title = "Connections, logs and traffic"
description = "Live connections with rerouting, log filtering, traffic graph and statistics, and runtime stats."
weight = 90
toc = true
+++

When something behaves strangely — a site loads direct when it should be proxied, an app ignores the tunnel, speeds collapse — this page is how you find out what actually happened, instead of guessing. Three views, three questions: `Connections` answers "where is this going right now?", `Logs` answers "what did the core say?", and traffic statistics answer "what used my bandwidth?".

## Connections {#connections}

The `Connections` page lists live connections grouped by program, refreshed every second. Unattributed traffic groups under `System`, and identical connections collapse into one row with a count.

<figure class="shot">
  <img src="../../images/screens/connections.webp" alt="The Connections page" loading="lazy">
  <figcaption>Connections groups live traffic by process, with protocol, outbound, traffic and speed.</figcaption>
</figure>

1. **Columns**: process and destination, protocol, outbound, traffic and speed.
2. **Connection list**: live connections grouped by process; empty while nothing is running.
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

The page needs `Enable connection statistics` in `Basic Settings` → `Core`, which is on by default. If the page is empty while traffic clearly flows, check that switch first, and check that a profile is actually running.

### Reading the page calmly {#reading-connections}

A busy computer makes hundreds of connections; that is normal, not a leak. Read it like this:

- **Group first.** Find the program you care about; ignore everything else.
- **Outbound is the verdict.** It names the profile carrying the connection, or direct. Hover it to see which routing rule matched.
- **Speed shows life.** A connection with traffic totals but zero speed is idle, not stuck.
- **`System` is not suspicious by itself.** It is traffic the core could not attribute to a program, which happens with system services.

## Logs {#logs}

The `Logs` page has three tabs: `Logs`, `Traffic Graph` and `Runtime Stats`.

Log lines from the app, tests, sing-box, Xray, system and API share one stream, with category tabs that appear as lines arrive. The filter toolbar searches text, with match-case and regular-expression toggles, and level chips for Errors, Warnings, Info and Debug with live counts. Matches are highlighted and a counter shows matched over total.

The view follows new lines while you are at the bottom. Scroll up to read history; a `Jump to latest` button shows how many lines arrived meanwhile. Right-click clears the view. To save logs to a file, use `Basic Settings` → `Diagnostics` → `Save logs`. Retention and levels are in `Basic Settings` → `Logs`.

### Reading logs without panic {#reading-logs}

Logs look alarming even on a healthy system. A calmer way to read them:

1. Start with the level chips. Turn on `Errors` only. If nothing is there, the core is probably fine and your problem is routing or the server, not a crash.
2. Add `Warnings`. Some warnings are routine — a connection that timed out, a DNS answer that arrived late. Look for the same warning repeating in a tight loop; repetition is the signal, a single line usually is not.
3. Search for the destination or profile name you care about instead of reading the whole stream.
4. Note the time. Correlate lines with what you did: pressed Connect, opened the site, switched profile. Lines from before that moment explain a different problem.
5. If you ask for help, reproduce the problem, then `Save logs` and share the file. A saved file with the failure inside beats a screenshot of three lines.

<div class="mistakes">

**Common mistakes:**

- Treating every red or yellow line as "the proxy is broken". Tests against dead servers produce errors by design; that is the test working.
- Clearing the view, then reproducing nothing, then saving an empty log for a bug report. Reproduce first, save second, clear last.
- Raising the log level to `trace` and drowning. More lines is not more clarity; filter first, raise levels only when the filtered view is empty.

</div>

## Traffic graph {#traffic-graph}

A live chart of Proxy and Direct upload/download rates, one point per second. Click legend entries to show or hide lines. Options set the time range (1, 2, 5 or 10 minutes), show other outbounds, smooth lines, clear history, or open Traffic Statistics.

The graph's real use is comparison: if you start a download and the Direct line moves while Proxy stays flat, that download is not using your tunnel, whatever the app claims. If both lines move, some traffic is proxied and some is direct — normal with routing rules, suspicious without them.

## Traffic statistics {#traffic-statistics}

`Settings` → `Tools` → `Traffic Statistics` shows recorded usage for the last 24 hours, 7, 30 or 90 days: download, upload and total tiles, a stacked bar chart, and breakdowns by profile and by app. History is kept for 90 days. Recording can be turned off in `Basic Settings` → `Core` → `Disable traffic statistics`, which also hides this dialog.

### Reading your usage {#reading-stats}

- **Start with the period.** "Last 24 hours" answers "what ate my data today?"; 30 days answers "is this subscription big enough?".
- **By app** finds the culprit: a sync client, a game update, a browser tab you forgot. The top entries are almost always the whole story.
- **By profile** shows which exit carried the traffic. If a profile you thought was idle has gigabytes, something is routed through it — check the `Connections` page while it happens.
- **Upload matters too.** A large upload you do not recognise deserves a look at which app did it.

<div class="example">

**Example:** your subscription quota dropped fast this week. Open Traffic Statistics, choose 7 days, look at By app. If one program dominates, you have your answer and can decide: route it direct, limit it, or accept it. No guessing, no blaming the provider.

</div>

## Runtime stats {#runtime-stats}

The `Runtime Stats` tab shows CPU and memory for RebConnect and the core, the running config and routing profile, exit country and IP, ping and service status with a re-check button, VPN endpoint states, active connection counts, proxy and direct speeds, database size, uptime, and when the next subscription and remote routing updates are due.

Use it as the one-screen health check: is the right profile running, is the exit where you expect, is the core eating CPU, and is a subscription update overdue? When reporting a problem, this tab plus saved logs answer most follow-up questions before they are asked.

## Diagnose it yourself {#diagnose}

### Which exit did this app or site use? {#which-exit}

1. Start the profile and open the app or site.
2. Open `Connections` and find the program's group.
3. Read the `Outbound` column: that is the exit carrying it.
4. Hover the outbound to see the routing rule that matched.

If the program does not appear at all, its traffic is not reaching RebConnect — with only System Proxy on, programs that ignore proxy settings bypass it. Tun mode catches those; see [Proxy modes](@/guides/proxy_modes.md).

### Why is this site going direct? {#why-direct}

1. Open the site, then find its connection on the `Connections` page.
2. If `Outbound` says direct, hover it: the matched rule is shown. A direct rule for local domains, a ready-made profile's domestic list, or a rule you added from this very page are the usual causes.
3. To change it, right-click the connection and reroute it to `Proxy` or a `Specific profile`, choosing how broadly the new rule matches.
4. Reload the site and confirm the outbound changed.

<div class="verify">

**Check it worked:** after rerouting and reloading, the connection's `Outbound` shows the proxy profile, and hovering shows your new rule. Existing connections keep their old path until they reconnect, which is why the reload matters.

</div>

### Everything is slow — is it me or the server? {#slow}

1. Run a URL test on the running profile. A healthy latency with slow browsing points away from the server.
2. Watch the `Traffic Graph` during the slow moment. Flat lines mean nothing is actually transferring; a busy Direct line means the traffic is not in the tunnel.
3. Check `Runtime Stats` for core CPU. A core pinned at high CPU can throttle everything.
4. Test another profile in the same group. If only one server is slow, it is the server. If all are slow, suspect your local network or the mode you are in.

### A program ignores the proxy completely {#ignores-proxy}

1. With System Proxy on, open the program and look for it in `Connections`.
2. If it never appears, it ignores system proxy settings. This is common for games and command-line tools.
3. Turn on Tun Mode, which carries the whole computer's traffic, and check again.
4. If it appears now, routing rules decide its exit like everything else.
