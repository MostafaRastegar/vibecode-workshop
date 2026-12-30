# کارگاه Vibecoding (از پرامپت تا ارکستراسیون)

این ریپو بستهٔ کامل یک کارگاه عملی ۴ ساعته (با احتساب استراحت) است: «از پرامپت‌زنی تا ارکستراسیون مهندسی». شرکت‌کننده‌ها با نقش «مدیر ارشد مهندسی» یک API مدیریت پست وبلاگ را با FastAPI می‌سازند؛ اول با یک ایجنت منضبط (قراردادمحور)، بعد با تیم چندایجنتی.

## مشخصات

- **مدت:** ۴ ساعت (۲ بخش × ۱۱۰ دقیقه + ۲۰ دقیقه استراحت)
- **سطح:** مبتدی (آشنایی پایه با پایتون/وب)؛ اصول مهندسی کامل اجرا می‌شود
- **استک:** Python + FastAPI + pytest + OpenCode (Multi-Agent)
- **دامنهٔ مثال:** Blog Post API (in-memory) — `GET/POST/GET{id}/DELETE{id}`

## نقشهٔ فایل‌ها

| مسیر | کاربرد |
|---|---|
| [`workshop/01-landing.md`](workshop/01-landing.md) | متن تبلیغ/لندینگ |
| [`workshop/02-runbook.md`](workshop/02-runbook.md) | **سند اصلی اجرا**: زمان‌بندی، سناریو، محتوای تدریس، پرامپت‌ها، Plan B |
| [`workshop/03-demo-guide.md`](workshop/03-demo-guide.md) | راهنمای گام‌به‌گام اجرای دمو و عیب‌یابی |
| [`workshop/04-participant-pack.md`](workshop/04-participant-pack.md) | هندآوت شرکت‌کننده (پیش‌نیاز، دستورات، پرامپت‌ها، چک‌لیست) |
| [`workshop/starter/`](workshop/starter/) | بستهٔ شروع پروژه (همین را کپی می‌کنند) |
| [`workshop/appendix/`](workshop/appendix/) | ضمیمه‌های اختیاری (نمونه skill / قانون Contract-First) |
| [`workshop/archive/`](workshop/archive/) | منابع خام اولیه (غیرمرجع) |

## بستهٔ شروع (`workshop/starter/`)

```text
starter/
  AGENTS.md
  requirements.txt
  .gitignore
  .opencode/agents/
    orchestrator.md
    architect.md
    coder.md
    reviewer.md
```

## شروع سریع (برای مدرس/شرکت‌کننده)

```bash
mkdir blog-demo && cd blog-demo
cp -r /path/to/workshop/starter/. .
python3 -m venv .venv
source .venv/bin/activate        # ویندوز: .venv\Scripts\activate
pip install -r requirements.txt
opencode
```

سپس طبق [`workshop/02-runbook.md`](workshop/02-runbook.md) پیش بروید. برای اجرای دموی چندایجنتی، راهنمای عملی در [`workshop/03-demo-guide.md`](workshop/03-demo-guide.md) است.

## پیش‌نیاز شرکت‌کننده

- آشنایی پایه با Python و مفهوم API/HTTP
- Python 3.10+
- OpenCode (Terminal یا Desktop) + دسترسی به یک مدل (`/connect`)
- یک ویرایشگر/ترمینال (VS Code پیشنهادی)

## نتیجهٔ مورد انتظار کارگاه

در پایان، شرکت‌کننده می‌تواند:
- قبل از کد، قرارداد (`.plan.md`) بنویسد و در Plan Gate تأیید بگیرد؛
- با FastAPI + pytest یک API کوچک وبلاگ را قراردادمحور پیاده کند؛
- از Swagger به‌عنوان دروازهٔ دستی و از تست به‌عنوان دروازهٔ ماشینی استفاده کند؛
- رفتار سیستم را در `BEHAVIORS.md` ثبت کند؛
- یک خط تولید چندایجنتی (architect/coder/reviewer/orchestrator) را اجرا و محدود کند.
