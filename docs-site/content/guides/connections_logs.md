+++
title = "Connections, logs and traffic"
description = "Live connections with rerouting, log filtering, traffic graph and statistics, and runtime stats."
weight = 90
toc = true
+++

Use this page when you need evidence rather than a guess: a site that should go through the proxy appears to go direct, an application seems to bypass the tunnel, or everything suddenly feels slow. Each view answers a different question. `Connections` shows where traffic is going right now, `Logs` shows what the application and the core reported, and the traffic views show how much data moved and which profile or program moved it. Start with the view that matches your question, then use the others to confirm what you found.

## Connections {#connections}

Open `Connections` to watch live traffic, grouped by program and refreshed every second. Traffic that cannot be attributed to a program is grouped under `System`. When several connections are identical, they are collapsed into a single row with a count, so a busy program does not bury the rest of the list.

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

To narrow a long list, use the funnel button on a column to filter by that column, and click a column header to sort. You can close a single connection, every connection belonging to one program, or everything currently listed, using the header button. Closing respects the active filter, so what you see is what gets closed.

Right-clicking a connection lets you reroute it without opening the rule editor. Choose `Direct`, `Proxy`, `Block`, or a `Specific profile`, then choose how much the new rule should cover: the domain together with its sub-domains, a broader suffix, a keyword, the IP address, or the whole process. Destinations that are already routed appear pre-checked and annotated, which means you can also review and undo existing rules from this page. For fixing one misbehaving site or application, this is usually the shortest path.

This page depends on `Enable connection statistics` under `Basic Settings` → `Core`, which is switched on by default. If traffic is clearly flowing but the page stays empty, check that switch first, and then confirm that a profile is actually running.

### Reading the page calmly {#reading-connections}

Hundreds of connections on a busy computer are normal; a long list is not, by itself, a sign of a leak. Read the page in this order:

- **Find the group first.** Locate the program you are investigating and ignore the rest until you have your answer.
- **Treat `Outbound` as the verdict.** It names the profile carrying the connection, or shows that it goes direct. Hover over it to see which routing rule matched.
- **Use speed to tell idle from stuck.** A connection with traffic totals but a speed of zero is idle, not frozen.
- **Do not panic over `System`.** That group holds traffic the core could not attribute to a program, which happens with system services.

## Logs {#logs}

Open `Logs` when you need the application's own account of what happened. The page has three tabs: `Logs`, `Traffic Graph`, and `Runtime Stats`. This section covers the `Logs` tab; the other two have their own sections below.

Lines from the application, tests, sing-box, Xray, the system, and the API all arrive in one stream. Category tabs appear as lines of each kind arrive, so you can look at one source at a time. The filter toolbar searches the text, with toggles for matching case and for regular expressions. Level chips for Errors, Warnings, Info, and Debug show live counts, matches are highlighted in the stream, and a counter shows how many lines match out of the total.

While you are scrolled to the bottom, the view follows new lines as they arrive. Scroll up to read earlier lines without the view moving; a `Jump to latest` button then shows how many lines arrived while you were reading, and takes you back to the end. Right-click clears the view. To keep a copy, go to `Basic Settings` → `Diagnostics` → `Save logs` and save the logs to a file. How long logs are retained and which levels are recorded are set under `Basic Settings` → `Logs`.

### Reading logs without panic {#reading-logs}

Even a healthy system produces log lines that look alarming out of context. Work through them in a deliberate order:

1. Start with the level chips and switch on `Errors` only. If nothing appears, the core is probably fine, and the problem is more likely routing or the server than a crash.
2. Add `Warnings`. Some warnings are routine, such as a connection that timed out or a DNS answer that arrived late. The signal to look for is the same warning repeating in a tight loop; a single line usually means little.
3. Search for the destination or profile name you care about instead of reading the whole stream from the top.
4. Pay attention to the time. Match lines against what you just did — pressing Connect, opening the site, switching profile. Lines from before that moment describe a different problem.
5. If you are going to ask for help, reproduce the problem first, then use `Save logs` and share the file. A saved file that contains the failure is far more useful than a screenshot of three lines.

<div class="mistakes">

**Common mistakes:**

- Reading every red or yellow line as proof that the proxy is broken. Tests against dead servers produce errors by design; that is the test doing its job.
- Clearing the view, failing to reproduce anything, and then saving an empty log for a bug report. Reproduce first, save second, clear last.
- Raising the log level to `trace` and drowning in output. More lines do not mean more clarity: filter first, and raise the level only when the filtered view is empty.

</div>

## Traffic graph {#traffic-graph}

