# Content Platform

اپ `content` روی `content.daizima.com` نگه داشته شده و در حال بازنویسی است.

## وضعیت فعلی

- اسکلت فرانت `apps/content` و gate دسترسی admin/super_admin باقی مانده است.
- ماژول اول: `/m/product-content` با زیرساخت OpenRouter.
- کلید OpenRouter فقط سمت بک‌اند است (`OPENROUTER_API_KEY`).

## فرانت

```bash
gh workflow run deploy.yml -f apps=admin,content
```

| Item | Value |
|------|--------|
| Domain | `https://content.daizima.com` |
| PM2 | `daizima-content` → `127.0.0.1:3024` |
| Env FE | `NUXT_PUBLIC_CONTENT_APP_URL=https://content.daizima.com` |

## SEO / Crawl budget

این ساب‌دامین نباید ایندکس شود و نباید بودجه کرال اصلی سایت را مصرف کند:

- `apps/content/public/robots.txt` → `Disallow: /`
- meta `robots` / `googlebot` → `noindex, nofollow, ...`
- پاسخ Nuxt با هدر `X-Robots-Tag`
- nginx (`_remote-nginx-content.conf`) هم همان `X-Robots-Tag` را می‌فرستد

نکته Search Console: برای `content.daizima.com` property جدا نساز. اگر domain property روی `daizima.com` داری، دیدن URLهای blocked-by-robots طبیعی است و کرال واقعی انجام نمی‌شود.

## بک‌اند / OpenRouter

Env لازم:

```env
OPENROUTER_API_KEY=
OPENROUTER_API_ENDPOINT=https://openrouter.ai/api/v1/
OPENROUTER_API_TIMEOUT=120
OPENROUTER_API_TITLE=Daizima Content
OPENROUTER_API_REFERER=https://content.daizima.com
CONTENT_OPENROUTER_TIMEOUT=120
CONTENT_OPENROUTER_MAX_MODELS=7
CONTENT_OPENROUTER_MAX_TOKENS=4096
```

API (نیاز به session/admin):

- `GET /api/content/status`
- `GET /api/content/openrouter/status`
- `GET /api/content/openrouter/models`
- `POST /api/content/openrouter/chat`
- `POST /api/content/openrouter/chat-multi`
- `GET/POST/PUT/DELETE /api/content/ai-models`
- `POST /api/content/ai-models/{id}/health`
- `GET/PUT/DELETE /api/content/openrouter/credentials`

صفحه مدیریت مدل‌ها در فرانت: `/m/ai-models`  
صفحه توکن OpenRouter: `/m/openrouter-settings`
