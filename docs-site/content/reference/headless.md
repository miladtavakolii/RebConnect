+++
title = "Headless, API and web UI"
description = "Run RebConnect without a window on a server or router, and control it through the API, rebctl, web UI, Docker or a service."
weight = 20
toc = true
+++

The same program runs without a window for servers, VMs and routers. It shares profiles, subscriptions and routing with the desktop app, but a data folder can be used by either the GUI or a headless instance, not both at once.

> [!NOTE]
> Operational names still say **RebConnect**: the binary is `RebConnect`, the core `RebCore`, the CLI `rebctl`, environment variables start with `REBCONNECT_`, and data folders are named `RebConnect`. Use them exactly as written here.

## Start headless {#start}

```bash
RebConnect --headless
```

`REBCONNECT_HEADLESS` set to a truthy value does the same, and on Windows `--service` runs under the Service Control Manager. Useful flags; each also has an environment form where noted:

| Flag | Meaning |
| --- | --- |
| `--data-dir DIR` | Data folder (`REBCONNECT_DATA_DIR`); alias `--appdata` |
| `--no-resume` | Do not restart the last profile |
| `--no-kill-switch` | Start without the kill switch |
| `--restart-mode auto\|exit\|exec` | How the process restarts itself (default `auto`) |
| `--log-format auto\|journal\|plain` | Log line format |
| `--api-listen …` | API listen: port, `IP:PORT`, `*:PORT`, or `off` |
| `--api-key-file PATH` | Read the API key from a file |
| `--api-admin-lan` | Allow management from the local network |
| `--api-allow …` | Allowed client addresses |
| `--health` | Print health as JSON and exit |
| `--print-connection` | Print `REBCONNECT_ADDR` / `REBCONNECT_KEY_FILE` lines for scripts |
| `--check` | Preflight checks, then exit |
| `--help`, `--version` | Help text; version prints `RebConnect <version>` |

GUI flags include `-appdata [DIR]`, `-tray`, `-many` for multiple instances, and `-debug`.


## First run on Linux, step by step {#first-run}

You need the program installed so that `RebConnect` and `rebctl` are on your path (Linux packages and Docker provide both), and a subscription link or a backup from the desktop app. Then:

1. **Stop the desktop app first.** One data folder serves either the GUI or a headless instance, never both. If you plan to run headless permanently, give it its own folder with `--data-dir`.
2. **Check the binary answers:**

```bash
RebConnect --version
RebConnect --check
```

`--version` prints `RebConnect <version>` even though the binary is called `RebConnect`. `--check` runs preflight checks and exits; fix anything it reports before going further.

3. **Start it in the foreground once**, so you see the log with your own eyes:

```bash
RebConnect --headless --data-dir /var/lib/rebconnect
```

On first start it creates the data folder, generates the API key at `config/api.key` inside it, and listens for API clients on `127.0.0.1:9095`. The local proxy inbound is `127.0.0.1:2080`, same as the desktop.

4. **Add your subscription** through the web UI (next sections) or restore a desktop backup. A fresh headless install has no profiles until you do one of these; nothing connects by magic.
5. **Verify from another terminal:**

```bash
RebConnect --health
curl -x socks5h://127.0.0.1:2080 https://example.com -o /dev/null -w '%{http_code}\n'
```

`--health` prints JSON and exits. The `curl` line only succeeds when a profile is actually running and routing traffic; a connection refusal means no profile is up yet, not that headless is broken.

6. **Then make it permanent** with the systemd unit or Docker below, instead of leaving a terminal open. Keep `--no-resume` in mind for servers: without it, the last profile restarts on boot, which is usually what a server wants.

<div class="mistakes">

**Common first-run mistakes:**

- Starting headless while the GUI still holds the same data folder. One of them must stop, or use separate `--data-dir` values.
- Expecting the API on the network. By default it is loopback-only; LAN access is an explicit opt-in (`--api-admin-lan`, `--api-allow`).
- Looking for a `rebconnect` command. The binary, CLI, units and variables all say RebConnect: `RebConnect`, `rebctl`, `rebconnect.service`, `REBCONNECT_*`.

</div>

## The API {#api}

Remote control uses a custom encrypted protocol, not plain HTTP, on port **9095** by default. In the GUI it is off until enabled in Integration Settings; headless it listens on `127.0.0.1:9095` by default with a key generated at `<data dir>/config/api.key` with owner-only permissions. `--api-listen off` disables it.

Endpoints cover status, groups, profiles, routes, live and historical traffic stats, settings, logs, events, connections and WARP, plus actions: connect/disconnect, modes, tests, import, backup and restore, rule-set and geo-asset updates, restart and shutdown. Management actions from the LAN require `--api-admin-lan` or the matching GUI switch.

Scripts connect with `rebctl` or the API library; `Copy for scripts` in Integration Settings and `--print-connection` hand you the address and key reference:

```bash
RebConnect --headless --data-dir /var/lib/rebconnect --print-connection
```

That prints `REBCONNECT_ADDR` and `REBCONNECT_KEY_FILE` lines you can paste into a script's environment. Prefer the key **file** over the raw key: the file stays owner-only on disk, while a key pasted into shell history, a unit file or a chat log is copied forever.

## rebctl and the web UI {#web-ui}

On Linux packages and Docker, `rebctl` is the command-line client. `rebctl web` serves a password-protected web UI for profiles, groups and subscriptions, traffic and logs, settings, and backup/restore.

