+++
title = "RebConnect"
description = "Cross-platform desktop proxy client with subscriptions, rule-based routing, system proxy and Tun mode, powered by sing-box and Xray-core."
template = "landing"
+++

<!-- no blank lines inside a section: CommonMark ends an HTML block at the first blank line -->
<section class="hero hero-tilt">
  <div class="hero-sentinel" aria-hidden="true"></div>
  <div class="tilt-bg" aria-hidden="true"><div class="tilt-grid"><img src="./images/screens/routing.webp" alt="" loading="eager" decoding="async" fetchpriority="low"><img src="./images/screens/settings.webp" alt="" loading="eager" decoding="async" fetchpriority="low"><img src="./images/screens/subscriptions.webp" alt="" loading="eager" decoding="async" fetchpriority="low"><img src="./images/screens/home.webp" alt="" loading="eager" decoding="async" fetchpriority="low"><img src="./images/screens/settings.webp" alt="" loading="eager" decoding="async" fetchpriority="low"><img src="./images/screens/routing.webp" alt="" loading="eager" decoding="async" fetchpriority="low"><img src="./images/screens/home.webp" alt="" loading="eager" decoding="async" fetchpriority="low"><img src="./images/screens/subscriptions.webp" alt="" loading="eager" decoding="async" fetchpriority="low"><img src="./images/screens/routing.webp" alt="" loading="eager" decoding="async" fetchpriority="low"></div></div>
  <div class="hero-inner hero-center">
    <div class="hero-copy">
      <span class="hero-eyebrow">Open-source · Windows · Linux · macOS</span>
      <h1>Every connection, <em>routed your way</em>.</h1>
      <p class="hero-sub">RebConnect is a desktop proxy client built on sing-box and Xray-core. Add a subscription once, test every config for latency and exit country, then decide site by site and app by app what goes through the proxy, what goes direct, and what never leaves at all.</p>
      <div class="hero-actions">
        <a class="btn btn-primary" href="./get_started/configuration/">Get started<svg class="ic" aria-hidden="true"><use href="#i-arrow-right"/></svg></a>
        <a class="btn btn-ghost" href="./get_started/downloads/">Downloads</a>
      </div>
      <p class="hero-note">Free under <b>GPL-3.0</b> · Works with <b>any provider or panel</b>, including Rebecca</p>
    </div>
    <div class="tilt-front"><img src="./images/screens/home.webp" alt="The RebConnect home screen with the connect card and a group of configs" width="1040" height="720" loading="eager" fetchpriority="high"></div>
  </div>
  <div class="route-strip" aria-label="Where traffic can go">
    <div class="route-line"></div>
    <div class="route-exits">
      <div class="route-exit"><b>Proxy</b><span>through the config you selected</span></div>
      <div class="route-exit"><b>Second config</b><span>chosen sites or apps, same core</span></div>
      <div class="route-exit"><b>Direct</b><span>local sites stay local and fast</span></div>
      <div class="route-exit"><b>WARP</b><span>leave through Cloudflare instead</span></div>
      <div class="route-exit"><b>Block</b><span>ads and trackers never connect</span></div>
    </div>
  </div>
</section>
<section class="paths">
  <div class="lp-head"><span class="eyebrow">Start here</span><h2>Pick the path that sounds like you</h2><p>Every guide is written as steps you can follow in order, with an example and a way to check it worked.</p></div>
  <div class="paths-grid">
    <a class="path-card" href="./get_started/configuration/"><span class="path-step">01 · NEW HERE</span><h3>I just want to connect</h3><p>Install, add your subscription link, test the configs and turn on System Proxy or Tun Mode. About five minutes.</p><div class="path-links">Quick start →</div></a>
    <a class="path-card" href="./guides/recipes/"><span class="path-step">02 · EVERYDAY</span><h3>I want it set up my way</h3><p>Local sites direct, one app through a second config, the fastest config chosen automatically, sharing to your phone.</p><div class="path-links">Recipes →</div></a>
    <a class="path-card" href="./guides/routing/"><span class="path-step">03 · CONTROL</span><h3>I want full control of routing</h3><p>Rule lists, quick lists, DNS, WARP exit, IP lists and the route lookup that shows which rule a site matches.</p><div class="path-links">Routing guide →</div></a>
    <a class="path-card" href="./reference/providers/"><span class="path-step">04 · PROVIDERS</span><h3>I run a panel or sell subscriptions</h3><p>Subscription headers, announcements, HWID, deep links and delivering a routing profile with the subscription.</p><div class="path-links">For providers →</div></a>
  </div>
