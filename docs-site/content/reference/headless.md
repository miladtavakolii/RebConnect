+++
title = "Headless, API and web UI"
description = "Run RebConnect without a window on a server or router, and control it through the API, rebctl, web UI, Docker or a service."
weight = 20
toc = true
+++

On a server, a virtual machine or a router there is often no desktop to open, so the same program can run with no window at all. Profiles, subscriptions and routing are shared with the desktop app — with one firm limit: a single data folder belongs either to the GUI or to a headless instance at any moment, never to both simultaneously.

> [!NOTE]
> Every operational name uses the current branding: the binary is `RebConnect`, the core is `RebCore`, the command-line client is `rebctl`, environment variables begin with `REBCONNECT_`, and the data folders are called `RebConnect`. **Throne** survives only as the former name — an old data folder under that name is copied or renamed on first start. Copy the names exactly as they appear on this page.

## Start headless {#start}

```bash
RebConnect --headless
```

Setting `REBCONNECT_HEADLESS` to any truthy value achieves the same result, while on Windows `--service` places the process under the Service Control Manager. The flags worth knowing are listed below; where an environment equivalent exists, it is named alongside.

| Flag | Meaning |
| --- | --- |
| `--data-dir DIR` | Where data lives (`REBCONNECT_DATA_DIR`); `--appdata` works as an alias |
| `--no-resume` | Leave the previously used profile stopped |
| `--no-kill-switch` | Come up with the kill switch disabled |
| `--restart-mode auto\|exit\|exec` | Strategy the process uses to restart itself (default `auto`) |
| `--log-format auto\|journal\|plain` | Shape of each log line |
| `--api-listen …` | API binding: a bare port, `IP:PORT`, `*:PORT`, or `off` |
| `--api-key-file PATH` | Take the API key from this file |
| `--api-admin-lan` | Permit management connections from the local network |
| `--api-allow …` | Client addresses that are permitted to connect |
| `--health` | Emit health as JSON, then exit |
| `--print-connection` | Emit `REBCONNECT_ADDR` / `REBCONNECT_KEY_FILE` lines that scripts can consume |
| `--check` | Run preflight checks, then exit |
| `--help`, `--version` | Usage text; the version form prints `RebConnect <version>` |

The GUI accepts its own set, among them `-appdata [DIR]`, `-tray`, `-many` when several instances should coexist, and `-debug`.

## First run on Linux, step by step {#first-run}

Before starting, make sure the installation puts both `RebConnect` and `rebctl` on your path — the Linux packages, which install under `/opt/RebConnect`, and the Docker image do — and have either a subscription link or a backup taken from the desktop app ready. Then work through the following:

1. **Close the desktop app before anything else.** Because one data folder can serve only one of the two modes, a running GUI will block a headless start against the same folder. For a permanent headless setup, point `--data-dir` at a folder of its own.
2. **Confirm the binary responds:**

```bash
RebConnect --version
RebConnect --check
```

The `--version` form reports `RebConnect <version>`. The `--check` form performs its preflight checks and exits; clear anything it flags before continuing.

3. **Run it once in the foreground**, so the log is in front of you rather than buried in a journal:

```bash
RebConnect --headless --data-dir /var/lib/rebconnect
```

That first launch creates the data folder if needed, generates an API key at `config/api.key` inside it, and begins accepting API clients on `127.0.0.1:9095`. The local proxy inbound sits on `127.0.0.1:2080`, exactly as on the desktop.

4. **Give it something to connect with**, either by adding a subscription through the web UI described below or by restoring a desktop backup. Until one of those happens a fresh installation holds no profiles, and nothing will connect on its own.
5. **Check the result from a second terminal:**

```bash
RebConnect --health
curl -x socks5h://127.0.0.1:2080 https://example.com -o /dev/null -w '%{http_code}\n'
```

The `--health` invocation prints JSON and exits. The `curl` request can only succeed while a profile is genuinely running and carrying traffic; if the connection is refused, that simply means no profile is up yet — it does not indicate a broken headless install.

