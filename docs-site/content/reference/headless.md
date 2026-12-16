+++
title = "Headless, API and web UI"
description = "Run RebConnect without a window on a server or router, and control it through the API, thronectl, web UI, Docker or a service."
weight = 20
toc = true
+++

The same program runs without a window for servers, VMs and routers. It shares profiles, subscriptions and routing with the desktop app, but a data folder can be used by either the GUI or a headless instance, not both at once.

> [!NOTE]
> Operational names still say **Throne**: the binary is `Throne`, the core `ThroneCore`, the CLI `thronectl`, environment variables start with `THRONE_`, and data folders are named `Throne`. Use them exactly as written here.

## Start headless {#start}

```bash
Throne --headless
```

`THRONE_HEADLESS` set to a truthy value does the same, and on Windows `--service` runs under the Service Control Manager. Useful flags; each also has an environment form where noted:

| Flag | Meaning |
| --- | --- |
| `--data-dir DIR` | Data folder (`THRONE_DATA_DIR`); alias `--appdata` |
| `--no-resume` | Do not restart the last profile |
| `--no-kill-switch` | Start without the kill switch |
| `--restart-mode auto\|exit\|exec` | How the process restarts itself (default `auto`) |
| `--log-format auto\|journal\|plain` | Log line format |
| `--api-listen …` | API listen: port, `IP:PORT`, `*:PORT`, or `off` |
| `--api-key-file PATH` | Read the API key from a file |
| `--api-admin-lan` | Allow management from the local network |
| `--api-allow …` | Allowed client addresses |
| `--health` | Print health as JSON and exit |
| `--print-connection` | Print `THRONE_ADDR` / `THRONE_KEY_FILE` lines for scripts |
| `--check` | Preflight checks, then exit |
| `--help`, `--version` | Help text; version prints `RebConnect <version>` |

GUI flags include `-appdata [DIR]`, `-tray`, `-many` for multiple instances, and `-debug`.

## The API {#api}

Remote control uses a custom encrypted protocol, not plain HTTP, on port **9095** by default. In the GUI it is off until enabled in Integration Settings; headless it listens on `127.0.0.1:9095` by default with a key generated at `<data dir>/config/api.key` with owner-only permissions. `--api-listen off` disables it.

Endpoints cover status, groups, profiles, routes, live and historical traffic stats, settings, logs, events, connections and WARP, plus actions: connect/disconnect, modes, tests, import, backup and restore, rule-set and geo-asset updates, restart and shutdown. Management actions from the LAN require `--api-admin-lan` or the matching GUI switch.

Scripts connect with `thronectl` or the API library; `Copy for scripts` in Integration Settings and `--print-connection` hand you the address and key reference.

## thronectl and the web UI {#web-ui}

On Linux packages and Docker, `thronectl` is the command-line client. `thronectl web` serves a password-protected web UI for profiles, groups and subscriptions, traffic and logs, settings, and backup/restore.

| Environment | Default | Meaning |
| --- | --- | --- |
| `THRONE_WEB_LISTEN` | `127.0.0.1:9096` | Web UI listen address |
| `THRONE_WEB_TLS` | `auto` | `auto` self-signs HTTPS off-loopback; `on` / `off` force |
| `THRONE_WEB_TLS_CERT` / `THRONE_WEB_TLS_KEY` | | Your own certificate |
| `THRONE_WEB_ALLOW_HOST` | | Allowed Host values |
| `THRONE_WEB_PASSWORD_FILE` | | Password from a file |
| `THRONE_ADDR`, `THRONE_KEY`, `THRONE_KEY_FILE` | | How thronectl reaches the API |

The web password is generated and logged once on first start; change it in the UI or with `thronectl web passwd`. Keep the UI on loopback or behind TLS and a strong password; it can reconfigure everything.

## Docker {#docker}

The image runs headless, with data in the `/var/lib/throne` volume, and starts the web UI when `THRONE_WEB_LISTEN` is set. Tun mode inside a container needs `NET_ADMIN` and the `/dev/net/tun` device, as in the shipped compose file, which also publishes the local proxy port 2080. A healthcheck runs `Throne --health`.

## Services {#services}

Linux packages ship systemd units that are never enabled automatically: `throne.service` for headless, `throne-web.service` for the web UI, and a per-user unit. Ambient capabilities can replace running as root, at the cost of the kill switch. macOS has a launchd plist for headless, and Windows installs a service named `Throne`.

## Data folders {#data-folders}

Inside the data folder, `config/` holds `throne.db`, `throne_stats.db`, the headless `api.key`, icons, logs, temp files and Tailscale state; geo assets sit in the data root.

| Mode | Default location |
| --- | --- |
| GUI portable | `config/` next to the program |
| GUI installed | Linux `~/.config/Throne`, macOS `~/Library/Preferences/Throne`, Windows `%LOCALAPPDATA%\Throne` |
| Headless | `--data-dir`, then `THRONE_DATA_DIR`, then systemd state directory, then Linux `/var/lib/throne`, macOS `/Library/Application Support/Throne`, Windows service `%ProgramData%\Throne` |

Backups move data between GUI and headless cleanly; see [OTP and backup](@/guides/otp_backup.md#backup). API restores refuse archives containing extra-core or local-file profiles.
