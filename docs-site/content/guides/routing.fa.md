+++
title = "مسیریابی"
description = "پروفایل‌های مسیریابی، پروفایل آمادهٔ کشورها، عبور ترافیک از کانفیگ دوم، مسدودسازی تبلیغات و خروجی WARP."
weight = 40
toc = true
+++

**پروفایل مسیریابی** تعیین می‌کند کدام ترافیک از پروکسی بگذرد، کدام مستقیم برود و کدام مسدود شود. در نوار کناری `Routing` را باز کنید. پروفایل فعال از کارت اتصال Home هم عوض می‌شود و هر گروه می‌تواند پروفایل مسیریابی خودش را داشته باشد که برای کانفیگ‌هایش جای سراسری را می‌گیرد.

<figure class="shot">
  <img src="../../../images/screens/routing.webp" alt="صفحهٔ مسیریابی" loading="lazy">
  <figcaption>Routing: پروفایل‌ها، دانلود آماده، قانون‌های کانفیگ دوم، گزینه‌ها و خروجی.</figcaption>
</figure>

## پنج خروجی، به زبان ساده {#five-exits}

هر اتصالی که وارد RebConnect شود دقیقاً از یک خروجی بیرون می‌رود. قانون‌ها از بالا به پایین بررسی می‌شوند و اولین قانونی که جور شود خروجی را انتخاب می‌کند. اگر هیچ قانونی جور نشد، **Final Exit** پروفایل اعمال می‌شود؛ پیش‌فرض `Proxy` است مگر عوضش کنید.

| خروجی | چه اتفاقی می‌افتد | کاربرد معمول |
| --- | --- | --- |
| **Proxy** | از کانفیگی که انتخاب کرده‌اید بیرون می‌رود | سایت‌های خارجی یا سانسورشده |
| **کانفیگ دوم** | از کانفیگ مشخص دیگری که در قانون نام برده‌اید بیرون می‌رود | یک برنامه یا سایت کشور دیگری می‌خواهد |
| **Direct** | از شبکهٔ خودتان، بدون پروکسی | سایت‌های داخلی، بانک، سرویس‌های محلی |
| **WARP** | از کانفیگ انتخاب‌شده و بعد از Cloudflare WARP بیرون می‌رود | سایت‌هایی که آدرس سرورتان را دوست ندارند |
| **Block** | اتصال رد می‌شود | تبلیغات، ردیاب‌ها، هر چیز ناخواسته |

### سه درخواست، سه سفر {#journeys}

<div class="example">

**سایت بانک داخلی** با پروفایل آمادهٔ ایران فعال: درخواست وارد RebConnect می‌شود، قانون rule-set با دامنهٔ داخلی جور می‌شود، خروجی **Direct**. بانک آدرس واقعی شما را می‌بیند، همان که می‌خواهد، و اتصال به سرعت خط خودتان است.

**سایت ویدیو** با همان پروفایل: هیچ قانون داخلی جور نمی‌شود، پس Final Exit اعمال می‌شود، خروجی **Proxy**. سایت کشور خروجی کانفیگ شما را می‌بیند.

**دامنهٔ تبلیغاتی** با `Block ads` روشن: rule-set تبلیغات پیش از قانون‌های دیگر جور می‌شود، خروجی **Block**. درخواست اصلاً از رایانه بیرون نمی‌رود و تبلیغ بار نمی‌شود.

</div>

شبیه‌ساز پایین می‌گذارد این مدل را با قانون‌های نمونه امتحان کنید، پیش از دست زدن به پروفایل واقعی‌تان.

## پروفایل‌ها {#profiles}

روی پروفایل بزنید تا فعال شود. مداد قانون‌هایش را ویرایش می‌کند؛ `More` تکثیر، کپی لینک اشتراکی `rebconnect://route/…` یا حذف می‌کند. دست‌کم یک پروفایل مسیریابی باید وجود داشته باشد. پروفایل **Default** آماده هیچ قانونی ندارد و همه‌چیز را از پروکسی می‌فرستد.

<figure class="shot">
  <img src="../../../images/screens/routing-annotated.webp" alt="صفحهٔ مسیریابی با شماره‌گذاری" loading="lazy">
  <figcaption>صفحهٔ مسیریابی با شماره‌گذاری</figcaption>
</figure>

