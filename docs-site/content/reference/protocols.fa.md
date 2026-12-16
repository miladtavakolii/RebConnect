+++
title = "پروتکل‌ها"
description = "هر 32 نوع پروفایل RebConnect، فیلدهایی که هر ویرایشگر نشان می‌دهد و بخش‌های مشترک انتقال، TLS و مالتی‌پلکس."
weight = 10
toc = true
+++

`Enter manually` تعداد 32 نوع پروفایل پیشنهاد می‌دهد. بیشترشان آماده از اشتراک و لینک اشتراکی می‌رسند؛ این صفحه برای وقتی است که دستی تایپ یا اصلاحشان می‌کنید. هر پروفایل سرور `Name`، `Address`، `Port` و دکمهٔ `Advanced Settings` مشترک دارد که در پایان توضیح داده شده‌اند.


## واقعاً با کدام پروتکل‌ها روبه‌رو می‌شوید؟ {#which}

سی‌ودو نوع زیاد به نظر می‌رسد، اما استفادهٔ روزمره فقط چندتایشان را لمس می‌کند. اگر ارائه‌دهنده اشتراک فرستاده باشد اصلاً انتخاب نمی‌کنید: نوع داخل هر کانفیگ می‌رسد. این فهرست برای شناختن چیزی است که دارید.

