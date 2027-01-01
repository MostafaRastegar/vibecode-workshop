# AGENTS.md — Trellite (Qt 6 / C++)

قبل از هر تغییر در این پوشه، فایل `ARCHITECTURE.md` را کامل بخوان و به‌عنوان قرارداد کار رعایت کن.

خلاصه قواعد کلیدی:

- ساختار لایه‌ای: `src/domain` (مدل/سرویس/رابط) → `src/infrastructure` (JSON/فایل) → `src/ui` (ویجت‌ها) → `src/app` (MainWindow/استایل). وابستگی فقط به سمت `domain`.
- منطق کسب‌وکار فقط در `TaskBoard`؛ ذخیره‌سازی فقط از طریق `TaskRepository`; `Task` بدون وابستگی به UI/ذخیره‌سازی.
- متن/رنگ/فرمت نمایشی فقط در `task_presentation`؛ استایل فقط در `style.h`؛ فایل‌ها را در ریشه نریز.
- Qt 6 + CMake مدرن (`qt_add_executable`, `qt_standard_project_setup(REQUIRES 6.8)`); بدون `.pro`. نصب پکیج‌ها و خطاهای رایج در `README.md` بخش «پیش‌نیازها و نصب پکیج‌ها» مستند شده است.
- هر تغییر دامنه/زیرساخت باید تست در `tests/domain_tests.cpp` داشته باشد.
- اعتبارسنجی: `cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release && cmake --build build && ctest --test-dir build --output-on-failure`.
- در تعارض: Guardrails سند > SOLID/Clean Code > ظاهر.
