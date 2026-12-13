// 静态冒烟：从 server.cpp 中抽出登录/注册/找回页面的内联脚本，
// 用最小 DOM 桩执行一遍，确保脚本不会因缺少元素或空指针而中断。
const fs = require("fs");
const src = fs.readFileSync(process.argv[2], "utf8");
const pages = ["kLoginHtml", "kRegisterHtml", "kRecoverHtml"];
let fail = 0;

for (const name of pages) {
  const start = src.indexOf(`const char ${name}[]`);
  const end = src.indexOf(')HTML";', start);
  if (start < 0 || end < 0) { console.log(`${name}: 未找到`); fail++; continue; }
  const seg = src.slice(start, end);
  const scriptAt = seg.indexOf("<script>");
  const scriptEnd = seg.lastIndexOf("</script>");
  const markup = seg.slice(0, scriptAt);
  const script = seg.slice(scriptAt + 8, scriptEnd);

  const ids = new Set([...markup.matchAll(/id="([^"]+)"/g)].map((m) => m[1]));
  const missing = [...script.matchAll(/getElementById\("([^"]+)"\)/g)]
    .map((m) => m[1])
    .filter((id) => !ids.has(id));
  if (missing.length) { console.log(`${name}: 引用了不存在的 id -> ${missing.join(", ")}`); fail++; continue; }

  const makeEl = () => ({
    value: "", checked: false, textContent: "", type: "text", hidden: false,
    style: {}, dataset: {},
    classList: { add() {}, remove() {}, toggle() {}, contains: () => false },
    addEventListener() {}, appendChild() {}, setAttribute() {},
    querySelectorAll: () => [], closest: () => null,
  });
  const els = new Map();
  const document = {
    getElementById(id) { if (!els.has(id)) els.set(id, makeEl()); return els.get(id); },
    querySelector: () => null,
    querySelectorAll: () => [],
    addEventListener() {},
    createElement: makeEl,
  };
  const window = { location: { search: "", href: "" }, localStorage: { getItem: () => null, setItem() {} } };
  const localStorage = window.localStorage;
  const fetch = () => new Promise(() => {}); // 永不 resolve，只验证同步部分
  try {
    new Function("document", "window", "localStorage", "fetch", "location", script)(
      document, window, localStorage, fetch, window.location);
    console.log(`${name}: 脚本执行通过`);
  } catch (e) {
    console.log(`${name}: 脚本报错 -> ${e.message}`);
    fail++;
  }
}
process.exit(fail ? 1 : 0);
