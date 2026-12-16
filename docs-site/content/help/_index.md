+++
title = "Help"
description = "FAQ, exact-error troubleshooting, and how to report a problem well."
weight = 5
sort_by = "weight"
toc = true
+++

## Start with the ladder {#ladder}

Most problems locate themselves in six checks, in order. Each step has an expected result; the first one that fails is your problem area.

Work down the ladder and stop at the first step that surprises you. Each step rules out a whole family of causes, so skipping ahead usually wastes time.

| Step | Where | Healthy looks like | If it fails, it tells you |
| --- | --- | --- | --- |
| 1. **Status area** | Bottom of the sidebar | `[group] profile` running, subtitle naming `Tun mode`, `System proxy` or `Local proxy only` as you intended | Nothing is started, or the mode is not the coverage you expected. Half of all "broken" reports end here. |
| 2. **URL test** | Right-click a profile → Test | A millisecond number, ideally green | The profile cannot reach the internet at all: dead server, expired subscription, or your own network. Routing is not the problem yet. |
| 3. **Exit IP and service check** | Same Test menu | Exit country and services match what the config name promises | The tunnel works but exits somewhere else, or the service rejects that exit. Pick another config; do not debug rules. |
| 4. **Route lookup** | Routing page → `Route lookup` | The destination matches the rule and exit you intended | Your rules say something different from what you meant: an earlier rule wins, or a per-group profile overrides the global one. |
| 5. **Connections** | Connections page, while the app misbehaves | The live connection shows the expected outbound and matched rule | Reality differs from lookup: the app uses another domain, ignores the system proxy, or bypasses by private range. Reroute from its right-click menu. |
| 6. **Logs and Runtime Stats** | Logs page | No repeating errors; next subscription update time is sane | The core is complaining about something specific — read the exact message, then find it in [Troubleshooting](@/help/troubleshooting.md). |

Two examples of reading the ladder. "Browser works, game does not" fails at step 1 or 5: System Proxy coverage, not a dead config. "Everything shows Unavailable" fails at step 2: check your own network and subscription expiry before touching routing.

## Pages {#pages}

- [FAQ](@/help/faq.md) — common questions, short answers
- [Troubleshooting](@/help/troubleshooting.md) — entries named by the exact message or symptom you see

## Before you report {#before-report}

Five minutes of gathering saves days of guessing:

1. Note the exact message or result word on screen — `Unavailable`, `Unknown`, `Local proxy only`. Troubleshooting entries are named by these words.
2. Run the ladder above and note the first step that fails.
3. Copy your version info from `Settings` → `About` → `Copy version info`.
4. Save the session log from `Basic Settings` → `Diagnostics` → `Save logs`, and read it before attaching: remove server addresses and subscription links.
5. Write what you expected, what happened, and the smallest steps that reproduce it. "Tun on, profile X running, site Y loads direct" beats "internet broken".

## Report a problem {#report}

Report on [GitHub Issues](https://github.com/rebeccapanel/RebConnect/issues). A useful report has: your system and RebConnect version (`Settings` → `About` → `Copy version info`), what you expected, what happened, and the session log from `Basic Settings` → `Diagnostics` → `Save logs`.

> [!WARNING]
> Logs and screenshots can contain server addresses and subscription links. Read before you attach, and never post a subscription link, share link or backup file publicly.
