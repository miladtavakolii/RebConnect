+++
title = "پروتکل‌ها"
description = "هر 32 نوع پروفایل RebConnect، فیلدهایی که هر ویرایشگر نشان می‌دهد و بخش‌های مشترک انتقال، TLS و مالتی‌پلکس."
weight = 10
toc = true
+++

`Enter manually` تعداد 32 نوع پروفایل پیشنهاد می‌دهد. بیشترشان آماده از اشتراک و لینک اشتراکی می‌رسند؛ این صفحه برای وقتی است که دستی تایپ یا اصلاحشان می‌کنید. هر پروفایل سرور `Name`، `Address`، `Port` و دکمهٔ `Advanced Settings` مشترک دارد که در پایان توضیح داده شده‌اند.

## نوع‌ها در یک نگاه {#types}

| نوع | هسته | نکته |
| --- | --- | --- |
| Auto Selector | sing-box | مجموعهٔ پروفایل، سریع‌ترین یا طبقه‌های اولویت |
| Socks | sing-box | SOCKS 5/4/4a و دروازهٔ شبکهٔ اختیاری |
| HTTP | sing-box | پروکسی HTTP با TLS اختیاری |
| Shadowsocks | sing-box | 18 رمز، افزونه و UDP روی TCP |
| Trojan | sing-box | رمز، انتقال‌ها و TLS |
| VMess | sing-box | UUID، alterId و امنیت |
| VLESS | sing-box | UUID، flow و رمزگذاری بسته |
| VLESS (Xray) | Xray | XHTTP، Reality، Finalmask، XDRIVE و KCP |
| Hysteria | sing-box | نسخهٔ 1 و 2، پرش پورت و realm |
| TUIC | sing-box | QUIC و کنترل ازدحام |
| Naive | sing-box | NaïveProxy با گزینهٔ QUIC |
| TrustTunnel | sing-box | گزینه‌های ضد DPI و بررسی سلامت |
| AnyTLS | sing-box | کنترل نشست بی‌کار |
| Mieru | sing-box | پیش‌تنظیم الگوی ترافیک |
| Snell | sing-box | نسخه‌های 4، 5 و 6 |
| ShadowTLS | sing-box | نسخه‌های 1 تا 3 و هدف دست‌دهی SNI |
| WireGuard | sing-box | AmneziaWG و WARP داخلش |
| MASQUE | sing-box | WARP روی HTTP/3 یا HTTP/2 |
| OpenVPN | sing-box | گواهی‌ها، پوشش کانال کنترل و OTP |
| OpenConnect | sing-box | AnyConnect، GlobalProtect، Fortinet، F5، Pulse و NC |
| IKEv2 | sing-box | احراز هویت PSK، EAP و گواهی |
| Tailscale | sing-box | کلید احراز هویت، گره خروجی و مسیرهای اعلامی |
| SSH | sing-box | رمز یا کلید و سنجاق کلید میزبان |
| DNSTT / VayDNS | sing-box | تونل DNS با اسکن ریزالور |
| MasterDNS | sing-box | تونل DNS با راهبردهای ریزالور بسیار |
| Direct | sing-box | بدون پروکسی؛ گزینه‌های اتصال در Advanced |
| Custom (sing-box outbound) | sing-box | JSON خام خروجی با اعتبارسنجی طرح |
| Custom (sing-box config) | sing-box | کانفیگ کامل sing-box |
| Custom (Xray outbound) | Xray | JSON خام خروجی Xray |
| Custom (Xray config) | Xray | کانفیگ کامل Xray؛ RebConnect ورودی، Tun و مسیریابی را اضافه می‌کند |
| Extra Core | خارجی | هر برنامهٔ خارجی با پورت SOCKS |
| Proxy Chain | sing-box | گام‌های مرتب از پروفایل‌های دیگر |

## بخش‌های مشترک {#shared}

### انتقال (sing-box) {#transport}

برای VLESS، VMess و Trojan: `Network` یکی از `tcp`، `ws`، `httpupgrade`، `http`، `grpc` یا `quic` است با `Path`، `Host`، `Headers`، `Method` برای http، فیلدهای دادهٔ زودهنگام برای ws و `Service Name` برای grpc. XHTTP در ویرایشگر Xray است.

### TLS (sing-box) {#tls}

