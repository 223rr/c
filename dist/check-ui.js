// 发布前前端冒烟（无需浏览器）：
// 1) 用最小 DOM 桩执行主页面内联脚本，确保不会在加载阶段抛错；
// 2) 对关键组件做静态断言，防止「排序标签 undefined」这类回归。
// 用法: node dist/check-ui.js poject/page_html.h
const fs = require("fs");

const file = process.argv[2] || "poject/page_html.h";
const raw = fs.readFileSync(file, "utf8");
const start = raw.indexOf("const char kIndexHtml[]");
const end = raw.indexOf(')HTML";', start);
if (start < 0 || end < 0) {
  console.log("找不到 kIndexHtml");
  process.exit(1);
}
const html = raw.slice(start, end);
const scriptAt = html.indexOf("<script>");
const scriptEnd = html.lastIndexOf("</script>");
const script = html.slice(scriptAt + 8, scriptEnd);

let failed = 0;
function assert(name, ok) {
  if (ok) console.log("  ok  " + name);
  else { console.log("  FAIL " + name); failed = 1; }
}

console.log("== 关键元素/兜底");
assert("排序文案包含 custom: 手动", /custom:\s*"手动"/.test(script));
assert("排序文案有兜底", /SORT_TEXT\[btn\.dataset\.sort\]\s*\|\|\s*"排序"/.test(script));
assert("拖拽手柄已渲染", /drag-handle/.test(script));
assert("上移/下移按钮", /moveTaskBy\(task\.id, -1\)/.test(script) && /moveTaskBy\(task\.id, 1\)/.test(script));
assert("手动提示条", /sortHint/.test(script));
assert("空状态主行动按钮", /empty-action/.test(script));
assert("客户端错误上报", /\/api\/client-error/.test(script));
assert("favicon 内联图标", /rel="icon"/.test(html));
assert("首屏聚合加载", /function bootstrapLoad\(\)/.test(script) && /\/api\/bootstrap/.test(script));
assert("Service Worker 注册", /serviceWorker\.register\("\/sw\.js"\)/.test(script));
assert("请求超时保护", /AbortController/.test(script));

console.log("== 脚本装载（DOM 桩）");
function makeEl() {
  return {
    value: "", checked: false, textContent: "", innerHTML: "", type: "text", hidden: false,
    style: { setProperty() {} }, dataset: {}, children: [], childNodes: [], tabIndex: 0,
    classList: { add() {}, remove() {}, toggle() {}, contains: () => false },
    addEventListener() {}, appendChild() {}, removeChild() {}, remove() {},
    setAttribute() {}, getAttribute: () => null, removeAttribute() {},
    querySelector: () => null, querySelectorAll: () => [], closest: () => null,
    insertBefore() {}, focus() {}, blur() {},
    getBoundingClientRect: () => ({ left: 0, top: 0, width: 0, height: 0, right: 0, bottom: 0 }),
    offsetWidth: 0, offsetHeight: 0, disabled: false, selectedIndex: 0, draggable: false,
    play: () => Promise.resolve(), pause() {},
  };
}
const document = {
  getElementById: () => makeEl(), querySelector: () => null, querySelectorAll: () => [],
  createElement: makeEl, addEventListener() {}, body: makeEl(), documentElement: makeEl(),
  cookie: "tj_csrf=abc", activeElement: null,
};
const window = {
  location: { search: "", href: "", pathname: "/" },
  localStorage: { getItem: () => null, setItem() {} },
  addEventListener() {}, matchMedia: () => ({ matches: false, addEventListener() {} }),
  innerWidth: 1440, innerHeight: 900,
};
const fetch = () => new Promise(() => {});
try {
  new Function("document", "window", "localStorage", "fetch", "location", "navigator", "setTimeout", "setInterval", "clearInterval", "clearTimeout", script)(
    document, window, window.localStorage, fetch, window.location, { clipboard: null }, () => {}, () => 0, () => {}, () => {});
  console.log("  ok  主页面脚本加载无异常");
} catch (err) {
  console.log("  FAIL 主页面脚本加载异常: " + err.message);
  failed = 1;
}

process.exit(failed ? 1 : 0);
