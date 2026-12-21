# 自部署预约服务（自己的 Cloudflare 账号）

Hyperbox 的预约（Booking）需要一个公网服务：别人打开你的预约链接时，它查你的日历忙闲、收预约、发确认邮件。默认用作者的 `book.hyperbox.email`，开启预约时会把日历凭证（Google 刷新令牌，或 CalDAV 账号密码）上传到那台服务器。

不想把凭证交给第三方，可以把服务端（仓库里的 `services/booking`，一个 Cloudflare Worker）部署到你自己的 Cloudflare 账号，绑自己的域名，再在 Hyperbox 里把预约服务器地址改成你的。凭证只进你自己的账号。

> 本文按 `services/booking/README.md` 的 Deploy 一节改写，命令以那份 README 为准。标注「待实测」的步骤还没在真实账号上完整跑过，照做时留意报错。

## 准备

- 一个 Cloudflare 账号，且你的域名已经托管在这个账号下（Zone 在同一账号）。
- 两个域名用途（可以是同一个主域名的子域）：
  - 预约页域名，如 `book.example.com`，别人打开的链接。
  - 发信域名，如 `notify.example.com`，确认和提醒邮件从这里发。建议和预约页分开，免得发信信誉互相影响。
- 本地装好 Node.js 和 wrangler（`npm install -g wrangler`），克隆本仓库。

## 部署步骤

以下命令都在 `services/booking` 目录里执行。仓库自带的 `deploy.sh` 是作者账号用的（`wrangler.jsonc` 里写死了他的 account_id 和域名），自部署先改配置，再直接用 wrangler。

### 1. 改 wrangler.jsonc

把下面几处换成你自己的（待实测：改完先 `wrangler deploy --dry-run` 看有没有报错）：

- `account_id`：你的 Cloudflare 账号 ID（控制台右侧栏能看到），或整行删掉让 wrangler 自己选。
- `routes[0].pattern`：你的预约页域名，如 `book.example.com`。
- `vars.PUBLIC_URL`：`https://book.example.com`。
- `vars.MAIL_FROM`：发信地址，如 `book@notify.example.com`。
- `vars.ABUSE_ADDRESS`：你的联系邮箱。
- `vars.TURNSTILE_SITE_KEY`：你自己的 Turnstile widget 的 site key（见第 5 步），暂时不用可以先留空占位（待实测：留空时预约页的验证行为）。
- `vars.SITE_URL`：你的主页，没有就填预约页域名。
- `d1_databases[0].database_id`：第 3 步建完数据库后填。

### 2. 登录

```sh
wrangler login
```

### 3. 建数据库

```sh
wrangler d1 create hyperbox-booking
```

把输出的 `database_id` 填回 `wrangler.jsonc` 的 `d1_databases[0].database_id`。

### 4. 开通发信

发信域名要在同一个 Cloudflare 账号下：

```sh
wrangler email sending enable notify.example.com
wrangler email sending dns get notify.example.com
```

第二条用来确认 SPF 和 DKIM 记录已经在 Zone 里。如果 Zone 里没有 DMARC 记录，手动加一条 TXT：`_dmarc.notify.example.com` = `v=DMARC1; p=quarantine; rua=mailto:<你的报告邮箱>`。

### 5. 设密钥

```sh
wrangler secret put MASTER_KEY          # 随机生成一个：head -c 32 /dev/urandom | base64
wrangler secret put GOOGLE_CLIENT_ID
wrangler secret put GOOGLE_CLIENT_SECRET
wrangler secret put TURNSTILE_SECRET
```

- `MASTER_KEY` 用来加密存下来的日历凭证。**永远不要轮换它**，换了之后已存的凭证全部解不开，所有人都要重新上传日历授权。自己备份好。
- `GOOGLE_CLIENT_ID` / `GOOGLE_CLIENT_SECRET` 是桌面端上传的 Google 刷新令牌所属的 OAuth 客户端。只用 CalDAV 日历的话，这两个可以先不设（待实测）。
- Turnstile 防机器人刷预约：Cloudflare 控制台 → Turnstile 新建一个 Managed 模式的 widget，主机名填你的预约页域名，site key 填进 `wrangler.jsonc`，secret 用上面命令存。

第一次设 secret 时 wrangler 会问要不要创建 Worker，选是。

### 6. 退信和投诉队列（可选，但建议）

```sh
wrangler queues create hyperbox-mail-events
wrangler queues create hyperbox-mail-events-dlq
wrangler queues subscription create hyperbox-mail-events --source email.sending --zone-id <你的 Zone ID> \
  --domain notify.example.com --events message.bounced,message.complained --name booking-bounces
```

Zone ID 在 Cloudflare 控制台域名概览页右侧。没有这一步，退信和垃圾投诉不会自动停发（待实测：不建队列时部署是否报错——`wrangler.jsonc` 里声明了队列消费者，可能需要先建队列才能部署）。

### 7. 部署

```sh
wrangler d1 migrations apply hyperbox-booking --remote
wrangler deploy
```

`routes` 配置会把预约页域名绑到这个 Worker。部署完打开 `https://book.example.com`，能看到预约服务页面说明起来了。看日志：`wrangler tail`。

## 在 Hyperbox 里指向你的服务器

1. 打开 Hyperbox → 设置 → 高级 → 预约 → 预约服务器。
2. 填你的地址，如 `https://book.example.com`（必须是 https；本地调试可以用 `http://localhost:8787`）。
3. 重启 Hyperbox，改动下次启动生效。
4. 再开启预约，凭证会上传到你自己的服务器，预约链接也是你域名下的。

留空则恢复默认的 `book.hyperbox.email`。也可以用环境变量 `HYPERBOX_BOOKING_URL` 覆盖，优先级高于设置。

注意：已经在默认服务器上开过预约的，换服务器等于换了一个服务，旧的预约链接和数据不会跟过来，需要在新服务器上重新开启、重新发链接。
