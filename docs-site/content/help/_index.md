+++
title = "Help"
description = "FAQ, exact-error troubleshooting, and how to report a problem well."
weight = 5
sort_by = "weight"
toc = true
+++

## Start with the ladder {#ladder}

Most problems locate themselves in six checks, in order. Each step has an expected result; the first one that fails is your problem area.

1. **Status area** — is a profile running, in the mode you expect?
2. **URL test** — does the profile answer at all?
3. **Exit IP and service check** — is the exit country and service access right?
4. **Route lookup** — does the destination match the rule you intended?
5. **Connections** — which rule and outbound did the live app actually use?
6. **Logs and Runtime Stats** — what did the core say, and when is the next update due?

## Pages {#pages}

- [FAQ](@/help/faq.md) — common questions, short answers
- [Troubleshooting](@/help/troubleshooting.md) — entries named by the exact message or symptom you see

## Report a problem {#report}

Report on [GitHub Issues](https://github.com/rebeccapanel/RebConnect/issues). A useful report has: your system and RebConnect version (`Settings` → `About` → `Copy version info`), what you expected, what happened, and the session log from `Basic Settings` → `Diagnostics` → `Save logs`.

> [!WARNING]
> Logs and screenshots can contain server addresses and subscription links. Read before you attach, and never post a subscription link, share link or backup file publicly.