6. **Make the setup permanent** using the systemd unit or Docker arrangement further down, rather than depending on an open terminal session. Think about `--no-resume` on servers in particular: without it the most recent profile comes back after a reboot, which is normally the behaviour a server should have.

<div class="mistakes">

**Mistakes that commonly spoil a first run:**

- Launching headless while the GUI still owns the same data folder. Stop one side, or give each its own `--data-dir`.
- Assuming the API is reachable across the network. It binds to loopback unless you explicitly opt into LAN access with `--api-admin-lan` and `--api-allow`.
- Searching for a `Throne` or `thronectl` command out of old habit. Binary, CLI, service units and variables alike use the current naming: `RebConnect`, `rebctl`, `rebconnect.service`, `REBCONNECT_*`.

</div>

## The API {#api}

Remote control speaks a custom encrypted protocol rather than plain HTTP, listening on port **9095** unless configured otherwise. In the GUI it stays switched off until you enable it in Integration Settings; headless mode instead listens on `127.0.0.1:9095` by default, with its key generated at `<data dir>/config/api.key` under owner-only permissions. Passing `--api-listen off` turns it off entirely.

Through the API you can reach status, groups, profiles, routes, both live and historical traffic statistics, settings, logs, events, connections and WARP. Actions are exposed as well: connecting and disconnecting, switching modes, running tests, importing, taking and restoring backups, updating rule-sets and geo assets, and restarting or shutting down. Management operations arriving from the LAN additionally require `--api-admin-lan`, or the equivalent switch in the GUI.

Scripts talk to it through `rebctl` or the API library. Both `Copy for scripts` in Integration Settings and the `--print-connection` flag give you the address together with a reference to the key:

```bash
RebConnect --headless --data-dir /var/lib/rebconnect --print-connection
```

The output is a pair of `REBCONNECT_ADDR` and `REBCONNECT_KEY_FILE` lines ready to paste into a script's environment. Referencing the key **file** is strongly preferable to embedding the raw key: the file remains owner-only on disk, whereas a key pasted into shell history, a unit file or a chat log tends to be copied around forever.

## rebctl and the web UI {#web-ui}

With the Linux packages and Docker, `rebctl` is the command-line client. Its `rebctl web` form serves a password-protected web interface covering profiles, groups and subscriptions, traffic and logs, settings, and backup and restore.

| Environment | Default | Meaning |
| --- | --- | --- |
| `REBCONNECT_WEB_LISTEN` | `127.0.0.1:9096` | Address the web UI binds to |
| `REBCONNECT_WEB_TLS` | `auto` | Under `auto`, bindings beyond loopback get self-signed HTTPS; `on` and `off` force the behaviour |
| `REBCONNECT_WEB_TLS_CERT` / `REBCONNECT_WEB_TLS_KEY` | | Certificate and key of your own |
| `REBCONNECT_WEB_ALLOW_HOST` | | Host values that will be accepted |
| `REBCONNECT_WEB_PASSWORD_FILE` | | Read the password from a file |
| `REBCONNECT_ADDR`, `REBCONNECT_KEY`, `REBCONNECT_KEY_FILE` | | How rebctl locates and authenticates to the API |

A web password is generated on first start and written to the log that one time; afterwards you can change it inside the UI or with `rebctl web passwd`. Treat the interface as powerful — it can reconfigure everything — so keep it on loopback, or place it behind TLS with a strong password.

### Walking through the web UI {#web-ui-walkthrough}

1. Bring up the headless instance, then start the interface with `rebctl web`, unless Docker or systemd is already starting it for you. It must be able to reach the API, so set `REBCONNECT_ADDR` and `REBCONNECT_KEY_FILE` whenever the defaults do not match your arrangement.
2. Take the generated password from the log line written at first start. It appears only once; if that moment has passed, reset it with `rebctl web passwd` rather than digging through old logs.
3. Browse to `http://127.0.0.1:9096` on the same machine, or forward the port over SSH. Sign in and replace the password straight away.
4. Add a subscription or restore a backup, choose a profile and connect. These are the same objects the desktop app manages, presented in a browser.
5. Look over traffic and logs in the interface, then confirm independently from a shell using `RebConnect --health` and the `curl` proxy test shown earlier.