| Environment | Default | Meaning |
| --- | --- | --- |
| `REBCONNECT_WEB_LISTEN` | `127.0.0.1:9096` | Web UI listen address |
| `REBCONNECT_WEB_TLS` | `auto` | `auto` self-signs HTTPS off-loopback; `on` / `off` force |
| `REBCONNECT_WEB_TLS_CERT` / `REBCONNECT_WEB_TLS_KEY` | | Your own certificate |
| `REBCONNECT_WEB_ALLOW_HOST` | | Allowed Host values |
| `REBCONNECT_WEB_PASSWORD_FILE` | | Password from a file |
| `REBCONNECT_ADDR`, `REBCONNECT_KEY`, `REBCONNECT_KEY_FILE` | | How rebctl reaches the API |

The web password is generated and logged once on first start; change it in the UI or with `rebctl web passwd`. Keep the UI on loopback or behind TLS and a strong password; it can reconfigure everything.

### Walking through the web UI {#web-ui-walkthrough}

1. Start headless, then start the web UI with `rebctl web` (or let Docker/systemd start it). It needs to reach the API, so set `REBCONNECT_ADDR` and `REBCONNECT_KEY_FILE` if the defaults do not match your setup.
2. Read the generated password from the first-start log line. It is shown once; if you missed it, reset it with `rebctl web passwd` instead of hunting through old logs.
3. Open `http://127.0.0.1:9096` on the same machine, or tunnel to it over SSH. Log in and change the password immediately.
4. Add a subscription or restore a backup, pick a profile, and connect — the same objects as the desktop app, in a browser.
5. Check traffic and logs in the UI, then confirm from a shell with `RebConnect --health` and the `curl` proxy test above.

## Docker {#docker}

The image runs headless, with data in the `/var/lib/rebconnect` volume, and starts the web UI when `REBCONNECT_WEB_LISTEN` is set. Tun mode inside a container needs `NET_ADMIN` and the `/dev/net/tun` device, as in the shipped compose file, which also publishes the local proxy port 2080. A healthcheck runs `RebConnect --health`.

A minimal compose file looks like this. Replace the image name with the image you built or were given; everything else is the shape that matters:

```yaml
services:
  rebconnect:
    image: <your-rebconnect-image>
    container_name: rebconnect
    restart: unless-stopped
    cap_add:
      - NET_ADMIN
    devices:
      - /dev/net/tun:/dev/net/tun
    environment:
      # Web UI inside the container; published to loopback only below.
      REBCONNECT_WEB_LISTEN: "0.0.0.0:9096"
    ports:
      - "127.0.0.1:2080:2080"
      - "127.0.0.1:9096:9096"
    volumes:
      - rebconnect-data:/var/lib/rebconnect
volumes:
  rebconnect-data:
```

Read it line by line: `NET_ADMIN` plus the TUN device are only needed for Tun mode — drop both if the container only serves the local proxy. The ports publish to `127.0.0.1` on the host, so the proxy and web UI are not exposed to your network until you deliberately change that. The named volume keeps profiles, subscriptions and the API key across container replacements; deleting the volume deletes the setup.

## Services {#services}

Linux packages ship systemd units that are never enabled automatically: `rebconnect.service` for headless, `rebconnect-web.service` for the web UI, and a per-user unit. Ambient capabilities can replace running as root, at the cost of the kill switch. macOS has a launchd plist for headless, and Windows installs a service named `RebConnect`.

## Data folders {#data-folders}

Inside the data folder, `config/` holds `rebconnect.db`, `rebconnect_stats.db`, the headless `api.key`, icons, logs, temp files and Tailscale state; geo assets sit in the data root.

| Mode | Default location |
| --- | --- |
| GUI portable | `config/` next to the program |
| GUI installed | Linux `~/.config/RebConnect`, macOS `~/Library/Preferences/RebConnect`, Windows `%LOCALAPPDATA%\RebConnect` |
| Headless | `--data-dir`, then `REBCONNECT_DATA_DIR`, then systemd state directory, then Linux `/var/lib/rebconnect`, macOS `/Library/Application Support/RebConnect`, Windows service `%ProgramData%\RebConnect` |

Backups move data between GUI and headless cleanly; see [OTP and backup](@/guides/otp_backup.md#backup). API restores refuse archives containing extra-core or local-file profiles.

## Keeping the API key safe {#api-safety}

The API key is full control: whoever holds it can read profiles, change routing, restore backups and shut the program down. Treat it like a root password for this one program.

- Keep the API on loopback (`127.0.0.1:9095`) unless you truly need LAN control. If you enable LAN access, also set `--api-allow` to the specific addresses allowed, and remember management from the LAN needs `--api-admin-lan` on top.
- Reference the key by file (`REBCONNECT_KEY_FILE`, `--api-key-file`) instead of pasting the value into scripts, unit files or environment dumps.
- The generated key file is owner-only (`config/api.key` in the data folder). Do not widen its permissions to make a script work; run the script as the right user instead.
- The web UI password is a second, separate secret. Changing one does not change the other.
- If a key may have leaked, stop the instance, delete `config/api.key`, and start again so a fresh key is generated; then update your scripts to the new key file.

<div class="verify">

**Check it worked:** `RebConnect --health` returns JSON, `curl` through `127.0.0.1:2080` succeeds with a profile running, and the web UI loads on `127.0.0.1:9096` after login. From another machine on the network, both ports should refuse connections unless you deliberately opened them.

</div>
