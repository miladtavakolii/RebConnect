+++
title = "RebConnect"
description = "Cross-platform desktop proxy client, powered by sing-box and Xray-core."
template = "landing"
+++

<!-- no blank lines inside a section: CommonMark ends an HTML block at the first blank line -->
<section class="hero hero-tilt">
  <div class="hero-sentinel" aria-hidden="true"></div>
  <div class="tilt-bg" aria-hidden="true"><div class="tilt-grid"><img src="./images/screens/routing.png" alt="" loading="eager"><img src="./images/screens/settings.png" alt="" loading="eager"><img src="./images/screens/subscriptions.png" alt="" loading="eager"><img src="./images/screens/home.png" alt="" loading="eager"><img src="./images/screens/settings.png" alt="" loading="eager"><img src="./images/screens/routing.png" alt="" loading="eager"><img src="./images/screens/home.png" alt="" loading="eager"><img src="./images/screens/subscriptions.png" alt="" loading="eager"><img src="./images/screens/routing.png" alt="" loading="eager"></div></div>
  <div class="hero-inner hero-center">
    <div class="hero-copy">
      <span class="hero-badge">Open-source · Windows · Linux · macOS</span>
      <h1>One client for <em>every connection</em>.</h1>
      <p class="hero-sub">Subscriptions, rule-based routing, system proxy and Tun mode, powered by sing-box and Xray-core.</p>
      <div class="hero-actions">
        <a class="btn btn-primary" href="./get_started/">
          Get Started
          <svg class="ic" aria-hidden="true"><use href="#i-arrow-right"/></svg>
        </a>
        <a class="btn btn-ghost" href="./get_started/downloads/">
          Downloads
        </a>
      </div>
    </div>
    <div class="tilt-front"><img src="./images/screens/home.png" alt="The RebConnect home screen" width="1000" loading="eager"></div>
  </div>
</section>
<!-- no blank lines inside a section -->
<section class="stats">
  <div><b>20+</b><span>protocols</span></div>
  <div><b>2</b><span>cores: sing-box and Xray</span></div>
  <div><b>3</b><span>desktop systems</span></div>
  <div><b>5</b><span>interface languages</span></div>
</section>
<section class="row">
  <div class="row-text"><span class="eyebrow">Routing</span><h2>Decide where every request goes</h2><p>A routing profile is a list of rules: this site goes through the proxy, that one goes direct, ads are blocked. Start from a ready-made profile for China, Iran or Russia, or write your own with the rule editor. A built-in route lookup tells you which rule a host would match before you connect.</p><a class="text-link" href="./guides/routing/">Read the routing guide →</a></div>
  <div class="row-shot"><img src="./images/screens/routing.png" alt="Routing" loading="lazy"></div>
</section>
<section class="row rev">
  <div class="row-text"><span class="eyebrow">Two configs, one core</span><h2>Use more than one server at the same time</h2><p>Keep Tun mode on config X and still send one site, one address range or one app through config Z. Both run inside the same core, so there is no second process to start, watch or restart. Add the rule from the Routing page in four clicks.</p><a class="text-link" href="./guides/routing/#other-configs">How it works →</a></div>
  <div class="row-shot"><img src="./images/screens/home.png" alt="Two configs, one core" loading="lazy"></div>
</section>
<section class="row">
  <div class="row-text"><span class="eyebrow">Subscriptions</span><h2>Add once, stay up to date</h2><p>Paste a subscription link and RebConnect turns it into a group. Groups refresh on their own and show what was added, changed or removed after every update. Test a whole group for latency, and see each exit as a country flag when the test ends.</p><a class="text-link" href="./get_started/configuration/">Quick start →</a></div>
  <div class="row-shot"><img src="./images/screens/subscriptions.png" alt="Subscriptions" loading="lazy"></div>
</section>
<section class="row rev">
  <div class="row-text"><span class="eyebrow">Settings</span><h2>Small controls for the things that matter</h2><p>Kill switch, start with the system, remember the last profile, allow other devices on your network: each is one toggle in Settings. Pick the theme and choose between a card list and a table with sorting, filters and columns of your own.</p><a class="text-link" href="./guides/startup/">Start with the system →</a></div>
  <div class="row-shot"><img src="./images/screens/settings.png" alt="Settings" loading="lazy"></div>
