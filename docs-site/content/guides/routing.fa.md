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

## پروفایل‌ها {#profiles}

روی پروفایل بزنید تا فعال شود. مداد قانون‌هایش را ویرایش می‌کند؛ `More` تکثیر، کپی لینک اشتراکی `throne://route/…` یا حذف می‌کند. دست‌کم یک پروفایل مسیریابی باید وجود داشته باشد. پروفایل **Default** آماده هیچ قانونی ندارد و همه‌چیز را از پروکسی می‌فرستد.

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

## از کانفیگ‌های دیگر {#second-config}

`Send traffic through another config` قانونی به پروفایل فعال اضافه می‌کند: انتخاب کنید چه چیزی جور شود، مقدار را تایپ کنید و کانفیگ را انتخاب کنید. بقیه همچنان از کانفیگ انتخاب‌شده می‌روند. هر دو کانفیگ در یک هسته اجرا می‌شوند و اتصال دومی برای مدیریت نیست.

| جور شدن | مقدار نمونه |
| --- | --- |
| Domain and its sub-domains | `example.com` |
| Exact domain | `api.example.com` |
| Domain contains | `video` |
| IP address or range | `203.0.113.0/24` |
| App name | `telegram.exe` |

قانون‌های موجود کانفیگ دوم بالای دکمه با عمل حذف فهرست شده‌اند. ویرایشگر کامل قانون همین را به‌علاوهٔ پورت، برنامه، rule-set و بیشتر پیشنهاد می‌دهد؛ ببینید [قانون‌های مسیریابی](@/guides/routing_rules.fa.md).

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

## خروج از {#exit}

| انتخاب | معنی |
| --- | --- |
| Selected profile | ترافیک پروکسی‌شده از کانفیگی که اجرا کرده‌اید خارج می‌شود. پیش‌فرض |
| Cloudflare WARP | ترافیک از کانفیگ انتخاب‌شده می‌گذرد و بعد از WARP بیرون می‌رود تا سایت‌ها آدرس Cloudflare ببینند |

WARP اول هویت ساخته‌شده می‌خواهد: `DNS, WARP and IP lists` ← `Exit` ← `Generate WARP config`. حالت‌ها، یافتن اندپوینت و فیلدهای پیشرفته در [DNS، WARP و فهرست‌های IP](@/guides/dns_warp.fa.md#warp) هستند.

قانون‌ها می‌توانند **Bypass WARP** هم باشند: مثل پروکسی، اما وقتی WARP روشن است از آن می‌گذرند؛ برای سایت‌هایی که آدرس Cloudflare را دوست ندارند.

## مسیریابی هر گروه {#per-group}

در ویرایشگر گروه، `Routing Profile` برای هر کانفیگ آن گروه جای پروفایل سراسری را می‌گیرد. وقتی یک اشتراک قانون‌های متفاوتی می‌خواهد استفاده کنید، یا بگذارید اشتراک با `Use the subscription's routing profile` مسیریابی خودش را بیاورد؛ ببینید [اشتراک‌ها](@/guides/subscriptions.fa.md#subscription-routing).

## بررسی کنید درست شد {#check-it-worked}

<div class="verify"><p><b>بررسی کنید درست شد:</b> Route lookup برای دامنهٔ داخلی و خارجی با قصد شما موافق است و بعد Connections همان قانون و خروجی را برای ترافیک زنده نشان می‌دهد. جستجوی درست اما زندهٔ اشتباه یعنی پروفایل گروه یا قانون زودتری برنده می‌شود.</p></div>
