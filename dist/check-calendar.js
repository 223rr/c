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
const window = { location: { search: "", href: "", pathname: "/" }, localStorage, addEventListener() {}, matchMedia: () => ({ matches: false, addEventListener() {} }), innerWidth: 1200, innerHeight: 900, scrollTo() {}, TJ_MULTI: false };
const fetch = () => new Promise(() => {});

class FakeDate extends Date {
  constructor(...args) { if (args.length === 0) super(2026, 11, 23, 12, 0, 0); else super(...args); }
  static now() { return new Date(2026, 11, 23, 12, 0, 0).getTime(); }
}


const testCode = `
  function ok(name, cond) { results.push((cond ? "ok   " : "FAIL ") + name); }
  // ===== tests (injected inside page script scope) =====
  function tFind(root, cls) {
    var out = [];
    (function walk(n) { (n.children || []).forEach(function (c) { if (String(c.className || "").split(/\\s+/).indexOf(cls) >= 0) out.push(c); walk(c); }); })(root);
    return out;
  }
  var sampleTasks = [
    { id: 1, title: "旧任务", done: true, priority: 2, due: "2026-12-20", target: "", repeat: "", doneAt: "2026-12-20", subs: [], tags: [], files: [], notes: "", spent: 0, sticker: "" },
    { id: 2, title: "明天交报告", done: false, priority: 2, due: "2026-12-24", target: "", repeat: "", doneAt: "", subs: [], tags: [], files: [], notes: "", spent: 0, sticker: "" },
    { id: 3, title: "周五小测", done: false, priority: 2, due: "2026-12-25", target: "", repeat: "", doneAt: "", subs: [], tags: [], files: [], notes: "", spent: 0, sticker: "" },
    { id: 4, title: "周六复盘", done: false, priority: 2, due: "2026-12-26", target: "", repeat: "", doneAt: "", subs: [], tags: [], files: [], notes: "", spent: 0, sticker: "" },
    { id: 5, title: "年底截止", done: false, priority: 2, due: "2026-12-31", target: "", repeat: "", doneAt: "", subs: [], tags: [], files: [], notes: "", spent: 0, sticker: "" },
    { id: 6, title: "周期任务带日期(旧)", done: false, priority: 2, due: "2026-12-24", target: "", repeat: "daily", doneAt: "", subs: [], tags: [], files: [], notes: "", spent: 0, sticker: "" }
  ];
  lastTasksCache = sampleTasks;
  var sampleStats = { done: 7, todayDone: 3, todayTotal: 5, days: [
    { date: "2026-12-23", count: 3 }, { date: "2026-12-22", count: 1 }, { date: "2026-12-21", count: 0 },
    { date: "2026-01-15", count: 2 }, { date: "2026-06-01", count: 1 }
  ] };

  // --- 1) 1年 · 一格一周：今年 12 行、含未来周与计划金点、当前周高亮 ---
  renderStatsHeat(sampleStats, 52);
  var rows52 = $("yearWeeks").children;
  ok("year view 12 month rows", rows52.length === 12);
  ok("year labels unique 1..12月", rows52.map(function (r) { return r.children[0].textContent; }).join(",") === "1月,2月,3月,4月,5月,6月,7月,8月,9月,10月,11月,12月");
  var cells52 = tFind($("yearWeeks"), "yw-cell");
  ok("year cells = 53 weeks", cells52.length === 53);
  ok("year has future cells", cells52.filter(function (c) { return c.classList.contains("future"); }).length >= 1);
  var planCells52 = cells52.filter(function (c) { return c.classList.contains("has-plan"); });
  ok("year future week has-plan for 12-31 due", planCells52.some(function (c) { return c.classList.contains("future"); }));
  ok("current week marked today+sel", cells52.some(function (c) { return c.classList.contains("today") && c.classList.contains("sel"); }));
  ok("year title 一格一周", $("heatTitle").textContent === "2026 年 · 一格一周");
  ok("year legend shown / week hidden", $("yearLegend").hidden === false && $("heatLegend").hidden === true && $("yearView").hidden === false && $("weekView").hidden === true && $("heatEmpty").hidden === true);
  // 点未来周：详情显示已安排截止
  var futurePlanCell = planCells52.filter(function (c) { return c.classList.contains("future"); })[0];
  futurePlanCell.click();
  ok("future week detail mentions 已安排", $("ddText").innerHTML.indexOf("已安排") >= 0 && $("ddText").innerHTML.indexOf("还没到") >= 0);
  ok("ddGo becomes 去安排", $("ddGo").textContent === "去安排");

  // --- 2) 6月 · 周格：26 格，月份不重复，跨越年份用“去年x月” ---
  renderStatsHeat(sampleStats, 26);
  var cells26 = tFind($("yearWeeks"), "yw-cell");
  ok("6m cells = 26", cells26.length === 26);
  var labs26 = $("yearWeeks").children.map(function (r) { return r.children[0].textContent; });
  ok("6m month labels unique", new Set(labs26).size === labs26.length);
  ok("6m title 最近 6 个月 · 一格一周", $("heatTitle").textContent === "最近 6 个月 · 一格一周");
  ok("6m no future cells", cells26.filter(function (c) { return c.classList.contains("future"); }).length === 0);
  ok("6m current week shows 看周报 (按周复盘)", $("ddReport").hidden === false);

  // --- 3) 1周 · 一日一格：7 格；未来可点看安排；过去空白=留白 ---
  renderStatsHeat(sampleStats, 1);
  var wd = $("weekDays").children;
  ok("week cells = 7", wd.length === 7);
  ok("week future days = 4 (24-27)", wd.filter(function (c) { return c.classList.contains("future"); }).length === 4);
  ok("past zero day label 留白", wd.some(function (c) { return c.dataset.iso === "2026-12-21" && c.innerHTML.indexOf("留白") >= 0; }));
  ok("future day 24 shows 安排 1 项", wd.some(function (c) { return c.dataset.iso === "2026-12-24" && c.innerHTML.indexOf("安排 1 项") >= 0; }));
  ok("future day not disabled", wd.every(function (c) { return c.disabled === false; }));
  ok("today detail 完成 3 项", $("ddText").innerHTML.indexOf("完成 3 项") >= 0);
  var f24 = wd.filter(function (c) { return c.dataset.iso === "2026-12-24"; })[0];
  f24.click();
  ok("future day detail 还没到 + 已安排", $("ddText").innerHTML.indexOf("还没到") >= 0 && $("ddText").innerHTML.indexOf("已安排 1 项截止") >= 0);
  ok("week title 最近 1 周 · 一日一格", $("heatTitle").textContent === "最近 1 周 · 一日一格");
  ok("day view hides 看周报", $("ddReport").hidden === true);

  // --- 4) 空态保留日历格 + 引导（不再整卡隐藏） ---
  var emptyStats = { done: 0, todayDone: 0, todayTotal: 0, days: [] };
  renderStatsHeat(emptyStats, 52);
  ok("empty year still renders 12 rows", $("yearWeeks").children.length === 12);
  ok("empty box shown below grid", $("heatEmpty").hidden === false && $("yearView").hidden === false && $("yearLegend").hidden === false);
  ok("empty copy gentle", $("heatEmptyTitle").textContent.indexOf("慢慢填") >= 0 && $("heatEmptyDesc").textContent.indexOf("不用一下子排满") >= 0);
  renderStatsHeat(emptyStats, 1);
  ok("empty week still renders 7 cells", $("weekDays").children.length === 7 && $("heatEmpty").hidden === false);

  // --- 5) 视图偏好记忆 ---
  saveFootRange(26);
  ok("foot pref saved local", localStorage.getItem("tj_foot_range") === "26" && loadFootRange() === 26);
  statsRange = loadFootRange();
  ok("statsRange restored to 26", statsRange === 26);

  // --- 6) 逾期柔和：文字“已过 · ”、class late、没有 ⚠ ---
  var lateNode = row({ id: 9, title: "拖了几天", done: false, priority: 2, due: "2026-12-20", target: "", repeat: "", doneAt: "", subs: [], subTotal: 0, subDone: 0, tags: [], files: [], notes: "", spent: 0, sticker: "" });
  var lateSpans = tFind(lateNode, "late");
  ok("overdue uses late class", lateSpans.length === 1);
  ok("overdue text 已过 · 2026-12-20 (no ⚠)", lateSpans[0].textContent === "已过 · 2026-12-20" && lateSpans[0].textContent.indexOf("⚠") < 0);
  ok("overdue tooltip gentle", lateSpans[0].title.indexOf("慢慢来") >= 0);

  // --- 7) 任务折叠：10 件默认 8 件，可展开/收起 ---
  var many = [];
  for (var ti = 0; ti < 10; ti++) many.push({ id: 100 + ti, title: "任务" + ti, done: false, priority: 2, due: "", target: "", repeat: "", doneAt: "", subs: [], subTotal: 0, subDone: 0, tags: [], files: [], notes: "", spent: 0, sticker: "" });
  $("search").value = "";
  state.sort = "id"; state.dir = "asc"; state.hideDone = false;
  taskFoldExpanded = false;
  render(many);
  ok("10 tasks folded to 8 rows", $("tasks").children.length === 8);
  ok("fold box visible with remaining 2", $("taskFold").hidden === false && $("taskFold").children[1].textContent.indexOf("展开其余 2 件") >= 0);
  $("taskFold").children[1].click();
  ok("expanded shows all 10", $("tasks").children.length === 10 && $("taskFold").children[1].textContent.indexOf("收起") >= 0);
  // 搜索时不折叠
  taskFoldExpanded = false; $("search").value = "任务";
  render(many);
  ok("no folding while searching", $("tasks").children.length === 10 && $("taskFold").hidden === true);
  $("search").value = "";

  // --- 8) 任务少：轻引导；空：两条低门槛行动 ---
  render(many.slice(0, 2));
  ok("few tasks hint shown", $("fewHint").hidden === false && $("fewHint").children[0].textContent.indexOf("只有 2 件小事") >= 0);
  ok("few hint has review/share actions", $("fewHint").children[2].children.length === 2 && $("fewHint").children[2].children[0].textContent === "写今日回顾" && $("fewHint").children[2].children[1].textContent === "做张手账卡片");
  render([]);
  ok("empty list has 2 primary actions + sample", $("tasks").children[0].children.some(function (c) { return c.className === "empty-actions"; }) && tFind($("tasks"), "empty-actions")[0].children.length === 2);
  ok("few hint hidden when empty", $("fewHint").hidden === true);
`;

const closeIdx = script.lastIndexOf("})();");
const results = [];
var full = "";
full = script.slice(0, closeIdx) + "\n" + testCode + "\n})();";
try {
  new Function("document", "window", "localStorage", "fetch", "location", "navigator", "setTimeout", "setInterval", "clearInterval", "clearTimeout", "Date", "results", full)(
    document, window, localStorage, fetch, window.location, { clipboard: null }, () => 0, () => 0, () => {}, () => {}, FakeDate, results);
} catch (err) { console.log("LOAD/RUN ERROR: " + err.stack); console.log("--- results so far ---"); console.log(results.join("\\n")); process.exit(1); }
console.log(results.join("\n"));
const failed = results.filter(r => r.startsWith("FAIL")).length;
console.log("\n" + (results.length - failed) + " passed, " + failed + " failed");
process.exit(failed ? 1 : 0);
