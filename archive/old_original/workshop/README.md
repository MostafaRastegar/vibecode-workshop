# کارگاه «از صفر تا صد Vibecoding»

مطالب کارگاه ۴ ساعته «از پرامپت‌زنی تا ارکستراسیون مهندسی». در این کارگاه شرکت‌کنندگان با استک Python + FastAPI + pytest و سیستم چندایجنت OpenCode، یک API را از قرارداد تا مستند نهایی می‌سازند.

## فایل‌ها

| فایل | کاربرد |
|---|---|
| [`01-landing-copy.md`](01-landing-copy.md) | متن تبلیغات برای لندینگ‌پیج و شبکه‌های اجتماعی |
| [`02-instructor-playbook.md`](02-instructor-playbook.md) | سناریوی مدرس: زمان‌بندی چهار ساعت، پرامپت‌ها و چالش‌ها |
| [`03-demo-guide.md`](03-demo-guide.md) | راهنمای ساخت پروژه تستی و اجرای دموی تیم چندایجنت |
| [`starter/`](starter/) | بسته اولیه پروژه که شرکت‌کنندگان در دمو استفاده می‌کنند |

## بسته اولیه پروژه (`starter/`)

| مسیر | کاربرد |
|---|---|
| `AGENTS.md` | قرارداد چهار فاز (PLAN، BUILD، REVIEW، BEHAVIORS) |
| `.opencode/agents/orchestrator.md` | مدیر جریان کار؛ فقط این ایجنت را مستقیم فراخوانی می‌کنید |
| `.opencode/agents/architect.md` | معمار؛ می‌نویسد `.plan.md` |
| `.opencode/agents/coder.md` | کدنویس؛ می‌نویسد `main.py` و `test_main.py` و اجرا می‌کند `pytest` |
| `.opencode/agents/reviewer.md` | ارزیاب بی‌طرف؛ کد را با `.plan.md` تطبیق می‌دهد |
| `requirements.txt` | FastAPI، uvicorn، pytest و httpx |
| `.gitignore` | فایل‌هایی که نباید به گیت راه پیدا کنند |

## شروع سریع دمو

```bash
mkdir blog-demo && cd blog-demo
cp -r path/to/workshop/starter/. .
python3 -m venv .venv && source .venv/bin/activate
pip install -r requirements.txt
opencode
```

سپس ایجنت `orchestrator` را انتخاب کنید و یک پرامپت بفرستید. مراحل کامل و آنچه در هر مرحله باید ببینید در [`03-demo-guide.md`](03-demo-guide.md) آمده است.
