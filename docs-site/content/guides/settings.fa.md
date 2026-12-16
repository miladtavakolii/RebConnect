+++
title = "تنظیمات"
description = "توضیح تک‌تک تنظیمات RebConnect: صفحهٔ Settings، تب‌های Basic Settings و تنظیمات Tun، Preset و Integration."
weight = 70
toc = true
+++

`Settings` در نوار کناری درِ ورودی است. سوییچ‌های روزمره آنجا هستند و گزینه‌های جزئی به‌صورت دیالوگ باز می‌شوند. **Ctrl+K** هر تنظیمی را با نام جستجو می‌کند و دیالوگش را با فیلد برجسته باز می‌کند که معمولاً از به‌یاد آوردن جای چیزها سریع‌تر است.

<figure class="shot">
  <img src="../../../images/screens/settings.webp" alt="صفحهٔ تنظیمات" loading="lazy">
  <figcaption>Settings: ظاهر، عمومی، شبکه، ابزارها و درباره.</figcaption>
</figure>

## صفحهٔ Settings {#settings-page}

### ظاهر {#appearance}

| گزینه | پیش‌فرض | معنی |
| --- | --- | --- |
| Theme | `Default` | تم تیرهٔ داخلی، `System`، سبک‌های Qt سکوی شما یا تم داخلی: QDarkStyle، FlatGray، LightBlue، SoftPink، BlackSoft |
| Home layout | `Cards` | فهرست گروهی `Cards` یا `Table` با مرتب‌سازی، فیلتر و ستون‌های قابل انتخاب |

### عمومی {#general-dialogs}

ردیف‌هایی که دیالوگ باز می‌کنند: `Basic Settings`، `Tun Settings`، `Preset Settings`، `Integration Settings`، `Keyboard shortcuts` (Integration Settings روی تب Shortcuts) و `OTP Manager`.

### شبکه {#network}

<figure class="shot">
  <img src="../../../images/screens/settings-network.webp" alt="سوییچ‌های شبکه در تنظیمات" loading="lazy">
  <figcaption>سوییچ‌های شبکه.</figcaption>
</figure>

