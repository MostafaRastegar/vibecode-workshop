## Contract-First (قانون آهنین)

- قبل از نوشتن هر کد پیاده‌سازی، ابتدا باید فایل قرارداد (مثلاً `.plan.md`) ایجاد شود.
- قرارداد باید شامل: تعریف مسیرها، مدل‌های ورودی/خروجی، کدهای وضعیت، دستورات تست باشد.
- پس از تکمیل قرارداد باید منتظر تأیید انسان بمانید، سپس وارد فاز پیاده‌سازی شوید.
- تغییر قرارداد باید از طریق "درخواست تغییر قرارداد" انجام شود و پس از ارزیابی تأثیر، وظایف وابسته به‌طور هدفمند باطل شوند.

## Contract-First (Iron Rule)

- Before writing any implementation code, a contract file (e.g., `.plan.md`) must be created first.
- The contract must include: route definitions, input/output models, status codes, and test commands.
- After the contract is complete, wait for human approval before entering the implementation phase.
- Changing the contract must go through a "change request" and, after impact assessment, dependent tasks must be explicitly invalidated.