</section>
<section class="lp">
  <div class="lp-head"><h2>Two ways to get online</h2><p>Turn on one, or both together.</p></div>
  <div class="cards two">
    <div class="card"><h3>System Proxy</h3><p>Sets the operating system proxy to RebConnect. Browsers and every program that follows the system proxy go through it. Light, needs no special rights.</p></div>
    <div class="card"><h3>Tun Mode</h3><p>Creates a virtual network adapter and carries the traffic of the whole computer: games, command-line tools, DNS, and programs that ignore proxy settings. Needs administrator or root rights.</p></div>
  </div>
</section>
<section class="band">
  <div class="band-inner"><span class="eyebrow">Kill switch</span><h2>If the tunnel drops, nothing leaks.</h2><p>With the kill switch on, RebConnect blocks every connection that does not go through it, even when no profile is running. For sensitive sites and services, a dropped connection means no connection, not your real address.</p><a class="text-link" href="./guides/kill_switch/">Read about the kill switch →</a></div>
</section>
<section class="lp">
  <div class="lp-head"><h2>And the small things</h2></div>
  <div class="cards">
    <div class="card"><h3>Back where you left off</h3><p>Start with the system and reconnect to the last config in the last mode.</p></div>
    <div class="card"><h3>Live connections</h3><p>See which program talks to which site, with the icon of each destination.</p></div>
    <div class="card"><h3>Cloudflare WARP</h3><p>Leave through WARP instead of a server with one switch on the Routing page.</p></div>
    <div class="card"><h3>Latency and exit country</h3><p>Test a config and see where its traffic really comes out.</p></div>
    <div class="card"><h3>Keyboard shortcuts</h3><p>Most actions have a shortcut you can change, and the window takes focus the moment it opens.</p></div>
    <div class="card"><h3>Five languages</h3><p>English, فارسی, العربية, Русский and 简体中文.</p></div>
  </div>
</section>
<section class="lp">
  <div class="lp-head"><h2>Three steps</h2></div>
  <div class="cards">
    <div class="card"><span class="num">1</span><h3>Add</h3><p>Paste a link, scan a QR code or add a subscription.</p></div>
    <div class="card"><span class="num">2</span><h3>Route</h3><p>Pick a routing profile, or send some traffic through another config.</p></div>
    <div class="card"><span class="num">3</span><h3>Connect</h3><p>Turn on System Proxy or Tun mode and you are online.</p></div>
  </div>
</section>
<section class="lp">
  <div class="lp-head"><h2>Many protocols</h2><p>And a custom outbound for sing-box or Xray when you need something else.</p></div>
  <div class="chips"><span>VLESS</span><span>VMess</span><span>Trojan</span><span>Shadowsocks</span><span>Hysteria2</span><span>TUIC</span><span>WireGuard</span><span>AnyTLS</span><span>ShadowTLS</span><span>NaïveProxy</span><span>SSH</span><span>SOCKS</span><span>HTTP</span><span>XHTTP</span><span>MASQUE</span><span>AmneziaWG</span><span>Mieru</span><span>Snell</span><span>OpenVPN</span><span>OpenConnect</span><span>IKEv2</span></div>
</section>
<section class="lp faq">
  <div class="lp-head"><h2>Questions</h2></div>
  <details><summary>Is RebConnect free?</summary><p>Yes. It is open-source under the GPL-3.0 license.</p></details>
  <details><summary>Which servers and panels does it work with?</summary><p>Any. RebConnect is a standalone client: it takes subscription links and share links from any provider or panel, including Rebecca.</p></details>
  <details><summary>Can two configs run at the same time?</summary><p>Yes, inside one core. Use a routing rule to send chosen traffic through the second config.</p></details>
  <details><summary>Why is my internet blocked with nothing running?</summary><p>The kill switch is on. Start a profile or turn it off in Settings.</p></details>
  <details><summary>Which systems does it run on?</summary><p>Windows, Linux and macOS.</p></details>
</section>
<section class="cta">
  <h2>Ready to connect?</h2>
  <p>Free, open-source, and a few minutes from your first connection.</p>
  <div class="hero-actions">
    <a class="btn btn-primary" href="./get_started/downloads/">Download RebConnect</a>
    <a class="btn btn-ghost" href="https://github.com/rebeccapanel/RebConnect">GitHub</a>
  </div>
</section>
