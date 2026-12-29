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
  function fakeCtx() {
    var ctx = { fillStyle: "", strokeStyle: "", lineWidth: 1, font: "", textAlign: "left", textBaseline: "alphabetic", globalAlpha: 1, lineCap: "butt", texts: [] };
    ["fillRect", "strokeRect", "clearRect", "beginPath", "fill", "stroke", "save", "restore", "translate", "rotate", "closePath", "moveTo", "lineTo", "bezierCurveTo", "quadraticCurveTo", "scale", "setLineDash", "roundRect", "rect", "arc", "arcTo", "ellipse", "clip"].forEach(function (k) { ctx[k] = function () {}; });
    ctx.fillText = function (t, x, y) { ctx.texts.push(String(t)); };
    ctx.measureText = function (t) { return { width: String(t).length * 20 }; };
    return ctx;
  }

  window.__testDone = (async function () {
    var today = localTodayISO();
    var origApi = api, origOpenWeekPlan = openWeekPlan, origOpenExportConfirm = openExportConfirm;

    // ===== 0) 组件与默认卡片模式 =====
    ok("weekly export card defaults to summary/share card", weeklyMode === "summary");
    ok("pfIcon references reusable paper-flower symbols", pfIcon("pf-flower-01", "pf-lg").indexOf('href="#pf-flower-01"') >= 0 && pfIcon("pf-flower-04", "pf-lg").indexOf("pf-lg") >= 0);

    // ===== 1) 任务手账卡（今日一页） =====
    localStorage.removeItem("tj_daypages");
    nookData = {
      stats: { plantInk: 12, done: 12, todayDone: 2, days: [] },
      reviews: [{ date: today, mood: "😊", text: "今天慢慢来" }],
      tasks: [
        { id: 1, title: "准备初级会计", done: false, due: today, priority: 2, tags: ["考证"], subTotal: 3, subDone: 2, repeat: "" },
        { id: 2, title: "背单词", done: true, doneAt: today, due: today, priority: 2, tags: ["考证"], subTotal: 0, subDone: 0, repeat: "" },
        { id: 3, title: "明天的事", done: false, due: addDays(1), priority: 3, tags: ["期末"], subTotal: 0, subDone: 0, repeat: "" }
      ]
    };
    renderNook();
    var tc = $("dayCard").innerHTML;
    ok("task card picks the nearest open task", tc.indexOf("准备初级会计") >= 0 && tc.indexOf("任务手账卡 · 今日一页") >= 0);
    ok("task card shows date circle, mood, tag, subtask chips", tc.indexOf("12.23") >= 0 && tc.indexOf("12月23日 周三") >= 0 && tc.indexOf("今天的心情 😊") >= 0 && tc.indexOf("考证") >= 0 && tc.indexOf("子任务 3") >= 0 && tc.indexOf("完成 2") >= 0);
    ok("task card keeps done count, note, seal and leaf icon", tc.indexOf("今天完成了 2 件小事") >= 0 && tc.indexOf("今天慢慢来") >= 0 && tc.indexOf("今日一页") >= 0 && tc.indexOf("pf-leaf-01") >= 0 && tc.indexOf("pf-flower") < 0);
    ok("task card checkbox reflects main task done state", tc.indexOf("tc-check on") < 0);
    daypagesAdd(today);
    renderNook();
    ok("collected task card shows checked page seal", $("dayCard").innerHTML.indexOf("已收下") >= 0 && $("dayCard").innerHTML.indexOf("dp-seal on") >= 0);
    localStorage.removeItem("tj_daypages");
    nookData.tasks = [{ id: 9, title: "已完成的那件", done: true, doneAt: today, due: today, priority: 2, tags: [], subTotal: 0, subDone: 0, repeat: "" }];
    renderNook();
    ok("task card falls back to a task finished today", $("dayCard").innerHTML.indexOf("已完成的那件") >= 0 && $("dayCard").innerHTML.indexOf("tc-check on") >= 0);

    // ===== 2) 周报数据 + 复盘卡 + 摘要数据 =====
    var wd = weekDates(0);
    var cardsTasks = [
      { id: 1, title: "背单词", done: true, doneAt: wd[6], due: wd[6], repeat: "", tags: ["考证"], spent: 1800 },
      { id: 2, title: "散步", done: true, doneAt: wd[5], due: "", repeat: "", tags: ["休息"], spent: 600 },
      { id: 3, title: "看综艺", done: true, doneAt: wd[4], due: "", repeat: "", tags: ["放松"], spent: 0 },
      { id: 4, title: "写周报", done: false, doneAt: "", due: wd[6], repeat: "", tags: ["复盘"], spent: 0 }
    ];
    var cardsReviews = [{ date: wd[6], mood: "😊", text: "今天慢慢来" }, { date: wd[5], mood: "😌", text: "散步真好" }];
    var cardsStats = { days: wd.map(function (d, i) { return { date: d, count: i >= 4 ? 1 : 0 }; }), leaves: [wd[1]] };
    weeklyRaw = { tasks: cardsTasks, stats: cardsStats, reviews: cardsReviews };
    weeklyWeek = 0;
    weeklyData = buildWeekly(weeklyRaw, 0);
    var rv = weeklyReviewData();
    ok("weekly review exposes next focus for the review card", rv.nextFocus === "写周报" && rv.doneCount === 3 && rv.restCount === 2 && rv.moodTop === "😊");
    renderWeeklyReview();
    var rh = $("weeklyReview").innerHTML;
    ok("review card has three designed rows + flower icons", rh.indexOf('aria-label="复盘卡"') >= 0 && rh.indexOf("本周完成") >= 0 && rh.indexOf("继续推进") >= 0 && rh.indexOf("一点心情") >= 0 && rh.indexOf("写周报") >= 0 && rh.indexOf("下计划") >= 0 && rh.indexOf("pf-flower-04") >= 0 && rh.indexOf("pf-flower-01") >= 0 && rh.indexOf("pf-leaf-01") >= 0);
    ok("review card keeps detailed stats below", rh.indexOf("本周复盘速览") >= 0 && rh.indexOf("本周到期 2 件，完成 1 件") >= 0 && rh.indexOf("这周心情：") >= 0);

    var items = weeklySummaryItems(weeklyData, weeklyRaw);
    ok("summary card lists top three topics from real tags", items.length === 3 && items[0].text === "考证" && items[1].text === "休息" && items[2].text === "放松");
    var wPartial = { dates: wd, restCount: 2, dayCounts: [0, 0, 1, 1, 1, 0, 0] };
    var dPartial = { tasks: [{ doneAt: wd[2], tags: ["考证"] }, { doneAt: wd[3], tags: ["考证"] }, { doneAt: wd[4], tags: ["考证"] }, { doneAt: wd[5], tags: [] }], reviews: [] };
    var items2 = weeklySummaryItems(wPartial, dPartial);
    ok("summary card fills missing rows with counts", items2.length === 3 && items2[0].text === "考证" && items2[1].text === "完成 4 件小事" && items2[2].text === "休息/充电 2 件");
    var emptyItems = weeklySummaryItems({ dates: wd, restCount: 0, dayCounts: [0, 0, 0, 0, 0, 0, 0] }, { tasks: [], reviews: [] });
    ok("empty week summary is gentle, three rows", emptyItems.length === 3 && emptyItems[0].text === "这周先留白，也没关系" && emptyItems[2].text === "想写的时候再开始");

    // ===== 3) 导出分享卡（摘要）默认模式画布 =====
    var ctx = fakeCtx();
    $("weeklyCanvas").width = 720; $("weeklyCanvas").height = 960;
    $("weeklyCanvas").getContext = function () { return ctx; };
    var reasonKey = weeklyReasonKey(wd[0]);
    localStorage.setItem(reasonKey, "这周想慢一点");
    $("weeklyMask").value = ""; weeklySkipReview = false;
    ctx.texts = [];
    drawWeeklySummary();
    var sumText = ctx.texts.join("");
    ok("summary canvas draws designed card title, date, items, reason and footer", sumText.indexOf("本周手账摘要") >= 0 && sumText.indexOf("12.17 – 12.23") >= 0 && sumText.indexOf("考证") >= 0 && sumText.indexOf("休息") >= 0 && sumText.indexOf("放松") >= 0 && sumText.indexOf("这周我想留下的理由") >= 0 && sumText.indexOf("这周想慢一点") >= 0 && sumText.indexOf("保持节奏，慢慢来") >= 0 && sumText.indexOf("任务手账 · 慢慢来，比较快") >= 0);
    $("weeklyMask").value = "考证"; ctx.texts = [];
    drawWeeklySummary();
    ok("summary canvas hides masked topics", ctx.texts.join("").indexOf("考证") < 0 && ctx.texts.join("").indexOf("休息") >= 0);
    $("weeklyMask").value = ""; weeklySkipReview = true; ctx.texts = [];
    drawWeeklySummary();
    ok("safe batch summary omits the reason", ctx.texts.join("").indexOf("这周想慢一点") < 0 && ctx.texts.join("").indexOf("本周手账摘要") >= 0);
    weeklySkipReview = false;
    localStorage.removeItem(reasonKey);

    var capturedConfirm = null;
    openExportConfirm = function (opts) { capturedConfirm = opts; };
    $("weeklyMask").value = "";
    weeklyDownloadConfirm();
    var confirmText = capturedConfirm ? capturedConfirm.items.join("|") + capturedConfirm.risks.join("|") : "";
    ok("summary export confirm describes share card contents", confirmText.indexOf("导出分享卡") >= 0 && confirmText.indexOf("本周主题关键词") >= 0 && confirmText.indexOf("不含任务标题与复盘原文") >= 0);
    openExportConfirm = origOpenExportConfirm;

    var origDataDraw = drawWeeklyData, origStoryDraw = drawWeeklyStory, origSummaryDraw = drawWeeklySummary;
    var draws = { data: 0, story: 0, summary: 0 };
    drawWeeklyData = function () { draws.data += 1; };
    drawWeeklyStory = function () { draws.story += 1; };
    drawWeeklySummary = function () { draws.summary += 1; };
    setWeeklyMode("story");
    var storyOk = weeklyMode === "story" && localStorage.getItem("tj_weekly_mode") === "story" && draws.story === 1;
    setWeeklyMode("data");
    var dataOk = weeklyMode === "data" && draws.data === 1;
    setWeeklyMode("summary");
    var summaryOk = weeklyMode === "summary" && draws.summary === 1 && localStorage.getItem("tj_weekly_mode") === "summary";
    ok("weekly card can switch between share card, story and data", storyOk && dataOk && summaryOk);
    drawWeeklyData = origDataDraw; drawWeeklyStory = origStoryDraw; drawWeeklySummary = origSummaryDraw;

    // ===== 4) 周计划卡（本周起三周，真实任务与休息日） =====
    var planTasks = [
      { id: 1, title: "背单词", done: false, due: "2026-12-22", doneAt: "", priority: 2, repeat: "", tags: [] },
      { id: 2, title: "写周报", done: true, due: "2026-12-23", doneAt: "2026-12-23", priority: 2, repeat: "", tags: [] },
      { id: 3, title: "刷题", done: false, due: "2026-12-24", doneAt: "", priority: 3, repeat: "", tags: [] },
      { id: 4, title: "每天碰一下", done: false, due: "", doneAt: "", priority: 2, repeat: "daily", tags: [] },
      { id: 5, title: "周复盘", done: true, due: "", doneAt: "2026-12-22", priority: 2, repeat: "weekly", tags: [] },
      { id: 6, title: "休息散步", done: false, due: "2026-12-23", doneAt: "", priority: 1, repeat: "", tags: ["休息"] },
      { id: 7, title: "四级真题", done: false, due: "2026-12-23", doneAt: "", priority: 3, repeat: "", tags: [] },
      { id: 8, title: "多出来的一件", done: false, due: "2026-12-23", doneAt: "", priority: 2, repeat: "", tags: [] }
    ];
    var plan = buildWeekPlan(planTasks, { leaves: ["2026-12-25", "2027-01-01"] }, today);
    function planDay(iso) {
      for (var wi = 0; wi < plan.weeks.length; wi++) for (var di = 0; di < 7; di++) if (plan.weeks[wi].days[di].iso === iso) return plan.weeks[wi].days[di];
      return null;
    }
    ok("week plan covers this Monday + three weeks", plan.weeks.length === 3 && plan.monday === "2026-12-21" && plan.weeks[0].days[0].iso === "2026-12-21" && plan.weeks[2].days[6].iso === "2027-01-10" && plan.rangeLabel === "12/21 – 1/10 · 本周起三周");
    var pd22 = planDay("2026-12-22"), pd23 = planDay("2026-12-23"), pd25 = planDay("2026-12-25"), pdJan1 = planDay("2027-01-01"), pd21 = planDay("2026-12-21"), pd24 = planDay("2026-12-24");
    ok("week plan shows due + done tasks; recurring tasks only when completed that day", pd22.chips.map(function (c) { return c.text; }).join("|") === "背单词|周复盘" && pd24.chips[0].text === "刷题" && pd23.chips.some(function (c) { return c.text === "每天碰一下"; }) === false);
    ok("week plan sorts open by priority, caps at three, counts overflow", pd23.chips.map(function (c) { return c.text; }).join("|") === "四级真题|多出来的一件|休息散步" && pd23.more === 1 && pd23.today === true && pd23.rest === false);
    ok("week plan marks pre-booked rest days and empty days", pd25.rest === true && pd25.chips.length === 1 && pd25.chips[0].text === "休息日" && pdJan1.rest === true && pd21.empty === true && pd21.chips.length === 0);

    api = function (p) {
      if (p.indexOf("/api/tasks") === 0) return Promise.resolve({ tasks: planTasks });
      if (p.indexOf("/api/stats") === 0) return Promise.resolve({ leaves: ["2026-12-25", "2027-01-01"] });
      return Promise.resolve({});
    };
    $("weekPlanModal").classList.remove("show");
    openWeekPlan();
    await tick(); await tick(); await tick(); await tick();
    var wph = $("weekPlanTable").innerHTML;
    ok("openWeekPlan renders three weekday-header rows + today/rest chips", $("weekPlanModal").classList.contains("show") && (wph.match(/wp-headrow/g) || []).length === 3 && wph.indexOf("wp-cell today") >= 0 && wph.indexOf("12/23 · 今天") >= 0 && wph.indexOf("wp-chip rest") >= 0 && wph.indexOf("休息日") >= 0 && wph.indexOf("背单词") >= 0 && wph.indexOf("四级真题") >= 0 && wph.indexOf("+1 件") >= 0 && wph.indexOf("每天碰一下") < 0);
    ok("week plan range label is filled", $("weekPlanRange").textContent === "12/21 – 1/10 · 本周起三周");
    var planOpened = 0;
    openWeekPlan = function () { planOpened += 1; };
    $("weeklyModal").classList.add("show");
    $("weeklyPlanBtn").click();
    ok("weekly modal button closes report and opens week plan", !$("weeklyModal").classList.contains("show") && planOpened === 1);
    openWeekPlan = origOpenWeekPlan;
    api = origApi;
    weeklyRaw = null; weeklyData = null; weeklyWeek = 0; weeklySkipReview = false;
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
    const mkt = fs.readFileSync("poject/marketing_html.h", "utf8");
    const rawChecks = [
      ["static: five reusable paper-flower SVG symbols", raw.includes('id="pf-flower-01"') && raw.includes('id="pf-flower-02"') && raw.includes('id="pf-flower-03"') && raw.includes('id="pf-flower-04"') && raw.includes('id="pf-leaf-01"') && raw.includes(".pf-icon")],
      ["static: task journal card uses design components", raw.includes("function daypageHtml") && raw.includes('aria-label="任务手账卡 · 今日一页"') && raw.includes("task-card") && raw.includes("pf-icon") && raw.includes("tc-date") && raw.includes("tc-check") && raw.includes("子任务 ")],
      ["static: review card rows + components", raw.includes('aria-label="复盘卡"') && raw.includes("本周完成") && raw.includes("继续推进") && raw.includes("一点心情") && raw.includes("下计划") && raw.includes("pf-flower-04") && raw.includes("pf-leaf-01")],
      ["static: weekly export defaults to share card summary", raw.includes('data-wmode="summary"') && raw.includes('var weeklyMode = "summary"') && raw.includes("function drawWeeklySummary") && raw.includes("function weeklySummaryItems") && raw.includes("本周手账摘要") && raw.includes("保持节奏，慢慢来") && raw.includes("导出分享卡") && raw.includes("本周主题关键词")],
      ["static: week plan card reads tasks + leaves", raw.includes('id="weekPlanModal"') && raw.includes('id="weekPlanTable"') && raw.includes('id="openWeekPlan"') && raw.includes('id="menuWeekPlan"') && raw.includes('id="weeklyPlanBtn"') && raw.includes("function buildWeekPlan") && raw.includes("function renderWeekPlan") && raw.includes("function openWeekPlan") && raw.includes("休息日") && raw.includes(".weekplan-modal") && raw.includes(".wp-headrow")],
      ["static: card design CSS", raw.includes(".task-card") && raw.includes(".wr-card") && raw.includes(".rc-row") && raw.includes(".wp-table") && raw.includes(".wp-cell.today") && raw.includes(".wp-chip.rest")],
      ["static: plans page mentions card system", mkt.includes("纸花卡片系统") && mkt.includes("周计划卡") && mkt.includes("任务手账卡") && mkt.includes("复盘卡") && mkt.includes("导出分享卡")],
      ["static: share ghost buttons keep dark text + paper border", raw.includes(".sh-btn.ghost { background: #FFFDF7; color: var(--ink); }") && raw.includes(".sh-modal .sh-btn.ghost { background: #FFFDF7; color: var(--ink); }") && raw.includes(".sh-modal .sh-btn {")],
      ["static: temp-link select stays inline on desktop", raw.includes(".sh-temp-row select { font: inherit; font-size: 12.5px; color: #5c503f; background: #FFFDF7; border: 1px solid #D9CDB4; border-radius: 8px; padding: 6px 8px; flex: 1 1 0; width: auto; min-width: 0; max-width: 100%; }") && raw.includes(".sh-modal .sh-mood .sh-btn { flex: 0 0 auto; font-size: 12px; padding: 6px 12px; align-self: flex-start; }")],
      ["static: shared modal button rule still scoped away from share buttons by overrides", raw.includes(".modal button {") && raw.includes(".sh-modal .sh-type {") && raw.includes(".sh-modal .sh-step {") && raw.includes(".sh-modal .sh-priv-opt {") && raw.includes(".sh-modal .sh-quick {")],
      ["static: task card seal is a one-line self-contained stamp", raw.includes(".tc-foot .dp-seal {\n    flex: 0 0 auto; margin-left: auto; display: inline-flex; align-items: center; justify-content: center;") && raw.includes("border: 1.5px solid #d6a18f;") && raw.includes("white-space: nowrap;") && raw.includes(".tc-foot .dp-seal.on { opacity: 1; background: rgba(216, 153, 135, .10); }")],
    ];
    rawChecks.forEach(([n, ok]) => results.push((ok ? "ok   " : "FAIL ") + n));
  } catch (err) { console.log("LOAD/RUN ERROR: " + err.stack); console.log("--- results so far ---"); console.log(results.join("\n")); process.exit(1); }
  console.log(results.join("\n"));
  const failed = results.filter(r => r.startsWith("FAIL")).length;
  console.log("\n" + (results.length - failed) + " passed, " + failed + " failed");
  process.exit(failed ? 1 : 0);
})();
