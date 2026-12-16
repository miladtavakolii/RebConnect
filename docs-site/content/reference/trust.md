+++
title = "Data, ports and privacy"
description = "What RebConnect stores, which ports it opens, when it asks for privileges, and what leaves your device."
weight = 40
toc = true
+++

A proxy client is in a sensitive position: all of your traffic passes through it, and now and then it asks for administrator rights. This page sets out plainly what RebConnect stores, which ports it opens, and what it sends off your device, so you can check every claim against your own machine.

## On your device {#on-device}

Everything RebConnect keeps lives in one data folder. Profiles, subscriptions, routing profiles, settings, and OTP entries sit in `config/rebconnect.db`; traffic history is kept separately in `config/rebconnect_stats.db`; and icons, logs, and temp files live alongside them. You can open the folder from **Settings** → **Tools** → **Open config folder**, and the location on each platform is listed in [Headless, API and web UI](@/reference/headless.md#data-folders).

The names match the program: the binaries are `RebConnect` and `RebCore`, the command-line tool is `rebctl`, environment variables start with `REBCONNECT_*`, deep links use `rebconnect://`, and the folders are called `RebConnect`. Only the backup extension, `.thrbackup`, still carries the former project name, Throne; an old Throne data folder is copied and renamed on first start.

### Walking the data folder {#data-walkthrough}

Open the folder from **Settings** → **Tools** → **Open config folder** and this is roughly what you will see:

```text
RebConnect/
  config/
    rebconnect.db          profiles, subscriptions, routing, settings, OTP entries
    rebconnect_stats.db    traffic history
    api.key            headless/API key, only when the API has run
    icons/             custom icons you chose
    logs/              session logs
    temp/              scratch files, safe to ignore
    tailscale/         Tailscale state, only if you use it
  (geo assets)        routing databases, in the data root
```

Three consequences are worth keeping in mind. First, copying the whole folder copies your entire setup, credentials and OTP secrets included, so treat any copy the way you would treat a backup. Second, the two databases are not equally precious: deleting `rebconnect_stats.db` costs you only your traffic history, while deleting `rebconnect.db` loses everything that matters. Third, the portable build keeps this folder next to the program itself, so deleting the program folder deletes your data along with it — take a backup first.

## Ports it opens {#ports}

| Port | Default | When |
| --- | --- | --- |
| `2080` | On, `127.0.0.1` | Local mixed SOCKS+HTTP inbound. LAN-wide only if you allow other devices |
| `5533` | Local | Built-in DNS server; shared with LAN only if you enable it |
| `9095` | Off in GUI, loopback headless | RebConnect API for scripts |
| Clash API / sing-box dashboard | Off | Only when you set a port in **Integration Settings** |
| `9096` | Headless web UI only | `rebctl web`, loopback by default |

Read this table as answering one question: who can reach each port? `127.0.0.1` means only programs running on this computer, and that is the default for every port above. It is also why the other devices on your Wi-Fi cannot use your proxy until you explicitly allow them. The moment a switch widens a port to the LAN, anyone on that network can try to use it — which is exactly why proxy authorization and the API key exist, and why the web UI wants a password and TLS once it leaves loopback.

In the GUI, nothing listens on the network by default. Every widening is a switch you flip yourself: allowing other devices, sharing DNS, enabling the API on the LAN, or binding the web UI beyond loopback. The authorization on the proxy inbound and the API key exist for precisely those cases, so use them when you flip the switch.

## Privileges {#privileges}

Day to day, the program runs as your normal user. Administrator or root rights are requested for the core only, and only for Tun mode and the kill switch; the grant is given once. If you would rather never be asked, **Disable privilege request** in **Basic Settings** → **Security** turns the asking off entirely, at the cost of those features. On Linux, ambient capabilities can stand in for root in headless use — except for the kill switch, which still needs the real thing.

## What leaves your device {#what-leaves}

| Traffic | When |
| --- | --- |
| Subscription fetches | When you add or update, on your schedule; through the proxy only if you enable that |
| Update checks | When you check, against GitHub releases |
| Latency, exit-IP and service tests | When you run them, through the tested profile |
| Exit-country lookup | To the lookup service you chose, through the profile |
| HWID headers | Only if you enable HWID for a subscription |
| WARP registration | Only when you generate a WARP config, to Cloudflare |
| WebDAV backups | Only to the server you configured, when you upload |
| Geo asset and rule-set downloads | From the providers/mirrors in settings |

### What leaves, scenario by scenario {#scenarios}

- **Browsing with System Proxy on.** Programs that follow the system proxy send their traffic to the selected config's server. Programs that ignore it connect directly, and your provider never sees them at all. Routing rules then divide the proxied part between the proxy, the second config, direct, WARP, and block.
- **Tun Mode with the kill switch on.** Everything leaves through RebConnect's routing decisions, or it does not leave at all. If the tunnel drops, connections stop instead of quietly falling back to your real address.
- **Updating a subscription.** One GET goes to the provider's URL, from your real address by default, carrying the `RebConnect/<version>` user agent and HWID headers only if you enabled them. If even that request should not reveal your address to the provider, enable the through-proxy option.
- **Testing configs.** URL, exit-IP, and service tests run through the tested profile, so the test services see the exit address rather than yours. The exit-country lookup likewise asks the lookup service you chose, through the profile.
- **Sharing to your phone.** With other devices allowed, the phone's traffic arrives at your computer first and then follows the same routing as everything else. Your computer has to stay on and connected for the phone to keep working.

Beyond that, there is no account to sign into, no analytics, and no traffic logging by the project. Your provider still sees whatever any proxy server sees — RebConnect cannot change that — and it is the kill switch and your routing rules that decide what reaches them in the first place.

## Backups are not encrypted {#backups}

A `.thrbackup` file contains your server credentials and OTP secrets in readable form, and there is no backup password to set. If a backup is going anywhere shared, encrypt the file yourself first. WebDAV credentials are handled separately: they are never written into a backup.

> [!NOTE]
> Treat a `.thrbackup` file like the data folder itself: anyone who can read it can read your credentials and OTP secrets.

## Check it on your own machine {#check-yourself}

You do not have to take any of this on faith:

1. Open the config folder and confirm the files listed above are the ones actually present. There is no account file and no analytics cache.
2. With the GUI running and no sharing switches on, look at the listening ports — `ss -tlnp` on Linux, Activity Monitor or `netstat` elsewhere. The proxy inbound should be bound to `127.0.0.1`, not `0.0.0.0`.
3. Turn on **Allow other devices** and look again: the bind widens. Turn it off and it narrows back. That switch, and only that switch, made the change.
4. Run an exit-IP test and compare it with a site that shows your address, once with a profile running and once with it stopped. The two addresses tell you exactly which path your traffic took.

<div class="verify">

**Check it worked:** the ports are bound to loopback by default, the data folder holds only the files described above, and widening any switch shows up in the port list the moment you flip it.

</div>
