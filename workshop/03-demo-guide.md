# راهنمای دمو — اجرای تیم چندایجنتی (Blog Post API)

این سند راه اجرای عملی دموی بخش ۲ است: یک پروژهٔ تمیز بسازید، `starter/` را کپی کنید، و چرخهٔ معمار → کدنویس → ارزیاب را با OpenCode اجرا کنید.

## پیش‌نیاز

- Python 3.10+
- OpenCode متصل به مدل (`/connect`)
- دسترسی به پوشهٔ `workshop/starter/`

## ۱) ساخت پروژهٔ تستی

```bash
mkdir blog-demo-agents && cd blog-demo-agents
cp -r /path/to/workshop/starter/. .
python3 -m venv .venv
source .venv/bin/activate        # ویندوز: .venv\Scripts\activate
pip install -r requirements.txt
```

> نکته: `cp -r .../starter/. .` (با `/.`) محتویات starter را در ریشهٔ پروژه کپی می‌کند، از جمله `AGENTS.md` و پوشهٔ `.opencode/`.

ساختار مورد انتظار بعد از کپی:

```text
AGENTS.md
.gitignore
requirements.txt
.opencode/
  agents/
    architect.md
    coder.md
    orchestrator.md
    reviewer.md
```

## ۲) باز کردن OpenCode و انتخاب Orchestrator

```bash
opencode
```

- با `/agents` ایجنت `orchestrator` را انتخاب کنید (یا در متن با `@orchestrator` صدا بزنید).
- مطمئن شوید ریشهٔ پروژه همان پوشه‌ای است که `AGENTS.md` و `.opencode/` داخلش هستند.

## ۳) پرامپت شروع (کپی)

```text
@orchestrator سلام. فایل AGENTS.md در این پروژه هست. می‌خواهم API مدیریت پست‌های وبلاگ با FastAPI بسازیم.

دامنه:
- GET /posts (فهرست پست‌ها)
- POST /posts (ساخت پست)
- GET /posts/{post_id} (گرفتن یک پست)
- DELETE /posts/{post_id} (حذف پست)
- ذخیره‌سازی in-memory، بدون دیتابیس، بدون احراز هویت.

لطفاً طبق پروتکل AGENTS.md کل چرخه را شروع کن: اول architect قرارداد `.plan.md` را بسازد، در Plan Gate متوقف شو و منتظر تایید من بمان. بعد از تایید من به coder و reviewer برو. در هر توقف انسانی دقیق بگو الان کجا هستیم و من چه باید بکنم.
```

## ۴) دروازهٔ ۱ — Plan Gate (قرارداد)

**باید ببینید:** orchestrator ایجنت `architect` را صدا می‌زند، فایل `.plan.md` ساخته می‌شود، و کار متوقف می‌شود.

**بررسی:**

```bash
cat .plan.md
```

چک‌لیست سریع:
- جدول API Contract برای ۴ روت
- مدل‌های Pydantic با اعتبارسنجی (`min_length=1` برای title/body)
- سناریوهای خطا: title/body خالی → 422، id ناموجود → 404
- دستور `pytest`
- `Plan Gate: ⏳ منتظر تأیید انسان`

**اگر کمبود دارد، همین‌جا اصلاح کنید (قبل از کد):**

```text
قبل از تایید، `.plan.md` را اصلاح کن: سناریوی 422 برای body خالی و 404 برای GET/DELETE ناموجود را صریح بنویس. فقط `.plan.md` را عوض کن و دوباره منتظر تایید بمان.
```

**ادامه:** وقتی راضی بودید:

```text
تایید
```

## ۵) ساخت و ممیزی خودکار

**باید ببینید:** orchestrator ایجنت `coder` را صدا می‌زند (`main.py`, `test_main.py`, اجرای `pytest`) سپس `reviewer` را صدا می‌زند و گزارش ممیزی می‌دهد.

**بررسی دستی:**

```bash
python -m pytest -q
```