## Docker {#docker}

The image runs the program headless, keeps its data in the `/var/lib/rebconnect` volume, and starts the web UI whenever `REBCONNECT_WEB_LISTEN` is set. Tun mode within a container requires the `NET_ADMIN` capability together with the `/dev/net/tun` device, mirroring the shipped compose file, which also publishes the local proxy port 2080. Its healthcheck invokes `RebConnect --health`.

A minimal compose file using the published image `ghcr.io/rebeccapanel/rebconnect:latest` has this shape:

```yaml
services:
  rebconnect:
    image: ghcr.io/rebeccapanel/rebconnect:latest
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

Reading it through: `NET_ADMIN` and the TUN device exist solely for Tun mode, so both can be dropped when the container only needs to serve the local proxy. Both ports are published on the host's `127.0.0.1`, meaning neither the proxy nor the web UI is exposed to your network until you deliberately alter that. Profiles, subscriptions and the API key survive container replacement inside the named volume — and deleting that volume deletes the whole setup with it.

## Services {#services}

The Linux packages include systemd units, none of which is ever enabled automatically: `rebconnect.service` runs the headless instance, `rebconnect-web.service` runs the web UI, and `rebconnect-user.service` is the per-user unit. Ambient capabilities offer an alternative to running as root, though the kill switch is the price of that choice. On macOS a launchd plist covers headless operation, and on Windows the installed service is named `RebConnect`.

## Data folders {#data-folders}

Within the data folder, the `config/` directory holds `rebconnect.db`, `rebconnect_stats.db`, the headless `api.key`, icons, logs, temporary files and Tailscale state, while geo assets live in the data root itself.

| Mode | Default location |
| --- | --- |
| GUI portable | A `config/` folder beside the program |
| GUI installed | Linux `~/.config/RebConnect`, macOS `~/Library/Preferences/RebConnect`, Windows `%LOCALAPPDATA%\RebConnect` |
| Headless | `--data-dir` first, then `REBCONNECT_DATA_DIR`, then the systemd state directory, then Linux `/var/lib/rebconnect`, macOS `/Library/Application Support/RebConnect`, or the Windows service location `%ProgramData%\RebConnect` |

Backups are the clean way to move data between the GUI and a headless instance. They keep the `.thrbackup` extension from the former name, with `RebConnect-backup.thrbackup` as the default filename; see [OTP and backup](@/guides/otp_backup.md#backup). Note that restoring through the API rejects any archive containing extra-core or local-file profiles.

## Keeping the API key safe {#api-safety}

Possession of the API key amounts to full control: its holder can read profiles, alter routing, restore backups and shut the program down. Handle it with the same care as a root password, scoped to this one program.

- Leave the API bound to loopback (`127.0.0.1:9095`) unless LAN control is genuinely necessary. If you do open it up, restrict `--api-allow` to the specific addresses that should be admitted, and remember that management from the LAN needs `--api-admin-lan` in addition.
- Point scripts at the key by file — `REBCONNECT_KEY_FILE` or `--api-key-file` — instead of pasting its value into scripts, unit files or environment dumps.
- The generated key file (`config/api.key` inside the data folder) is owner-only by design. Rather than widening its permissions to make a script work, run that script as the correct user.
- The web UI password is a separate secret of its own; rotating one leaves the other untouched.
- Should a key possibly have leaked, stop the instance, remove `config/api.key`, and start again so a fresh key is generated, then point your scripts at the new key file.

<div class="verify">

**Check it worked:** `RebConnect --health` answers with JSON, a `curl` request through `127.0.0.1:2080` succeeds while a profile is running, and the web UI loads at `127.0.0.1:9096` once you have signed in. From any other machine on the network both ports should refuse connections, unless you opened them on purpose.

</div>