</section>
<section class="stats">
  <div><b>32</b><span>profile types you can add by hand</span></div>
  <div><b>2</b><span>cores: sing-box and Xray</span></div>
  <div><b>3</b><span>desktop systems</span></div>
  <div><b>5</b><span>interface languages, incl. فارسی</span></div>
</section>
<section class="row">
  <div class="row-text"><span class="eyebrow">Subscriptions</span><h2>Add once. It keeps itself current.</h2><p>Paste a subscription link and it becomes a group that refreshes on its own schedule. After every update you see exactly what was added, changed or removed. Filters keep only the countries and protocols you want, and the card shows traffic, expiry and the provider announcement.</p><a class="text-link" href="./guides/subscriptions/">The subscriptions guide →</a></div>
  <figure class="row-shot"><img src="./images/screens/subscriptions.webp" alt="Subscriptions page with groups" loading="lazy"><figcaption>Subscriptions — groups, update state and settings</figcaption></figure>
</section>
<section class="row rev">
  <div class="row-text"><span class="eyebrow">Routing</span><h2>Decide where every request goes</h2><p>A routing profile is a list of rules: this site through the proxy, that one direct, ads blocked, one app through a second config. Start from a ready-made profile for Iran, China or Russia, use the quick lists for simple entries, or open the rule editor for ports, processes, rule-sets and more. Route lookup shows which rule a host would match before you connect.</p><a class="text-link" href="./guides/routing/">The routing guide →</a></div>
  <figure class="row-shot"><img src="./images/screens/routing.webp" alt="Routing page with profiles and options" loading="lazy"><figcaption>Routing — profiles, ready-made downloads and options</figcaption></figure>
</section>
<section class="row">
  <div class="row-text"><span class="eyebrow">Testing</span><h2>Know which config is actually good</h2><p>One test measures real latency through the profile, finds the exit IP and country, and can check whether ChatGPT, Netflix, YouTube Premium and other services work from that exit. Speed tests, compound tests that filter step by step, and an auto selector that keeps the fastest profile ready are built in.</p><a class="text-link" href="./guides/profiles/#testing">Testing and the auto selector →</a></div>
  <figure class="row-shot"><img src="./images/screens/home-profiles.webp" alt="Config list with flags and latency results" loading="lazy"><figcaption>Configs with country flags and latency results</figcaption></figure>
</section>
<section class="row rev">
  <div class="row-text"><span class="eyebrow">Settings</span><h2>Small controls, deep options</h2><p>Kill switch, start with the system, remember the last profile, allow other devices: each is one switch. Underneath, Basic Settings holds the listen port, test URLs, subscription requests, DNS, certificates and backups, all searchable with Ctrl+K.</p><a class="text-link" href="./guides/settings/">Every setting explained →</a></div>
  <figure class="row-shot"><img src="./images/screens/settings.webp" alt="Settings page" loading="lazy"><figcaption>Settings — appearance, general, network, tools, about</figcaption></figure>
</section>
<section class="lp">
  <div class="lp-head"><span class="eyebrow">Two ways in</span><h2>System Proxy, Tun Mode, or both</h2><p>Turn on one, or both together. Routing rules apply either way.</p></div>
  <div class="cards two">
    <div class="card"><h3>System Proxy</h3><p>Sets the operating system proxy to RebConnect. Browsers and every program that follows the system proxy go through it. Light, instant, no administrator rights.</p><span class="card-link"><a class="text-link" href="./guides/proxy_modes/">Compare the modes →</a></span></div>
    <div class="card"><h3>Tun Mode</h3><p>A virtual network adapter carries the whole computer: games, command-line tools, DNS, and programs that ignore proxy settings. Needs administrator or root rights once.</p><span class="card-link"><a class="text-link" href="./guides/proxy_modes/#tun">How Tun works →</a></span></div>
  </div>
</section>
<section class="band">
  <div class="band-inner"><span class="eyebrow">Kill switch</span><h2>If the tunnel drops, nothing leaks.</h2><p>With the kill switch on, RebConnect blocks every connection that does not go through it, even when no profile is running. For sensitive sites and services, a dropped connection means no connection, not your real address.</p><a class="text-link" href="./guides/kill_switch/">Read about the kill switch →</a></div>