The `Traffic Graph` tab is a live chart of Proxy and Direct upload and download rates, with one point per second. Click an entry in the legend to show or hide its line. The options let you set the time range (1, 2, 5, or 10 minutes), show other outbounds, smooth the lines, clear the history, or open Traffic Statistics.

The graph earns its keep when you compare the lines. Start a download: if the Direct line moves while the Proxy line stays flat, that download is not using your tunnel, whatever the application claims. If both lines move, some traffic is proxied and some is direct — expected when routing rules split traffic, and worth investigating when you have no such rules.

## Traffic statistics {#traffic-statistics}

Go to `Settings` → `Tools` → `Traffic Statistics` to see recorded usage over the last 24 hours, or the last 7, 30, or 90 days. The dialog shows download, upload, and total tiles, a stacked bar chart, and breakdowns by profile and by app. History is kept for 90 days. If you do not want this recording at all, turn it off with `Disable traffic statistics` under `Basic Settings` → `Core`; doing so also hides this dialog.

### Reading your usage {#reading-stats}

- **Choose the period to match the question.** The last 24 hours answers "what used my data today?", while 30 days answers "is this subscription big enough?".
- **Look by app to find the culprit.** A sync client, a game update, or a browser tab you forgot — the top entries are almost always the whole story.
- **Look by profile to see which exit carried the traffic.** If a profile you believed was idle shows gigabytes, something is being routed through it; watch the `Connections` page while it happens.
- **Check upload as well as download.** A large upload you do not recognise is worth tracing to the app that produced it.

<div class="example">

**Example:** your subscription quota dropped much faster than usual this week. Open Traffic Statistics, select 7 days, and look at the breakdown by app. If one program dominates, you have your answer, and the decision becomes practical: route it direct, limit it, or accept the usage. No guessing, and no blaming the provider without evidence.

</div>

## Runtime stats {#runtime-stats}

The `Runtime Stats` tab gathers the current state in one place: CPU and memory use for RebConnect and the core, the running config and routing profile, the exit country and IP, ping and service status with a re-check button, VPN endpoint states, active connection counts, proxy and direct speeds, database size, uptime, and when the next subscription and remote routing updates are due.

Treat it as a one-screen health check. Is the right profile running? Is the exit where you expect it to be? Is the core consuming unusual amounts of CPU? Is a subscription update overdue? When you report a problem, this tab together with saved logs answers most follow-up questions before they are asked.

## Diagnose it yourself {#diagnose}

The four checks below combine the views above into a routine for the most common questions.

### Which exit did this app or site use? {#which-exit}

1. Start the profile, then open the app or site.
2. Open `Connections` and find that program's group.
3. Read the `Outbound` column: that is the exit carrying its traffic.
4. Hover over the outbound to see which routing rule matched.

If the program never appears at all, its traffic is not reaching RebConnect. With only System Proxy on, programs that ignore proxy settings bypass it entirely. Tun mode catches those programs instead; see [Proxy modes](@/guides/proxy_modes.md).

### Why is this site going direct? {#why-direct}

1. Open the site, then find its connection on the `Connections` page.
2. If `Outbound` shows direct, hover over it to see the rule that matched. The usual causes are a direct rule for local domains, the domestic list in a ready-made routing profile, or a rule you added earlier from this very page.
3. To change the outcome, right-click the connection and reroute it to `Proxy` or a `Specific profile`, choosing how broadly the new rule should match.
4. Reload the site and confirm that the outbound has changed.

<div class="verify">

**Check it worked:** after rerouting and reloading, the connection's `Outbound` shows the proxy profile, and hovering over it shows your new rule. Connections that were already open keep their old path until they reconnect, which is why reloading matters.

</div>

### Everything is slow — is it me or the server? {#slow}

1. Run a URL test on the running profile. Healthy latency alongside slow browsing points away from the server.
2. Watch the `Traffic Graph` during the slow moment. Flat lines mean nothing is actually transferring; a busy Direct line means the traffic is not in the tunnel.
3. Check `Runtime Stats` for core CPU use. A core pinned at high CPU can throttle everything passing through it.
4. Test another profile in the same group. If only one server is slow, the server is the problem. If all of them are slow, suspect your local network or the mode you are running in.

### A program ignores the proxy completely {#ignores-proxy}

1. With System Proxy on, open the program and look for it in `Connections`.
2. If it never appears, it is ignoring the system proxy settings. This is common for games and command-line tools.
3. Turn on Tun Mode, which carries the whole computer's traffic, and check the page again.
4. If the program appears now, routing rules decide its exit just like everything else.
