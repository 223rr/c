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

  window.__testDone = (async function () {
    var nkToday = localTodayISO();
    var nkOrigApi = api, nkOrigToast = toast, nkOrigShare = openShareCard;

    // ===== 1) 纸花成长：只增不减、叶子/纸花阈值、下一目标 =====
    var p0 = plantInfo(0), p1 = plantInfo(1), p3 = plantInfo(3), p8 = plantInfo(8), p9 = plantInfo(9);
    var p24 = plantInfo(24), p25 = plantInfo(25), p50 = plantInfo(50), p100 = plantInfo(100), p125 = plantInfo(125);
    ok("seed stage at 0, next leaf at 3", p0.stage === "小种子" && p0.leaves === 0 && p0.flowers === 0 && p0.next.kind === "leaf" && p0.next.left === 3);
    ok("sprout at 1-2, small seedling at 3-8", p1.stage === "嫩芽" && p1.leaves === 1 && p1.next.left === 2 && p3.stage === "小苗" && p3.leaves === 2 && p3.next.left === 3 && p8.stage === "小苗" && p8.next.left === 1);
    ok("leaves grow and bud milestone comes at 24->25", p9.stage === "长叶" && p9.leaves === 4 && p24.leaves === 6 && p24.next.kind === "flower" && p24.next.left === 1);
    ok("first flower at 25, second at 50", p25.stage === "初开" && p25.flowers === 1 && p25.next.kind === "flower" && p25.next.left === 25 && p50.stage === "开花" && p50.flowers === 2 && p50.next.left === 25);
    ok("full bouquet at 100/125, then done", p100.stage === "一小束" && p100.flowers === 4 && p100.next.left === 25 && p125.stage === "一小束" && p125.flowers === 5 && p125.next.kind === "done");
    var nkMono = true, nkLastLeaves = -1, nkLastFlowers = -1;
    for (var i = 0; i <= 140; i++) {
      var pi = plantInfo(i);
      if (pi.leaves < nkLastLeaves || pi.flowers < nkLastFlowers || pi.ink !== i) nkMono = false;
      nkLastLeaves = pi.leaves; nkLastFlowers = pi.flowers;
    }
    ok("growth is monotonic: leaves and flowers never shrink", nkMono);
    var nkSvg0 = nookPlantSvg(p0), nkSvg25 = nookPlantSvg(p25);
    ok("plant composition uses paper-flower SVG components", nkSvg0.indexOf("<svg") === 0 && nkSvg0.indexOf("pf-leaf-01") >= 0 && nkSvg25.indexOf("pf-flower-01") >= 0 && nkSvg25.indexOf("pf-flower-03") >= 0 && nkSvg25.indexOf("pf-flower-02") >= 0 && nkSvg25.indexOf("plant-sway") >= 0 && nkSvg25.indexOf("慢慢长") >= 0);
    var nkSvg5 = nookPlantSvg(plantInfo(5)), nkSvg125 = nookPlantSvg(p125);
    ok("small blossoms sit on a left stem branch, not floating", nkSvg5.indexOf('M111 152 C 100 144 88 128 82 104') >= 0 && nkSvg5.indexOf('M82 104 C 76 92 72 80 70 72') >= 0 && nkSvg5.indexOf('M82 104 C 73 100 63 96 55 92') >= 0 && nkSvg5.indexOf('M82 104 C 81 100 80 95 79 91') >= 0 && nkSvg5.indexOf('stroke="#7E9064"') > 0 && nkSvg5.indexOf('stroke="#7E9064"') < nkSvg5.indexOf("pf-flower-03"));
    ok("larger plant moves the flower branch anchor with its bigger leaves", nookPlantSvg(plantInfo(9)).indexOf('M105 157 C 94 149 88 128 82 104') >= 0);
    ok("bouquet flowers each have stems and layered blooms moved inward", nkSvg125.indexOf('M107 168 C 88 161 62 147 38 130') >= 0 && nkSvg125.indexOf('M117 90 C 112 76 103 59 91 46') >= 0 && nkSvg125.indexOf('M187 100 C 188 78 186 56 188 38') >= 0 && nkSvg125.indexOf('<use href="#pf-flower-04" x="63" y="18" width="54" height="54"') >= 0 && nkSvg125.indexOf('<use href="#pf-flower-03" x="158" y="22" width="54" height="54"') >= 0 && nkSvg125.indexOf('<use href="#pf-flower-01" x="10" y="100" width="54" height="54"') >= 0);

    // ===== 2) 今日一页：有记录/留白都收得下 =====
    localStorage.removeItem("tj_daypages");
    nookData = { stats: { plantInk: 37, done: 37, todayDone: 2, days: [] }, reviews: [{ date: nkToday, mood: "😊", text: "今天慢慢来" }] };
    renderNook();
    ok("nook renders stage, counts and next growth hint", $("plantStage").textContent === "初开" && $("plantInkNum").textContent === "37" && $("plantLeafNum").textContent === "6" && $("plantFlowerNum").textContent === "1" && $("plantNext").textContent === "再完成 13 件小事，开一朵纸花。");
    var nkCard = $("dayCard").innerHTML;
    ok("today page shows date, done count, mood and review line", nkCard.indexOf("12月23日") >= 0 && nkCard.indexOf("今天完成了 2 件小事") >= 0 && nkCard.indexOf("今天的心情 😊") >= 0 && nkCard.indexOf("今天慢慢来") >= 0 && nkCard.indexOf("今日一页") >= 0);
    ok("day card starts uncollected with empty book", $("dayCollect").textContent === "收下今日一页" && $("dayCollect").disabled === false && $("nookPageCount").textContent === "本机已收下 0 页" && $("nookPages").innerHTML.indexOf("还没有收下") >= 0);
    nookData = { stats: { plantInk: 0, done: 0, todayDone: 0, days: [] }, reviews: [] };
    renderNook();
    ok("blank day is still a valid page (no pressure)", $("plantStage").textContent === "小种子" && $("plantNext").textContent.indexOf("第一片叶子") >= 0 && $("dayCard").innerHTML.indexOf("今天先留白，也是一页") >= 0 && $("dayCard").innerHTML.indexOf("今天还没写小记") >= 0);

    // ===== 3) openNook 拉取数据；收下今日一页（本机）；做成日卡图 =====
    var nkCalls = [], nkToasts = [];
    api = function (p) {
      nkCalls.push(p);
      if (p.indexOf("/api/stats") === 0) return Promise.resolve({ plantInk: 12, done: 12, todayDone: 1, days: [] });
      if (p.indexOf("/api/reviews") === 0) return Promise.resolve({ items: [{ date: nkToday, mood: "🙂", text: "写了就很好" }] });
      return Promise.resolve({});
    };
    toast = function (t) { nkToasts.push(t); };
    $("nookModal").classList.remove("show");
    openNook();
    await tick(); await tick(); await tick(); await tick();
    ok("openNook loads stats + reviews and opens the nook", $("nookModal").classList.contains("show") && $("plantInkNum").textContent === "12" && $("plantStage").textContent === "长叶" && $("dayCard").innerHTML.indexOf("写了就很好") >= 0);
    localStorage.removeItem("tj_daypages");
    renderNook();
    $("dayCollect").click();
    var nkStored = JSON.parse(localStorage.getItem("tj_daypages") || "[]");
    ok("collecting today's page stores the date and updates the card", nkStored.indexOf(nkToday) >= 0 && $("dayCollect").textContent === "已收进日卡册 ✓" && $("dayCollect").disabled === true && $("nookPageCount").textContent === "本机已收下 1 页" && $("dayCard").innerHTML.indexOf("已收下") >= 0 && nkToasts.some(function (t) { return t.indexOf("收下今日一页") >= 0; }));
    $("dayCollect").click();
    ok("collecting twice does not duplicate the day", JSON.parse(localStorage.getItem("tj_daypages") || "[]").length === 1);
    localStorage.setItem("tj_daypages", JSON.stringify(["2026-12-20", "2026-12-21", nkToday]));
    renderNook();
    ok("day-card book lists collected dates newest first", $("nookPageCount").textContent === "本机已收下 3 页" && $("nookPages").innerHTML.indexOf("12/23") >= 0 && $("nookPages").innerHTML.indexOf("12/21") >= 0 && $("dayCollect").disabled === true);
    var nkShared = null;
    openShareCard = function (kind) { nkShared = kind; };
    $("nookModal").classList.add("show");
    $("dayShare").click();
    ok("make day-card image closes nook and opens today's share card", !$("nookModal").classList.contains("show") && nkShared === "today");
    openShareCard = nkOrigShare;
    api = nkOrigApi; toast = nkOrigToast;
    localStorage.removeItem("tj_daypages");
    nookData = null;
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
    const srv = fs.readFileSync("poject/server.cpp", "utf8");
    const mkt = fs.readFileSync("poject/marketing_html.h", "utf8");
    const rawChecks = [
      ["static: nook modal + plant + day card + entries", raw.includes('id="nookModal"') && raw.includes('id="plantArt"') && raw.includes('id="plantStage"') && raw.includes('id="dayCard"') && raw.includes('id="dayCollect"') && raw.includes('id="dayShare"') && raw.includes('id="nookPages"') && raw.includes('id="menuNook"') && raw.includes('id="openNook"') && raw.includes('id="railNook"') && raw.includes("桌角纸花 · 今日一页")],
      ["static: no-pressure plant copy + rules", raw.includes("不浇水、不喂食、不会枯萎") && raw.includes("每完成 3 件小事，长一片叶子；每 25 件，开一朵纸花") && raw.includes("它只陪你记录，不会催你")],
      ["static: plant/day-card JS + local book", raw.includes("function plantInfo") && raw.includes("function nookPlantSvg") && raw.includes("function renderNook") && raw.includes("function openNook") && raw.includes("function collectDayPage") && raw.includes("tj_daypages") && raw.includes('openShareCard("today")')],
      ["static: nook CSS + motion guards", raw.includes(".nook-modal") && raw.includes(".plant-sway") && raw.includes(".day-page") && raw.includes("@keyframes plantSway") && raw.includes("body.lite-mode .plant-sway, body.data-saver .plant-sway { animation: none; }") && raw.includes("prefers-reduced-motion")],
      ["static: server keeps monotonic plant ink high-water", srv.includes('plantPrefs.find("plantink")') && srv.includes("plantInk") && srv.includes("std::max<long long>(plantStored") && srv.includes("历史高水位，只增不减") && srv.includes('\\"plantInk\\":')],
      ["static: privacy page explains plant ink + local day book", srv.includes("桌角纸花与今日一页") && srv.includes("历史累计完成过的小事数的高水位") && srv.includes("只存在你这台设备的浏览器 localStorage")],
      ["static: plans page mentions plant + day card", mkt.includes("桌角纸花 · 今日一页") && mkt.includes("每完成 3 件小事长一片叶子") && mkt.includes("不浇水、不枯萎")],
    ];
    rawChecks.forEach(([n, ok]) => results.push((ok ? "ok   " : "FAIL ") + n));
  } catch (err) { console.log("LOAD/RUN ERROR: " + err.stack); console.log("--- results so far ---"); console.log(results.join("\n")); process.exit(1); }
  console.log(results.join("\n"));
  const failed = results.filter(r => r.startsWith("FAIL")).length;
  console.log("\n" + (results.length - failed) + " passed, " + failed + " failed");
  process.exit(failed ? 1 : 0);
})();