</section>
<section class="lp">
  <div class="lp-head"><span class="eyebrow">And the rest</span><h2>The small things are covered too</h2></div>
  <div class="cards">
    <a class="card" href="./guides/connections_logs/"><h3>Live connections</h3><p>See which program talks to which site, the rule it matched, and reroute or close it on the spot.</p></a>
    <a class="card" href="./guides/dns_warp/"><h3>DNS and WARP</h3><p>Remote and direct DNS, FakeIP, Cloudflare WARP in three modes, and a finder for working WARP endpoints.</p></a>
    <a class="card" href="./guides/otp_backup/"><h3>OTP manager</h3><p>A built-in authenticator for TOTP and HOTP codes, with QR import and one-click copy from the tray.</p></a>
    <a class="card" href="./guides/shortcuts/"><h3>Shortcuts and palette</h3><p>Ctrl+K finds every command and setting. Global hotkeys and in-app shortcuts are yours to rebind.</p></a>
    <a class="card" href="./guides/otp_backup/#backup"><h3>Backup and WebDAV</h3><p>Back up profiles, routing, settings and OTP entries to a file or your own WebDAV server.</p></a>
    <a class="card" href="./reference/headless/"><h3>Headless and API</h3><p>Run it without a window on a server or router, and control it through the API or web UI.</p></a>
  </div>
</section>
<section class="lp">
  <div class="lp-head"><span class="eyebrow">Quick start</span><h2>Three steps to online</h2></div>
  <div class="cards">
    <div class="card"><span class="num">1</span><h3>Add</h3><p>Paste a link, scan a QR code, import a file or add a subscription.</p></div>
    <div class="card"><span class="num">2</span><h3>Test and route</h3><p>Run the latency test, pick a routing profile, send some traffic elsewhere if you like.</p></div>
    <div class="card"><span class="num">3</span><h3>Connect</h3><p>Turn on System Proxy or Tun Mode. That is the whole ritual.</p></div>
  </div>
</section>
<section class="lp">
  <div class="lp-head"><span class="eyebrow">Protocols</span><h2>Almost everything, in one list</h2><p>Share links, subscriptions, Clash and sing-box / Xray JSON, WireGuard and OpenVPN files. And a custom outbound or full config when you need something else.</p></div>
  <div class="chips"><span>VLESS</span><span>VLESS (Xray)</span><span>XHTTP</span><span>VMess</span><span>Trojan</span><span>Shadowsocks</span><span>Hysteria2</span><span>TUIC</span><span>WireGuard</span><span>AmneziaWG</span><span>AnyTLS</span><span>ShadowTLS</span><span>NaïveProxy</span><span>TrustTunnel</span><span>MASQUE</span><span>Mieru</span><span>Snell</span><span>SSH</span><span>SOCKS</span><span>HTTP</span><span>OpenVPN</span><span>OpenConnect</span><span>IKEv2</span><span>Tailscale</span><span>DNSTT</span><span>MasterDNS</span></div>
  <p style="margin-top:1.4rem"><a class="text-link" href="./reference/protocols/">Every protocol and its fields →</a></p>
</section>
<section class="lp faq">
  <div class="lp-head"><span class="eyebrow">Questions</span><h2>Before you ask</h2></div>
  <details><summary>Is RebConnect free?</summary><p>Yes. It is open-source under the GPL-3.0 license, with no account and no tracking of your traffic.</p></details>
  <details><summary>Which servers and panels does it work with?</summary><p>Any. RebConnect is a standalone client: it takes subscription links and share links from any provider or panel, including Rebecca.</p></details>
  <details><summary>Can two configs run at the same time?</summary><p>Yes, inside one core. A routing rule sends chosen sites, address ranges or apps through the second config while everything else uses the selected one.</p></details>
  <details><summary>Why is my internet blocked with nothing running?</summary><p>The kill switch is on. Start a profile, or turn it off in Settings → Network.</p></details>
  <details><summary>Which systems does it run on?</summary><p>Windows, Linux and macOS, plus a headless mode for servers, VMs and routers.</p></details>
</section>
<section class="cta">
  <h2>Ready to connect?</h2>
  <p>Free, open-source, and a few minutes from your first connection.</p>
  <div class="hero-actions">
    <a class="btn btn-primary" href="./get_started/downloads/">Download RebConnect</a>
    <a class="btn btn-ghost" href="https://github.com/rebeccapanel/RebConnect">GitHub</a>
  </div>
</section>
