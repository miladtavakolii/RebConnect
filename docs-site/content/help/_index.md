+++
title = "Help"
description = "FAQ, exact-error troubleshooting, and how to report a problem well."
weight = 5
sort_by = "weight"
toc = true
+++

## Start with the ladder {#ladder}

Six checks, taken in sequence, will place most faults for you. Every rung has a result you should expect, and the first rung that disappoints marks the area where your problem lives.

Descend one rung at a time and pause at the first surprise. Because each check eliminates an entire family of explanations, jumping ahead tends to cost more time than it saves.

| Step | Where | Healthy looks like | If it fails, it tells you |
| --- | --- | --- | --- |
| 1. **Status area** | Along the bottom of the sidebar | `[group] profile` shown as running, with a subtitle reading `Tun mode`, `System proxy` or `Local proxy only` — whichever coverage you meant to have | Either nothing has been started, or the active mode covers less (or more) than you assumed. Half of all "it is broken" reports are resolved right here. |
| 2. **URL test** | Right-click a profile → Test | A figure in milliseconds, green if all is well | That profile has no path to the internet whatsoever: a dead server, an expired subscription, or trouble on your own network. Routing is not yet part of the story. |
| 3. **Exit IP and service check** | The same Test menu | The exit country and the reachable services agree with what the config name promises | Traffic does flow, but it emerges somewhere unexpected, or the service refuses that particular exit. Choose a different config rather than debugging rules. |
| 4. **Route lookup** | Routing page → `Route lookup` | The destination resolves to the rule and exit you had in mind | Your rules express something other than your intention: an earlier rule takes precedence, or a per-group profile overrides the global one. |
| 5. **Connections** | Connections page, observed while the misbehaviour happens | The live connection displays the outbound and matched rule you expected | Observed behaviour diverges from the lookup: the app contacts a different domain, disregards the system proxy, or slips past via a private range. Reroute it from its right-click menu. |
| 6. **Logs and Runtime Stats** | Logs page | No error repeating itself, and the next subscription update scheduled at a sensible time | The core is objecting to something concrete. Read its exact wording, then look that wording up in [Troubleshooting](@/help/troubleshooting.md). |

Reading the ladder is easier with examples. When the browser works but a game does not, expect failure at step 1 or 5 — a matter of System Proxy coverage rather than a dead config. When everything reports Unavailable, the failure sits at step 2, so examine your own network and the subscription's expiry before touching any routing.

## Pages {#pages}

- [FAQ](@/help/faq.md) — questions people ask often, answered briefly
- [Troubleshooting](@/help/troubleshooting.md) — entries titled with the precise message or symptom in front of you

## Before you report {#before-report}

Spending five minutes gathering evidence can spare days of speculation:

1. Write down the exact message or result word shown on screen — `Unavailable`, `Unknown`, `Local proxy only`. Troubleshooting entries take their names from precisely these words.
2. Climb down the ladder above and note which step is the first to fail.
3. Take your version details from `Settings` → `About` → `Copy version info`.
4. Save the session log via `Basic Settings` → `Diagnostics` → `Save logs`, and read through it before attaching anything: strip out server addresses and subscription links.
5. Describe what you expected, what actually happened, and the smallest sequence of steps that reproduces it. "Tun on, profile X running, site Y loads direct" helps far more than "internet broken".

## Report a problem {#report}

File reports on [GitHub Issues](https://github.com/rebeccapanel/RebConnect/issues). A report that can be acted on includes your system and RebConnect version (`Settings` → `About` → `Copy version info`), what you expected, what happened instead, and the session log saved from `Basic Settings` → `Diagnostics` → `Save logs`.

> [!WARNING]
> Server addresses and subscription links can hide inside logs and screenshots. Inspect anything before you attach it, and never publish a subscription link, a share link or a backup file.
