+++
title = "دانلودها"
description = "RebConnect را برای Windows، Linux و macOS از کجا بگیریم."
weight = 15
toc = true
+++

نصب‌کننده و بستهٔ پرتابل هر نسخه در [GitHub Releases](https://github.com/rebeccapanel/RebConnect/releases) است. سیستم خود را انتخاب کنید و بعد [نصب](@/get_started/installation.fa.md) را بخوانید.

## کدام بسته {#which-package}

| سیستم | انتخاب |
| --- | --- |
| Windows | نصب‌کننده برای نصب عادی، یا ZIP پرتابل اگر نصب نمی‌خواهید |
| Linux | بستهٔ توزیع خودتان (deb، rpm، AUR) یا آرشیو پرتابل |
| macOS | بستهٔ برنامه؛ پیش از اولین اجرا آن را به `/Applications` ببرید |

بسته‌های پرتابل همهٔ داده را در پوشهٔ `config` کنار برنامه نگه می‌دارند و برای حمل یا حذف آسان‌اند. بسته‌های نصب‌شده داده را در پروفایل کاربر نگه می‌دارند.

## مطمئن شوید چه چیزی دانلود کرده‌اید {#verify}

RebConnect را فقط از ریپوی GitHub بالا دانلود کنید. کلاینت پروکسی همهٔ ترافیک شما را می‌بیند، پس نسخه‌ای از یک آینهٔ ناشناس خطر واقعی است، نه تشریفات. اگر سایتی نسخهٔ «پریمیوم» یا «آنلاک‌شده» پیشنهاد می‌دهد، آن RebConnect نیست.

## ساخت از سورس {#building}

RebConnect به Qt 6، CMake، Ninja و کامپایلر C++20 نیاز دارد؛ هستهٔ Go از `core/` ساخته می‌شود.

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/gcc_64
cmake --build build
```

## نسخه‌های قدیمی‌تر {#older-versions}

همهٔ نسخه‌ها در صفحهٔ Releases می‌مانند. برگشت به نسخهٔ قدیمی ممکن است، اما پایگاه دادهٔ جدیدتر شاید در ساخت قدیمی باز نشود؛ پیش از برگشت [پشتیبان](@/guides/otp_backup.fa.md#backup) بگیرید.