`Security` خالی یا `tls`. تنظیمات: `Allow insecure`، `Certificate`، `ALPN`، `SNI` و `Handshake Timeout`. استتار: حالت `Fragment`، `Fingerprint` مربوط به uTLS (chrome، firefox، edge، safari، ios، android، random و بیشتر)، `Cipher Suites` و `Reality Pbk` / `Reality SID`؛ کلید عمومی غیرخالی یعنی REALITY. TLS برای پروتکل‌هایی که لازمش دارند قفل روشن است.

### مالتی‌پلکس {#multiplex}

برای Shadowsocks، Trojan، VLESS و VMess: `Keep default`، `On`، `Off` یا `Custom`. سفارشی پروتکل (`smux`، `yamux`، `h2mux`)، بیشینهٔ جریان یا اتصال، کمینهٔ جریان، پدینگ و TCP Brutal با نرخ آپلود/دانلود را تنظیم می‌کند. پیش‌فرض‌ها از [Preset Settings](@/guides/settings.fa.md#preset-settings) می‌آیند.

### جریان Xray {#xray-stream}

VLESS (Xray) بخش‌های خودش را دارد. `Network`: `raw`، `xhttp`، `ws`، `httpupgrade`، `grpc`، `kcp`، `xdrive`، `hysteria` و `masque`. `Security`: خالی، `tls` یا `reality` با SNI، اثر انگشت، ALPN، SHA256 گواهی سنجاق‌شده، ECH، مجموعه‌های رمز، کران نسخهٔ TLS و spiderX ریلیتی. `Finalmask` JSON خام فاینال‌ماسک را ویرایش می‌کند. مالتی‌پلکس هم‌زمانی، هم‌زمانی XUDP و مدیریت UDP/443 را اضافه می‌کند.

حالت XHTTP یکی از `auto`، `packet-up`، `stream-up` یا `stream-one` است با پنل اضافی پدینگ، جایگذاری و تکه‌کردن آپلود، شناسهٔ نشست، سقف‌های xmux و سرور دانلود جدا. XDRIVE ترافیک را در Google Drive، S3، سرویس قالب یا فضای محلی نگه می‌دارد با فیلدهای تنظیم. KCP مقدارهای MTU، TTI، ظرفیت‌ها و پنجرهٔ ارسال را آشکار می‌کند.

## فیلدها بر اساس پروتکل {#fields}

| نوع | فیلدهای فراتر از نام، آدرس و پورت |
| --- | --- |
| VLESS | UUID، Flow (`xtls-rprx-vision`)، Packet Encoding و Traffic (tcp/udp) |
| VLESS (Xray) | UUID، Encryption (پیش‌فرض `none`) و Flow از جمله `xtls-rprx-vision-udp443` |
| VMess | UUID با سازنده، Alter Id، Security، Packet Encoding و Traffic |
| Trojan | Password و Traffic |
| Shadowsocks | روش Encryption، Password، Plugin (`obfs-local`، `v2ray-plugin`)، Plugin Args و UDP over TCP |
| Hysteria | Protocol Version 1/2، Server Ports، Up/Down Mbps؛ احراز هویت و رمز مبهم‌سازی نسخهٔ 1؛ رمز، مبهم‌سازی (`salamander`، `gecko`) با اندازهٔ بسته، realm عبور از NAT، بازهٔ پرش و پروفایل BBR نسخهٔ 2 |
| TUIC | UUID، Password، کنترل ازدحام، حالت رلهٔ UDP، UDP روی جریان، zero-RTT و ضربان |
| WireGuard | کلیدهای خصوصی/عمومی/از پیش مشترک، Reserved، زنده نگه داشتن، آدرس محلی، MTU، کارگرها، رابط سیستم، گزینه‌های Amnezia، Generate WARP config و Find WARP endpoint |
| MASQUE | کلید خصوصی، کلید عمومی همتا، آدرس محلی، MTU، نسخهٔ HTTP، Generate WARP identity و Find WARP endpoint |
| Socks | Username، Password، Version 5/4/4a و دروازهٔ شبکه |
| HTTP | Username، Password و TLS اختیاری |
| SSH | User، Password، کلید خصوصی یا مسیرش، رمز کلید، کلید میزبان و الگوریتم‌ها و نسخهٔ مشتری |
| AnyTLS | Password، بررسی/تایم‌اوت نشست بی‌کار، کمینهٔ نشست بی‌کار و فرادادهٔ مشتری |
| ShadowTLS | Password، Version 1/2/3 و TLS با SNI به‌عنوان هدف دست‌دهی |
| Naive | Username، Password، QUIC، هدرهای اضافی، هم‌زمانی ناامن، UDP روی TCP و کنترل ازدحام |
| Mieru | Username، Password، Transport TCP/UDP، Server Ports، مالتی‌پلکس، دست‌دهی، MTU و الگوی ترافیک |
| Snell | Version 4/5/6، PSK، User Key، Network، مبهم‌سازی یا حالت نسخهٔ 6 و استفادهٔ دوباره از اتصال |
| TrustTunnel | Username، Password، Custom SNI، Client Random و کلیدش، بررسی سلامت، QUIC و کنترل ازدحام |
| DNSTT / VayDNS | Mode، Domain، Public Key، نوع رکورد، اندازهٔ شناسهٔ مشتری، طول QNAME، بار هر پرسش، ریزالورها با راهبرد و Find resolvers، بک‌اند (SOCKS5/Shadowsocks/SSH) و تایم‌اوت‌ها |
| MasterDNS | Domains، Mode، Encryption و Key، ریزالورها با نه راهبرد، تکثیر، فشرده‌سازی، محدوده‌های MTU و تست |
| OpenVPN | Network، Username، Password، چالش ایستا، MTU، ورودی OTP، فقط مسیرهای اعلامی، Tunnel DNS، گواهی CA/مشتری و کلید، پوشش کانال کنترل و JSON پیشرفته |
| OpenConnect | Flavor، Username، Password، Auth Group، Server Path، MTU، ورودی OTP، Tunnel DNS، TLS و گزینه‌های پیشرفتهٔ نشست/توکن/انطباق/انتقال |
| IKEv2 | Transport، Remote/Local ID، گواهی CA، مسیرهای اعلامی، Tunnel DNS، روش احراز هویت، پیشنهادها و عمرها |
| Tailscale | Auth key، Control URL، Hostname، پذیرش مسیرها، زودگذر، گزینه‌های گره خروجی، اعلام مسیرها و DNS سراسری |
| Extra Core | آدرس و پورت SOCKS، مسیر هسته، آرگومان با `%s` برای مسیر کانفیگ، متن کانفیگ و بدون لاگ |
| Proxy Chain | فهرست مرتب گام‌ها و Test hops |
| Auto Selector | ببینید [انتخاب‌گر خودکار](@/guides/profiles.fa.md#auto-selector) |

گزینه‌های AmneziaWG داخل WireGuard شمار و اندازهٔ بستهٔ اضافی، S1 تا S4، H1 تا H4، بسته‌های امضا I1 تا I5 با سازندهٔ امضای QUIC، کلید حفاظت هدر، پدینگ، تایمرهای کلید دوباره/رد/زنده نگه داشتن، تریلر تصادفی و غیرفعال کردن کوکی را پوشش می‌دهند.

## Advanced Settings {#advanced}

دکمه روی پروفایل‌های سرور گزینه‌های شماره‌گیری و استتار را باز می‌کند:

- **Server Address**: آدرس تایپ‌شده یا [فهرست IP](@/guides/dns_warp.fa.md#ip-lists) به‌عنوان منبع اندپوینت.
- **Dial**: استفادهٔ دوباره از آدرس، TCP Fast Open، چندمسیری TCP، تکهٔ UDP، بازکنندهٔ QUIC، تایم‌اوت اتصال، رابط اتصال و آدرس‌های اتصال IPv4/IPv6.
- **TLS**: غیرفعال کردن SNI، ECH با نام پرسش/ریزالور/کانفیگ، کران نسخهٔ TLS، جعل TLS با SNI و روش، ترفندهای TLS، تأخیر پشتیبان تکه‌تکه کردن، سنجاق SHA256 گواهی و کلید عمومی و گواهی و کلید مشتری.
- **QUIC** (Hysteria، TUIC، MASQUE): تایم‌اوت بی‌کاری، زنده نگه داشتن، پنجرهٔ دریافت جریان و اتصال، بیشینهٔ جریان هم‌زمان، اندازهٔ بستهٔ آغازین و کشف MTU مسیر.
- **Interface** (OpenVPN، OpenConnect): رابط سیستم، نام رابط، تایم‌اوت UDP، نگاشت، فیلتر و سقف‌های NAT.
