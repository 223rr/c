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
  function makeDays(counts) {
    var out = [];
    for (var i = 0; i < counts.length; i++) out.push({ date: addDays(-(counts.length - 1 - i)), count: counts[i] });
    return out;
  }
  function fakeCtx() {
    var ctx = { fillStyle: "", strokeStyle: "", lineWidth: 1, font: "", textAlign: "left", textBaseline: "alphabetic", texts: [] };
    ["fillRect", "strokeRect", "clearRect", "beginPath", "fill", "stroke", "save", "restore", "translate", "rotate", "moveTo", "lineTo", "arc", "arcTo", "closePath", "roundRect", "rect", "setLineDash", "quadraticCurveTo", "bezierCurveTo", "clip"].forEach(function (k) { ctx[k] = function () {}; });
    ctx.fillText = function (t, x, y) { ctx.texts.push({ t: String(t), x: x, y: y }); };
    ctx.strokeText = function (t, x, y) { ctx.texts.push({ t: String(t), x: x, y: y }); };
    ctx.measureText = function (t) { return { width: String(t).length * 22 }; };
    return ctx;
  }

  window.__testDone = (async function () {
    var tgToday = localTodayISO();
    var tgOrigApi = api, tgOrigToast = toast, tgOrigOpenStats = openStats, tgOrigAnimate = animateNumber, tgOrigShowTip = showTip;

    // ===== 1) 假条与连续：只衔接，不计数，不事后补 =====
    var s1 = streakInfoOfStats({ days: makeDays([0, 1, 1]), leaves: [] });
    ok("streak counts today + yesterday when written", s1.streak === 2 && s1.leavesUsed === 0);
    var s2 = streakInfoOfStats({ days: makeDays([0, 1, 1, 0]), leaves: [] });
    ok("today not yet written does not reset the streak", s2.streak === 2 && s2.leavesUsed === 0);
    var s3 = streakInfoOfStats({ days: makeDays([0, 1, 1, 0]), leaves: [tgToday] });
    ok("pre-booked leave today bridges and is not counted as done", s3.streak === 2 && s3.leavesUsed === 1);
    var s4 = streakInfoOfStats({ days: makeDays([0, 1, 1, 0, 0]), leaves: [addDays(-1)] });
    ok("pre-booked leave bridges a skipped day", s4.streak === 2 && s4.leavesUsed === 1);
    var s5 = streakInfoOfStats({ days: makeDays([0, 1, 1, 0, 0]), leaves: [] });
    ok("unbooked skipped day resets the streak", s5.streak === 0);
    var s6 = streakInfoOfStats({ days: makeDays([1, 0, 0, 0]), leaves: [addDays(-2), addDays(-1)] });
    ok("two leave days bridge without inflating the count", s6.streak === 1 && s6.leavesUsed === 2);
    var s7 = streakInfoOfStats({ days: makeDays([1, 0, 1]), leaves: [addDays(-1)] });
    ok("a completed day next to leave counts itself", s7.streak === 2 && s7.leavesUsed === 1);
    var s8 = streakInfoOfStats({ days: makeDays([1, 0, 0]), leaves: [addDays(-1)] });
    ok("leave only bridges; it is not a streak day by itself", s8.streak === 1 && s8.leavesUsed === 1);
    ok("recent active days and completion counts use the last N days",
      recentActiveDays({ days: makeDays([0, 1, 2, 0, 0, 1, 1, 0, 1, 0]) }, 84) === 5 &&
      recentActiveDays({ days: makeDays([0, 1, 2, 0, 0, 1, 1, 0, 1, 0]) }, 7) === 3 &&
      recentDoneCount({ days: makeDays([0, 1, 2, 0, 0, 1, 1, 0, 1, 0]) }, 7) === 3);

    // ===== 2) 进度足迹：近 12 周为主、连续降级、假条面板 =====
    var tgStats = {
      today: tgToday, todayDone: 2, todayTotal: 3, done: 20, done12w: 12, bestStreak: 4, streak: 3,
      days: makeDays([0, 1, 2, 0, 0, 1, 1, 0, 1, 0]),
      leaves: [addDays(-2), addDays(10)]
    };
    animateNumber = function (el, target, suffix) { if (el) el.textContent = Math.round(Number(target) || 0) + (suffix || ""); };
    api = function (p) {
      if (p.indexOf("/api/stats") === 0) return Promise.resolve(tgStats);
      if (p.indexOf("/api/reviews") === 0) return Promise.resolve({ items: [] });
      return Promise.resolve({});
    };
    $("statsModal").classList.remove("show");
    if ($("openStats")) $("openStats").setAttribute("aria-disabled", "false");
    openStats();
    await tick(); await tick(); await tick(); await tick();
    ok("stats modal shows 12-week done + active days as primary cards", $("statTotal").textContent === "12" && $("statActive").textContent === "5" && $("statToday").textContent === "2");
    ok("streak is demoted with leave-bridge hint; best stays secondary", $("statStreak").textContent === "3" && $("statBest").textContent === "4" && $("statStreakSub").textContent.indexOf("1 张假条") >= 0);
    loadRails(null, tgStats);
    ok("rail shows active days this week instead of streak", $("railStreak").textContent === "这周写了 3 天");
    ok("leave panel shows current-month quota + upcoming leave", $("leaveQuota").textContent === "本月还有 1 张" && nText($("leaveList")).indexOf("1月2日") >= 0 && $("leaveList").children.length === 1 && $("leaveDate").min === addDays(1) && $("leaveDate").max === addDays(365));
    ok("leave hint starts with a future-date instruction", $("leaveDateHint").textContent.indexOf("先选一个未来的日期") >= 0);

    lastStats = { leaves: [tgToday, addDays(2)] };
    renderLeaves(lastStats);
    ok("today's leave shows as active and has no cancel button", $("leaveQuota").textContent === "本月 2 张已用完" && nText($("leaveList")).indexOf("今天安心歇") >= 0 && $("leaveList").children[0].children.every(function (c) { return c.tagName !== "BUTTON"; }));
    ok("future leave gets a cancel button", $("leaveList").children[1].children.some(function (c) { return c.tagName === "BUTTON"; }) && $("leaveList").children[1].children.some(function (c) { return c.dataset.leaveCancel === addDays(2); }));
    animateNumber = tgOrigAnimate;

    // ===== 3) 假条提交 / 撤回：只能提前、客户端的月额度与消息 =====
    var tgCalls = [], tgToasts = [];
    api = function (p) { tgCalls.push(decodeURIComponent(p)); return Promise.resolve({ ok: true }); };
    toast = function (t) { tgToasts.push(t); };
    openStats = function () { tgToasts.push("__refresh__"); return Promise.resolve(); };
    $("statsModal").classList.remove("show");
    lastStats = { leaves: ["2026-12-24"] };
    $("leaveMsg").hidden = true; $("leaveMsg").textContent = "";
    $("leaveDate").value = tgToday;
    submitLeave();
    ok("leave booking rejects today (must be planned ahead)", tgCalls.length === 0 && !$("leaveMsg").hidden && $("leaveMsg").textContent.indexOf("只能提前") >= 0);
    lastStats = { leaves: ["2026-12-24", "2026-12-25"] };
    $("leaveDate").value = "2026-12-26";
    submitLeave();
    ok("leave booking rejects a third leave in the same month", tgCalls.length === 0 && $("leaveMsg").textContent.indexOf("2 张假条已经用完了") >= 0);
    lastStats = { leaves: [] };
    $("leaveDate").value = "2027-01-02";
    $("leaveMsg").hidden = true;
    submitLeave();
    await tick(); await tick();
    ok("leave booking calls /api/leave/add with date + today for pre-use check", (tgCalls[0] || "").indexOf("/api/leave/add?date=2027-01-02&today=" + tgToday) === 0);
    ok("leave booking toasts and refreshes stats", tgToasts.some(function (t) { return t.indexOf("假条贴好了") >= 0; }) && tgToasts.indexOf("__refresh__") >= 0);
    tgCalls = []; tgToasts = [];
    window.confirm = function () { return true; };
    $("leaveList").listeners.click[0]({ target: { closest: function () { return { dataset: { leaveCancel: "2027-01-02" } }; } } });
    await tick(); await tick();
    ok("cancel future leave calls /api/leave/cancel", (tgCalls[0] || "").indexOf("/api/leave/cancel?date=2027-01-02&today=" + tgToday) === 0 && tgToasts.some(function (t) { return t.indexOf("已撤回假条") >= 0; }));
    api = tgOrigApi; toast = tgOrigToast; openStats = tgOrigOpenStats; lastStats = null;
    window.confirm = function () { return true; };

    // ===== 4) 搭子边界：只到「仅搭子」，不再展示连续 =====
    syncCurtain("buddies");
    ok("buddy privacy copy no longer promises streak visibility", $("privacyState").textContent.indexOf("看不到具体任务和连续天数") >= 0 && $("privacyState").textContent.indexOf("是否在写") >= 0);
    syncCurtain("public");
    ok("legacy public privacy is shown as buddies-only", $("privacyState").textContent.indexOf("仅搭子") >= 0 && $("privacyState").textContent.indexOf("公开") < 0);

    // ===== 5) 复盘：点一句就成文 =====
    $("reviewText").value = "";
    $("reviewHint").hidden = false;
    $("reviewPrompts").listeners.click[0]({ target: { closest: function () { return { dataset: { prompt: "今天有一件小事，值得记下来。" } }; } } });
    ok("review prompt inserts a complete gentle sentence", $("reviewText").value === "今天有一件小事，值得记下来。" && $("reviewHint").hidden === true);
    $("reviewPrompts").listeners.click[0]({ target: { closest: function () { return { dataset: { prompt: "明天只做一件最小的事，不贪多。" } }; } } });
    ok("second review prompt starts on a new line", $("reviewText").value.split(String.fromCharCode(10)).length === 2 && $("reviewText").value.indexOf("明天只做一件最小的事") > 0);

    // ===== 6) 回归提示：歇了几天 + 本周完成 + 假条 =====
    $("guide").hidden = true; $("tipCard").hidden = true;
    var tgTip = null;
    showTip = function (o) { tgTip = o; };
    localStorage.removeItem("tj_back_seen");
    var tgBackDays = makeDays([0, 0, 0, 0, 0, 1, 0, 0, 0, 0]);
    maybeGentleNudges({ todayDone: 0, days: tgBackDays, leaves: [] });
    ok("comeback tip counts days away and this week's small wins", !!tgTip && tgTip.title.indexOf("歇了 4 天") >= 0 && tgTip.text.indexOf("这周还是完成了 1 件小事") >= 0);
    tgTip = null;
    localStorage.removeItem("tj_back_seen");
    maybeGentleNudges({ todayDone: 0, days: tgBackDays, leaves: [addDays(-2)] });
    ok("comeback tip recognizes pre-planned rest days", !!tgTip && tgTip.title.indexOf("休息好啦") >= 0 && tgTip.text.indexOf("提前留的 1 天休息日") >= 0);
    showTip = tgOrigShowTip; $("guide").hidden = false; $("tipCard").hidden = false;
    localStorage.removeItem("tj_back_seen");

    // ===== 7) 周报：手账体叙事 / 理由 / 心情 / 遮挡 / 数据版切换 =====
    weeklyMode = "story";
    ok("weekly image can be shown in narrative story mode", weeklyMode === "story");
    var tgWkDates = weekDates(0);
    var tgPrevDates = weekDates(7);
    var tgWkCounts = [0, 0, 1, 1, 1, 1, 1];
    var tgStoryTasks = [
      { id: 1, title: "背单词", done: true, doneAt: tgWkDates[6], due: tgWkDates[6], repeat: "", tags: ["考证"], spent: 1800 },
      { id: 2, title: "散步 10 分钟", done: true, doneAt: tgWkDates[5], due: "", repeat: "", tags: ["休息"], spent: 600 },
      { id: 3, title: "看一集综艺", done: true, doneAt: tgWkDates[4], due: "", repeat: "", tags: ["放松"], spent: 0 },
      { id: 4, title: "写周报", done: false, doneAt: "", due: tgWkDates[6], repeat: "", tags: ["复盘"], spent: 0 },
      { id: 5, title: "没记专注的小事", done: true, doneAt: tgWkDates[3], due: "", repeat: "", tags: ["学期"], spent: 0 },
      { id: 6, title: "期末刷题", done: true, doneAt: tgWkDates[2], due: "", repeat: "", tags: ["期末"], spent: 900 },
      { id: 7, title: "上周的散步", done: true, doneAt: tgPrevDates[3], due: tgPrevDates[3], repeat: "", tags: ["休息"], spent: 1200 }
    ];
    var tgStoryReviews = [
      { date: tgWkDates[6], mood: "😊", text: "今天慢慢来" },
      { date: tgWkDates[5], mood: "😊", text: "散步真好" },
      { date: tgWkDates[4], mood: "😌", text: "看综艺" }
    ];
    var tgStoryStats = { days: tgWkDates.map(function (d, i) { return { date: d, count: tgWkCounts[i] }; }), leaves: [tgWkDates[1]] };
    weeklyRaw = { tasks: tgStoryTasks, stats: tgStoryStats, reviews: tgStoryReviews };
    weeklyWeek = 0;
    weeklyData = buildWeekly(weeklyRaw, 0);
    var tgRv = weeklyReviewData();
    ok("weekly summary includes mood counts + planned leave days", tgRv.moodDays === 3 && tgRv.moodTop === "😊" && tgRv.moodList[0].mood === "😊" && tgRv.moodList[0].count === 2 && tgRv.leavesInWeek === 1);
    renderWeeklyReview();
    var tgRhtml = $("weeklyReview").innerHTML;
    ok("weekly panel shows a mood strip", tgRhtml.indexOf("这周心情：") >= 0 && tgRhtml.indexOf("😊 ×2") >= 0 && tgRhtml.indexOf("😌 ×1") >= 0 && tgRhtml.indexOf("wr-moods") >= 0);

    var tgCtx = fakeCtx();
    $("weeklyCanvas").width = 720; $("weeklyCanvas").height = 960;
    $("weeklyCanvas").getContext = function () { return tgCtx; };
    var tgReasonKey = weeklyReasonKey(tgWkDates[0]);
    localStorage.removeItem(tgReasonKey);
    $("weeklyReason").value = "这周想记住普通的一天";
    $("weeklyReason").listeners.input[0].call($("weeklyReason"), {});
    ok("reason input saves per week", localStorage.getItem(tgReasonKey) === "这周想记住普通的一天");

    $("weeklyMask").value = "";
    var tgText = weeklyTextReport();
    ok("weekly text report includes mood, leave and reason", tgText.indexOf("心情：😊 2 天、😌 1 天") >= 0 && tgText.indexOf("假条：这周用了 1 天休息日") >= 0 && tgText.indexOf("这周想留下的理由：这周想记住普通的一天") >= 0);

    var tgStory = weeklyStoryFor(weeklyData, weeklyRaw);
    var tgJoined = tgStory.lines.join("|");
    ok("narrative uses real counts, best day, rest/leave, focus and moods",
      tgJoined.indexOf("这周你写下了 5 件小事，分布在 5 天里。") >= 0 &&
      tgJoined.indexOf("最投入的一天是") >= 0 &&
      tgJoined.indexOf("有 2 件是休息和充电，还提前贴了 1 张假条——休息也算数。") >= 0 &&
      tgJoined.indexOf("专注了 55 分钟") >= 0 &&
      tgJoined.indexOf("心情里出现最多的是 😊") >= 0 &&
      tgStory.quote === "今天慢慢来" && tgStory.foot.indexOf("本周完成 5 件") >= 0);

    tgCtx.texts = []; $("weeklyMask").value = ""; weeklySkipReview = false;
    drawWeeklyStory();
    var tgCanvasText = tgCtx.texts.map(function (x) { return x.t; }).join("");
    ok("story canvas draws title, narrative, quote, reason and footnote",
      tgCanvasText.indexOf("任务手账 · 这一周") >= 0 && tgCanvasText.indexOf("这周你写下了 5 件小事") >= 0 &&
      tgCanvasText.indexOf("休息也算数") >= 0 && tgCanvasText.indexOf("今天慢慢来") >= 0 &&
      tgCanvasText.indexOf("这周我想留下的理由") >= 0 && tgCanvasText.indexOf("这周想记住普通的一天") >= 0 &&
      tgCanvasText.indexOf("本周完成 5 件") >= 0 && tgCanvasText.indexOf("慢慢来，比较快") >= 0);

    $("weeklyMask").value = "慢慢来"; tgCtx.texts = [];
    drawWeeklyStory();
    var tgMaskedText = tgCtx.texts.map(function (x) { return x.t; }).join("");
    ok("mask word hides the review quote from the story canvas", tgMaskedText.indexOf("今天慢慢来") < 0 && tgMaskedText.indexOf("任务手账 · 这一周") >= 0);
    $("weeklyMask").value = "";

    var tgOrigDataDraw = drawWeeklyData, tgOrigStoryDraw = drawWeeklyStory;
    var tgDraws = { data: 0, story: 0 };
    drawWeeklyData = function () { tgDraws.data += 1; };
    drawWeeklyStory = function () { tgDraws.story += 1; };
    setWeeklyMode("data");
    ok("weekly image can switch to data version and remembers choice", weeklyMode === "data" && localStorage.getItem("tj_weekly_mode") === "data" && tgDraws.data === 1);
    setWeeklyMode("story");
    ok("weekly image can switch back to story version", weeklyMode === "story" && tgDraws.story === 1 && localStorage.getItem("tj_weekly_mode") === "story");
    drawWeeklyData = tgOrigDataDraw; drawWeeklyStory = tgOrigStoryDraw;

    var tgEmptyRaw = { tasks: [], stats: { days: tgWkDates.map(function (d) { return { date: d, count: 0 }; }) }, reviews: [] };
    var tgEmptyStory = weeklyStoryFor(buildWeekly(tgEmptyRaw, 0), tgEmptyRaw);
    ok("empty week story is gentle, not fabricated", tgEmptyStory.lines[0] === "这周没有完成记录，也没关系。" && tgEmptyStory.quote === "" && tgEmptyStory.foot.indexOf("这周没有完成记录") >= 0);

    localStorage.removeItem(tgReasonKey);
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
    const srv = fs.readFileSync("poject/server.cpp", "utf8");
    const rawChecks = [
      ["static: stats cards lead with 12-week done/active, streak is soft", raw.includes('id="statActive"') && raw.includes('id="statsSecondary"') && raw.includes('id="statStreakSub"') && raw.includes("近 12 周完成") && raw.includes("有记录的天") && raw.includes("连着写") && raw.includes("最佳连续") && raw.includes("body.gentle-hide-stats .foot-stat.stat-soft")],
      ["static: leave panel markup + pre-booking copy", raw.includes('id="leaveCard"') && raw.includes('id="leaveDate"') && raw.includes('id="leaveAdd"') && raw.includes('id="leaveList"') && raw.includes("只能提前贴给未来的某一天") && raw.includes("过了那天就不能补")],
      ["static: leave markers in footprint", raw.includes(".leave-card {") && raw.includes(".wd-cell.rest") && raw.includes(".yw-cell.has-leave") && raw.includes("已预约休息日")],
      ["static: narrative weekly mode + per-week reason", raw.includes('id="weeklyMode"') && raw.includes('data-wmode="story"') && raw.includes('data-wmode="data"') && raw.includes('id="weeklyReason"') && raw.includes("手账体 · 叙事") && raw.includes("手账体 · 只记普通日子") && raw.includes("function weeklyStoryFor") && raw.includes("function weeklyReasonFor") && raw.includes("tj_weekly_mode") && raw.includes("这周我想留下的理由")],
      ["static: weekly mood strip + gentle review starters", raw.includes("function weeklyMoodSummary") && raw.includes("这周心情：") && raw.includes(".wr-moods") && raw.includes("今天有一件小事，值得记下来。") && raw.includes("明天只做一件最小的事，不贪多。") && !raw.includes("最想完成、却没做成的是")],
      ["static: buddy boundary no streak/public tier", raw.includes("看不到具体任务和连续天数") && !raw.includes("item.streak") && !raw.includes("连续打卡") && !raw.includes("已设为公开") && srv.includes("wanted == \"public\" ? \"buddies\" : wanted") && srv.includes("it->second == \"private\" ? \"private\" : \"buddies\"") && !srv.includes("<< state.streak")],
      ["static: server leave API + validation", srv.includes('"/api/leave/add", "/api/leave/cancel"') && srv.includes("leavesFile") && srv.includes("loadLeaveDays") && srv.includes("saveLeaveDays") && srv.includes("只能提前贴给未来的休息日；当天和过去不能补") && srv.includes("这个月的 2 张假条已经用完了") && srv.includes("已经到期的假条不能撤回")],
      ["static: stats API exposes streak/leaves and bridges leave in best streak", srv.includes(',\\"streak\\":') && srv.includes(',\\"leaves\\":[') && srv.includes("leaveDates")],
      ["static: privacy page reflects leave + buddy visibility", srv.includes("只能提前预约，不能当天补或事后补") && srv.includes("看不到具体任务和连续天数") && srv.includes("leaves.txt") && srv.includes("更新日期：2026-12-29")],
      ["static: comeback tip uses gap + weekly wins + leave", raw.includes("歇了 \" + gap + \" 天，又回来啦") && raw.includes("休息好啦，欢迎回来") && raw.includes("提前留的 ") && raw.includes("这周还是完成了 ")],
      ["static: monthly report softens streak wording", raw.includes("本月最长连着写") && raw.includes("leaveSetOf(stats)")],
      ["static: weekly confirm copy mentions story/data", raw.includes("手账体（叙事）") && raw.includes("手账体里的理由也会一并带上")],
    ];
    rawChecks.forEach(([n, ok]) => results.push((ok ? "ok   " : "FAIL ") + n));
  } catch (err) { console.log("LOAD/RUN ERROR: " + err.stack); console.log("--- results so far ---"); console.log(results.join("\n")); process.exit(1); }
  console.log(results.join("\n"));
  const failed = results.filter(r => r.startsWith("FAIL")).length;
  console.log("\n" + (results.length - failed) + " passed, " + failed + " failed");
  process.exit(failed ? 1 : 0);
})();
