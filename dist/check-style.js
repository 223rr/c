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
  function fire(el, type, x, y, target) {
    (el.listeners[type] || []).forEach(function (fn) {
      var ev = { touches: type === "touchstart" ? [{ clientX: x, clientY: y }] : undefined,
        changedTouches: type === "touchend" ? [{ clientX: x, clientY: y }] : undefined,
        target: target || el, prevented: false, stopped: false,
        preventDefault: function () { this.prevented = true; }, stopPropagation: function () { this.stopped = true; } };
      fn.call(el, ev);
    });
  }
  window.__testDone = (async function () {
    // ===== 1) 低负担配色 =====
    ok("default accent red", (document.body.getAttribute("data-accent") || "") === "" && localStorage.getItem("tj_accent") !== "warm");
    ok("accent names include low-saturation warm/mist", ACCENT_NAME.warm && ACCENT_NAME.mist);
    applyAccent("warm");
    ok("warm accent applies attribute + stores", document.body.getAttribute("data-accent") === "warm" && localStorage.getItem("tj_accent") === "warm" && $("accentSel").value === "warm");
    applyAccent("mist");
    ok("mist accent applies", document.body.getAttribute("data-accent") === "mist" && $("accentSel").value === "mist");
    applyAccent("red");
    ok("red removes accent attribute", !document.body.getAttribute("data-accent"));

    // ===== 2) 字号 =====
    applyFontSize("l");
    ok("font size large sets data-fs + select + storage", document.body.getAttribute("data-fs") === "l" && $("fsSel").value === "l" && localStorage.getItem("tj_fs") === "l");
    applyFontSize("xl");
    ok("font size xl sets data-fs", document.body.getAttribute("data-fs") === "xl" && $("fsSel").value === "xl");
    applyFontSize("m");
    ok("font size standard clears data-fs", !document.body.getAttribute("data-fs") && $("fsSel").value === "m");
    applyFontSize("nonsense");
    ok("invalid font size falls back to m", !document.body.getAttribute("data-fs"));
    applyFontSize("l");

    // ===== 3) 留白 =====
    applyRoomy(true);
    ok("roomy adds class + select + storage", document.body.classList.contains("roomy") && $("roomSel").value === "1" && localStorage.getItem("tj_roomy") === "1");
    applyRoomy(false);
    ok("roomy off removes class", !document.body.classList.contains("roomy") && $("roomSel").value === "0");
    applyRoomy(true);

    // ===== 4) 纸感纹理开关 =====
    applyTexture(false);
    ok("texture off adds no-texture class + unchecks", document.body.classList.contains("no-texture") && $("textureOn").checked === false && localStorage.getItem("tj_texture") === "0");
    applyTexture(true);
    ok("texture on removes no-texture class + checks", !document.body.classList.contains("no-texture") && $("textureOn").checked === true && localStorage.getItem("tj_texture") === "1");

    // ===== 5) 手势基础逻辑 =====
    var swipes = [];
    var el = document.createElement("div");
    bindSwipe(el, function () { swipes.push("left"); }, function () { swipes.push("right"); });
    fire(el, "touchstart", 300, 200); fire(el, "touchend", 100, 205);
    ok("swipe left triggers onLeft", swipes.join(",") === "left");
    swipes = [];
    fire(el, "touchstart", 100, 200); fire(el, "touchend", 300, 206);
    ok("swipe right triggers onRight", swipes.join(",") === "right");
    swipes = [];
    fire(el, "touchstart", 100, 200); fire(el, "touchend", 125, 200);
    ok("short drag is ignored", swipes.length === 0);
    fire(el, "touchstart", 100, 200); fire(el, "touchend", 110, 300);
    ok("vertical scroll is ignored", swipes.length === 0);
    fire(el, "touchstart", 300, 200, { closest: function () { return { tagName: "INPUT" }; } });
    fire(el, "touchend", 100, 200);
    ok("swipe starting in input/textarea ignored", swipes.length === 0);
    swipes = [];
    fire(el, "touchstart", 300, 200); fire(el, "touchend", 100, 200);
    var clickEv = { prevented: false, stopped: false, preventDefault: function () { this.prevented = true; }, stopPropagation: function () { this.stopped = true; } };
    (el.listeners.click || []).forEach(function (fn) { fn.call(el, clickEv); });
    ok("click shortly after swipe is suppressed (no accidental cell tap)", clickEv.prevented === true && clickEv.stopped === true);

    // ===== 6) 日历视图绑定（statsModal 左右滑） =====
    statsRange = 1;
    heatStatsCache = { done: 0, todayDone: 0, todayTotal: 0, days: [] };
    renderStatsHeat(heatStatsCache, 1);
    ok("initial view 1 week", statsRange === 1 && $("heatTitle").textContent.indexOf("最近 1 周") >= 0);
    fire($("statsModal"), "touchstart", 320, 300); fire($("statsModal"), "touchend", 120, 304);
    ok("swipe left on stats modal → 6 months", statsRange === 26 && $("heatTitle").textContent.indexOf("最近 6 个月") >= 0 && localStorage.getItem("tj_foot_range") === "26");
    fire($("statsModal"), "touchstart", 320, 300); fire($("statsModal"), "touchend", 120, 304);
    ok("swipe left again → 1 year", statsRange === 52 && $("heatTitle").textContent.indexOf("年 · 一格一周") >= 0);
    fire($("statsModal"), "touchstart", 120, 300); fire($("statsModal"), "touchend", 320, 304);
    ok("swipe right goes back to 6 months", statsRange === 26);
    fire($("statsModal"), "touchstart", 120, 300); fire($("statsModal"), "touchend", 320, 304);
    ok("swipe right again goes back to 1 week", statsRange === 1);

    // ===== 7) 周报/月报左右滑 =====
    var wRefresh = 0;
    var origRefreshWeekly = refreshWeeklyView;
    refreshWeeklyView = function () { wRefresh += 1; };
    weeklyWeek = 0;
    fire($("weeklyModal"), "touchstart", 320, 200); fire($("weeklyModal"), "touchend", 120, 205);
    ok("weekly swipe left at current week stays clamped", weeklyWeek === 0);
    fire($("weeklyModal"), "touchstart", 120, 200); fire($("weeklyModal"), "touchend", 320, 205);
    ok("weekly swipe right goes to previous week", weeklyWeek === -1 && wRefresh === 1);
    fire($("weeklyModal"), "touchstart", 320, 200); fire($("weeklyModal"), "touchend", 120, 205);
    ok("weekly swipe left goes forward one week", weeklyWeek === 0 && wRefresh === 2);
    refreshWeeklyView = origRefreshWeekly;
    var reportShifts = [];
    var origReportShift = reportShift;
    reportShift = function (d) { reportShifts.push(d); };
    fire($("reportModal"), "touchstart", 320, 200); fire($("reportModal"), "touchend", 120, 204);
    fire($("reportModal"), "touchstart", 120, 200); fire($("reportModal"), "touchend", 320, 204);
    ok("report swipe left/right shifts months +/-1", reportShifts.join(",") === "1,-1");
    reportShift = origReportShift;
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
    const rawChecks = [
      ["static: paper grain layer", raw.includes("--paper-grain") && raw.includes("body:not(.lite-mode):not(.no-texture) .sheet")],
      ["static: washi tape on composer", raw.includes(".composer::before") && raw.includes("border-left: 2px dashed")],
      ["static: stacked page edges + dashed inner frame", raw.includes("9px 9px 0 -2px #EADFC9") && raw.includes("outline: 1px dashed rgba(120, 100, 60, .22)")],
      ["static: hand-written header accent", raw.includes("header h1::after") && raw.includes("· 手账")],
      ["static: low-saturation accent CSS warm/mist", raw.includes("body[data-accent=\"warm\"]") && raw.includes("body[data-accent=\"mist\"]")],
      ["static: settings expose accent/fs/room/texture", raw.includes('id="fsSel"') && raw.includes('id="roomSel"') && raw.includes('id="textureOn"') && raw.includes('value="warm"') && raw.includes('value="mist"')],
      ["static: font-size CSS for large/xl", raw.includes("body[data-fs=\"l\"] .title") && raw.includes("body[data-fs=\"xl\"] .title") && raw.includes("body[data-fs=\"l\"] #notes")],
      ["static: spacious mode CSS", raw.includes("body.roomy .sheet") && raw.includes("body.roomy #tasks li") && raw.includes("body.roomy .modal")],
      ["static: touch targets CSS", raw.includes("touch-action: manipulation") && raw.includes(".check { width: 40px; height: 40px;") && raw.includes(".actions button { min-height: 38px;") && raw.includes(".tag-act, .subdel, .subedit, .submove { min-width: 38px;") && raw.includes(".yw-cell { width: 30px; height: 30px; }")],
      ["static: swipe hints in stats/weekly/report", raw.includes('id="heatSwipeHint"') && raw.includes("左右滑动切换月份") && raw.includes("左右滑动切换上一周")],
      ["static: server accepts new prefs", fs.readFileSync("poject/server.cpp", "utf8").includes('"warm", "mist"') && fs.readFileSync("poject/server.cpp", "utf8").includes('saveAppearance("fs"') && fs.readFileSync("poject/server.cpp", "utf8").includes('saveAppearance("texture"')],
    ];
    rawChecks.forEach(([n, ok]) => results.push((ok ? 'ok   ' : 'FAIL ') + n));
  } catch (err) { console.log("LOAD/RUN ERROR: " + err.stack); console.log("--- results so far ---"); console.log(results.join("\n")); process.exit(1); }
  console.log(results.join("\n"));
  const failed = results.filter(r => r.startsWith("FAIL")).length;
  console.log("\n" + (results.length - failed) + " passed, " + failed + " failed");
  process.exit(failed ? 1 : 0);
})();
