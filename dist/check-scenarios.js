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
  async function waitUntil(cond, max) {
    for (var i = 0; i < (max || 60); i++) { if (cond()) return true; await tick(); }
    return !!cond();
  }

  window.__testDone = (async function () {
    // ===== 1) 场景模板体系 =====
    var tplById = {};
    PLAN_TPL.forEach(function (t) { tplById[t.id] = t; });
    ["semester", "final14", "cert21", "rest7", "review4"].forEach(function (id) {
      ok("plan template exists: " + id, !!tplById[id]);
    });
    ok("semester template spans 16 weeks with 12 gentle tasks", !!tplById.semester && tplById.semester.days === 112 && tplById.semester.tasks.length === 12 && tplById.semester.tag === "学期" && tplById.semester.exam === false);
    ok("final14 template has 10 tasks over 14 days", !!tplById.final14 && tplById.final14.days === 14 && tplById.final14.tasks.length === 10 && tplById.final14.tag === "期末");
    ok("cert21 has daily repeating kickoff + 3 checkpoints", !!tplById.cert21 && tplById.cert21.days === 21 && tplById.cert21.tasks.length === 4 && tplById.cert21.tasks.some(function (x) { return x[3] === "daily"; }));
    ok("rest7 is all priority-1 rest tasks tagged 休息 and no countdown", !!tplById.rest7 && tplById.rest7.exam === false && tplById.rest7.tag === "休息" && tplById.rest7.tasks.length === 7 && tplById.rest7.tasks.every(function (x) { return x[2] === 1; }) && tplById.rest7.tasks.every(function (x) { return x[1].indexOf("散步") >= 0 || x[1].indexOf("综艺") >= 0 || x[1].indexOf("发呆") >= 0 || x[1].indexOf("早点睡") >= 0 || x[1].indexOf("泡杯") >= 0 || x[1].indexOf("信任的人") >= 0 || x[1].indexOf("舒服") >= 0; }));
    ok("review4 includes weekly recurring review tasks", !!tplById.review4 && tplById.review4.days === 28 && tplById.review4.exam === false && tplById.review4.tasks.some(function (x) { return x[3] === "weekly"; }) && tplById.review4.tasks.some(function (x) { return x[0] === 27; }));

    // 预览与套用：非考试模板不要求日期、不设倒计时；考试模板仍设倒计时
    var origApi = api, origRefresh = refresh, origToast = toast;
    planTplId = "rest7";
    $("planExamDate").value = "";
    planPreview();
    ok("non-exam template preview explains no countdown", $("planExamHint").textContent.indexOf("不设考试倒计时") >= 0);
    planTplId = "cet4";
    $("planExamDate").value = "2027-01-13";
    planPreview();
    ok("exam template preview still shows target countdown", $("planExamHint").textContent.indexOf("距目标日还有") >= 0);

    var addCalls = [];
    api = function (p) {
      if (p.indexOf("/api/tasks") === 0) return Promise.resolve({ tasks: [] });
      if (p.indexOf("/api/add?") === 0) { addCalls.push(decodeURIComponent(p)); return Promise.resolve({}); }
      return Promise.resolve({});
    };
    refresh = function () { return Promise.resolve(); };
    toast = function () {};
    try { localStorage.removeItem("tj_exam"); } catch (e) {}
    examRaw = "";

    planTplId = "rest7";
    $("planExamDate").value = "";
    $("planApply").disabled = false;
    $("planErr").hidden = true;
    addCalls = [];
    planApplyTasks();
    await waitUntil(function () { return addCalls.length >= 7; }, 80);
    for (var t0 = 0; t0 < 4; t0++) await tick();
    ok("rest7 applies 7 rest tasks without a target date", addCalls.length === 7 && addCalls.every(function (p) { return p.indexOf("/api/add?title=") === 0 && p.indexOf("&priority=1") >= 0 && p.indexOf("&tags=休息") >= 0 && p.indexOf("&repeat=") >= 0; }));
    ok("rest7 tasks are scheduled by day offsets", addCalls.some(function (p) { return p.indexOf("&due=" + addDays(0) + "&") >= 0; }) && addCalls.some(function (p) { return p.indexOf("&due=" + addDays(6) + "&") >= 0; }));
    ok("rest7 does not set an exam countdown", examRaw === "" && !localStorage.getItem("tj_exam"));

    addCalls = [];
    planTplId = "cert21";
    $("planExamDate").value = "2027-01-13";
    $("planApply").disabled = false;
    planApplyTasks();
    await waitUntil(function () { return addCalls.length >= 4; }, 80);
    await waitUntil(function () { return examRaw !== ""; }, 80);
    ok("cert21 adds a daily repeating task with no fixed due", addCalls.some(function (p) { return p.indexOf("&repeat=daily") >= 0 && p.indexOf("&due=&") >= 0; }));
    ok("cert21 adds 3 dated checkpoints", addCalls.filter(function (p) { return p.indexOf("&due=&") < 0 && p.indexOf("&due=") >= 0; }).length === 3);
    ok("cert21 sets exam countdown without the day count suffix", examRaw === "考证打卡|2027-01-13");
    api = origApi; refresh = origRefresh; toast = origToast;
    planTplId = "cet4";

    // ===== 2) 休息小事入口 =====
    $("restPanel").hidden = true;
    $("restToggle").setAttribute("aria-expanded", "false");
    $("restToggle").click();
    ok("rest toggle opens panel + updates aria-expanded", $("restPanel").hidden === false && $("restToggle").getAttribute("aria-expanded") === "true");
    $("restToggle").click();
    ok("rest toggle closes panel again", $("restPanel").hidden === true && $("restToggle").getAttribute("aria-expanded") === "false");

    var restCalls = [], restToasts = [], restRefreshed = 0;
    api = function (p) { restCalls.push(p); return Promise.resolve({}); };
    refresh = function () { restRefreshed += 1; return Promise.resolve(); };
    toast = function (t) { restToasts.push(t); };
    $("restPanel").hidden = false;
    $("restToggle").setAttribute("aria-expanded", "true");
    var restBtn = { dataset: { rest: "散步 10 分钟，不数步数" } };
    $("restChips").listeners.click[0]({ target: { closest: function () { return restBtn; } } });
    await tick(); await tick(); await tick();
    var restPath = decodeURIComponent(restCalls[0] || "");
    ok("rest chip adds a priority-1 task tagged 休息", restPath.indexOf("/api/add?title=散步 10 分钟，不数步数") === 0 && restPath.indexOf("priority=1") >= 0 && restPath.indexOf("tags=休息") >= 0);
    ok("rest chip toast says rest counts", restToasts.some(function (t) { return t.indexOf("休息也算一件小事") >= 0; }));
    ok("rest panel closes after logging rest", $("restPanel").hidden === true && $("restToggle").getAttribute("aria-expanded") === "false");
    ok("rest logging refreshes the list", restRefreshed === 1);
    $("restChips").listeners.click[0]({ target: { closest: function () { return null; } } });
    await tick();
    ok("click outside rest buttons is ignored", restCalls.length === 1);
    api = origApi; refresh = origRefresh; toast = origToast;

    // ===== 3) 复盘模板 =====
    var tplHeads = { daily: "今天完成的一件小事", week: "这周我完成了", final: "这周复习到哪", exam: "今天碰了哪一部分", rest: "这周我休息了什么" };
    var tplKeys = Object.keys(tplHeads);
    ok("review templates expose 5 scenario keys", tplKeys.every(function (k) { return !!REVIEW_TPLS[k]; }));
    $("reviewText").value = "";
    $("reviewHint").hidden = false;
    var allFilled = true;
    tplKeys.forEach(function (k) {
      $("reviewTplChips").listeners.click[0]({ target: { closest: function () { return { dataset: { rtpl: k } }; } } });
      if ($("reviewText").value !== REVIEW_TPLS[k] || $("reviewText").value.indexOf(tplHeads[k]) < 0) allFilled = false;
    });
    ok("clicking each review template fills its own text", allFilled);
    ok("review template hides the empty-write hint", $("reviewHint").hidden === true);
    $("reviewText").value = "已有内容";
    window.confirm = function () { return false; };
    $("reviewTplChips").listeners.click[0]({ target: { closest: function () { return { dataset: { rtpl: "week" } }; } } });
    ok("declining replace keeps existing review text", $("reviewText").value === "已有内容");
    window.confirm = function () { return true; };
    $("reviewTplChips").listeners.click[0]({ target: { closest: function () { return { dataset: { rtpl: "week" } }; } } });
    ok("confirming replace swaps in the weekly template", $("reviewText").value === REVIEW_TPLS.week);
    $("reviewText").value = "保留";
    $("reviewTplChips").listeners.click[0]({ target: { closest: function () { return { dataset: { rtpl: "nope" } }; } } });
    ok("unknown review template key is ignored", $("reviewText").value === "保留");

    // ===== 4) 周复盘统计 =====
    var wkDates = weekDates(0);
    var prevDates = weekDates(7);
    ok("week window is rolling 7 days ending today", wkDates.length === 7 && wkDates[6] === localTodayISO());
    var weeklyTasks = [
      { id: 1, title: "背单词", done: true, doneAt: wkDates[6], due: wkDates[6], repeat: "", tags: ["考证"], spent: 1800 },
      { id: 2, title: "散步 10 分钟", done: true, doneAt: wkDates[5], due: "", repeat: "", tags: ["休息"], spent: 600 },
      { id: 3, title: "看一集综艺", done: true, doneAt: wkDates[4], due: "", repeat: "", tags: ["放松"], spent: 0 },
      { id: 4, title: "写周报", done: false, doneAt: "", due: wkDates[6], repeat: "", tags: ["复盘"], spent: 0 },
      { id: 5, title: "每周日回看", done: false, doneAt: "", due: wkDates[6], repeat: "weekly", tags: ["复盘"], spent: 0 },
      { id: 6, title: "上周的大任务", done: true, doneAt: prevDates[6], due: prevDates[6], repeat: "", tags: ["考证"], spent: 7200 },
      { id: 7, title: "没记专注的小事", done: true, doneAt: wkDates[3], due: "", repeat: "", tags: ["学期"], spent: 0 },
      { id: 8, title: "期末刷题", done: true, doneAt: wkDates[2], due: "", repeat: "", tags: ["期末"], spent: 900 },
      { id: 9, title: "上周的散步", done: true, doneAt: prevDates[3], due: prevDates[3], repeat: "", tags: ["休息"], spent: 1200 }
    ];
    var dayCounts = [0, 0, 1, 1, 1, 1, 1];
    var weeklyStats = { days: wkDates.map(function (d, i) { return { date: d, count: dayCounts[i] }; }) };
    weeklyRaw = { tasks: weeklyTasks, stats: weeklyStats, reviews: [{ date: wkDates[6], mood: "", text: "今天慢慢来" }, { date: prevDates[3], mood: "", text: "上周的复盘" }] };
    weeklyWeek = 0;
    weeklyData = buildWeekly(weeklyRaw, 0);
    var rv = weeklyReviewData();
    ok("done this week counted from doneAt (5)", rv.doneCount === 5);
    ok("active days counted from week bars (5/7)", rv.activeDays === 5);
    ok("due completion rate counts only dated, non-recurring tasks (50%)", rv.dueTotal === 2 && rv.dueDone === 1 && rv.rate === 50);
    ok("focus seconds sum only tasks completed this week (3300s)", rv.focusSec === 3300);
    ok("tag focus distribution is sorted (考证 1800 > 期末 900 > 休息 600)", rv.byTag.length === 3 && rv.byTag[0].tag === "考证" && rv.byTag[0].sec === 1800 && rv.byTag[1].tag === "期末" && rv.byTag[1].sec === 900 && rv.byTag[2].tag === "休息" && rv.byTag[2].sec === 600);
    ok("top focus tasks are sorted", rv.byTask.length === 3 && rv.byTask[0].title === "背单词" && rv.byTask[0].sec === 1800 && rv.byTask[2].title === "散步 10 分钟");
    ok("rest count includes 休息 + 放松 tags (2)", rv.restCount === 2 && weeklyData.restCount === 2);
    ok("last week's reviews are not counted in this week", weeklyData.weekReviews === 1);

    renderWeeklyReview();
    var rhtml = $("weeklyReview").innerHTML;
    ok("weekly review panel shows 4 stat cells", rhtml.indexOf("本周复盘速览") >= 0 && rhtml.indexOf("<b>5</b><span>本周完成") >= 0 && rhtml.indexOf("<b>5/7</b>") >= 0 && rhtml.indexOf("<b>50%</b>") >= 0 && rhtml.indexOf("<b>55 分</b>") >= 0);
    ok("weekly review explains rate + counts rest", rhtml.indexOf("本周到期 2 件，完成 1 件") >= 0 && rhtml.indexOf("其中 <b>2</b> 件是休息 / 充电——休息也算数") >= 0);
    ok("weekly review draws tag distribution bars", rhtml.indexOf("耗时分布 · 按标签") >= 0 && rhtml.indexOf("#考证") >= 0 && rhtml.indexOf("#期末") >= 0 && rhtml.indexOf("#休息") >= 0 && rhtml.indexOf("width:100%") >= 0 && rhtml.indexOf("width:50%") >= 0);
    ok("weekly review lists top focus tasks", rhtml.indexOf("专注最多") >= 0 && rhtml.indexOf("《背单词》30 分") >= 0 && rhtml.indexOf("《期末刷题》15 分") >= 0);
    ok("weekly review offers weekly review CTA", rhtml.indexOf("wrWrite") >= 0 && rhtml.indexOf("套「周复盘」模板") >= 0);

    $("weeklyMask").value = "";
    var wtxt = weeklyTextReport();
    ok("weekly text report has review summary", wtxt.indexOf("复盘速览：") >= 0 && wtxt.indexOf("到期任务完成率：50%（完成 1 / 到期 2 件）") >= 0 && wtxt.indexOf("专注时长：55 分钟（#考证 30 分、#期末 15 分、#休息 10 分）") >= 0 && wtxt.indexOf("休息 / 充电：2 件（休息也算数）") >= 0);
    ok("weekly text report lists top focus tasks", wtxt.indexOf("专注最多：《背单词》30 分") >= 0);
    $("weeklyMask").value = "背单词";
    wtxt = weeklyTextReport();
    ok("weekly text report masks focus task titles", wtxt.indexOf("含遮挡词，已隐藏") >= 0 && wtxt.indexOf("背单词") < 0);
    $("weeklyMask").value = "";

    // 周复盘 CTA → 打开今日复盘并套用「周复盘」模板
    var wrBtn = $("wrWrite");
    ok("weekly CTA button is bound", !!wrBtn && !!wrBtn.listeners.click && wrBtn.listeners.click.length > 0);
    var reviewItems = [], reviewToasts = [], reviewApiCalls = [];
    api = function (p) {
      reviewApiCalls.push(p);
      if (p.indexOf("/api/stats") === 0) return Promise.resolve({ today: localTodayISO(), todayDone: 2 });
      if (p.indexOf("/api/reviews") === 0) return Promise.resolve({ items: reviewItems });
      return Promise.resolve({});
    };
    toast = function (t) { reviewToasts.push(t); };
    $("weeklyModal").classList.add("show");
    $("reviewModal").classList.remove("show");
    $("reviewText").value = "";
    pendingReviewTpl = "";
    wrBtn.listeners.click[wrBtn.listeners.click.length - 1].call(wrBtn, { target: wrBtn });
    await waitUntil(function () { return $("reviewText").value === REVIEW_TPLS.week; }, 80);
    ok("weekly CTA closes weekly modal and pre-fills weekly review template", !$("weeklyModal").classList.contains("show") && $("reviewModal").classList.contains("show") && $("reviewText").value === REVIEW_TPLS.week && pendingReviewTpl === "" && $("reviewHint").hidden === true);

    $("reviewText").value = "";
    reviewItems = [{ date: localTodayISO(), mood: "", text: "今天已有小记" }];
    reviewToasts = [];
    pendingReviewTpl = "week";
    openReview();
    await waitUntil(function () { return $("reviewText").value === "今天已有小记"; }, 80);
    for (var t1 = 0; t1 < 4; t1++) await tick();
    ok("weekly CTA does not overwrite an existing daily review", $("reviewText").value === "今天已有小记" && pendingReviewTpl === "" && reviewToasts.some(function (t) { return t.indexOf("今天已有小记") >= 0; }));
    reviewItems = [];
    api = origApi; toast = origToast; pendingReviewTpl = "";
    $("reviewModal").classList.remove("show");
    $("weeklyModal").classList.remove("show");

    // 周报提示与换周
    var origDraw = drawWeekly;
    drawWeekly = function () {};
    refreshWeeklyView();
    ok("weekly hint shows completions, active days and rest", $("weeklyHint").textContent.indexOf("完成 5 件") >= 0 && $("weeklyHint").textContent.indexOf("有记录 5 天") >= 0 && $("weeklyHint").textContent.indexOf("休息/充电 2 件") >= 0);
    ok("refresh renders the weekly review panel", $("weeklyReview").innerHTML.indexOf("本周复盘速览") >= 0);
    weeklyWeek = -1;
    var rvPrev = weeklyReviewData();
    ok("previous week switch uses last week's window", rvPrev.dates[6] === prevDates[6] && rvPrev.doneCount === 2 && rvPrev.restCount === 1 && rvPrev.focusSec === 8400 && rvPrev.rate === 100 && rvPrev.dueTotal === 2);
    refreshWeeklyView();
    ok("previous week panel shows last week's 2 done + 100%", $("weeklyReview").innerHTML.indexOf("<b>2</b><span>本周完成") >= 0 && $("weeklyReview").innerHTML.indexOf("<b>100%</b>") >= 0 && $("weeklyHint").textContent.indexOf("1 周前") >= 0);

    // 空白一周：不伪造 0%，诚实说明
    weeklyWeek = 0;
    weeklyRaw = {
      tasks: weeklyTasks.filter(function (t) { return t.id === 6 || t.id === 9; }),
      stats: { days: wkDates.map(function (d) { return { date: d, count: 0 }; }) },
      reviews: []
    };
    weeklyData = buildWeekly(weeklyRaw, 0);
    refreshWeeklyView();
    var emptyHtml = $("weeklyReview").innerHTML;
    ok("empty week shows — and explains why", emptyHtml.indexOf("—") >= 0 && emptyHtml.indexOf("本周没有设截止日的任务，完成率不适用") >= 0 && emptyHtml.indexOf("这周还没记休息的小事") >= 0 && emptyHtml.indexOf("还没有专注记录") >= 0);
    ok("empty week does not fabricate a rate or tag distribution", emptyHtml.indexOf("0%") < 0 && emptyHtml.indexOf("耗时分布 · 按标签") < 0);
    var etxt = weeklyTextReport();
    ok("empty week text report is honest", etxt.indexOf("到期任务完成率：本周没有设截止日的任务（不适用）") >= 0 && etxt.indexOf("专注时长：0 分钟（还没有专注记录）") >= 0 && etxt.indexOf("休息 / 充电：0 件") >= 0);
    drawWeekly = origDraw;
    weeklyRaw = null;
    weeklyData = null;
    weeklyWeek = 0;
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
    const count = (s, sub) => s.split(sub).length - 1;
    const rawChecks = [
      ["static: rest quick entry markup + 6 suggestions + gentle copy", raw.includes('id="restToggle"') && raw.includes('id="restPanel"') && raw.includes('id="restChips"') && count(raw, 'data-rest="') === 6 && raw.includes("休息也是手账的一部分") && raw.includes("不带着愧疚") && raw.includes("休息也算数")],
      ["static: five scenario templates wired into PLAN_TPL", raw.includes('id: "semester"') && raw.includes('id: "final14"') && raw.includes('id: "cert21"') && raw.includes('id: "rest7"') && raw.includes('id: "review4"') && raw.includes("学期计划 · 16 周") && raw.includes("期末复习 · 14 天") && raw.includes("考证打卡 · 21 天") && raw.includes("休息充电 · 7 天") && raw.includes("周复盘 · 4 周")],
      ["static: plan apply supports repeat + optional countdown", raw.includes('var repeat = item[3] || "";') && raw.includes("if (tpl.exam !== false) setExam") && raw.includes("&repeat=") && raw.includes("tpl.exam !== false && !/^\\d{4}-\\d{2}-\\d{2}$/.test(dateStr)")],
      ["static: non-exam preview wording", raw.includes("这个模板不设考试倒计时")],
      ["static: review template chips + five scenario templates", raw.includes('id="reviewTplChips"') && count(raw, 'data-rtpl="') === 5 && raw.includes('data-rtpl="daily"') && raw.includes('data-rtpl="week"') && raw.includes('data-rtpl="final"') && raw.includes('data-rtpl="exam"') && raw.includes('data-rtpl="rest"') && raw.includes("这周我休息了什么")],
      ["static: weekly review container + renderer + text report", raw.includes('id="weeklyReview"') && raw.includes("function weeklyReviewData()") && raw.includes("function renderWeeklyReview()") && raw.includes("复盘速览：") && raw.includes("还没有专注记录")],
      ["static: weekly rest counter + hint + CTA", raw.includes("restCount: restCount") && raw.includes("休息/充电 ") && raw.includes("renderWeeklyReview();") && raw.includes('id="wrWrite"') && raw.includes("套「周复盘」模板") && raw.includes("pendingReviewTpl")],
      ["static: scenario CSS", raw.includes(".rest-panel {") && raw.includes(".review-tpls {") && raw.includes(".weekly-review .wr-grid") && raw.includes(".weekly-review .wr-actions")],
      ["static: labels renamed to scenario templates + weekly review", raw.includes("计划与场景模板") && raw.includes("本周周报 / 周复盘") && raw.includes("本周手账周报 · 周复盘") && raw.includes("或「散步 10 分钟」")],
      ["static: plans landing page covers scenario templates + rest + weekly review", fs.readFileSync("poject/marketing_html.h", "utf8").includes('id="semester"') && fs.readFileSync("poject/marketing_html.h", "utf8").includes('id="final14"') && fs.readFileSync("poject/marketing_html.h", "utf8").includes('id="cert21"') && fs.readFileSync("poject/marketing_html.h", "utf8").includes('id="rest7"') && fs.readFileSync("poject/marketing_html.h", "utf8").includes('id="review4"') && fs.readFileSync("poject/marketing_html.h", "utf8").includes("周报 · 周复盘：用数据看见自己") && fs.readFileSync("poject/marketing_html.h", "utf8").includes("休息也算数") && fs.readFileSync("poject/marketing_html.h", "utf8").includes("计划与场景模板 / 倒计时")],
      ["static: server still accepts repeat on add", fs.readFileSync("poject/server.cpp", "utf8").includes('const std::string repeat = queryValue(query, "repeat");')],
    ];
    rawChecks.forEach(([n, ok]) => results.push((ok ? "ok   " : "FAIL ") + n));
  } catch (err) { console.log("LOAD/RUN ERROR: " + err.stack); console.log("--- results so far ---"); console.log(results.join("\n")); process.exit(1); }
  console.log(results.join("\n"));
  const failed = results.filter(r => r.startsWith("FAIL")).length;
  console.log("\n" + (results.length - failed) + " passed, " + failed + " failed");
  process.exit(failed ? 1 : 0);
})();
