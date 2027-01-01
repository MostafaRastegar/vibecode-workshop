# Trellite — مدیریت وظایف (Qt 6 / C++)

اپلیکیشن کانبان سه‌ستونه با Qt Widgets و ظاهر پاستلی: افزودن، جابه‌جایی با Drag & Drop، انجام‌شده، حذف با بازگردانی، جستجو، فیلتر اولویت و ذخیره‌سازی JSON.

> قرارداد معماری و قواعد توسعه (برای توسعه‌دهنده و AI Agent): [`ARCHITECTURE.md`](ARCHITECTURE.md) — خلاصه شروع سریع: [`AGENTS.md`](AGENTS.md)

## پیش‌نیازها و نصب پکیج‌ها

پروژه به این ابزارها نیاز دارد: **کامپایلر C++17**، **CMake 3.16+**، **Ninja** (اختیاری ولی پیشنهادی) و **Qt 6.8+ با ماژول Widgets** (شامل هدرها و ابزارهای `moc/uic/rcc`).

### Ubuntu / Debian — روش استاندارد (با sudo)

```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build qt6-base-dev qt6-base-dev-tools qmake6
```

| بسته | نقش |
|---|---|
| `build-essential` | کامپایلر `g++`، `make` و هدرهای پایه C/C++ |
| `cmake` | پیکربندی و ساخت پروژه |
| `ninja-build` | ژنراتور سریع ساخت (برای `-G Ninja`) |
| `qt6-base-dev` | هدرها و فایل‌های CMake ماژول‌های Qt 6 (Core/Gui/Widgets/...) |
| `qt6-base-dev-tools` | ابزارهای `moc`، `uic`، `rcc` |
| `qmake6` | ابزار `qmake6`/`qtpaths6` (برخی فایل‌های CMake Qt به آن ارجاع می‌دهند) |
| `qt6-qpa-plugins` | پلاگین‌های اجرای پنجره (xcb/wayland/offscreen) — معمولاً از قبل نصب است |

بررسی نصب:

```bash
cmake --version
ninja --version
qtpaths6 --qt-version   # یا: qmake6 -v
```

### Ubuntu / Debian — بدون sudo (نصب محلی در خانه کاربر)

اگر دسترسی `sudo` نداری، اسکریپت آماده پروژه همین بسته‌ها را دانلود و در `~/.local/opt/qt6-dev` استخراج می‌کند و wrapperهای `cmake`/`ctest`/`ninja` را در `~/.local/bin` می‌سازد:

```bash
bash scripts/setup-local-qt.sh
```

این wrapperها `CMAKE_PREFIX_PATH` و `LD_LIBRARY_PATH` لازم را خودکار تنظیم می‌کنند؛ پس اگر `~/.local/bin` در `PATH` باشد، همان دستور ساده `cmake -S . -B build -G Ninja ...` کار می‌کند. اگر نبود:

```bash
export PATH="$HOME/.local/bin:$PATH"
```

### macOS / Windows

- **macOS (Homebrew):** `brew install cmake ninja qt` و سپس `cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"`
- **Windows:** Qt Online Installer (Qt 6.8+، Desktop MSVC یا MinGW) + CMake + Ninja، سپس در «Qt Command Prompt» یا با تنظیم `CMAKE_PREFIX_PATH` روی مسیر `C:\Qt\6.x.x\msvc...` اجرا کن.
- **سایر توزیع‌ها:** بسته‌های معادل Qt 6 Base development، cmake و ninja را نصب کن (مثلاً Fedora: `sudo dnf install cmake ninja-build qt6-qtbase-devel`).

