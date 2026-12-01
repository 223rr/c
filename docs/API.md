# Task Journal HTTP API

服务默认监听 `http://127.0.0.1:8080`，只接受本机访问。所有接口返回 JSON（`/attach`、`/decor`、`/api/export.md` 例外）。

自检：`GET /api/help` 会列出全部接口。

## 读取

| 接口 | 说明 |
|---|---|
| `GET /api/tasks?sort=id\|priority\|date&q=关键词` | 任务列表，含 `subs`、`tags`、`notes`、`spent`、`repeat`、`doneAt` |
| `GET /api/stats` | 最近 12 周每天完成数 + 总数 |
| `GET /api/reviews` | 复盘记录（日期、心情、感想） |
| `GET /api/trash` | 最近删除的任务 |
| `GET /api/export.md` | 导出 Markdown |

## 写入

| 接口 | 说明 |
|---|---|
| `GET /api/add?title=&priority=1-3&due=&target=&repeat=&tags=` | 新建一条；`priority` 也接受 高/中/低 |
| `POST /api/import` | 批量导入，见下 |
| `GET /api/done?id=` | 完成 / 取消完成（开关） |
| `GET /api/remove?id=` | 删除（进回收站） |
| `GET /api/update?id=&priority=&due=&target=` | 修改字段，日期传 `-` 表示清空 |
| `GET /api/subadd?id=&title=`、`/api/subtoggle?id=&index=`、`/api/subremove?id=&index=` | 子任务 |
| `GET /api/notes?id=&notes=` | 覆盖备注 |
| `POST /api/attach?id=&name=`（原始字节）、`GET /api/attach?name=`、`GET /api/detach?id=&name=` | 附件 |
| `GET /api/sticker?id=&sticker=` | 贴纸 emoji |
| `GET /api/spent?id=&seconds=` | 累加专注秒数 |
| `GET /api/review?date=&mood=&text=` | 保存当天复盘 |
| `GET /api/restore?index=` | 从回收站恢复 |
| `GET /api/clear-done` | 清空已完成 |

## 批量导入 `POST /api/import`

正文按行解析，每行一条任务，字段用**制表符**（或 `|`）分隔：

```
标题 [\t 优先级] [\t 截止日] [\t 目标完成日] [\t 标签]
```

- 优先级：`1/2/3` 或 `高/中/低`
- 日期必须是 `YYYY-MM-DD`，也允许留空
- 标签用空格或逗号分隔
- 空行与 `#` 开头的行会被忽略
- 支持 Markdown 待办前缀：`- [ ] 写周报`
- 日期非法或标题为空的行会被跳过，计入 `skipped`

返回：`{"ok":true,"added":2,"skipped":1,"ids":[1,2]}`

### 示例

```powershell
$body = @"
写周报	高	2026-12-05	2026-12-03	工作 汇报
- [ ] 买菜	低	2026-12-02
只有标题
"@
Invoke-WebRequest 'http://127.0.0.1:8080/api/import' -Method Post `
  -Body ([Text.Encoding]::UTF8.GetBytes($body)) -ContentType 'text/plain; charset=utf-8'
```

```bash
curl -X POST http://127.0.0.1:8080/api/import \
  -H "Content-Type: text/plain; charset=utf-8" \
  --data-binary $'写周报\t高\t2026-12-05\t2026-12-03\t工作 汇报\n- [ ] 买菜\t低\t2026-12-02'
```

## 约定

- 目标完成日不得晚于截止日，否则返回 400。
- 数据文件是程序目录下的 `tasks.txt`，可直接备份。