1. **Profiles**: پروفایل‌های مسیریابی با تعداد قانون‌ها؛ تیک‌خورده **Active** است و مداد ویرایشش می‌کند.
2. **Download a ready-made profile**: پروفایل‌های آمادهٔ چین، ایران و روسیه که برایتان گرفته می‌شوند.
3. **Through other configs**: قانون‌هایی که یک سایت یا برنامه را از کانفیگ دوم می‌فرستند، بالای ردیف افزودن فهرست می‌شوند.
4. **Options**: ‏**Block ads** و **Toggle WARP** و **Route lookup** و تنظیمات DNS و WARP و فهرست‌های IP.
`New` پروفایل را چهار جور می‌سازد:

| نوع | چیست |
| --- | --- |
| Rule list | ویرایشگر ساخت‌یافته: فهرست‌های سریع، قانون‌ها، اندپوینت‌ها و DNS |
| Raw JSON | شیء `route` دست‌نویس sing-box |
| From URL (remote) | قانون‌هایی که از آدرس گرفته و طبق زمان‌بندی تازه می‌شوند |
| Import from clipboard | پروفایل مسیریابی اشتراکی از کلیپ‌بورد، با تأیید پیش از ورود |

<figure class="shot">
  <img src="../../../images/screens/routing-profiles.webp" alt="فهرست پروفایل‌های مسیریابی با پروفایل فعال مشخص‌شده" loading="lazy">
  <figcaption>فهرست پروفایل‌ها. تیک و نشان Active پروفایل در حال استفاده را مشخص می‌کنند.</figcaption>
</figure>

## پروفایل‌های آماده {#ready-made}

`Download a ready-made profile` گزینه‌های **Iran**، **China** و **Russia** را پیشنهاد می‌دهد. هر کدام پروفایل راه‌دور نگه‌داری‌شده‌ای دانلود می‌کند که rule-setهایش سایت‌ها و آدرس‌های داخلی را مستقیم می‌فرستند و ترافیک سانسورشده و خارجی از پروکسی می‌رود. ورود را تأیید می‌کنید، به‌روزرسانی خودکار پیش‌فرض روشن است و پروفایل بعد مثل هر پروفایل راه‌دوری خودش تازه می‌شود.

برای بیشتر آدم‌ها این سریع‌ترین چیدمان درست است: پروفایل کشورتان را دانلود کنید، فعالش کنید و وصل شوید.

### قدم‌به‌قدم: پروفایل ایران {#iran-walkthrough}

1. `Routing` را باز و `Download a ready-made profile` را پیدا کنید.
2. **Iran** را انتخاب و ورود را تأیید کنید. پروفایل مسیریابی راه‌دور تازه‌ای در فهرست ظاهر می‌شود و به‌روزرسانی خودکارش روشن است.
3. روی پروفایل ایران بزنید تا فعال شود. نشان `Active` روی آن می‌نشیند.
4. به `Home` بروید، کانفیگی اجرا و `System Proxy` یا `Tun Mode` را روشن کنید.
5. یک سایت داخلی و یک سایت خارجی باز کنید. داخلی باید مستقیم و سریع بار شود؛ خارجی از کانفیگ شما.