### ساخت، تست و اجرا

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/qt-todo-app
```

> اگر از ماکروسافت/کیت دیگری استفاده می‌کنی، می‌توانی به‌جای `-G Ninja` از `-G "Unix Makefiles"` استفاده کنی و بعد `cmake --build build` بزنی.

### خطاهای رایج

| خطا | علت و راه‌حل |
|---|---|
| `zsh: command not found: cmake` | CMake نصب نیست یا `~/.local/bin` در `PATH` نیست. `sudo apt install cmake` یا `export PATH="$HOME/.local/bin:$PATH"` |
| `Could not find a package configuration file provided by "Qt6"` | بسته `qt6-base-dev` نصب نیست، یا `CMAKE_PREFIX_PATH` تنظیم نشده (اسکریپت محلی این را خودکار می‌کند) |
| `Could NOT find WrapVulkanHeaders` | فقط هشدار است و مانع ساخت نیست؛ در صورت نیاز `libvulkan-dev` نصب کن |
| `ninja: command not found` | `sudo apt install ninja-build` یا از `-G "Unix Makefiles"` استفاده کن |
| `Could not load the Qt platform plugin "xcb"` | بسته `qt6-qpa-plugins` و کتابخانه‌های X11 نصب نیست؛ یا در محیط بدون نمایشگر از `QT_QPA_PLATFORM=offscreen` استفاده کن |
| `Qt6 requires C++17` یا خطای کامپایلر | `build-essential` و نسخه `g++` (یا clang) سازگار با C++17 را نصب کن |

## قابلیت‌ها

- برد سه‌ستونه: «برای انجام»، «در حال انجام»، «انجام‌شده»
- کارت‌ها با دسته، اولویت (بالا/متوسط/پایین)، توضیحات و سررسید رنگی
- کشیدن و رها کردن (Drag & Drop) کارت‌ها بین ستون‌ها و تغییر ترتیب با خط نشانگر و انیمیشن
- منوی ⋯ روی هر کارت برای جابه‌جایی بین ستون‌ها و حذف
- حذف با نوار بازگردانی (Undo) در پایین صفحه
- جستجو در عنوان/توضیحات/دسته، فیلتر اولویت و ناوبری کناری (همه / سررسید امروز / انجام‌شده‌ها)
- ذخیره خودکار در `tasks.json` زیر مسیر داده‌های برنامه
- میانبرها: `Ctrl+N` وظیفه جدید، `Ctrl+F` جستجو، `Ctrl+S` ذخیره

## ساختار پوشه‌ها و مسئولیت‌ها

```
qt-todo-app/
├── CMakeLists.txt
├── README.md
├── assets/
│   └── chevron-down.png
├── src/
│   ├── main.cpp
│   ├── app/
│   │   ├── mainwindow.*      # هماهنگ‌کننده (Coordinator) بین دامنه، ذخیره‌سازی و ویجت‌ها
│   │   └── style.h           # شیت استایل QSS
│   ├── domain/
│   │   ├── task.h            # مدل دامنه (Task، Priority، Status) بدون وابستگی به UI/ذخیره‌سازی
│   │   ├── task_filter.*     # فیلتر ارزشی (TaskFilter) با منطق تطبیق مستقل و قابل تست
│   │   ├── task_board.*      # سرویس TaskBoard: اعتبارسنجی، افزودن/حذف/بازگردانی، تغییر وضعیت، جابه‌جایی
│   │   └── task_repository.h # قرارداد TaskRepository (لایه دامنه)
│   ├── infrastructure/
│   │   ├── task_json.*             # نگاشت Task به/از JSON
│   │   └── json_task_repository.*  # پیاده‌سازی JsonTaskRepository با QSaveFile
│   └── ui/
│       ├── taskcard.* / taskcolumn.*  # کارت و ستون با پشتیبانی Drag & Drop
│       ├── boardwidget.*              # رندر برد سه‌ستونه و انیمیشن ورود کارت
│       ├── sidebar.*                  # ناوبری، شمارنده‌ها و کارت نکته
│       ├── toast.*                    # پیام شناور حذف و بازگردانی
│       ├── taskdialog.*               # دیالوگ افزودن وظیفه
│       └── task_presentation.*        # نگاشت‌های نمایشی (برچسب‌ها، رنگ‌ها، سررسید، اعداد فارسی)
└── tests/
    └── domain_tests.cpp        # تست‌های دامنه (JSON، مخزن، فیلتر و برد)
```