| گزینه | پیش‌فرض | معنی |
| --- | --- | --- |
| Allow other devices to connect | خاموش | باز کردن ورودی پروکسی محلی به LAN شما؛ ببینید [اشتراک‌گذاری](@/guides/proxy_modes.fa.md#lan) |
| Kill switch | خاموش | مسدود کردن همهٔ ترافیک بیرون از RebConnect تا وقتی اجراست |
| Remember last profile | خاموش | اجرای دوبارهٔ آخرین پروفایل در آخرین حالتش هنگام راه‌اندازی |
| Start with system | خاموش | اجرای RebConnect هنگام ورود شما |
| Restart core | عمل | ری‌استارت هسته بدون ری‌استارت برنامه |

### ابزارها و درباره {#tools-about}

`Auto Selector Stats` تا وقتی انتخاب‌گر خودکار در حال اجراست دیده می‌شود. `Open web dashboard` وقتی پورت API مربوط به sing-box فعال باشد دیده می‌شود. `Traffic Statistics`، `Route lookup`، `Update rule-sets` (فقط وقتی پروفایلی در حال اجراست) و `Open config folder` همیشه اینجا هستند. `Check for updates` و `About` نسخه، نسخهٔ هسته‌ها و لینک‌های پروژه را نشان می‌دهند؛ `Hide window`، `Restart program` و `Quit` صفحه را تمام می‌کنند.

## Basic Settings {#basic-settings}

نه تب با فیلد جستجو در چپ. تغییرات هنگام تأیید دیالوگ اعمال می‌شوند.

### عمومی {#basic-general}

| گزینه | پیش‌فرض | معنی |
| --- | --- | --- |
| Language | `System` | English، 简体中文، فارسی، Русский، العربية؛ بعد از ری‌استارت اعمال می‌شود |
| Hide main window at startup | خاموش | شروع در سینی سیستم |
| Disable tray | خاموش | بستن پنجره به‌جای پنهان شدن در سینی، خروج می‌کند |
| Skip confirmation when deleting profiles | خاموش | حذف بدون پرسش |
| Allow updating to beta versions | خاموش | گنجاندن پیش‌انتشارها در بررسی به‌روزرسانی |
| Send RebConnect's own requests through the proxy | خاموش | دریافت اشتراک و به‌روزرسانی از پروفایل در حال اجرا می‌گذرد |
| Ignore TLS errors in RebConnect's own requests | خاموش | برای چیدمان گواهی خراب؛ ایمنی را ضعیف می‌کند |
| Register throne:// links at startup | وابسته به نصب | مدیریت لینک‌های عمیق `throne://` با دکمه‌های Install/Uninstall |
| Register config files at startup | خاموش | باز کردن فایل کانفیگ JSON/YAML با RebConnect |

### ظاهر {#basic-appearance}

تم دوباره، با پیش‌نمایش زنده. `Enable custom icons` آیکون‌های سینی/وضعیت را با فایل‌های PNG مربعی خودتان برای حالت‌های خاموش، پروکسی، متصل و Tun جایگزین می‌کند. `Follow status icon in taskbar` وضعیت را آنجا هم نشان می‌دهد. `Animations` انیمیشن رابط را جابه‌جا می‌کند. `Font` و `Font Size` فونت رابط را تنظیم می‌کنند. `Show profile security` جزئیات انتقال و TLS را به ستون Type اضافه می‌کند. `Table style` میان برجسته‌سازی ردیف `Classic` و `Refined` انتخاب می‌کند.

### اتصال {#connection}

| گزینه | پیش‌فرض | معنی |
| --- | --- | --- |
| Listen Address | `127.0.0.1` | ورودی مخلوط محلی کجا گوش دهد |
| Listen Port | `2080` | SOCKS و HTTP روی یک پورت |
| Random port | خاموش | هر اجرا پورت آزادی انتخاب شود |
| Proxy Format | `{ip}:{port}` | آدرس برای برنامه‌های دیگر چطور کپی شود (Windows) |
| Disable mixed inbound | خاموش | اصلاً پورت پروکسی محلی نباشد |
| Custom Inbound | خالی | ورودی‌های اضافی sing-box به‌صورت JSON |
| Restart proxy when the system proxy is turned off | خاموش | وقتی System Proxy خاموش شد هسته ری‌استارت شود |
| Enable authorization | خاموش | روی ورودی نام کاربری و رمز لازم باشد |
| Inbound Username / Password | خالی | اطلاعات ورود بالا |
| DNS server Listen Port | `5533` | پورت سرور DNS داخلی |
| Allow other devices to use this DNS server | خاموش | اشتراک آن سرور DNS با LAN شما |

### تست {#testing}

| گزینه | پیش‌فرض | معنی |
| --- | --- | --- |
| Latency Test URL | `http://cp.cloudflare.com/` | آدرسی که تست URL از هر پروفایل درخواست می‌کند |
| Concurrency | `10` | پروفایل‌های هم‌زمان تست‌شده |
| Timeout | `5000` میلی‌ثانیه | سقف هر درخواست |
| Direct Test URL | خالی | آدرس اختیاری بیرون از پروکسی برای تشخیص شبکهٔ محلی مرده |
| Speed test mode | دانلود + آپلود | یا فقط دانلود، فقط آپلود، دانلود ساده |
| Speed test Timeout | `5000` میلی‌ثانیه | برای هر جهت |
| Simple Download URL | `http://cachefly.cachefly.net/5mb.test` | فایل حالت دانلود ساده |
| Look up exit country | روشن | حل آی‌پی خروجی به کشور بعد از تست‌ها |
| Lookup service | `Automatic` | یا ip-api.com، ipwho.is، ipinfo.io، ipapi.co، IP2Location.io، FreeIPAPI، Cloudflare |
| فهرست Service Check | همه روشن | بررسی سرویس چه سرویس‌هایی را پوشش دهد |

### اشتراک‌ها {#basic-subscriptions}

زمان‌بندی به‌روزرسانی خودکار، پاک کردن پیش از به‌روزرسانی، پنجرهٔ تغییرات، توقف پروفایل فعال، User Agent، نسخه‌های TLS و HTTP، ارسال HWID و پارامترهای سفارشی سیستم. همه در [اشتراک‌ها](@/guides/subscriptions.fa.md#auto-update) توضیح داده شده‌اند.

### هسته {#core}

| گزینه | پیش‌فرض | معنی |
| --- | --- | --- |
| Enable connection statistics | روشن | صفحهٔ Connections را تغذیه می‌کند |
| Disable traffic statistics | خاموش | توقف ثبت تاریخچهٔ ترافیک |
| NTP Settings | خاموش | همگام‌سازی ساعت از هسته: سرور، پورت، بازه، خروجی مستقیم یا پروکسی. وقتی ساعت اشتباه TLS را خراب می‌کند کمک می‌کند |
| Xray VLESS Preference | XHTTP And Reality | کدام لینک VLESS در ویرایشگر Xray باز شود: XHTTP Only، XHTTP And Reality، All VLESS |
| GeoIP / GeoSite Asset URL | Loyalsoldier | دادهٔ جغرافیایی Xray از کجا دانلود شود؛ ارائه‌دهنده‌های ایران، روسیه و بالادست پیشنهاد می‌شوند |

### لاگ‌ها {#basic-logs}

`Max log lines` (پیش‌فرض 500)، فونت و اندازهٔ لاگ، سطح لاگ sing-box (پیش‌فرض `info`، از `trace` تا `panic`)، سطح لاگ Xray (پیش‌فرض `warning`) و `Hide lines matching`، الگویی برای خط‌هایی که هرگز نمی‌خواهید ببینید.

### امنیت {#security}

| گزینه | پیش‌فرض | معنی |
| --- | --- | --- |
| Kill switch | خاموش | همان سوییچ Settings ← Network |
| Use Mozilla certificate store | خاموش | اعتبارسنجی TLS با انبار ریشهٔ Mozilla |
| Trust system certificates in Xray | خاموش | Xray از انبار گواهی سیستم‌عامل استفاده کند |
| Skip TLS certificate authentication by default | خاموش | پروفایل‌های تازه TLS ناامن را اجازه دهند؛ راحت و ناامن |
| TLS engine | `Go` | یا موتور سیستم هر جا موجود باشد |
| Disable privilege request | خاموش | هرگز دسترسی ادمین/root نپرس |
| Always start as standard user | خاموش | فقط Windows |

### پشتیبان و عیب‌یابی {#backup-diagnostics}

پشتیبان، بازیابی و WebDAV در [OTP و پشتیبان‌گیری](@/guides/otp_backup.fa.md#backup) پوشش داده شده‌اند. `Diagnostics` می‌تواند پروفایل عملکرد هستهٔ در حال اجرا را ثبت کند و `Save logs` لاگ نشست، از جمله خروجی هسته، را برای گزارش باگ در فایل می‌نویسد.

## Tun Settings {#tun-settings}

| گزینه | پیش‌فرض | معنی |
| --- | --- | --- |
| MTU | `1500` | اندازهٔ بستهٔ آداپتور، 1000 تا 10000؛ 9000 برای شبکه‌های جامبو |
| Enable IPv6 | خاموش | افزودن آدرس IPv6 به آداپتور |
| Strict route | روشن برای Windows 10+، خاموش جاهای دیگر | اجبار همهٔ ترافیک به آداپتور در سطح سیستم‌عامل |
| Enable Tun routing | خاموش | حذف آدرس‌های مستقیم و rule-setها در مسیریابی سیستم‌عامل هم؛ rule-set بزرگ هزینهٔ پردازنده دارد |
| Auto redirect | روشن، فقط Linux | مسیریابی سریع‌تر nftables؛ ماشین نمی‌تواند دروازه باشد |
| L3 bridge bypass | خاموش | ارسال مستقیم UDP و ICMP دورزده‌شده با حفظ NAT برای بازی‌ها |
| IPv4 / IPv6 CIDR | `172.19.0.1/24`، `fdfe:dcba:9876::1/96` | آدرس‌های آداپتور با دکمهٔ برگرداندن پیش‌فرض |
| Private Range Bypass | روشن | محدوده‌های خصوصی و لینک‌محلی کلاً از هسته می‌گذرند؛ فهرست قابل ویرایش |
| Restart core | عمل | توقف پروفایل و ری‌استارت هسته، مثلاً وقتی Tun اجرا نمی‌شود |

## Preset Settings {#preset-settings}

پیش‌تنظیم‌ها فیلدهای پروفایل مانده روی `Keep default` یا خالی را پر می‌کنند. مقداری که در پروفایل تایپ شده همیشه برنده است.

- **Multiplex**: پروتکل sing-box (پیش‌فرض `smux`، `yamux`، `h2mux`)، حالت، بیشینهٔ جریان/اتصال، کمینهٔ جریان، پدینگ، TCP Brutal با نرخ آپلود/دانلود و اینکه مالتی‌پلکس پیش‌فرض روشن باشد یا نه. هم‌زمانی Xray، بیشینهٔ اتصال، هم‌زمانی XUDP، مدیریت UDP/443 و پیش‌فرض روشن.
- **TLS**: پیاده‌سازی و زمان‌بندی تکه‌تکه کردن، TLS Tricks (SNI با حروف مخلوط)، اثر انگشت پیش‌فرض uTLS و جعل SNI با روش، هر کدام با سوییچ پیش‌فرض روشن.
- **HTTP/2 & QUIC**: تایم‌اوت بی‌کاری، زنده نگه داشتن، پنجرهٔ دریافت جریان و اتصال، بیشینهٔ جریان هم‌زمان، اندازهٔ بستهٔ آغازین QUIC و کشف MTU مسیر. خالی پیش‌فرض هسته را نگه می‌دارد. مقادیر HTTP/2 برای Hysteria و TUIC هم اعمال می‌شوند.

## Integration Settings {#integration-settings}

چهار تب: `Global Hotkeys` و `Shortcuts` در [شورتکات‌ها و پالت فرمان](@/guides/shortcuts.fa.md) پوشش داده شده‌اند.

**RebConnect API** کنترل راه‌دور برای اسکریپت‌ها را آشکار می‌کند: فعالش کنید، گوش دادن فقط این رایانه یا شبکهٔ محلی، پورت (پیش‌فرض 9095)، آدرس‌های مجاز، اینکه مشتری‌های LAN بتوانند مدیریت کنند و کلید دسترسی با نمایش/کپی/ساخت دوباره. `Copy for scripts` خط‌های آمادهٔ محیط را کپی می‌کند. سمت بدون رابط در [بدون رابط، API و رابط وب](@/reference/headless.fa.md) مستند شده است.

**Core APIs** واسط Clash (آدرس، پورت، راز) و API مربوط به sing-box با داشبورد وبش (پورت لوپ‌بک و راز ساخته‌شده) را فعال می‌کند. پورت خالی یعنی خاموش. پورت‌ها نباید با هم، ورودی مخلوط یا سرور DNS برخورد کنند؛ دیالوگ بررسی می‌کند.
