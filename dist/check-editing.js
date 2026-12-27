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
  function tFind(root, cls) {
    var out = [];
    (function walk(n) { (n.children || []).forEach(function (c) { if (String(c.className || "").split(/\\s+/).indexOf(cls) >= 0) out.push(c); walk(c); }); })(root);
    return out;
  }
  function tick() { return new Promise(function (r) { setTimeout(r, 0); }); }
  window.__testDone = (async function () {
    // ===== 1) 截止日可选 =====
    ok("due defaults empty (no forced deadline)", $("due").value === "");
    $("repeat").value = "daily"; syncRepeatFields();
    ok("repeat hides date chips", $("chipDue").hidden === true && $("chipTarget").hidden === true);
    $("repeat").value = ""; syncRepeatFields();
    ok("clearing repeat keeps due empty", $("due").value === "");
    var origApi = api, origRefresh = refresh, captured = "";
    api = function (p) { captured = p; return Promise.resolve({ id: 99 }); };
    refresh = function () { return Promise.resolve(); };
    $("title").value = "随手记一个想法"; $("due").value = ""; $("target").value = ""; $("repeat").value = ""; $("tags").value = "";
    $("addForm").listeners.submit[0]({ preventDefault: function () {} });
    ok("submit without due sends due=&target=", captured.indexOf("due=&target=") >= 0);
    $("title").value = "有期限的事"; $("due").value = "2026-12-25";
    $("addForm").listeners.submit[0]({ preventDefault: function () {} });
    ok("submit with due sends the date", captured.indexOf("due=2026-12-25") >= 0);
    api = origApi; refresh = origRefresh;

    // ===== 2) 完成反馈三档 =====
    ok("fx default calm", fxMode === "calm");
    applyFx("off");
    ok("fx off stored", localStorage.getItem("tj_fx") === "off" && $("fxSel").value === "off");
    var before = document.body.children.length;
    spawnConfetti();
    ok("confetti skipped when off", document.body.children.length === before);
    applyFx("full");
    spawnConfetti();
    ok("confetti only in full mode", document.body.children.length > before);
    document.body.children = [];
    var calls = [];
    api = function (p) { calls.push(p); return Promise.resolve({}); };
    refresh = function () { return Promise.resolve(); };
    applyFx("off");
    var t = { id: 55, title: "完成测试", done: false, priority: 2, due: "", target: "", repeat: "", doneAt: "", subs: [], subTotal: 0, subDone: 0, tags: [], files: [], notes: "", spent: 0, sticker: "" };
    var li = row(t);
    var chk = tFind(li, "check")[0];
    chk.click();
    ok("fx off: completes immediately, no done animation class", calls.some(function (p) { return p.indexOf("/api/done?id=55") >= 0; }) && !li.classList.contains("done"));
    calls = [];
    applyFx("calm");
    var li2 = row(t); var chk2 = tFind(li2, "check")[0]; chk2.click();
    ok("fx calm: line-through animation path, request delayed", li2.classList.contains("done") && calls.length === 0);
    applyFx("calm"); api = origApi; refresh = origRefresh;

    // ===== 3) 自动保存 / 本机草稿 / 离线 / 失败 / 恢复 =====
    var saved = [];
    function apiImpl(p) {
      saved.push(p);
      if (p.indexOf("/api/tasks") === 0) return Promise.resolve({ tasks: [] });
      if (p.indexOf("/api/stats") === 0) return Promise.resolve({ days: [], done: 0 });
      return Promise.resolve({ ok: true });
    }
    api = apiImpl; refresh = function () { return Promise.resolve(); };
    var task = { id: 77, title: "原标题", done: false, priority: 2, due: "", target: "", repeat: "", doneAt: "", subs: [], subTotal: 0, subDone: 0, tags: [], files: [], notes: "原备注", spent: 0, sticker: "" };
    openDrawer(task);
    ok("drawer title input populated from task", $("drawerTitleInput").value === "原标题");
    ok("autosave hint visible", $("drawerSaveState").hidden === false && $("drawerSaveState").textContent.indexOf("自动保存") >= 0);
    $("notes").value = "新备注：今天有点乱"; markDirty();
    ok("draft written to localStorage on input", !!JSON.parse(localStorage.getItem("tj_draft_77") || "{}").notes && JSON.parse(localStorage.getItem("tj_draft_77")).notes === "新备注：今天有点乱");
    ok("dirty status shown", $("drawerSaveState").textContent.indexOf("未保存") >= 0);
    await flushDrawerSave(true);
    ok("autosave sent notes", saved.some(function (p) { return p.indexOf("/api/notes?id=77") >= 0 && p.indexOf(encodeURIComponent("新备注：今天有点乱")) >= 0; }));
    ok("draft cleared after save", localStorage.getItem("tj_draft_77") === null);
    ok("saved status shown", $("drawerSaveState").textContent.indexOf("已保存") >= 0);
    ok("drawerTask updated after save", drawerTask.notes === "新备注：今天有点乱");
    // title edit + save both
    saved = [];
    $("drawerTitleInput").value = "改后的标题"; markDirty();
    await flushDrawerSave(true);
    ok("title change saves via /api/update", saved.some(function (p) { return p.indexOf("/api/update?id=77") >= 0 && p.indexOf(encodeURIComponent("改后的标题")) >= 0; }));
    ok("drawer heading updated", $("drawerTitle").textContent === "改后的标题");
    // offline
    saved = [];
    navigator.onLine = false;
    $("notes").value = "离线时写的碎碎念"; markDirty();
    await flushDrawerSave(true);
    ok("offline: draft kept in localStorage", (JSON.parse(localStorage.getItem("tj_draft_77") || "{}").notes || "") === "离线时写的碎碎念");
    ok("offline: no request sent", saved.length === 0);
    ok("offline: status warns + draft", $("drawerSaveState").textContent.indexOf("离线") >= 0 && $("drawerSaveState").textContent.indexOf("本机草稿") >= 0);
    navigator.onLine = true;
    // failure
    api = function (p) { saved.push(p); return Promise.reject(new Error("网络断了")); };
    await flushDrawerSave(true);
    ok("failure: status error + retry hint", $("drawerSaveState").textContent.indexOf("保存失败") >= 0 && $("drawerSaveState").textContent.indexOf("重试") >= 0);
    ok("failure: draft still kept", !!localStorage.getItem("tj_draft_77"));
    // restore draft on reopen
    api = apiImpl; refresh = function () { return Promise.resolve(); };
    closeDrawer();
    var task2 = { id: 77, title: "改后的标题", done: false, priority: 2, due: "", target: "", repeat: "", doneAt: "", subs: [], subTotal: 0, subDone: 0, tags: [], files: [], notes: "改后的标题时服务器旧备注", spent: 0, sticker: "" };
    openDrawer(task2);
    ok("draft restored into drawer fields", $("notes").value === "离线时写的碎碎念" && drawerDirty === true);
    ok("restore status shown", $("drawerSaveState").textContent.indexOf("已恢复") >= 0);
    await flushDrawerSave(true);
    ok("restored draft saved", saved.some(function (p) { return p.indexOf("/api/notes?id=77") >= 0; }) && localStorage.getItem("tj_draft_77") === null);
    api = origApi; refresh = origRefresh;

    // ===== 4) 子任务：重命名 / 上下移 / 抽屉内直接添加 =====
    saved = [];
    api = function (p) { saved.push(p); if (p.indexOf("/api/tasks") === 0) return Promise.resolve({ tasks: [subTask] }); return Promise.resolve({ ok: true }); };
    refresh = function () { return Promise.resolve(); };
    var subTask = { id: 88, title: "六级备考", done: false, priority: 2, due: "", target: "", repeat: "", doneAt: "", subs: [{ title: "背单词", done: false }, { title: "练听力", done: false }], subTotal: 2, subDone: 0, tags: ["考证"], files: [], notes: "", spent: 0, sticker: "" };
    openDrawer(subTask);
    var subBox = tFind($("drawerSubs"), "subs")[0];
    ok("drawer shows subtasks section", !!subBox && tFind(subBox, "sub").length === 2);
    var rows = tFind(subBox, "sub");
    tFind(rows[0], "subedit")[0].click();
    await tick(); await tick();
    ok("subtask rename calls /api/subrename with new title", saved.some(function (p) { return p.indexOf("/api/subrename?id=88&index=0&title=") >= 0 && p.indexOf(encodeURIComponent("新子任务名")) >= 0; }));
    saved = [];
    tFind(rows[0], "submove")[0].click();
    await tick(); await tick();
    ok("subtask move calls /api/submove delta", saved.some(function (p) { return p.indexOf("/api/submove?id=88&index=0&delta=1") >= 0; }));
    saved = [];
    var addForm = tFind(subBox, "subadd")[0];
    addForm.children[0].value = "做真题";
    addForm.listeners.submit[0]({ preventDefault: function () {} });
    await tick(); await tick();
    ok("subtask add calls /api/subadd", saved.some(function (p) { return p.indexOf("/api/subadd?id=88&title=") >= 0 && p.indexOf(encodeURIComponent("做真题")) >= 0; }));
    api = origApi; refresh = origRefresh;

    // ===== 5) 按标签分组 & 多标签筛选 =====
    customTags = ["专业课", "考证", "休息"];
    var gTasks = [
      { id: 101, title: "写实验报告", done: false, priority: 2, due: "", target: "", repeat: "", doneAt: "", subs: [], tags: ["专业课"], files: [], notes: "", spent: 0, sticker: "" },
      { id: 102, title: "背单词", done: false, priority: 2, due: "", target: "", repeat: "", doneAt: "", subs: [], tags: ["考证"], files: [], notes: "", spent: 0, sticker: "" },
      { id: 103, title: "做真题", done: false, priority: 2, due: "", target: "", repeat: "", doneAt: "", subs: [], tags: ["考证"], files: [], notes: "", spent: 0, sticker: "" },
      { id: 104, title: "随手想想", done: false, priority: 2, due: "", target: "", repeat: "", doneAt: "", subs: [], tags: [], files: [], notes: "", spent: 0, sticker: "" }
    ];
    lastTasksCache = gTasks; lastList = gTasks; state.hideDone = false; state.sort = "id"; state.tags = []; state.groupBy = "tag"; $("search").value = "";
    render(gTasks);
    var heads = tFind($("tasks"), "group-head");
    ok("grouped by first tag: 3 groups", heads.length === 3);
    ok("group order 专业课/考证/未分组", heads.map(function (h) { return h.children[0].textContent; }).join(",") === "#专业课,#考证,未分组");
    ok("grouped list has all tasks + heads", $("tasks").children.length === 7);
    state.groupBy = ""; render(gTasks);
    ok("flat mode has no group heads", tFind($("tasks"), "group-head").length === 0);
    state.tags = ["专业课", "考证"];
    ok("multi-tag OR: 专业课 task matches", taskMatchesTags(gTasks[0]) === true);
    ok("multi-tag OR: 考证 task matches", taskMatchesTags(gTasks[1]) === true);
    ok("multi-tag OR: untagged does not match", taskMatchesTags(gTasks[3]) === false);
    renderTagBar();
    ok("tag bar shows all + known tags", $("tagBar").hidden === false && tFind($("tagBar"), "tag-pick").length === 4);
    var restBtn = tFind($("tagBar"), "tag-pick").filter(function (b) { return b.textContent === "#休息"; })[0];
    restBtn.click();
    ok("click tag adds to multi-select", state.tags.indexOf("休息") >= 0 && state.tags.length === 3);
    state.tags = []; state.groupBy = ""; renderTagBar();

    // ===== 6) 随手记 / 碎碎念 =====
    var memos = [{ id: "m1", at: "2026-12-27 22:10", mood: "焦虑", text: "这周有点焦虑" }];
    var memoCalls = [];
    api = function (p) {
      memoCalls.push(p);
      if (p === "/api/memos") return Promise.resolve({ items: memos.slice() });
      if (p.indexOf("/api/memos?text=") === 0) {
        var m = /text=([^&]*)/.exec(p); var mood = /mood=([^&]*)/.exec(p);
        var item = { id: "m2", at: "2026-12-27 23:50", mood: mood ? decodeURIComponent(mood[1]) : "", text: m ? decodeURIComponent(m[1]) : "" };
        memos.unshift(item);
        return Promise.resolve({ ok: true, item: item });
      }
      if (p.indexOf("/api/memos/delete") === 0) { memoCalls.push("deleted"); return Promise.resolve({ ok: true }); }
      return Promise.resolve({ ok: true });
    };
    refresh = function () { return Promise.resolve(); };
    openMemoModal();
    await tick(); await tick();
    ok("memo modal opens and lists existing", $("memoModal").classList.contains("show") && tFind($("memoList"), "memo-item").length === 1 && $("memoCount").textContent.indexOf("共 1 条") >= 0);
    $("memoText").value = "今天有点累，但不想把它变成任务"; memoMood = "累"; renderMemoMoods();
    saveMemo();
    await tick(); await tick();
    ok("memo saved with mood via /api/memos", memoCalls.some(function (p) { return p.indexOf("/api/memos?text=") === 0 && p.indexOf("mood=" + encodeURIComponent("累")) >= 0; }));
    ok("memo list updated + input cleared", tFind($("memoList"), "memo-item").length === 2 && $("memoText").value === "" && memoItems.length === 2);
    ok("memo saved status shown", $("memoState").textContent.indexOf("已记下") >= 0);
    // offline draft
    memoCalls = [];
    navigator.onLine = false;
    $("memoText").value = "离线写一句"; memoMood = "平静"; saveMemo();
    ok("memo offline keeps draft", $("memoState").textContent.indexOf("离线") >= 0 && !!localStorage.getItem("tj_memo_draft") && memoCalls.length === 0);
    navigator.onLine = true;
    closeMemoModal();
    // restore memo draft on reopen
    openMemoModal();
    ok("memo draft restored on reopen", $("memoText").value === "离线写一句" && $("memoState").textContent.indexOf("恢复") >= 0);
    // failure keeps text
    api = function (p) { memoCalls.push(p); return Promise.reject(new Error("网络不稳")); };
    $("memoText").value = "失败也要留住"; saveMemo();
    await tick(); await tick();
    ok("memo failure keeps text + draft", $("memoText").value === "失败也要留住" && $("memoState").textContent.indexOf("没记上") >= 0);
    api = origApi; refresh = origRefresh;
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
  } catch (err) { console.log("LOAD/RUN ERROR: " + err.stack); console.log("--- results so far ---"); console.log(results.join("\n")); process.exit(1); }
  console.log(results.join("\n"));
  const failed = results.filter(r => r.startsWith("FAIL")).length;
  console.log("\n" + (results.length - failed) + " passed, " + failed + " failed");
  process.exit(failed ? 1 : 0);
})();
