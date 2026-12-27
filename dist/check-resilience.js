const fs = require("fs");
const raw = fs.readFileSync("poject/page_html.h", "utf8");
const start = raw.indexOf("const char kIndexHtml[]");
const end = raw.indexOf(')HTML";', start);
const html = raw.slice(start, end);
const scriptAt = html.indexOf("<script>");
const scriptEnd = html.lastIndexOf("</script>");
const script = html.slice(scriptAt + 8, scriptEnd);

class CL {
  constructor(n) { this.n = n; this.s = new Set(); }
  sync() { this.n._cn = Array.from(this.s).join(" "); }
  add(...c) { c.forEach(x => this.s.add(x)); this.sync(); }
  remove(...c) { c.forEach(x => this.s.delete(x)); this.sync(); }
  toggle(c, force) { if (force === undefined) { if (this.s.has(c)) this.s.delete(c); else this.s.add(c); } else if (force) this.s.add(c); else this.s.delete(c); this.sync(); }
  contains(c) { return this.s.has(c); }
}
class Node {
  constructor(tag, id) {
    this.tagName = (tag || "div").toUpperCase(); this.id = id || ""; this.children = [];
    this._cn = ""; this.classList = new CL(this); this.dataset = {}; this.style = { setProperty() {}, width: "" };
    this.attrs = {}; this.listeners = {}; this.hidden = false; this.disabled = false; this.value = ""; this.checked = false;
    this.textContent = ""; this._innerHTML = ""; this.parentNode = null; this.title = ""; this.type = "button";
  }
  set className(v) { this._cn = String(v || ""); this.classList.s = new Set(this._cn.split(/\s+/).filter(Boolean)); }
  get className() { return this._cn || ""; }
  set innerHTML(v) { this._innerHTML = String(v); this.children = []; }
  get innerHTML() { return this._innerHTML; }
  appendChild(c) { c.parentNode = this; this.children.push(c); return c; }
  removeChild(c) { const i = this.children.indexOf(c); if (i >= 0) this.children.splice(i, 1); return c; }
  remove() { if (this.parentNode) this.parentNode.removeChild(this); }
  setAttribute(k, v) { this.attrs[k] = String(v); if (k === "type") this.type = String(v); }
  getAttribute(k) { return k in this.attrs ? this.attrs[k] : null; }
  removeAttribute(k) { delete this.attrs[k]; }
  addEventListener(ev, fn) { (this.listeners[ev] = this.listeners[ev] || []).push(fn); }
  click() { (this.listeners.click || []).forEach(fn => fn.call(this, { target: this, preventDefault() {}, stopPropagation() {}, closest: () => null })); }
  focus() {} blur() {} scrollIntoView() {} insertBefore(c, ref) { this.appendChild(c); return c; }
  querySelectorAll(sel) {
    const out = [];
    const cls = sel.startsWith(".") ? sel.slice(1) : null;
    const walk = (n) => { for (const c of n.children) { if (cls && (c.classList.contains(cls) || (c.className || "").split(/\s+/).includes(cls))) out.push(c); else if (!cls) out.push(c); walk(c); } };
    walk(this); return out;
  }
  querySelector(sel) { return this.querySelectorAll(sel)[0] || null; }
  closest() { return null; }
  getBoundingClientRect() { return { left: 0, top: 0, width: 0, height: 0, right: 0, bottom: 0 }; }
  get offsetWidth() { return 0; } get offsetHeight() { return 0; }
}
const reg = {};
function getEl(id) { if (!reg[id]) { reg[id] = new Node("div", id); } return reg[id]; }
const rangeBtns = ["1", "26", "52"].map(r => { const b = new Node("button"); b.dataset.range = r; return b; });
const document = {
  getElementById: getEl,
  createElement: (t) => new Node(t),
  createElementNS: (ns, t) => new Node(t),
  createTextNode: (t) => { const n = new Node("#text"); n.textContent = String(t); return n; },
  querySelector: () => null,
  querySelectorAll: (sel) => (sel.indexOf("heatRange") >= 0 && sel.indexOf("button") >= 0) ? rangeBtns : [],
  addEventListener() {}, body: new Node("body"), documentElement: new Node("html"),
  cookie: "tj_csrf=abc", activeElement: null,
};
const store = {};
const localStorage = { getItem: (k) => (k in store ? store[k] : null), setItem: (k, v) => { store[k] = String(v); }, removeItem: (k) => { delete store[k]; } };
const nav = { clipboard: null, onLine: true };
const window = { location: { search: "", href: "", pathname: "/" }, localStorage, addEventListener() {}, matchMedia: () => ({ matches: false, addEventListener() {} }), innerWidth: 1200, innerHeight: 900, scrollTo() {}, TJ_MULTI: false, prompt: () => "新子任务名", confirm: () => true };
const fetch = () => new Promise(() => {});