| روبه‌رو می‌شوید با | به زبان ساده چیست |
| --- | --- |
| **VLESS** (اغلب با REALITY) | رایج‌ترین چیدمان مدرن. یک UUID شما را مشخص می‌کند و REALITY اتصال را شبیه بازدید TLS معمولی از سایتی واقعی پنهان می‌کند. |
| **Trojan** | رمز روی TLS، طوری طراحی شده که شبیه ترافیک HTTPS عادی دیده شود. |
| **Shadowsocks** | پروکسی رمزگذاری‌شدهٔ قدیمی و ساده. هنوز رایج است، به‌ویژه به‌عنوان پشتیبان. |
| **VMess** | پروتکل قدیمی V2Ray. خوب کار می‌کند؛ پنل‌های تازه معمولاً VLESS را ترجیح می‌دهند. |
| **Hysteria 2** | روی QUIC/UDP ساخته شده؛ روی شبکه‌های پراتلاف یا محدودشده اغلب سریع است. |
| **WireGuard / WARP** | تونل VPN واقعی. WARP سرویس رایگان WireGuard کلادفلر است؛ RebConnect می‌تواند آن را بعد از کانفیگ انتخابی‌تان هم زنجیر کند. |
| **OpenVPN / OpenConnect / IKEv2** | VPNهای کلاسیک کاری و دانشگاهی. وقتی کارفرما فایل یا آدرس دروازه می‌دهد با این‌ها روبه‌رو می‌شوید، نه از پنل پروکسی. |
| **Socks / HTTP** | پروکسی‌های محلی ساده، مثلاً برنامه‌ای دیگر روی رایانه یا شبکهٔ محلی خودتان. |
| **Auto Selector** | اصلاً پروتکل نیست: مجموعه‌ای که سریع‌ترین کانفیگ سالم را برایتان انتخاب می‌کند. ببینید [Auto Selector](@/guides/profiles.fa.md#auto-selector). |

بقیه — TUIC، Naive، AnyTLS، Mieru، Snell، ShadowTLS، TrustTunnel، MASQUE، SSH، Tailscale، تونل‌های DNS (DNSTT/VayDNS و MasterDNS)، JSON سفارشی و Extra Core — برای ارائه‌دهنده‌های خاص یا شبکه‌های ویژه‌اند. اگر پنلتان از یکی استفاده کند، اشتراک آماده تحویلش می‌دهد؛ به‌ندرت دستی تایپش می‌کنید.

<div class="example">

**مثال:** گروهی زیر نام کانفیگ `VLESS / WEBSOCKET / TLS` نشان می‌دهد. از چپ به راست بخوانید: پروتکل VLESS، انتقال WebSocket، امنیت TLS. همین یک خط می‌گوید کدام بخش‌های ویرایشگر پر خواهند بود.

</div>

## خواندن لینک اشتراکی {#reading-a-link}

لینک اشتراکی یک پروفایل کامل را در یک خط جا می‌دهد. لازم نیست رمزگشایی‌اش کنید — چسباندن کافی است — اما دانستن بخش‌هایش وقتی لینک خراب است یا ارائه‌دهنده می‌پرسد چه گرفته‌اید کمک می‌کند.

```text
vless://<uuid>@<server-address>:<port>?security=reality&sni=<site>&pbk=<public-key>&sid=<short-id>&type=tcp&flow=xtls-rprx-vision#<name>
```

| بخش | معنی |
| --- | --- |
| `vless://` | پروتکل. طرح باید با حروف کوچک باشد وگرنه لینک شناخته نمی‌شود. |
| `<uuid>` | هویت شما روی آن سرور، مثل نام کاربری و رمز در یک. |
| `<server-address>:<port>` | کجا وصل شود. |
| `security=reality` | حالت پنهان‌سازی؛ `tls` و خالی مقدارهای رایج دیگرند. |
| `sni=` | نام سایتی که هنگام دست‌دهی TLS ارائه می‌شود. |
| `pbk=` / `sid=` | کلید عمومی REALITY و شناسهٔ کوتاه، صادرشده از سرور. |
| `type=` | انتقال: `tcp`، `ws`، `grpc`، `xhttp` و مانندشان. |
| `flow=` | حالت بهینه‌سازی VLESS؛ باید با سرور یکی باشد. |
| `#<name>` | نام نمایشی در فهرست شما. فقط ظاهری است. |

پروتکل‌های دیگر همین شکل را با فیلدهای خودشان دنبال می‌کنند: Trojan و Shadowsocks رمز را جای UUID می‌گذارند، لینک‌های Hysteria گزینه‌های `sni` و مبهم‌سازی دارند و WireGuard معمولاً به‌جای لینک با فایل `.conf` می‌رسد.

<div class="mistakes">

**اشتباه‌های رایج با لینک‌ها:**

- ویرایش دستی لینک و خراب کردن یک نویسه از UUID یا `pbk` — کانفیگ بعد در همهٔ تست‌ها شکست می‌خورد. به‌جای تعمیر، دوباره کپی کنید.
- چسباندن لینک با فاصله یا شکست خط از برنامهٔ گفتگو. کلش را از پیام اصلی دوباره بچسبانید.
- نام بعد از `#` را مدرک مکان دانستن. فقط برچسب است؛ تست Exit IP را اجرا کنید تا کشور واقعی را ببینید.

</div>

## تایپ دستی پروفایل {#manual-fields}

`Enter manually` (Ctrl+N) ویرایشگر را در گروه فعلی باز می‌کند. چهار ایده تقریباً هر نوعی را پوشش می‌دهد:

1. **Name** — هرچه دوست دارید. فقط در فهرست شما دیده می‌شود.
2. **Address و Port** — سرور، دقیقاً همان‌طور که ارائه‌دهنده داده است. دامنه اشکالی ندارد؛ RebConnect حلش می‌کند.
3. **اعتبار شما** — UUID (در VLESS/VMess/TUIC)، رمز (در Trojan/Shadowsocks/AnyTLS) یا کلیدها (WireGuard). کپی‌اش کنید؛ دوباره تایپ نکنید.
4. **انتقال و امنیت** — اتصال چطور پیچیده می‌شود. باید دقیقاً با سرور یکی باشند؛ تشخیص خودکار وجود ندارد.

اگر هرکدام از این چهار تا نیست، به‌جایش از ارائه‌دهنده لینک اشتراکی یا اشتراک بخواهید. حدس زدن انتقال یا SNI تقریباً هیچ‌وقت جواب نمی‌دهد و حدس اشتباه در تست‌ها دقیقاً شبیه سرور مرده دیده می‌شود.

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

انتقال پوششی است که پروتکل داخلش سفر می‌کند. `tcp` ساده اتصال مستقیم است. `ws` (WebSocket) و `grpc` داخل اتصال‌های شبیه وب سوار می‌شوند و وقتی شبکه یا CDN فقط ترافیک وب را اجازه می‌دهد کمک می‌کنند؛ `Path` یا `Service Name` اضافه می‌کنند که باید با سرور یکی باشد، به‌همراه سرآیند `Host`. `httpupgrade` و `http` پوشش‌های وب مشابه‌اند و `quic` روی UDP اجرا می‌شود. هیچ‌وقت آزادانه انتخاب نمی‌کنید: سرور تصمیم می‌گیرد و لینک اشتراکی انتخاب را حمل می‌کند.

برای VLESS، VMess و Trojan: `Network` یکی از `tcp`، `ws`، `httpupgrade`، `http`، `grpc` یا `quic` است با `Path`، `Host`، `Headers`، `Method` برای http، فیلدهای دادهٔ زودهنگام برای ws و `Service Name` برای grpc. XHTTP در ویرایشگر Xray است.

### TLS (sing-box) {#tls}

امنیت تعیین می‌کند اتصال چطور پنهان و رمزگذاری شود. خالی یعنی بدون پوشش TLS (کمیاب و معمولاً فقط داخل تونلی دیگر). `tls` رمزگذاری می‌کند و برای نام `SNI` گواهی ارائه می‌دهد، مثل مرورگری که از آن سایت بازدید می‌کند. **REALITY** یک قدم جلوتر است: سرور دست‌دهی سایتی واقعی را قرض می‌گیرد تا کاوشگرها آن سایت را ببینند، درحالی‌که کلاینت شما با کلید عمومی `Reality Pbk` و `Reality SID` خودش را ثابت می‌کند. اگر `pbk` هست، REALITY است — `Allow insecure` را هم تیک نزنید و SNI را از چیزی که ارائه‌دهنده تنظیم کرده عوض نکنید.

`Security` خالی یا `tls`. تنظیمات: `Allow insecure`، `Certificate`، `ALPN`، `SNI` و `Handshake Timeout`. استتار: حالت `Fragment`، `Fingerprint` مربوط به uTLS (chrome، firefox، edge، safari، ios، android، random و بیشتر)، `Cipher Suites` و `Reality Pbk` / `Reality SID`؛ کلید عمومی غیرخالی یعنی REALITY. TLS برای پروتکل‌هایی که لازمش دارند قفل روشن است.

### مالتی‌پلکس {#multiplex}

مالتی‌پلکس اتصال‌های کوچک زیاد را داخل یک اتصال بزرگ‌تر حمل می‌کند. روی شبکه‌هایی که اتصال تازه را جریمه می‌کنند می‌تواند کمک کند و وقتی یک اتصال پراتلاف همه‌چیز را معطل می‌کند آسیب می‌زند. روی `Keep default` بگذاریدش مگر ارائه‌دهنده خلافش را بگوید؛ آن‌وقت پیش‌تنظیم [Preset Settings](@/guides/settings.fa.md#preset-settings) تصمیم می‌گیرد.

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

## اگر ارائه‌دهنده چند پروتکل پیشنهاد می‌دهد {#choosing}

پنل‌ها اغلب همان سرور را در سه یا چهار پروتکل می‌دهند. لازم نیست از پیش برنده انتخاب کنید:

1. اشتراک را اضافه کنید و تست URL را روی کل گروه اجرا کنید.
2. بر اساس تأخیر مرتب کنید، بعد روی بهترین‌هایشان بررسی Exit IP و سرویس را اجرا کنید.
3. دو یا سه نوع سالم نگه دارید. وقتی پروتکلی روی شبکه‌ای فیلتر است، دیگری معمولاً رد می‌شود.
4. اگر می‌خواهید این کار خودکار شود، گروه را پشت [Auto Selector](@/guides/profiles.fa.md#auto-selector) بگذارید.

<div class="verify">

**بررسی کنید درست شد:** پروفایل تست URL را رد می‌کند، تست Exit IP کشور مورد انتظار را نشان می‌دهد و صفحه‌ای واقعی با پروفایل در حال اجرا بارگذاری می‌شود. تأخیر سبز به‌تنهایی مدرک این نیست که خروجی همان‌جایی است که فکر می‌کنید.

</div>