لازم نیست قانون‌هایش را بخوانید تا استفاده‌اش کنید. اگر سایتی راه اشتباه رفت، قانون خودتان را برایش اضافه کنید؛ قانون‌های شما هنگام به‌روزرسانی پروفایل راه‌دور می‌مانند. برای بررسی دامنهٔ مشخص پیش از اتصال، [Route lookup](#route-lookup) را ببینید.

<div class="mistakes">

**«پروفایل را دانلود کردم ولی چیزی عوض نشد.»** دانلود کردن فعال کردن نیست: روی پروفایل بزنید تا نشان `Active` رویش باشد و مطمئن شوید کانفیگی واقعاً در حال اجراست.

**«سایت داخلی کند است یا کشور اشتباه نشان می‌دهد.»** شاید از پروکسی می‌رود. در Route lookup تستش کنید؛ اگر با قانون مستقیم جور نمی‌شود، در ویرایشگر پروفایل به Direct list خودتان اضافه‌اش کنید.

</div>

## از کانفیگ‌های دیگر {#second-config}

`Send traffic through another config` قانونی به پروفایل فعال اضافه می‌کند: انتخاب کنید چه چیزی جور شود، مقدار را تایپ کنید و کانفیگ را انتخاب کنید. بقیه همچنان از کانفیگ انتخاب‌شده می‌روند. هر دو کانفیگ در یک هسته اجرا می‌شوند و اتصال دومی برای مدیریت نیست.

<figure class="shot">
  <img src="../../../images/screens/through-other.webp" alt="ارسال ترافیک از کانفیگ دیگر" loading="lazy">
  <figcaption>«Send traffic through another config»: انتخاب کنید چه چیزی جور شود، مقدارش چیست و از کدام کانفیگ برود.</figcaption>
</figure>

1. **Send traffic through another config**: ‏**Match** مشخص می‌کند چه چیزی جور شود (دامنه، دامنهٔ دقیق، کلیدواژه، IP یا برنامه)، **Value** سایت یا برنامه است و **Config** کانفیگ دومی است که استفاده می‌شود؛ **OK** قانون را اضافه می‌کند.
| جور شدن | مقدار نمونه |
| --- | --- |
| Domain and its sub-domains | `example.com` |
| Exact domain | `api.example.com` |
| Domain contains | `video` |
| IP address or range | `203.0.113.0/24` |
| App name | `telegram.exe` |

قانون‌های موجود کانفیگ دوم بالای دکمه با عمل حذف فهرست شده‌اند. ویرایشگر کامل قانون همین را به‌علاوهٔ پورت، برنامه، rule-set و بیشتر پیشنهاد می‌دهد؛ ببینید [قانون‌های مسیریابی](@/guides/routing_rules.fa.md).

### قدم‌به‌قدم: تلگرام از کانفیگ دوم {#second-walkthrough}

فرض کنید کانفیگ اصلی‌تان از یک کشور بیرون می‌رود ولی می‌خواهید تلگرام از کانفیگ دیگری برود؛ شاید برای پیام‌رسانی سریع‌تر یا پایدارتر.

1. مطمئن شوید هر دو کانفیگ در گروه‌هایتان هستند. دومی لازم نیست جدا اجرا شود؛ وقتی قانونی به آن اشاره کند RebConnect در همان هسته اجرایش می‌کند.
2. `Routing` را باز و پروفایلی را که استفاده می‌کنید فعال کنید.
3. `Send traffic through another config` را انتخاب کنید.
4. جور شدن را **App name** و مقدار را `telegram.exe` بگذارید (نام واقعی برنامه در سیستم‌تان).
5. کانفیگ دوم را انتخاب و تأیید کنید. قانون تازه در فهرست بالای دکمه ظاهر می‌شود.
6. مثل همیشه وصل شوید. ترافیک تلگرام حالا از کانفیگ دوم بیرون می‌رود؛ مرورگر و بقیه همچنان از کانفیگ انتخاب‌شده می‌روند.

همین الگو برای سایت هم کار می‌کند: **Domain and its sub-domains**، مقدار `example.com`، کانفیگ را انتخاب کنید؛ فقط همان سایت خروجی عوض می‌کند.

<div class="verify">

**بررسی کنید درست شد:** وقتی تلگرام فعال است [اتصال‌ها](@/guides/connections_logs.fa.md#connections) را باز کنید. ردیف‌هایش کانفیگ دوم را خروجی نشان می‌دهند و ردیف‌های مرورگر پروفایل انتخاب‌شده را.

</div>

{{ alert_warning() }}
قانون به پروفایل مشخصی اشاره می‌کند. اگر آن پروفایل را حذف کنید، قانون کانفیگ را خراب می‌کند تا وقتی حذف یا به هدف دیگری وصلش کنید. RebConnect وقتی کانفیگ در حال اجرا به پروفایل گمشده ارجاع دهد هشدار می‌دهد.
{% end %}

قانون از این راه به پروفایل قفل‌شده، JSON خام، راه‌دور با به‌روزرسانی خودکار یا متعلق به اشتراک اضافه نمی‌شود و هنگام باز بودن ویرایشگر هم نمی‌شود؛ برنامه دلیل را می‌گوید.

## امتحان کنید: این کجا می‌رود؟ {#simulator}

مقصد نمونه و پروفایل مسیریابی نمونه انتخاب کنید. این تصویرسازی با قانون‌های نمونه است؛ برای پروفایل واقعی خودتان از `Route lookup` برنامه استفاده کنید.

<div class="sim" id="routeSim">
<div class="sim-controls"><label>مقصد</label><button type="button" data-dest="example.ir" aria-pressed="true">example.ir</button><button type="button" data-dest="youtube.com" aria-pressed="false">youtube.com</button><button type="button" data-dest="telegram.exe" aria-pressed="false">telegram.exe</button><button type="button" data-dest="ads.example.com" aria-pressed="false">ads.example.com</button><button type="button" data-dest="192.168.1.1" aria-pressed="false">192.168.1.1</button></div>
<div class="sim-controls"><label for="simProfile">پروفایل مسیریابی</label><select id="simProfile"><option value="default">Default (همه‌چیز پروکسی)</option><option value="iran">سبک آمادهٔ ایران</option><option value="second">کانفیگ دوم برای تلگرام</option><option value="warp">مسدودسازی تبلیغات + خروجی WARP</option></select></div>
<div class="sim-line"></div>
<div class="sim-exits"><div class="sim-exit exit-proxy" data-exit="proxy"><span class="exit-dot exit-proxy"></span>پروکسی</div><div class="sim-exit exit-second" data-exit="second"><span class="exit-dot exit-second"></span>کانفیگ دوم</div><div class="sim-exit exit-direct" data-exit="direct"><span class="exit-dot exit-direct"></span>مستقیم</div><div class="sim-exit exit-warp" data-exit="warp"><span class="exit-dot exit-warp"></span>WARP</div><div class="sim-exit exit-block" data-exit="block"><span class="exit-dot exit-block"></span>مسدود</div></div>
<p class="sim-result" id="simResult"></p>
<p class="sim-note">فقط قانون نمونه است. پروفایل، ترتیب قانون و Final Exit شما واقعاً تعیین می‌کنند.</p>
</div>
<script>
(function(){var dest="example.ir";var rules={default:{},iran:{"example.ir":["direct","با rule-set ایران جور شد: سایت‌های داخلی مستقیم می‌روند."]},second:{"telegram.exe":["second","با قانون برنامه جور شد: تلگرام از کانفیگ دوم می‌رود."]},warp:{"ads.example.com":["block","پیش از قانون‌های دیگر با Block ads جور شد."]}};function run(){var p=document.getElementById("simProfile").value;var r=(rules[p]||{})[dest];var exit=r?r[0]:(p==="warp"?"warp":"proxy");var why=r?r[1]:(p==="warp"?"هیچ قانونی جور نشد، پس Final Exit اعمال می‌شود: پروکسی و بعد خروج از WARP.":"هیچ قانونی جور نشد، پس Final Exit اعمال می‌شود: پروکسی.");document.querySelectorAll("#routeSim .sim-exit").forEach(function(e){e.classList.toggle("on",e.dataset.exit===exit)});document.getElementById("simResult").textContent=dest+" ← "+why}document.querySelectorAll("#routeSim [data-dest]").forEach(function(b){b.addEventListener("click",function(){dest=b.dataset.dest;document.querySelectorAll("#routeSim [data-dest]").forEach(function(x){x.setAttribute("aria-pressed",x===b?"true":"false")});run()})});document.getElementById("simProfile").addEventListener("change",run);run()})();
</script>

## Route lookup: پیش از اتصال بپرسید {#route-lookup}

`Route lookup` برای یک مقصد جواب می‌دهد «این کجا می‌رود؟»، بدون اتصال. سریع‌ترین راه فهمیدن و اشکال‌زدایی پروفایل مسیریابی است.

<figure class="shot">
  <img src="../../../images/screens/route-lookup.webp" alt="Route Lookup" loading="lazy">
  <figcaption>در Route Lookup یک برنامه، دامنه یا IP وارد کنید و Test را بزنید تا ببینید با کدام قانون جور می‌شود.</figcaption>
</figure>

1. **Routing profile**: پروفایلی که قانون‌هایش تست می‌شوند.
2. **ورودی تست**: ‏**Process** و **Domain** و **IP address** و **Port** و **Network** و **Sniffed protocol** — هرچه می‌دانید پر کنید.
3. **Test**: جست‌وجو را بدون وصل‌شدن اجرا می‌کند.
4. **جدول نتیجه**: **Rule** جورشده، **Action** آن و **Details**.
### قدم‌به‌قدم {#route-lookup-walkthrough}

1. `Routing` ← `Route lookup` را باز کنید. وقتی پروفایلی در حال اجراست کانفیگ زنده را تست می‌کند و می‌گوید؛ وگرنه پروفایل مسیریابی مورد تست را انتخاب می‌کنید.
2. دامنه‌ای تایپ کنید، مثلاً سایت داخلی‌ای که انتظار دارید مستقیم برود. برای وب‌سایت معمولی پورت `443` و شبکهٔ TCP را بگذارید.
3. `Test` را بزنید. نتیجه قانون جورشده و خروجی را نام می‌برد، یا می‌گوید هیچ قانونی جور نشد و Final Exit اعمال می‌شود.
4. همین را با دامنهٔ خارجی و بعد با نام برنامه‌ای مثل `telegram.exe` امتحان کنید.

<div class="example">

**خواندن نتیجه:** «قانون جورشده ← Direct» یعنی قانونی تصمیم گرفته است. «هیچ قانونی جور نشد، Final Exit: Proxy» یعنی هیچ چیز در پروفایل آن مقصد را نگرفته و پیش‌فرض برده‌اش. اگر جواب غافلگیرتان کرد، احتمالاً قانون زودتری اول جور می‌شود؛ قانون‌ها از بالا به پایین ارزیابی می‌شوند و اولین جورشده برنده است.

</div>

## گزینه‌ها {#options}

<figure class="shot">
  <img src="../../../images/screens/routing-options.webp" alt="گزینه‌های مسیریابی: Block ads، Toggle WARP، Route lookup، Update rule-sets و DNS, WARP and IP lists" loading="lazy">
  <figcaption>گزینه‌ها و انتخاب خروجی.</figcaption>
</figure>

| گزینه | معنی |
| --- | --- |
| Block ads | رد کردن اتصال‌های جور با rule-set نگه‌داری‌شدهٔ تبلیغات و ردیاب، پیش از قانون‌های دیگر شما |
| Toggle WARP | همان Exit through ← Cloudflare WARP پایین |
| Route lookup | تست اینکه دامنه، IP یا برنامه با کدام قانون جور می‌شود، بدون اتصال |
| Update rule-sets | تازه‌سازی rule-setهای راه‌دور در هستهٔ در حال اجرا؛ فقط وقتی پروفایلی در حال اجراست |
| DNS, WARP and IP lists | باز کردن Routing Settings: DNS سراسری، هویت WARP و فهرست‌های IP |

### Block ads {#block-ads}

`Block ads` را روشن کنید تا اتصال‌های جور با rule-set نگه‌داری‌شدهٔ تبلیغات و ردیاب، پیش از اجرای قانون‌های دیگرتان رد شوند. صفحه‌ها بدون اینکه آن درخواست‌ها اصلاً از رایانه بیرون بروند بار می‌شوند. این rule-set است نه جادو: دامنهٔ تبلیغاتی تازه‌ای که در فهرست نیست همچنان بار می‌شود، و اگر سایتی چون چیزی که لازم دارد در فهرست است خراب شد، `Block ads` را خاموش کنید تا مطمئن شوید علتش همین است، بعد تصمیم بگیرید.

## خروج از {#exit}

| انتخاب | معنی |
| --- | --- |
| Selected profile | ترافیک پروکسی‌شده از کانفیگی که اجرا کرده‌اید خارج می‌شود. پیش‌فرض |
| Cloudflare WARP | ترافیک از کانفیگ انتخاب‌شده می‌گذرد و بعد از WARP بیرون می‌رود تا سایت‌ها آدرس Cloudflare ببینند |

WARP اول هویت ساخته‌شده می‌خواهد: `DNS, WARP and IP lists` ← `Exit` ← `Generate WARP config`. حالت‌ها، یافتن اندپوینت و فیلدهای پیشرفته در [DNS، WARP و فهرست‌های IP](@/guides/dns_warp.fa.md#warp) هستند.

توجه کنید WARP اینجا چیست: یک پرش اضافه *بعد از* کانفیگ انتخاب‌شده‌تان، نه جایگزین آن و نه سرور رایگان مستقل. کانفیگ شما همچنان ترافیک را می‌برد؛ Cloudflare فقط قدم آخری است که سایت‌ها می‌بینند.

قانون‌ها می‌توانند **Bypass WARP** هم باشند: مثل پروکسی، اما وقتی WARP روشن است از آن می‌گذرند؛ برای سایت‌هایی که آدرس Cloudflare را دوست ندارند.

## مسیریابی هر گروه {#per-group}

در ویرایشگر گروه، `Routing Profile` برای هر کانفیگ آن گروه جای پروفایل سراسری را می‌گیرد. وقتی یک اشتراک قانون‌های متفاوتی می‌خواهد استفاده کنید، یا بگذارید اشتراک با `Use the subscription's routing profile` مسیریابی خودش را بیاورد؛ ببینید [اشتراک‌ها](@/guides/subscriptions.fa.md#subscription-routing).

## بررسی کنید درست شد {#check-it-worked}

<div class="verify">

**بررسی کنید درست شد:** Route lookup برای دامنهٔ داخلی و خارجی با قصد شما موافق است و بعد Connections همان قانون و خروجی را برای ترافیک زنده نشان می‌دهد. جستجوی درست اما زندهٔ اشتباه یعنی پروفایل گروه یا قانون زودتری برنده می‌شود.

</div>