class FakeDate extends Date {
  constructor(...args) { if (args.length === 0) super(2026, 11, 23, 12, 0, 0); else super(...args); }
  static now() { return new Date(2026, 11, 23, 12, 0, 0).getTime(); }
}


const testCode = `  function ok(name, cond) { results.push((cond ? "ok   " : "FAIL ") + name); }
  function tick() { return new Promise(function (r) { setTimeout(r, 0); }); }
  function nText(n) { var s = n.textContent || ""; (n.children || []).forEach(function (c) { s += nText(c); }); return s; }
  window.__testDone = (async function () {
    // ===== 1) API 错误分类：账号/业务 vs 服务异常 vs 断网 vs 超时 =====
    var origFetch = fetch;
    var origApi = api;
    function mockRes(status, body) {
      return Promise.resolve({ status: status, ok: status >= 200 && status < 300, text: function () { return Promise.resolve(body); } });
    }
    var cases = [
      [400, JSON.stringify({ error: "账号或密码不对（还可尝试 4 次）" }), "账号或密码不对", true, "400 账号/密码错误"],
      [500, "<html><body>Bad Gateway</body></html>", "服务器暂时忙不过来（HTTP 500）", false, "500 网关 HTML 不误报成网络"],
      [429, JSON.stringify({ error: "尝试太频繁了，请 1 分钟后再试" }), "尝试太频繁", true, "429 限流"],
      [409, JSON.stringify({ error: "账号已存在" }), "账号已存在", true, "409 业务冲突"],
      [403, JSON.stringify({ error: "没有权限" }), "没有权限", true, "403 权限"],\n      [404, JSON.stringify({ error: "task not found" }), "task not found", true, "404 未找到"]
    ];
    for (var ci = 0; ci < cases.length; ci++) {
      var cs = cases[ci];
      fetch = (function (st, body) { return function () { return mockRes(st, body); }; })(cs[0], cs[1]);
      var got = null;
      try { await api("/api/test-" + cs[0]); } catch (e) { got = e; }
      ok("api classifies " + cs[4], !!got && got.message.indexOf(cs[2]) >= 0 && got.business === cs[3] && got.status === cs[0]);
    }
    fetch = function () { return Promise.reject(new TypeError("Failed to fetch")); };
    var netErr = null;
    try { await api("/api/test-net"); } catch (e) { netErr = e; }
    ok("network failure → 连不上服务器 + 检查网络", !!netErr && netErr.message.indexOf("连不上服务器") >= 0 && netErr.message.indexOf("检查网络") >= 0 && netErr.code === "network");
    fetch = function () { var e = new Error("aborted"); e.name = "AbortError"; return Promise.reject(e); };
    var timeErr = null;
    try { await api("/api/test-timeout"); } catch (e) { timeErr = e; }
    ok("timeout → 请求超时（12 秒）+ 草稿不会丢", !!timeErr && timeErr.message.indexOf("请求超时") >= 0 && timeErr.message.indexOf("12 秒") >= 0 && timeErr.code === "timeout");
    // 网络错误文案对保存失败友好：提示本机草稿不丢
    fetch = function () { return Promise.reject(new TypeError("Failed to fetch")); };
    var netErr2 = null;
    try { await api("/api/test-net2"); } catch (e) { netErr2 = e; }
    ok("save-failure network text mentions local drafts safe", !!netErr2 && netErr2.message.indexOf("本机草稿") >= 0);
    fetch = origFetch;

    // ===== 2) 加载状态 / 骨架屏 / 失败提示 / 重试 =====
    setLoadState("网络有点慢，还在加载…", "slow", true);
    ok("load-state shows slow message + retry", $("loadState").hidden === false && $("loadState").className.indexOf("slow") >= 0 && $("loadRetry").hidden === false && $("loadStateText").textContent.indexOf("网络有点慢") >= 0);
    hideLoadState();
    ok("hide load-state resets class/retry", $("loadState").hidden === true && $("loadRetry").hidden === true && $("loadState").className === "load-state");
    showSkeleton();
    ok("skeleton has 4 shimmer rows", $("tasks").children.length === 4 && $("tasks").children.every(function (c) { return c.className.indexOf("skeleton-row") >= 0; }));
    var retried = 0;
    var origBootstrap = bootstrapLoad;
    bootstrapLoad = function () { retried += 1; return Promise.resolve(); };
    showLoadError("服务器暂时忙不过来（HTTP 502），不是你操作的问题；请稍后重试，已输入的修改会留在本机草稿里");
    var errBox = $("tasks").children[0];
    ok("load error card explains server side issue", errBox.className === "load-error" && errBox.children[1].textContent.indexOf("服务器暂时忙不过来") >= 0 && errBox.children[2].textContent.indexOf("不是你的操作问题") >= 0);
    errBox.children[3].children[0].click();
    ok("load error retry calls bootstrap", retried === 1);
    $("loadRetry").click();
    ok("load-state retry button calls bootstrap", retried === 2);
    bootstrapLoad = origBootstrap;
    showLoadError("连不上服务器：请检查网络/Wi-Fi 后重试");
    ok("network error card gives network troubleshooting", $("tasks").children[0].children[2].textContent.indexOf("检查 Wi-Fi") >= 0);
    // snapshot preview while slow
    localStorage.setItem("tj_snapshot", JSON.stringify({ at: Date.now() - 3600000, tasks: [{ id: 1, title: "离线任务", done: false, priority: 2, due: "", target: "", repeat: "", doneAt: "", subs: [], subTotal: 0, subDone: 0, tags: [], files: [], notes: "", spent: 0, sticker: "" }] }));
    ok("slow preview renders snapshot with honest banner", applySnapshotOffline(true) === true && $("offlineBanner").hidden === false && $("offlineBanner").textContent.indexOf("网络有点慢") >= 0 && $("offlineBanner").textContent.indexOf("先显示上次同步") >= 0 && $("tasks").children.length === 1 && lastList.some(function (x) { return x.title === "离线任务"; }));
    ok("offline fallback banner distinct", applySnapshotOffline(false) === true && $("offlineBanner").textContent.indexOf("离线 / 服务暂时不可达") >= 0);
    localStorage.removeItem("tj_snapshot");

    // ===== 3) 省流量模式 =====
    applyDataSaver(true);
    ok("data saver on: class/window/select/storage", document.body.classList.contains("data-saver") && window.__dataSaver === true && $("datasaverOn").checked === true && localStorage.getItem("tj_datasaver") === "1");
    var soundFetch = 0;
    fetch = function () { soundFetch += 1; return mockRes(200, "{}"); };
    await loadSound();
    ok("data saver skips audio fetch", soundFetch === 0);
    applyDataSaver(false);
    ok("data saver off clears state", !document.body.classList.contains("data-saver") && window.__dataSaver === false && localStorage.getItem("tj_datasaver") === "0");
    fetch = origFetch;

    // ===== 4) 备份提醒 / 备份中心 =====
    var backupCalls = [];
    var info = { ok: true, count: 2, latest: "2026-12-27", bytes: 2048, max: 14 };
    api = function (p) {
      backupCalls.push(p);
      if (p.indexOf("/api/backup-info") === 0) return Promise.resolve(info);
      return Promise.resolve({ ok: true });
    };
    try { localStorage.removeItem("tj_last_export"); localStorage.removeItem("tj_backup_snooze"); } catch (e) {}
    backupInfoCache = null;
    maybeBackupReminder([{ id: 1, title: "有任务" }]);
    await tick(); await tick();
    ok("reminder shown when never manually backed up", $("backupReminder").hidden === false && nText($("backupReminder")).indexOf("还没有手动备份过") >= 0 && nText($("backupReminder")).indexOf("自动快照：2 份") >= 0);
    $("backupReminder").children[2].click();
    ok("7-day snooze hides + stores", $("backupReminder").hidden === true && Number(localStorage.getItem("tj_backup_snooze")) > Date.now());
    try { localStorage.removeItem("tj_backup_snooze"); localStorage.setItem("tj_last_export", new Date().toISOString()); } catch (e) {}
    maybeBackupReminder([{ id: 1, title: "有任务" }]);
    await tick();
    ok("recent export (<14d) hides reminder", $("backupReminder").hidden === true);
    try { localStorage.setItem("tj_last_export", new Date(Date.now() - 20 * 86400000).toISOString()); } catch (e) {}
    maybeBackupReminder([{ id: 1, title: "有任务" }]);
    await tick(); await tick();
    ok("old export shows days ago", $("backupReminder").hidden === false && nText($("backupReminder")).indexOf("20 天前") >= 0);
    backupInfoCache = null;
    openBackupModal();
    await tick(); await tick();
    ok("backup modal shows auto snapshots + last export", $("backupModal").classList.contains("show") && $("backupAutoInfo").textContent.indexOf("已有 2 份快照") >= 0 && $("backupAutoInfo").textContent.indexOf("2026-12-27") >= 0 && $("backupLastInfo").textContent.indexOf("20 天前") >= 0);
    $("bkJson").click();
    ok("clicking manual export marks backed up + hides reminder", !!localStorage.getItem("tj_last_export") && $("backupReminder").hidden === true && $("backupLastInfo").textContent.indexOf("刚刚") >= 0);
    closeBackupModal();
    ok("backup modal closes", !$("backupModal").classList.contains("show"));
    api = origApi;
  })();
`;
const closeIdx = script.lastIndexOf("})();");
const results = [];
var full = "";
full = script.slice(0, closeIdx) + "\n" + testCode + "\n})();";
(async () => {
  try {
    new Function("document", "window", "localStorage", "fetch", "location", "navigator", "setTimeout", "setInterval", "clearInterval", "clearTimeout", "Date", "results", full)(
      document, window, localStorage, fetch, window.location, nav, setTimeout, () => 0, () => {}, clearTimeout, FakeDate, results);
    if (window.__testDone) await window.__testDone;
    const srv = fs.readFileSync('poject/server.cpp', 'utf8');
    const rawChecks = [
      ["static: static skeleton before JS", raw.includes('<ul id="tasks" aria-busy="true">') && raw.includes('<li class="skeleton-row" aria-hidden="true">')],
      ["static: load state + retry + backup reminder markup", raw.includes('id="loadState"') && raw.includes('id="loadRetry"') && raw.includes('id="backupReminder"')],
      ["static: backup modal + export entries + privacy link", raw.includes('id="backupModal"') && raw.includes('id="bkJson"') && raw.includes('id="backupRestoreBtn"') && raw.includes('href="/privacy"')],
      ["static: data-saver toggle + css", raw.includes('id="datasaverOn"') && raw.includes("body.data-saver .decor-layer") && raw.includes("省流量模式")],
      ["static: bootstrap staged + slow timers + snapshot preview", raw.includes("var seq = ++loadSeq;") && raw.includes("loadSlowTimer = setTimeout") && raw.includes("applySnapshotOffline(true)")],
      ["static: loading/error helpers", raw.includes("function setLoadState(") && raw.includes("手账暂时没翻开") && raw.includes("这不是你的操作问题")],
      ["static: backup helpers", raw.includes("function maybeBackupReminder(") && raw.includes("function loadBackupInfo(") && raw.includes("function markBackupDone(")],
      ["static: server backup-info + datasaver pref", srv.includes('path == "/api/backup-info"') && srv.includes('saveAppearance("datasaver"')],
      ["static: server privacy expanded", srv.includes("隐私与数据说明") && srv.includes("自动快照") && srv.includes("不会主动采集") && srv.includes("保存多久") && srv.includes("不能替代你导出的离线备份")],
      ["static: auth help + status-aware messages", srv.includes("遇到问题？") && srv.includes("注册遇到问题？") && srv.includes("重设遇到问题？") && srv.includes("服务器暂时忙不过来（HTTP") && srv.includes("连不上服务器：请检查网络/Wi-Fi 后再试")],
      ["static: auth scripts parse text + timeout", srv.includes("ctrl.abort(); }, 12000)") && srv.includes("r.text().then(function (txt)")],
    ];
    rawChecks.forEach(([n, ok]) => results.push((ok ? 'ok   ' : 'FAIL ') + n));
  } catch (err) { console.log("LOAD/RUN ERROR: " + err.stack); console.log("--- results so far ---"); console.log(results.join("\n")); process.exit(1); }
  console.log(results.join("\n"));
  const failed = results.filter(r => r.startsWith("FAIL")).length;
  console.log("\n" + (results.length - failed) + " passed, " + failed + " failed");
  process.exit(failed ? 1 : 0);
})();