گزارش reviewer باید شامل این‌ها باشد: نتیجه PASS/FAIL، جدول تطبیق سناریوها، بررسی نشت secret، آدرس Swagger، و نمونه `curl`.

اگر `❌ FAIL` بود: orchestrator طبق پروتکل حداکثر ۲ دور coder/reviewer را تکرار می‌کند.

## ۶) دروازهٔ ۲ — Swagger Gate (تست دستی)

در یک ترمینال جدا (با همان venv فعال):

```bash
uvicorn main:app --reload
```

مرورگر: `http://127.0.0.1:8000/docs`

حداقل این‌ها را دستی تست کنید:
- `POST /posts` با بدنهٔ معتبر → 201
- `POST /posts` با `title` خالی → 422
- `GET /posts/{id}` با id ناموجود → 404

نمونهٔ `curl`:

```bash
curl -X POST http://127.0.0.1:8000/posts \
  -H "Content-Type: application/json" \
  -d '{"title":"first post","body":"hello world"}'

curl -X POST http://127.0.0.1:8000/posts \
  -H "Content-Type: application/json" \
  -d '{"title":"","body":"x"}'
```

**ادامه:** بعد از تأیید دستی:

```text
تایید Swagger انجام شد.
```

## ۷) مستند نهایی

**باید ببینید:** orchestrator فایل `BEHAVIORS.md` را می‌سازد.

```bash
cat BEHAVIORS.md
```

سه بخش مورد انتظار: رفتارهای فعلی، محدودیت‌ها، فایل‌های تغییریافته.

## نکات تدریسی (برای کلاس)

- **دو توقف انسانی:** فقط Plan Gate و Swagger Gate. بقیه خودکار.
- **هر اجرای ایجنت ~۵ دقیقه:** بعد از هر پرامپت ساکت نمانید؛ همان حین انتظار هدف مرحله را توضیح بدهید (Plan: چه باید در قرارداد باشد، Build: چه فایل‌هایی باید ساخته شود، Review: چه چیزهایی باید چک شود).
- **بی‌طرفی reviewer:** در `reviewer.md` دسترسی ویرایش بسته است (`edit: deny`) — نمی‌تواند نتیجه را با دستکاری کد «سبز» کند.
- **محدودیت orchestrator:** فقط اجازهٔ صدا زدن architect/coder/reviewer را دارد.
- **قرارداد مرجع است:** coder نباید `.plan.md` را عوض کند؛ اگر قرارداد مشکل دارد، برمی‌گردد به architect.
- **بعد از چالش‌های عمدی:** اگر با پرامپت چالش (مثل secret/تغییر متناقض) وضعیت پروژه خراب شد، با `/undo` یا پیام «تغییر را برگردان» پروژه را به حالت سالم برگردانید و بعد وارد فاز بعد شوید.

## عیب‌یابی

| نشانه | دلیل رایج | راه‌حل |
|---|---|---|
| `pytest: command not found` / `ModuleNotFoundError` | venv فعال نیست | `source .venv/bin/activate` سپس `pip install -r requirements.txt` |
| `python -m pytest` هم خطا داد | پکیج نصب نشده | `python -m pip install -r requirements.txt` |
| ایجنت‌ها در `/agents` دیده نمی‌شوند | OpenCode در ریشهٔ پروژه باز نشده | از پوشه‌ای که `.opencode/` دارد اجرا کن؛ `/reload` |
| `AGENTS.md` پیدا نمی‌شود | starter درست کپی نشده | مطمئن شو `AGENTS.md` در ریشهٔ پروژه است (`ls`) |
| Swagger باز نمی‌شود | uvicorn بالا نیست / پورت اشغال | `uvicorn main:app --reload --port 8000` |
| تست‌ها fail می‌مانند | mismatch با قرارداد | خروجی pytest را بخوان؛ اگر دور سوم شد، دستی مداخله کن (درس Fix Loop) |