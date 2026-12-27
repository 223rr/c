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
  function tFind(root, cls) {
    var out = [];
    (function walk(n) { (n.children || []).forEach(function (c) { if (String(c.className || "").split(/\\s+/).indexOf(cls) >= 0) out.push(c); walk(c); }); })(root);
    return out;
  }
  window.__testDone = (async function () {
    var todayISO = localTodayISO();
    var tasks = [
      { id: 1, title: "背单词", done: true, doneAt: todayISO, priority: 2, due: "", target: "", repeat: "", subs: [], subTotal: 0, subDone: 0, tags: ["考证"], files: [], notes: "", spent: 0, sticker: "" }
    ];
    var stats = { days: [{ date: todayISO, count: 1 }], done: 1, todayDone: 1, todayTotal: 1, bestStreak: 1, total: 1 };
    var dirtyReviews = [{ date: todayISO, mood: "😊", text: "今天打了电话 13800138000，有点紧张" }];
    var cleanReviews = [{ date: todayISO, mood: "😊", text: "今天慢慢来" }];

    // ===== 1) 分享前隐私审计 + 二次确认 =====
    shReal = shBuildReal(tasks, stats, dirtyReviews);
    shState = { step: 4, kind: "today", tag: "daily", tpl: "private", priv: "private", anon: false,
      edits: { title: "", highlight: "", quote: "", nick: "小明" }, copyBatch: 0, selectedCopy: 0,
      copyDraft: { title: "", body: "", tags: "" }, mood: "", posted: false, buddy: "", wm: true, longImage: false, monthKey: "" };
    var audit = shAuditContent();
    ok("audit catches phone in auto review quote", audit.hits.some(function (h) { return h.label.indexOf("手机") >= 0; }));
    ok("audit flags task detail template", audit.hasTasks === true);
    var exported = false;
    var origDoShExport = doShExportImage;
    doShExportImage = function () { exported = true; };
    shExportImage();
    ok("share export asks for confirmation first", $("exportConfirm").classList.contains("show") && exported === false);
    ok("confirm disabled before ticking", $("ecGo").disabled === true);
    ok("risks shown (private + sensitive)", $("ecRisk").hidden === false && $("ecRisk").children.length >= 2);
    ok("agree text mentions suspicion", $("ecAgreeText").textContent.indexOf("疑似") >= 0);
    $("ecGo").click();
    ok("clicking before agree exports nothing", exported === false);
    $("ecAgree").checked = true; $("ecAgree").listeners.change[0].call($("ecAgree"));
    ok("agree enables confirm", $("ecGo").disabled === false);
    $("ecGo").click();
    ok("confirm callback runs after gate", exported === true && $("exportConfirm").classList.contains("show") === false);

    // clean public highlight → no hits, no task-detail risk
    shState.tpl = "highlight"; shState.priv = "public"; shState.anon = true;
    shState.edits = { title: "", highlight: "", quote: "", nick: "" };
    shReal = shBuildReal(tasks, stats, cleanReviews);
    var audit2 = shAuditContent();
    ok("clean public card has no phone hits", audit2.hits.length === 0);
    ok("highlight does not flag task details", audit2.hasTasks === false);
    shExportImage();
    ok("clean card still needs explicit tick (no one-click bypass)", $("exportConfirm").classList.contains("show") && $("ecGo").disabled === true);
    $("ecAgree").checked = true; $("ecAgree").listeners.change[0].call($("ecAgree"));
    $("ecGo").click();

    // ===== 2) 临时链接：上传需再次确认；有到期时间；可撤回 =====
    var apiCalls = [];
    var origApiShare = api;
    api = function (p) {
      apiCalls.push(p);
      if (p.indexOf("/api/share-image/list") === 0) return Promise.resolve({ items: [] });
      if (p.indexOf("/api/share-image/revoke") === 0) return Promise.resolve({ ok: true });
      return Promise.resolve({ ok: true });
    };
    var fetchCalls = [];
    var origFetchShare = fetch;
    fetch = function (url, opts) {
      fetchCalls.push({ url: url, opts: opts });
      return Promise.resolve({ status: 200, ok: true, json: function () { return Promise.resolve({ ok: true, link: { token: "tok1", url: "/s/tok1.png", expiresLabel: "2026-12-29 00:00", expiresIn: 86400, views: 0 } }); } });
    };
    $("shExportImg").src = "data:image/png;base64," + btoa("fake-png-bytes");
    $("shTtl").value = "86400";
    shMakeLink();
    ok("temp link asks for second confirmation (upload)", $("exportConfirm").classList.contains("show") && fetchCalls.length === 0);
    ok("temp link confirm explains expiry/revoke", $("ecList").children.length >= 4 && $("ecRisk").children.length >= 2);
    $("ecAgree").checked = true; $("ecAgree").listeners.change[0].call($("ecAgree"));
    $("ecGo").click();
    await tick(); await tick(); await tick();
    ok("upload posted PNG to /api/share-image with ttl", fetchCalls.length === 1 && fetchCalls[0].url === "/api/share-image?ttl=86400" && fetchCalls[0].opts.method === "POST" && fetchCalls[0].opts.body instanceof Blob);
    ok("DEBUG link hidden=" + $("shLinkBox").hidden + " url=" + $("shLinkUrl").value + " meta=" + $("shLinkMeta").textContent, true);\n    ok("link box shows URL + expiry", $("shLinkBox").hidden === false && $("shLinkUrl").value.indexOf("/s/tok1.png") >= 0 && $("shLinkMeta").textContent.indexOf("到期时间") >= 0 && $("shLinkMeta").textContent.indexOf("24 小时") >= 0);
    ok("link token remembered", shLinkToken === "tok1");
    $("shRevokeLink").click();
    await tick(); await tick();
    ok("revoke calls server + hides box", apiCalls.some(function (p) { return p.indexOf("/api/share-image/revoke?token=tok1") === 0; }) && $("shLinkBox").hidden === true && shLinkToken === "");
    // link list render + revoke from list
    await tick(); await tick();\n    renderShLinks([{ token: "tok2", url: "/s/tok2.png", expiresLabel: "2026-12-30 12:00", expiresIn: 3600, views: 2 }]);
    var linkRows = tFind($("shLinkList"), "sh-link-item");
    ok("active links list shows expiry + views", linkRows.length === 1 && linkRows[0].children[0].textContent.indexOf("已看 2 次") >= 0);
    linkRows[0].children[2].click();
    await tick(); await tick();
    ok("revoke from list works", apiCalls.some(function (p) { return p.indexOf("/api/share-image/revoke?token=tok2") === 0; }));

    // ===== 3) 发送给搭子也需二次确认 =====
    shState.buddy = "搭子A"; shState.copyDraft = { title: "标题", body: "正文", tags: "#日常" };
    var letterCalls = [];
    api = function (p) { letterCalls.push(p); return Promise.resolve({ ok: true }); };
    $("shSendBuddy").click();
    ok("send to buddy asks for confirmation first", $("exportConfirm").classList.contains("show") && letterCalls.length === 0);
    ok("send confirm explains recipient + no image", $("ecList").children.length >= 3 && $("ecAgreeText").textContent.indexOf("搭子") >= 0);
    $("ecAgree").checked = true; $("ecAgree").listeners.change[0].call($("ecAgree"));
    $("ecGo").click();
    await tick(); await tick();
    ok("after confirm, letter/send is called", letterCalls.some(function (p) { return p.indexOf("/api/letter/send?to=") === 0; }));
    api = origApiShare; fetch = origFetchShare; doShExportImage = origDoShExport;

    // ===== 4) 周报：导出前确认；批量 ZIP 参数；文字版 =====
    weeklyRaw = { tasks: tasks, stats: stats, reviews: cleanReviews };
    weeklyData = buildWeekly(weeklyRaw, 0);
    weeklyWeek = 0;
    $("weeklyMask").value = "";
    var weeklyBatchArgs = null;
    var origWeeklyUrls = weeklyBatchUrls, origDownloadZip = downloadZip;
    weeklyBatchUrls = function (n, safe) { weeklyBatchArgs = { n: n, safe: safe }; return [{ name: "a.png", data: new Uint8Array([1, 2, 3]) }]; };
    var zipped = null;
    downloadZip = function (name, files) { zipped = { name: name, files: files }; };
    $("weeklyBatchN").value = "4"; $("weeklyBatchSafe").checked = true;
    weeklyBatchConfirm();
    ok("weekly batch asks for confirmation first", $("exportConfirm").classList.contains("show") && weeklyBatchArgs === null && zipped === null);
    $("ecAgree").checked = true; $("ecAgree").listeners.change[0].call($("ecAgree"));
    $("ecGo").click();
    ok("weekly batch runs with 4 weeks + safe flag", weeklyBatchArgs && weeklyBatchArgs.n === 4 && weeklyBatchArgs.safe === true && zipped && zipped.name.indexOf("周报") >= 0);
    var weeklySingle = false;
    var origWeeklySingle = doWeeklyDownload;
    doWeeklyDownload = function () { weeklySingle = true; };
    weeklyDownloadConfirm();
    ok("weekly single export asks for confirmation", $("exportConfirm").classList.contains("show") && weeklySingle === false);
    $("ecAgree").checked = true; $("ecAgree").listeners.change[0].call($("ecAgree"));
    $("ecGo").click();
    ok("weekly single export runs after confirm", weeklySingle === true);
    doWeeklyDownload = origWeeklySingle;
    var wtxt = weeklyTextReport();
    ok("weekly text version has date/stats/review", wtxt.indexOf("周报文字版") >= 0 && wtxt.indexOf("本周完成 1 项") >= 0 && wtxt.indexOf("复盘摘录") >= 0);
    $("weeklyMask").value = "慢慢来";
    wtxt = weeklyTextReport();
    ok("weekly text version applies mask words", wtxt.indexOf("含遮挡词") >= 0 && wtxt.indexOf("今天慢慢来") < 0);
    $("weeklyMask").value = "";
    weeklyBatchUrls = origWeeklyUrls; downloadZip = origDownloadZip;

    // ===== 5) 月报：统计版 PNG / 批量 ZIP / 文字版 与确认 =====
    reportRaw = { tasks: tasks, stats: stats, reviews: dirtyReviews };
    reportMonth = todayISO.slice(0, 7);
    $("reportMonthLabel").textContent = reportMonth.replace("-", "年") + "月";
    $("reportBatchN").value = "3";
    var renderedMonths = [];
    var origRenderMonth = reportRenderMonthUrl, origDataUrlToBytes = dataUrlToBytes;
    reportRenderMonthUrl = function (mk) { renderedMonths.push(mk); return "data:image/png;base64," + btoa("x"); };
    dataUrlToBytes = function () { return new Uint8Array([1, 2, 3]); };
    zipped = null;
    downloadZip = function (name, files) { zipped = { name: name, files: files }; };
    reportBatchConfirm();
    ok("monthly batch asks for confirmation first", $("exportConfirm").classList.contains("show") && renderedMonths.length === 0 && zipped === null);
    ok("monthly batch confirm states stats-only", $("ecList").children.length === 4 && $("ecAgreeText").textContent.indexOf("统计") >= 0);
    $("ecAgree").checked = true; $("ecAgree").listeners.change[0].call($("ecAgree"));
    $("ecGo").click();
    ok("monthly batch renders 3 months + zips", renderedMonths.length === 3 && zipped && zipped.files.length === 3 && zipped.name.indexOf("月报") >= 0);
    var singleMonthCalls = 0;
    var origTrigger = triggerDownload;
    triggerDownload = function (name, href) { singleMonthCalls += 1; };
    reportExportPngConfirm();
    ok("monthly single export asks for confirmation", $("exportConfirm").classList.contains("show") && singleMonthCalls === 0);
    $("ecAgree").checked = true; $("ecAgree").listeners.change[0].call($("ecAgree"));
    $("ecGo").click();
    ok("monthly single export triggers download after confirm", singleMonthCalls === 1);
    triggerDownload = origTrigger;
    reportRenderMonthUrl = origRenderMonth; dataUrlToBytes = origDataUrlToBytes; downloadZip = origDownloadZip;
    var rtxt = reportTextReport();
    ok("monthly text version has stats + review text", rtxt.indexOf("月报文字版") >= 0 && rtxt.indexOf("本月完成 1 件小事") >= 0 && rtxt.indexOf("今天打了电话") >= 0);

    // ===== 6) ZIP / CRC 工具正确性 =====
    ok("crc32 known vector", zipCrc32(new TextEncoder().encode("123456789")) === 0xCBF43926);
    window.__zipBlob = makeZipBlob([
      { name: "a.txt", data: new TextEncoder().encode("hello zip") },
      { name: "sub/b.bin", data: new Uint8Array([1, 2, 3, 4, 5]) }
    ]);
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
    if (window.__zipBlob) { const buf = Buffer.from(await window.__zipBlob.arrayBuffer()); fs.writeFileSync("_test_share.zip", buf); }
  } catch (err) { console.log("LOAD/RUN ERROR: " + err.stack); console.log("--- results so far ---"); console.log(results.join("\n")); process.exit(1); }
  console.log(results.join("\n"));
  const failed = results.filter(r => r.startsWith("FAIL")).length;
  console.log("\n" + (results.length - failed) + " passed, " + failed + " failed");
  process.exit(failed ? 1 : 0);
})();
