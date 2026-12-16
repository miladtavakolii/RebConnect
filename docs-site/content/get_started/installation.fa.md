+++
title = "نصب"
description = "نصب RebConnect روی Windows، Linux و macOS."
weight = 10
toc = true
+++

فایل‌ها را از [دانلودها](@/get_started/downloads.fa.md) بگیرید.

## Windows {#windows}

نصب‌کننده را اجرا کنید، یا بستهٔ پرتابل را هر جا که خواستید باز کنید و `RebConnect.exe` را اجرا کنید. حالت Tun و کیل‌سوییچ به دسترسی ادمین نیاز دارند و RebConnect بار اول که از آن‌ها استفاده کنید همین را می‌پرسد.

## Linux {#linux}

بستهٔ مناسب توزیع خود را نصب کنید، یا آرشیو پرتابل را باز کنید و فایل `RebConnect` را اجرا کنید. حالت Tun و کیل‌سوییچ لازم دارند هسته با دسترسی root اجرا شود و RebConnect برای تنظیم آن اجازه می‌خواهد.

## macOS {#macos}

اپل برنامه‌های بدون گواهی امضاشده را مسدود می‌کند، پس یک بار پرچم قرنطینه را بردارید:

```text
xattr -d com.apple.quarantine /path/to/RebConnect.app
```

پیش از اولین اجرا برنامه را به `/Applications` ببرید. ارتقای دسترسی داخلی `Terminal` را باز می‌کند تا هسته setuid-root شود و تا وقتی برنامه در `Downloads` است ممکن است شکست بخورد.

## به‌روزرسانی {#updates}

`Settings` ← `About` ← `Check for updates` آخرین نسخهٔ RebConnect را بررسی می‌کند.
