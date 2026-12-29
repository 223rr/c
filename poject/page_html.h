// 主页面的完整 HTML（从 server.cpp 抽出来的独立文件，便于编辑）
// 由 server.cpp 通过 #include "page_html.h" 引入，仍然放在匿名命名空间里。
#pragma once
const char kIndexHtml[] = R"HTML(<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>任务手账</title>
<meta name="theme-color" content="#e8dcc4">
<link rel="manifest" href="/manifest.webmanifest">
<link rel="icon" href="data:image/svg+xml,%3Csvg xmlns=%27http://www.w3.org/2000/svg%27 viewBox=%270 0 32 32%27%3E%3Crect width=%2732%27 height=%2732%27 rx=%275%27 fill=%27%23fffdf4%27 stroke=%27%239e4232%27 stroke-width=%272%27/%3E%3Cpath d=%27M8 10h16M8 16h16M8 22h10%27 stroke=%27%239e4232%27 stroke-width=%272.4%27 stroke-linecap=%27round%27/%3E%3C/svg%3E">
<style>
:root {
    /* 纸与墨 */
    --desk: #e8dcc4;
    --paper: #fffdf4;
    --paper-2: #fdf8e8;
    --ink: #2b2a26;
    --ink-soft: #6d6656;
    --ink-muted: #8a7f68;
    --rule: #e7ddc6;
    --line: #e3d8bd;
    /* 主色：砖红 */
    --red: #9e4232;
    --red-deep: #8b3a2b;
    --red-wash: rgba(var(--red-rgb), .10);
    --red-rgb: 158, 66, 50;
    --tape: rgba(238, 219, 148, .72);
    /* 圆角与阴影 */
    --radius-sm: 4px;
    --radius-md: 6px;
    --radius-lg: 10px;
    --radius-pill: 999px;
    --shadow-1: 0 6px 12px -10px rgba(90, 74, 40, .7);
    --shadow-2: 0 18px 34px -22px rgba(90, 74, 40, .6);
    --shadow-3: 0 26px 50px -26px rgba(30, 22, 10, .9);
    /* 间距与字号 */
    --space-1: 4px; --space-2: 8px; --space-3: 12px; --space-4: 16px; --space-5: 24px;
    --fs-xs: 11px; --fs-sm: 12.5px; --fs-md: 14px; --fs-lg: 16px; --fs-xl: 20px;
    /* 优先级色 */
    --p3-bg: #f1d9d4; --p3-fg: #8f3b30;
    --p2-bg: #efe3c6; --p2-fg: #806025;
    --p1-bg: #dbe6d7; --p1-fg: #3f6140;
    color-scheme: light;
  }
  :root {
    --desk: #e8dcc4;
    --paper: #fffdf4;
    --ink: #2b2a26;
    --ink-soft: #6d6656;
    --rule: #e7ddc6;
    --red: #9e4232;
    --blue: #2f5d8a;
    --tape: rgba(238, 219, 148, .72);
    --p3-bg: #f1d9d4; --p3-fg: #8f3b30;
    --p2-bg: #efe3c6; --p2-fg: #806025;
    --p1-bg: #dbe6d7; --p1-fg: #3f6140;
    color-scheme: light;
  }
  * { box-sizing: border-box; }

  body {
    margin: 0;
    min-height: 100vh;
    padding: 44px 18px 90px;
    color: var(--ink);
    font: 16px/1.85 var(--font-main, "KaiTi", "STKaiti", "楷体", Georgia, serif);
    background-color: var(--desk);
    background-image:
      radial-gradient(circle at 18% 12%, rgba(255,255,255,.5), transparent 45%),
      radial-gradient(circle at 82% 6%, rgba(210,190,150,.55), transparent 50%),
      repeating-linear-gradient(92deg, rgba(160,140,100,.05) 0 1px, transparent 1px 7px),
      repeating-linear-gradient(2deg, rgba(160,140,100,.04) 0 1px, transparent 1px 9px);
  }
  body::after {
    content: "";
    position: fixed; inset: 0; z-index: 0; pointer-events: none;
    opacity: .5;
    background-image: url("data:image/svg+xml;utf8,<svg xmlns='http://www.w3.org/2000/svg' width='140' height='140'><filter id='n'><feTurbulence type='fractalNoise' baseFrequency='0.85' numOctaves='3' stitchTiles='stitch'/></filter><rect width='140' height='140' filter='url(%23n)' opacity='0.14'/></svg>");
  }

  .wrap { max-width: 780px; margin: 0 auto; position: relative; z-index: 1; }

  .sheet {
    position: relative;
    background: var(--paper);
    border: 1px solid #e3d8bd;
    border-radius: 3px;
    box-shadow:
      0 1px 0 #fff inset,
      inset 0 0 26px -18px rgba(120, 100, 60, .45),
      inset 26px 0 30px -30px rgba(120, 100, 60, .55),
      inset -22px 0 28px -28px rgba(120, 100, 60, .4),
      0 18px 34px -22px rgba(90, 74, 40, .5),
      0 2px 6px rgba(90, 74, 40, .1);
    padding: 26px 30px 24px 46px;
  }
  /* 左侧装订/撕页痕迹，很淡的一条 */
  .sheet::after {
    content: "";
    position: absolute; left: 31px; top: 0; bottom: 0; width: 4px;
    background: linear-gradient(90deg, rgba(140, 120, 80, .09), rgba(140, 120, 80, 0));
    box-shadow: -1px 0 0 rgba(255, 255, 255, .55) inset;
    pointer-events: none;
  }

  /* ---------- 纸面风格 ---------- */
  body.theme-lined .sheet {
    background-image: repeating-linear-gradient(to bottom,
      transparent 0 30px, rgba(140, 120, 80, .16) 30px 31px);
  }
  body.theme-grid .sheet {
    background-image:
      repeating-linear-gradient(to bottom, transparent 0 23px, rgba(140, 120, 80, .13) 23px 24px),
      repeating-linear-gradient(to right, transparent 0 23px, rgba(140, 120, 80, .13) 23px 24px);
  }
  body.theme-kraft {
    --desk: #d7c6a4;
    --paper: #e9d9b9;
    --ink: #3f3220;
    --ink-soft: #6b5738;
    --rule: #d9c6a2;
    --tape: rgba(226, 205, 150, .6);
  }
  body.theme-kraft .sheet { border-color: #cbb894; }
  body.theme-kraft .sheet::after { background: linear-gradient(90deg, rgba(110, 88, 52, .12), transparent); }
  body.theme-white {
    --desk: #eceadf;
    --paper: #ffffff;
    --ink: #232323;
    --ink-soft: #6a6a6a;
    --rule: #ededed;
  }
  body.theme-white .sheet { border-color: #e6e6e6; }
  .sheet::before {
    content: "";
    position: absolute; left: 16px; top: 26px; bottom: 26px;
    width: 10px;
    background-image: radial-gradient(circle, #d8cbaf 0 3.2px, transparent 3.6px);
    background-size: 10px 26px;
    background-repeat: repeat-y;
    opacity: .9;
  }

  .clip {
    position: absolute; top: -17px; right: 30px;
    width: 34px; height: 64px;
    color: #9c9074; transform: rotate(9deg); opacity: .85;
    pointer-events: none;
  }

  header { position: relative; margin-bottom: 20px; padding: 0 104px 12px 0; }
  header::after {
    content: "";
    position: absolute; left: 0; right: 0; bottom: 0;
    height: 2px;
    background: linear-gradient(90deg, var(--ink) 0 58%, transparent 58%);
    opacity: .5;
  }
  .eyebrow {
    display: inline-block;
    font-size: 12.5px; font-weight: 700;
    letter-spacing: .2em; text-transform: uppercase;
    color: var(--red);
    border: 1.5px solid var(--red);
    padding: 2px 9px 1px;
    transform: rotate(-3deg);
    border-radius: 2px;
    opacity: .9;
  }
  h1 {
    margin: 12px 0 2px;
    font-size: 34px; font-weight: 700;
    letter-spacing: .06em;
    transform: rotate(-.8deg);
  }
  .sub { color: var(--ink-soft); font-size: 13px; }
  .sub .cloud { margin-right: 4px; opacity: .7; }

  /* 同步状态：只留一枚小云朵，绿色=已同步，悬停才出文字 */
  .sync-badge {
    display: inline-flex; align-items: center; justify-content: center;
    width: 20px; height: 20px; border-radius: 50%;
    color: #6f8f5c; background: rgba(111, 143, 92, .10);
    font-size: 13px; line-height: 1; cursor: default;
    transition: color .2s, background .2s;
  }
  .sync-badge .cloud { margin: 0; opacity: 1; font-size: 13px; }
  .sync-badge.bad { color: #b04a3a; background: rgba(176, 74, 58, .12); }
  .sync-badge.busy { color: #a2977c; background: rgba(162, 151, 124, .12); }

  .note {
    position: absolute; top: 0; right: 0;
    background: #f7ea9e;
    padding: 7px 14px 9px;
    transform: rotate(3.2deg);
    box-shadow: 0 6px 12px -8px rgba(90,74,40,.8);
    text-align: center; color: #6f6028;
  }
  .note span { display: block; font-size: 11px; letter-spacing: .24em; }
  .note strong { display: block; font-size: 21px; line-height: 1.25; }

  .tape {
    position: absolute; top: -13px; left: 42%;
    width: 150px; height: 27px;
    background: var(--tape);
    border-left: 1px dashed rgba(120,100,60,.28);
    border-right: 1px dashed rgba(120,100,60,.28);
    transform: rotate(-1.6deg);
    box-shadow: 0 2px 4px rgba(120,100,60,.12);
  }

  /* ---------- 录入 ---------- */
  .composer { margin-bottom: 8px; }
  .quickrow { display: flex; gap: 10px; align-items: flex-end; justify-content: flex-start; }
  .quickrow .field { flex: 0 1 460px; min-width: 0; max-width: 100%; }
  .field-label {
    display: block;
    font-size: 11.5px; letter-spacing: .18em; text-transform: uppercase;
    color: var(--ink-soft);
    margin: 0 0 1px 1px;
    font-family: "Segoe UI", system-ui, sans-serif;
  }

  input[type=text], input[type=date], input[type=search] {
    width: 100%;
    font: inherit; color: var(--ink);
    background: transparent;
    border: 0;
    border-bottom: 1px solid rgba(205, 193, 165, .55);
    border-radius: 0;
    padding: 4px 2px 5px;
    outline: none;
    transition: border-color .22s, background .22s;
  }
  input[type=text]:focus, input[type=date]:focus, input[type=search]:focus {
    border-bottom: 1.5px solid var(--red);
    background: rgba(255, 250, 235, .75);
  }
  input::placeholder { color: #bbb197; }
  select {
    font: inherit; color: var(--ink); background: transparent;
    border: 0; border-bottom: 1px solid rgba(205, 193, 165, .55);
    border-radius: 0; padding: 4px 2px 5px; width: 100%; outline: none;
    transition: border-color .22s;
  }
  select:focus { border-bottom-color: var(--red); }
  input[type=date] { cursor: pointer; }
  input[type=date]::-webkit-datetime-edit { color: #bcb29a; font-size: 14.5px; }
  input[type=date].filled::-webkit-datetime-edit { color: var(--ink); font-size: 16px; }

  .stamp-btn {
    font: inherit; font-size: 15px; letter-spacing: .14em;
    color: #fff6e6;
    background: radial-gradient(120% 130% at 28% 22%, #b4533f 0%, #9d4332 55%, #8a3a2b 100%);
    border: 0;
    border-radius: 7px;
    padding: 10px 24px 11px;
    cursor: pointer;
    box-shadow:
      0 2px 3px -1px rgba(110, 42, 30, .35),
      0 12px 20px -14px rgba(110, 42, 30, .95),
      0 1px 0 rgba(255, 255, 255, .22) inset,
      0 -1px 0 rgba(70, 25, 18, .25) inset;
    transform: rotate(-1.2deg);
    transition: transform .15s, filter .15s, box-shadow .2s;
    flex: 0 0 auto;
  }
  .stamp-btn:hover {
    filter: brightness(1.07);
    box-shadow:
      0 3px 5px -1px rgba(110, 42, 30, .4),
      0 14px 22px -14px rgba(110, 42, 30, .95),
      0 1px 0 rgba(255, 255, 255, .26) inset;
  }
  .stamp-btn:active { transform: rotate(-1.2deg) translateY(1px) scale(.985); }
  .stamp-btn.busy { animation: stamp .34s ease; }
  @keyframes stamp {
    0% { transform: rotate(-1.2deg) scale(1); }
    45% { transform: rotate(-2.4deg) scale(.94); }
    100% { transform: rotate(-1.2deg) scale(1); }
  }

  .hint-err {
    color: var(--red); font-size: 12.5px; margin-top: 4px;
    min-height: 0; opacity: 0; transition: opacity .18s;
  }
  .hint-err.show { opacity: 1; }
  .shake { animation: shake .32s ease; }
  @keyframes shake {
    0%, 100% { transform: translateX(0); }
    25% { transform: translateX(-4px); }
    75% { transform: translateX(4px); }
  }
  .bad { border-bottom-color: var(--red) !important; }

  .parsed {
    font-size: 12.5px; color: var(--ink-soft);
    margin-top: 6px; min-height: 19px;
    opacity: 0; transition: opacity .18s;
  }
  .parsed.show { opacity: 1; }
  .parsed b { color: var(--red); font-weight: 700; }
  .parsed-note { color: #a2977c; font-size: 11.5px; }
  .meta-chip {
    font-size: 11.5px; color: #7a5b46; background: rgba(255, 246, 214, .8);
    border: 1px solid rgba(206, 192, 162, .7); border-radius: 999px; padding: 1px 7px;
  }

  /* 参数胶囊：点开才显示对应面板 */
  .composer { position: relative; }
  .chips { display: flex; flex-wrap: wrap; gap: 4px; margin-top: 10px; }
  .chip {
    display: inline-flex; align-items: center; gap: 5px;
    font: inherit; font-size: 12.5px; color: var(--ink-soft);
    background: transparent;
    border: 1px solid transparent;
    border-radius: 999px; padding: 4px 11px 5px; cursor: pointer;
    transition: color .15s, background .15s;
  }
  .chip:hover { color: var(--red); background: rgba(255, 246, 214, .55); }
  .chip[aria-expanded="true"], .chip.on {
    color: var(--red);
    background: rgba(255, 246, 214, .9);
  }
  .chip[aria-expanded="true"] {
    box-shadow: 0 0 0 1px rgba(var(--red-rgb), .22) inset;
  }
  .chip-ico { font-size: 12px; line-height: 1; opacity: .8; }
  /* 悬停时提示可添加；已设置的显示可编辑的铅笔 */
  .chip::after {
    content: "+"; margin-left: 1px; font-size: 11px; line-height: 1;
    color: var(--red); opacity: 0; transition: opacity .15s;
  }
  .chip:hover::after { opacity: .75; }
  .chip.on::after { content: "✎"; }
  /* 自然语言识别到时，胶囊亮一下 */
  .chip.flash { animation: chipFlash .55s ease; }
  @keyframes chipFlash {
    0% { transform: scale(1); }
    35% { transform: scale(1.12) rotate(-2deg); background: rgba(255, 228, 176, .95); color: var(--red); }
    100% { transform: scale(1); }
  }
  .pop {
    position: absolute; left: 0; top: 100%; z-index: 15;
    margin-top: 8px; min-width: 220px;
    background: var(--paper); border: 1px solid #e3d8bd; border-radius: 8px;
    box-shadow: 0 16px 30px -18px rgba(60, 48, 30, .7);
    padding: 12px 14px;
  }
  .pop[hidden] { display: none; }
  .pop-label {
    display: block; font-size: 11.5px; letter-spacing: .14em; color: #a2977c;
    font-family: "Segoe UI", system-ui, sans-serif; margin-bottom: 7px;
  }
  .pop input[type="date"], .pop input[type="text"], .pop select {
    width: 100%; font: inherit; font-size: 14.5px; color: var(--ink);
    background: transparent; border: 0; border-bottom: 1px solid rgba(205,193,165,.7);
    padding: 4px 2px; outline: none;
  }
  .pop input:focus, .pop select:focus { border-bottom: 1.5px solid var(--red); }

  .details {
    overflow: hidden;
    max-height: 0;
    opacity: 0;
    transition: max-height .32s ease, opacity .28s ease, margin-top .32s ease;
  }
  .details.open { max-height: 220px; opacity: 1; margin-top: 14px; }
  .detail-grid {
    display: grid;
    grid-template-columns: minmax(0, 1fr) 160px 160px;
    gap: 12px 16px;
    align-items: center;
    padding-top: 12px;
    border-top: 1px dashed #ded0b0;
  }
  .seg { display: inline-flex; gap: 8px; align-items: center; }
  .seg button {
    font: inherit; font-size: 14.5px; letter-spacing: .08em;
    color: var(--ink-soft);
    background: transparent;
    border: 1px solid rgba(207, 193, 161, .9);
    border-radius: 999px;
    padding: 4px 17px 5px;
    cursor: pointer;
    transition: background .16s, color .16s, border-color .16s;
  }
  .seg button:hover { border-color: var(--ink-soft); }
  .seg button[data-v="3"][aria-pressed="true"] { background: var(--p3-bg); color: var(--p3-fg); border-color: var(--p3-bg); }
  .seg button[data-v="2"][aria-pressed="true"] { background: var(--p2-bg); color: var(--p2-fg); border-color: var(--p2-bg); }
  .seg button[data-v="1"][aria-pressed="true"] { background: var(--p1-bg); color: var(--p1-fg); border-color: var(--p1-bg); }
  .seg button[aria-pressed="true"] { font-weight: 700; }

  .more-toggle {
    font: inherit; font-size: 12.5px; color: var(--ink-soft);
    background: transparent; border: 0; cursor: pointer;
    padding: 2px 0; margin-top: 4px;
    border-bottom: 1px dashed rgba(160,145,115,.6);
  }
  .more-toggle:hover { color: var(--red); }

  /* ---------- 查看栏 ---------- */
  .viewbar {
    display: grid;
    grid-template-columns: minmax(0, 1fr) auto;
    gap: 12px 20px;
    align-items: center;
    margin: 18px 0 4px;
    padding-top: 14px;
    border-top: 1px dashed #ded0b0;
  }
  #search { border-bottom-color: rgba(205, 193, 165, .38); }
  #search:focus { border-bottom-color: var(--red); }
  .sortseg { display: inline-flex; gap: 2px; align-items: center; transition: opacity .2s; }
  .sortseg.dim { opacity: .38; }
  .sortseg.dim:hover { opacity: 1; }
  .sortseg button {
    font: inherit; font-size: 15px;
    color: var(--ink-soft);
    background: transparent; border: 0;
    padding: 6px 10px 7px;
    cursor: pointer;
    border-bottom: 2px solid transparent;
    border-radius: 3px 3px 0 0;
    transition: color .15s, border-color .15s, background .15s;
    white-space: nowrap;
  }
  .sortseg button:hover { color: var(--ink); background: rgba(255, 246, 214, .6); }
  .sortseg button[aria-pressed="true"] {
    color: var(--red); border-bottom-color: var(--red); font-weight: 700;
  }
  .listfoot { display: flex; justify-content: space-between; align-items: center; gap: 12px; padding-top: 8px; }
  .count { font-size: 11.5px; color: #b3a88e; letter-spacing: .08em; opacity: .9; }

  /* 右上角收纳按钮：手绘风，无圆圈底 */
  .corner-tools {
    position: fixed; top: 14px; right: 18px; z-index: 20;
    display: flex; gap: 4px;
  }
  .icon-btn {
    position: relative;
    width: 26px; height: 26px;
    display: inline-flex; align-items: center; justify-content: center;
    font: inherit; font-size: 15px; line-height: 1;
    color: var(--ink-soft); background: transparent;
    border: 0; cursor: pointer;
    opacity: .8;
    transition: color .15s, opacity .15s, transform .15s;
  }
  .icon-btn:hover {
    color: var(--red); opacity: 1; transform: rotate(-5deg);
  }
  .icon-btn:hover::after {
    content: "";
    position: absolute; left: 2px; right: 2px; bottom: -2px;
    border-bottom: 1.4px dashed rgba(var(--red-rgb), .55);
    border-radius: 50%;
  }
  .icon-btn:active { transform: rotate(-5deg) translateY(1px); }
  .more-menu {
    position: absolute; top: 38px; right: 0; min-width: 156px;
    display: flex; flex-direction: column; gap: 2px;
    background: var(--paper); border: 1px solid #e3d8bd; border-radius: 8px;
    box-shadow: 0 18px 34px -20px rgba(60, 48, 30, .75);
    padding: 6px;
  }
  .more-menu[hidden] { display: none; }
  .more-menu button, .more-menu a {
    font: inherit; font-size: 13.5px; text-align: left; text-decoration: none;
    color: var(--ink-soft); background: transparent; border: 0; border-radius: 5px;
    padding: 7px 12px; cursor: pointer;
  }
  .more-menu button:hover, .more-menu a:hover { background: rgba(255, 246, 214, .8); color: var(--red); }
  .foot-actions { display: flex; gap: 14px; }
  .foot-actions button, .foot-actions a {
    font: inherit; font-size: 13px; color: var(--ink-soft);
    background: transparent; border: 0;
    border-bottom: 1px dashed rgba(160, 145, 115, .55);
    padding: 0; cursor: pointer; text-decoration: none;
  }
  .foot-actions button:hover, .foot-actions a:hover { color: var(--red); border-color: var(--red); }
  .foot-actions button:disabled { opacity: .45; cursor: default; border-color: transparent; }

  mark { background: #f6e6a8; color: inherit; padding: 0 1px; border-radius: 2px; }

  .toast {
    position: fixed; left: 50%; bottom: 26px; z-index: 40;
    transform: translate(-50%, 16px);
    display: flex; align-items: center; gap: 14px;
    background: #2b2a26; color: #f7f1e2;
    padding: 10px 16px; border-radius: 6px; font-size: 14px;
    box-shadow: 0 12px 24px -14px rgba(0, 0, 0, .8);
    opacity: 0; pointer-events: none;
    transition: opacity .22s, transform .22s;
  }
  .toast.show { opacity: 1; transform: translate(-50%, 0); pointer-events: auto; }
  .toast button {
    font: inherit; font-size: 13.5px; color: #f3d38a;
    background: transparent; border: 0;
    border-bottom: 1px solid #f3d38a;
    padding: 0; cursor: pointer;
  }

  /* 任务详情抽屉 */
  .drawer-backdrop {
    position: fixed; inset: 0; z-index: 24;
    background: rgba(60, 48, 30, .28);
    opacity: 0; pointer-events: none; transition: opacity .25s;
  }
  .drawer-backdrop.show { opacity: 1; pointer-events: auto; }
  .drawer {
    position: fixed; top: 0; right: 0; bottom: 0; z-index: 25;
    width: min(430px, 94vw);
    display: flex; flex-direction: column;
    background: var(--paper);
    border-left: 1px solid #e3d8bd;
    box-shadow: -22px 0 44px -28px rgba(60, 48, 30, .8);
    transform: translateX(100%);
    transition: transform .28s cubic-bezier(.2, .8, .2, 1);
    padding: 20px 22px 16px;
  }
  .drawer.show { transform: none; }
  /* 手账搭子 */
  .buddy-presence {
    font-size: 13px; color: #8d8369; padding: 8px 10px; margin-bottom: 12px;
    background: rgba(255, 246, 214, .55); border-radius: 6px;
  }
  .buddy-add { display: flex; gap: 8px; margin-bottom: 14px; }
  .buddy-add input {
    flex: 1 1 auto; min-width: 0; font: inherit; font-size: 14px; color: var(--ink);
    background: transparent; border: 0; border-bottom: 1px solid rgba(205, 193, 165, .7);
    padding: 4px 2px; outline: none;
  }
  .buddy-add input:focus { border-bottom: 1.5px solid var(--red); }
  .buddy-add button {
    font: inherit; font-size: 13px; letter-spacing: .08em;
    color: #fff6e6; background: var(--red); border: 0; border-radius: 5px;
    padding: 6px 14px; cursor: pointer;
  }
  .buddy-list { list-style: none; margin: 0; padding: 0; }
  .buddy-item {
    display: flex; align-items: center; gap: 10px; flex-wrap: wrap;
    padding: 12px 2px; border-bottom: 1px dashed var(--rule);
  }
  .buddy-name { font-size: 15.5px; font-weight: 600; }
  .buddy-meta { font-size: 12.5px; color: #8d8369; }
  .buddy-stamps { margin-left: auto; display: flex; gap: 4px; }
  .stamp-chip {
    font: inherit; font-size: 13px; line-height: 1; padding: 4px 8px 5px;
    border: 1px solid rgba(206, 192, 162, .85); border-radius: 999px;
    background: transparent; color: var(--ink-soft); cursor: pointer; opacity: .75;
    transition: opacity .15s, border-color .15s, background .15s;
  }
  .stamp-chip:hover { opacity: 1; border-color: var(--red); }
  .stamp-chip.on { opacity: 1; background: rgba(255, 246, 214, .9); border-color: var(--red); }
  .buddy-remove {
    font: inherit; font-size: 12px; color: #b3a88e; background: transparent;
    border: 0; cursor: pointer; padding: 0 2px;
  }
  .buddy-remove:hover { color: var(--red); }
  .buddy-hint { font-size: 12px; color: #a89c80; margin-top: 14px; line-height: 1.6; }
  /* ---------- 索引贴导航 ---------- */
  .corner-tools { gap: 3px; align-items: flex-start; }
  .icon-btn.tab-btn {
    width: auto; height: 30px; border-radius: 3px 3px 0 0;
    padding: 0 9px; font-size: 12.5px; letter-spacing: .04em;
    display: inline-flex; align-items: center; gap: 3px;
    background: #fdf4d8; border: 1px solid #e0d3b0; border-bottom: 0;
    box-shadow: 0 3px 6px -4px rgba(90, 74, 40, .7);
    color: #7a6d54; transform: translateY(3px);
    transition: transform .15s, background .15s, color .15s;
  }
  .icon-btn.tab-btn .ti { font-size: 12px; filter: grayscale(.25); }
  .icon-btn.tab-btn:hover { color: var(--red); transform: translateY(-2px); background: #fff9e6; }
  .icon-btn.tab-btn:hover::after { content: none; }
  .icon-btn.tab-btn:nth-child(2) { background: #fbeede; }
  .icon-btn.tab-btn:nth-child(3) { background: #f6efe0; }
  .icon-btn.tab-btn:nth-child(4) { background: #f8f0d6; }
  .icon-btn.tab-btn:nth-child(5) { background: #f2eee1; }
  .corner-tools .more-menu { top: 34px; }

  /* ---------- 文具风按钮 / 输入 ---------- */
  .btn-paper {
    font: inherit; font-size: 13px; letter-spacing: .08em; color: var(--ink);
    background: linear-gradient(180deg, #fdf3d0, #f3e2ae);
    border: 1px solid rgba(206, 192, 162, .9); border-radius: 2px;
    padding: 7px 16px 8px; cursor: pointer; transform: rotate(-1.4deg);
    box-shadow: 0 6px 11px -9px rgba(90, 74, 40, .85), inset 0 1px 0 rgba(255,255,255,.6);
    transition: transform .13s, box-shadow .13s, color .13s;
  }
  .btn-paper:hover { color: var(--red); transform: rotate(-.6deg) translateY(-1px); }
  .btn-paper:active {
    transform: rotate(-1.4deg) translateY(1px);
    box-shadow: inset 0 2px 5px rgba(90, 74, 40, .25);
  }
  .btn-seal {
    width: 44px; height: 44px; border-radius: 50%; padding: 0;
    font: inherit; font-size: 15px; color: #fff2dd;
    background: radial-gradient(circle at 32% 28%, #b75440, #8b3a2b 78%);
    border: 2px dashed rgba(255, 240, 220, .5); cursor: pointer;
    box-shadow: 0 7px 12px -8px rgba(110, 42, 30, .95), inset 0 0 0 3px rgba(255,245,230,.12);
    transform: rotate(-8deg); transition: transform .15s, filter .15s;
    flex: 0 0 auto;
  }
  .btn-seal:hover { filter: brightness(1.08); transform: rotate(-4deg) scale(1.04); }
  .btn-seal:active { transform: rotate(-8deg) scale(.9); }

  /* 抽屉里的输入统一成横格纸 */
  .drawer .letter-form input[type=text],
  .drawer .letter-form textarea,
  .drawer .letter-form select,
  .drawer .buddy-add input {
    border: 0; border-bottom: 1px solid rgba(205, 193, 165, .75); border-radius: 0;
    background: transparent; padding: 5px 2px;
  }
  .drawer .letter-form textarea {
    border: 0; border-bottom: 1px solid rgba(205, 193, 165, .75);
    background: repeating-linear-gradient(transparent 0 25px, rgba(200,190,165,.4) 25px 26px);
    line-height: 26px;
  }
  .drawer .letter-form input:focus,
  .drawer .letter-form textarea:focus { border-bottom: 1.5px solid var(--red); }
  .drawer select {
    appearance: none; -webkit-appearance: none;
    background-image: linear-gradient(45deg, transparent 49%, #9c8f74 50%),
                      linear-gradient(-45deg, transparent 49%, #9c8f74 50%);
    background-size: 6px 6px, 6px 6px;
    background-position: calc(100% - 12px) 55%, calc(100% - 7px) 55%;
    background-repeat: no-repeat;
    padding-right: 24px;
  }
  .privacy-note {
    font-size: 12px; line-height: 1.7; color: #6f6249;
    background: linear-gradient(180deg, #fff8d9, #f7edc4);
    padding: 9px 12px; margin: 10px 0 4px;
    box-shadow: 0 6px 11px -9px rgba(90, 74, 40, .8);
    transform: rotate(-.6deg);
  }

  /* 拉窗帘动画 */
  .curtain {
    position: fixed; inset: 0; z-index: 75; pointer-events: none;
    display: flex;
  }
  .curtain span {
    flex: 1 1 50%; background: linear-gradient(90deg, #2f2a22, #4a4136);
    transform: scaleX(0); transition: transform .5s cubic-bezier(.3,.8,.3,1);
  }
  .curtain span:first-child { transform-origin: left; }
  .curtain span:last-child { transform-origin: right; }
  .curtain.on span { transform: scaleX(1); }
  .curtain-label {
    position: fixed; inset: 0; z-index: 76; display: grid; place-items: center;
    color: #f3e6c8; font-size: 22px; letter-spacing: .3em; opacity: 0;
    transition: opacity .3s .35s; pointer-events: none;
  }
  .curtain.on + .curtain-label { opacity: 1; }
  .curtain-label.open-state { color: #6f6249; }

  .stamp-pop.seal-art {
    width: 96px; height: 96px; border-radius: 50%;
    background: radial-gradient(circle at 34% 28%, #b75440, #8b3a2b 80%);
    color: #fff2dd; display: grid; place-items: center; font-size: 40px;
    border: 3px dashed rgba(255, 240, 220, .55);
    box-shadow: 0 10px 18px -10px rgba(110, 42, 30, .95), inset 0 0 14px rgba(70,25,18,.4);
  }

  /* 印章吧唧 */
  .stamp-pop {
    position: fixed; left: 50%; top: 42%; z-index: 80;
    font-size: 64px; pointer-events: none;
    animation: stampPop 3s ease forwards;
  }
  @keyframes stampPop {
    0% { transform: translate(-50%, -50%) scale(2.4) rotate(-18deg); opacity: 0; }
    18% { transform: translate(-50%, -50%) scale(.92) rotate(-6deg); opacity: 1; }
    30% { transform: translate(-50%, -50%) scale(1.06) rotate(-9deg); }
    40% { transform: translate(-50%, -50%) scale(1) rotate(-7deg); }
    80% { opacity: 1; }
    100% { opacity: 0; transform: translate(-50%, -80%) scale(1) rotate(-7deg); }
  }

  /* 空信箱手绘 */
  .empty-art { display: block; margin: 6px auto 10px; color: #cdbf9f; }
  /* 今日手账桌 */
  .desk-modal { max-width: 560px; }
  .desk-surface {
    position: relative; min-height: 220px; margin: 12px 0 4px;
    padding: 18px 16px 22px; border-radius: 8px;
    background:
      repeating-linear-gradient(90deg, rgba(90, 60, 30, .05) 0 1px, transparent 1px 26px),
      linear-gradient(180deg, #c99f6b, #b98d59 60%, #ac7f4d);
    box-shadow: inset 0 0 26px rgba(60, 38, 18, .35), 0 10px 18px -14px rgba(50, 30, 10, .9);
    display: flex; flex-wrap: wrap; gap: 12px; align-content: flex-start;
  }
  .desk-note {
    width: 116px; padding: 10px 10px 12px; font-size: 12.5px; line-height: 1.5;
    color: #3f3324; border-radius: 2px; position: relative;
    box-shadow: 0 8px 12px -9px rgba(40, 25, 10, .9);
    transform: rotate(-2deg);
  }
  .desk-note:nth-child(even) { transform: rotate(1.6deg); }
  .desk-note .who { display: block; font-weight: 700; font-size: 13.5px; margin-bottom: 3px; }
  .desk-note.mine { background: linear-gradient(180deg, #fff6cd, #f7e6a8); }
  .desk-note.active { background: linear-gradient(180deg, #ffe9b8, #f3d68f); }
  .desk-note.idle { background: linear-gradient(180deg, #f1e7cf, #e6d8b8); opacity: .85; }
  .desk-note.hidden-note { background: linear-gradient(180deg, #e8e0cf, #dcd2bd); color: #6f6652; }
  .desk-note::before {
    content: ""; position: absolute; top: -6px; left: 50%; width: 34px; height: 11px;
    transform: translateX(-50%) rotate(-3deg);
    background: rgba(238, 219, 148, .8);
  }

  /* 拍立得视图 */
  #buddyList.polaroid { gap: 14px; }
  #buddyList.polaroid .buddy-item.stamp {
    width: 138px; padding: 8px 8px 26px; border-radius: 3px;
    background: #fffdf6; transform: rotate(-1.2deg);
    border: 0; box-shadow: 0 10px 16px -12px rgba(60, 44, 24, .9);
  }
  #buddyList.polaroid .buddy-item.stamp:nth-child(even) { transform: rotate(1.6deg); }
  #buddyList.polaroid .stamp-face {
    height: 96px; font-size: 40px; border: 0;
    background: linear-gradient(180deg, #e9dcc0, #d9c9a4);
  }
  #buddyList.polaroid .buddy-name {
    position: absolute; left: 10px; right: 10px; bottom: 6px; margin: 0;
    font-size: 13px; font-weight: 600;
  }
  #buddyList.polaroid .buddy-meta { display: none; }
  #buddyList.polaroid .buddy-stamps { position: absolute; right: 6px; top: 4px; }

  /* 折纸小鸟 */
  .dove {
    position: fixed; z-index: 80; font-size: 26px; pointer-events: none;
    animation: doveFly 1.6s cubic-bezier(.3, .6, .4, 1) forwards;
  }
  @keyframes doveFly {
    0% { transform: translate(-40px, 60vh) rotate(-12deg) scale(.9); opacity: 0; }
    15% { opacity: 1; }
    60% { transform: translate(45vw, 26vh) rotate(6deg) scale(1.05); }
    100% { transform: translate(108vw, -8vh) rotate(-18deg) scale(.8); opacity: .9; }
  }
  /* 邮票风格的搭子卡 */
  .buddy-list { display: flex; flex-wrap: wrap; gap: 10px; }
  .buddy-item.stamp {
    width: 126px; padding: 9px 9px 7px; background: #fffdf4;
    border: 1px solid #d8c9a6; border-radius: 2px;
    box-shadow: 0 7px 13px -10px rgba(90, 74, 40, .95);
    position: relative; transform: rotate(-1.6deg);
    transition: transform .15s, filter .2s;
  }
  .buddy-item.stamp:nth-child(even) { transform: rotate(1.4deg); }
  .buddy-item.stamp:hover { transform: rotate(0deg) translateY(-2px); }
  .buddy-item.stamp::before {
    content: ""; position: absolute; inset: 0;
    border: 2px dotted rgba(180, 160, 120, .0);
    background-image: radial-gradient(circle, var(--paper) 0 2.2px, transparent 2.4px);
    background-size: 8px 8px; background-position: center;
    pointer-events: none; opacity: .0;
  }
  .buddy-item.stamp.dim { filter: grayscale(1); opacity: .6; }
  .stamp-face {
    height: 62px; display: grid; place-items: center;
    background: linear-gradient(180deg, #fff8e3, #f6e9c6);
    border: 1px dashed #d9c9a4; border-radius: 1px;
    font-size: 26px; color: var(--red);
  }
  .buddy-item.stamp .buddy-name { font-size: 13.5px; margin-top: 6px; }
  .buddy-item.stamp .buddy-meta { font-size: 11px; line-height: 1.5; }
  .buddy-stamps { display: flex; gap: 4px; margin-top: 6px; flex-wrap: wrap; }
  .stamp-chip {
    font: inherit; font-size: 11.5px; line-height: 1; padding: 4px 7px 5px;
    border: 1px solid rgba(var(--red-rgb), .5); border-radius: 50%;
    background: rgba(255, 246, 214, .6); color: var(--red); cursor: pointer;
    transition: transform .12s, background .15s;
  }
  .stamp-chip:hover { transform: scale(1.12) rotate(-6deg); }
  .stamp-chip.on { background: var(--red); color: #fff6e6; }
  .buddy-item.stamp .buddy-remove {
    position: absolute; top: 2px; right: 4px; font-size: 11px; color: #c0b498;
  }
  .curtain-btn {
    margin-left: auto; font: inherit; font-size: 12px; letter-spacing: .06em;
    color: var(--ink-soft); background: transparent;
    border: 1px solid rgba(206, 192, 162, .8); border-radius: 999px;
    padding: 2px 10px; cursor: pointer;
  }
  .curtain-btn.on { color: #fff6e6; background: var(--red); border-color: var(--red); }
  .mail-dot {
    position: absolute; top: 2px; right: 2px; width: 7px; height: 7px;
    border-radius: 50%; background: #b03a28; box-shadow: 0 0 0 1px #fffdf4;
  }
  .icon-btn { position: relative; }
  .buddy-privacy {
    display: flex; align-items: center; gap: 8px; font-size: 12.5px; color: #8d8369;
    margin-bottom: 12px;
  }
  .buddy-privacy select {
    font: inherit; font-size: 13px; color: var(--ink); background: transparent;
    border: 1px solid rgba(206, 192, 162, .85); border-radius: 5px; padding: 3px 8px;
  }
  .letter-form { display: flex; flex-direction: column; gap: 8px; margin-bottom: 16px; }
  .letter-form input, .letter-form select, .letter-form textarea {
    font: inherit; font-size: 14px; color: var(--ink); background: transparent;
    border: 1px solid rgba(206, 192, 162, .8); border-radius: 6px; padding: 7px 9px; outline: none;
  }
  .letter-form textarea { min-height: 84px; resize: vertical; line-height: 1.7; }
  .letter-form input:focus, .letter-form textarea:focus { border-color: var(--red); }
  .letter-form button {
    font: inherit; font-size: 13.5px; letter-spacing: .1em; color: #fff6e6;
    background: var(--red); border: 0; border-radius: 5px; padding: 8px 16px; cursor: pointer;
  }
  .letter-sub { font-size: 12px; color: #a2977c; letter-spacing: .1em; margin-bottom: 8px; }
  .shared-list { list-style: none; margin: 0; padding: 0; }
  .shared-item {
    display: flex; align-items: center; gap: 8px; padding: 11px 2px;
    border-bottom: 1px dashed var(--rule); cursor: pointer;
  }
  .shared-item:hover { color: var(--red); }
  .shared-item .name { font-size: 15px; font-weight: 600; }
  .shared-item .meta { margin-left: auto; font-size: 12px; color: #8d8369; }
  .shared-detail[hidden] { display: none; }
  .shared-head { display: flex; align-items: baseline; gap: 10px; margin-bottom: 10px; }
  .shared-head strong { font-size: 16px; }
  .shared-head .buddy-remove { margin-left: auto; }
  .shared-tasks { list-style: none; margin: 0 0 12px; padding: 0; }
  .shared-task {
    display: flex; align-items: center; gap: 8px; padding: 8px 2px;
    border-bottom: 1px dashed var(--rule); font-size: 15px;
  }
  .shared-task.done .t { color: #b3a894; text-decoration: line-through; }
  .shared-task .t { flex: 1 1 auto; }
  .shared-task button {
    font: inherit; font-size: 12px; color: var(--ink-soft); background: transparent;
    border: 1px solid rgba(206, 192, 162, .85); border-radius: 999px; padding: 2px 8px; cursor: pointer;
  }
  .shared-task button:hover { color: var(--red); border-color: var(--red); }
  .shared-notes { list-style: none; margin: 0; padding: 0; }
  .shared-note {
    font-size: 13px; color: #6b6152; background: rgba(255, 246, 214, .8);
    border-left: 3px solid rgba(var(--red-rgb), .35); padding: 6px 9px; margin-bottom: 6px;
  }

  .letter-list { list-style: none; margin: 0; padding: 0; }
  .letter-card {
    position: relative; padding: 12px 14px 14px; margin-bottom: 12px; border-radius: 3px;
    box-shadow: 0 8px 14px -11px rgba(90, 74, 40, .9); transform: rotate(-.5deg);
  }
  .letter-card:nth-child(even) { transform: rotate(.6deg); }
  .letter-card[data-style="postcard"] { background: linear-gradient(180deg, #fff8e6, #fbeed0); border: 1px solid #e9d9b4; }
  .letter-card[data-style="kraft"] { background: linear-gradient(180deg, #ecd9b4, #e2cda2); border: 1px solid #d3bd91; }
  .letter-card[data-style="letter"] { background: linear-gradient(180deg, #fffdf6, #f8f4e6); border: 1px solid #e6dfcc; }
  .letter-card::after {
    content: "❤"; position: absolute; right: 10px; bottom: 8px;
    color: rgba(var(--red-rgb), .55); font-size: 12px;
  }
  .letter-from { font-size: 12.5px; color: #96896d; }
  .letter-text { font-size: 14.5px; line-height: 1.75; margin-top: 4px; white-space: pre-wrap; }


  .drawer-head { display: flex; align-items: flex-start; gap: 10px; padding-bottom: 10px; border-bottom: 1px dashed #ded0b0; }
  .drawer-head h2 { margin: 0; font-size: 19px; line-height: 1.4; flex: 1; word-break: break-word; }
  .drawer-head .close {
    border: 0; background: transparent; cursor: pointer;
    font-size: 20px; line-height: 1; color: var(--ink-soft); padding: 0 2px;
  }
  .drawer-head .close:hover { color: var(--red); }  .drawer-body { flex: 1 1 auto; overflow: auto; padding-top: 12px; }
  #notes {
    width: 100%; min-height: 170px;
    font: inherit; font-size: 15px; line-height: 28px; color: var(--ink);
    background: repeating-linear-gradient(transparent 0 27px, rgba(200, 190, 165, .45) 27px 28px);
    border: 0; outline: none; resize: vertical; padding: 0 2px;
  }
  .links { margin-top: 8px; display: flex; flex-direction: column; gap: 2px; }
  .links a { color: var(--blue); font-size: 13.5px; word-break: break-all; }
  .files { list-style: none; margin: 4px 0 0; padding: 0; }
  .files li { display: flex; align-items: center; gap: 8px; padding: 3px 0; border-bottom: 0; font-size: 14px; }
  .files a { color: var(--blue); word-break: break-all; flex: 1; }
  .files button { border: 0; background: none; color: #c0b295; cursor: pointer; font-size: 15px; }
  .files button:hover { color: var(--red); }
  .upload {
    display: inline-block; margin-top: 8px;
    font-size: 13.5px; color: var(--red); cursor: pointer;
    border-bottom: 1px dashed rgba(var(--red-rgb), .6);
  }

  /* 摆拍：宝丽来风格照片 */
  .photos { display: flex; gap: 10px; flex-wrap: wrap; margin-top: 6px; }
  .photo {
    position: relative;
    background: #fffdf7;
    padding: 5px 5px 20px;
    box-shadow: 0 6px 14px -10px rgba(60, 48, 30, .9), 0 1px 0 rgba(255,255,255,.8) inset;
    border: 1px solid #e6dcc4;
    cursor: zoom-in;
    transition: transform .18s, box-shadow .18s;
  }
  .photo:nth-child(3n+1) { transform: rotate(-2.2deg); }
  .photo:nth-child(3n+2) { transform: rotate(1.6deg); }
  .photo:nth-child(3n)   { transform: rotate(-.8deg); }
  .photo:hover { transform: rotate(0) scale(1.04); box-shadow: 0 10px 22px -12px rgba(60, 48, 30, 1); z-index: 2; }
  .photo img { display: block; width: 100%; height: 100%; object-fit: cover; }
  .photo i {
    position: absolute; top: -9px; left: 50%; transform: translateX(-50%) rotate(-3deg);
    width: 44px; height: 14px; background: var(--tape);
    border-left: 1px dashed rgba(120,100,60,.25);
    border-right: 1px dashed rgba(120,100,60,.25);
  }
  .photos.small .photo { width: 76px; height: 76px; padding: 4px 4px 4px; }
  .photos.small .photo img { width: 100%; height: 100%; }
  .photos.small .photo i { display: none; }
  .photos.large .photo { width: 128px; height: 148px; }
  .photos.large .photo img { height: 118px; }

  .lightbox {
    position: fixed; inset: 0; z-index: 60;
    display: none; align-items: center; justify-content: center;
    background: rgba(30, 24, 14, .78);
    padding: 34px;
  }
  .lightbox.show { display: flex; }
  .lightbox img {
    max-width: 100%; max-height: 100%;
    background: #fffdf7; padding: 10px 10px 34px;
    box-shadow: 0 30px 60px -30px rgba(0, 0, 0, .9);
    transform: rotate(-.6deg);
  }

  /* 手账表面装饰层：贴在纸面上，压住正文，方便直接拖动 */
  .decor-layer { position: absolute; inset: 0; pointer-events: none; z-index: 5; }
  .decor {
    position: absolute;
    pointer-events: auto;
    cursor: grab;
    touch-action: none;
    filter: drop-shadow(0 8px 12px rgba(60, 48, 30, .28));
  }
  .decor img { display: block; width: 100%; height: auto; pointer-events: none; user-select: none; }
  .decor.selected { outline: 1px dashed rgba(var(--red-rgb), .75); outline-offset: 3px; }
  .decor.selected:active { cursor: grabbing; }
  .decor-tools {
    position: absolute; top: -24px; right: -4px;
    display: none; gap: 4px;
  }
  .decor.selected .decor-tools { display: flex; }
  .decor-tools button {
    font: inherit; font-size: 11px; line-height: 1;
    padding: 3px 6px; cursor: pointer;
    color: var(--ink-soft); background: #fffdf7;
    border: 1px solid #cdbf9f; border-radius: 3px;
  }
  .decor-tools button:hover { color: var(--red); border-color: var(--red); }
  .decor-resize {
    position: absolute; right: -7px; bottom: -7px;
    width: 15px; height: 15px; border-radius: 50%;
    background: #fffdf7; border: 1.5px solid var(--red);
    cursor: nwse-resize; display: none;
    touch-action: none;
  }
  .decor.selected .decor-resize { display: block; }
  .decor-rotate {
    position: absolute; left: -7px; top: -7px;
    width: 15px; height: 15px; border-radius: 50%;
    background: #fffdf7; border: 1.5px solid var(--blue);
    cursor: grab; display: none;
    touch-action: none;
    font-size: 10px; line-height: 12px; text-align: center; color: var(--blue);
  }
  .decor.selected .decor-rotate { display: block; }

  /* 装饰入口：右下角一张小胶带，贴在纸面空白处 */
  .decor-fab {
    position: fixed; right: 26px; bottom: 26px; z-index: 20;
    display: inline-flex; align-items: center; gap: 6px;
    font: inherit; font-size: 12.5px; letter-spacing: .1em;
    color: var(--ink-soft);
    background:
      repeating-linear-gradient(45deg, rgba(255, 246, 214, .9) 0 6px, rgba(255, 250, 232, .9) 6px 12px);
    border: 1px solid rgba(206, 192, 162, .65);
    border-radius: 2px; padding: 6px 13px 7px;
    box-shadow: 0 7px 14px -9px rgba(90, 74, 40, .6);
    transform: rotate(-3deg);
    cursor: pointer;
    transition: transform .18s, color .18s, box-shadow .18s;
  }
  .decor-fab:hover {
    color: var(--red); transform: rotate(-1deg) translateY(-1px);
    box-shadow: 0 9px 16px -9px rgba(90, 74, 40, .7);
  }
  .decor-fab.pulse { animation: fabPulse 1.5s ease 3; }
  @keyframes fabPulse {
    0%, 100% { transform: rotate(-3deg) scale(1); }
    50% { transform: rotate(-3deg) scale(1.06); }
  }

  .paper-menu {
    position: fixed; right: 26px; bottom: 66px; z-index: 21;
    display: flex; flex-direction: column; gap: 2px; min-width: 132px;
    background: var(--paper); border: 1px solid #e3d8bd; border-radius: 8px;
    box-shadow: 0 16px 30px -18px rgba(60, 48, 30, .75);
    padding: 6px; transform: rotate(-1deg);
  }
  .paper-menu[hidden] { display: none; }
  .paper-menu button {
    font: inherit; font-size: 13px; text-align: left; color: var(--ink-soft);
    background: transparent; border: 0; border-radius: 5px; padding: 6px 10px; cursor: pointer;
    transition: background .15s, color .15s;
  }
  .paper-menu button:hover { background: rgba(255, 246, 214, .8); color: var(--red); }
  .paper-menu button[aria-pressed="true"] { color: var(--red); background: rgba(255, 246, 214, .9); }
  .paper-menu button.sep {
    border-top: 1px dashed rgba(190, 175, 140, .5);
    margin-top: 4px; padding-top: 8px; border-radius: 0 0 5px 5px;
  }
  .drawer-foot {
    display: flex; align-items: center; justify-content: space-between; gap: 10px;
    padding-top: 12px; border-top: 1px dashed #ded0b0;
  }
  .drawer-foot .muted { font-size: 12.5px; color: var(--ink-soft); }
  .stamp-btn.small { font-size: 13.5px; padding: 6px 16px 7px; letter-spacing: .1em; }

  /* 回收站 */
  .trash { list-style: none; margin: 0; padding: 0; }
  .trash li {
    display: flex; align-items: baseline; gap: 10px;
    padding: 9px 0; border-bottom: 1px dashed var(--rule); font-size: 15px;
  }
  .trash .t-title { flex: 1; min-width: 0; word-break: break-word; }
  .trash .t-meta { font-size: 12.5px; color: #9a9078; white-space: nowrap; }
  .trash button {
    font: inherit; font-size: 13px; color: var(--red);
    background: none; border: 0; padding: 0; cursor: pointer;
    border-bottom: 1px dashed rgba(var(--red-rgb), .6);
  }
  .trash .empty-line { color: #a2977c; font-size: 14px; border: 0; }

  /* 复盘 / 打卡 */
  .modal.wide { max-width: 560px; }
  .modal textarea {
    width: 100%; min-height: 110px; resize: vertical;
    font: inherit; font-size: 15px; line-height: 27px; color: var(--ink);
    background: repeating-linear-gradient(transparent 0 26px, rgba(200, 190, 165, .45) 26px 27px);
    border: 0; outline: none; padding: 0 2px; margin: 6px 0 14px;
  }

  /* 打卡面板：三张小便签 + 圆形印章按钮 */
  .stat-cards {
    display: grid; grid-template-columns: repeat(3, 1fr); gap: 16px;
    margin: 20px 6px 18px;
  }
  .stat-card {
    position: relative;
    padding: 16px 10px 13px;
    text-align: center;
    background: linear-gradient(180deg, #fff4c9, #fae5a2);
    box-shadow:
      0 15px 22px -13px rgba(90, 74, 40, .95),
      0 3px 6px -3px rgba(90, 74, 40, .25);
    transform: rotate(-2.2deg);
  }
  .stat-card:nth-child(2) {
    transform: rotate(1.3deg);
    background: linear-gradient(180deg, #fff8d6, #f8e9ae);
  }
  .stat-card:nth-child(3) {
    transform: rotate(-1.3deg);
    background: linear-gradient(180deg, #fff6cd, #f7e4a4);
  }
  /* 便签上的一小条撕下来的纸胶带 */
  .stat-card::before {
    content: "";
    position: absolute; top: -8px; left: 50%;
    width: 54px; height: 16px;
    transform: translateX(-50%) rotate(-3deg);
    background: linear-gradient(90deg, rgba(244, 229, 175, .78), rgba(250, 240, 200, .62));
    clip-path: polygon(0 22%, 6% 3%, 18% 14%, 31% 0, 45% 11%, 60% 2%, 74% 13%, 88% 4%,
                       100% 18%, 96% 82%, 84% 97%, 70% 86%, 55% 100%, 40% 88%, 26% 99%,
                       12% 88%, 2% 96%);
  }
  .stat-num {
    display: block; font-size: 30px; line-height: 1.15; color: var(--red);
    letter-spacing: .02em;
    text-shadow: 0 0 1.5px rgba(var(--red-rgb), .35), .6px .8px 0 rgba(var(--red-rgb), .18);
  }
  .stat-label {
    display: block; margin-top: 5px; font-size: 11.5px; letter-spacing: .14em;
    color: #a2906f; font-family: "Segoe UI", system-ui, sans-serif;
  }

  .actions-row.center { justify-content: center; }

  /* 盖章按钮（随机角度 + 斑驳做旧） */
  .seal-btn {
    position: relative;
    width: 60px; height: 60px; border-radius: 50%;
    border: 2px dashed rgba(255, 240, 220, .55);
    background: radial-gradient(circle at 32% 28%, #b75440 0%, #a04534 55%, #8b3a2b 100%);
    color: #fff2dd; font: inherit; font-size: 23px; letter-spacing: 0;
    display: inline-flex; align-items: center; justify-content: center;
    cursor: pointer;
    transform: rotate(var(--seal-rot, -9deg));
    box-shadow:
      0 8px 14px -9px rgba(110, 42, 30, .95),
      inset 0 0 0 3px rgba(255, 245, 230, .12),
      inset 0 0 12px rgba(70, 25, 18, .35);
    transition: transform .16s, filter .16s, box-shadow .2s;
  }
  /* 印泥斑驳：白点提亮 + 噪点正片叠底，模拟盖不匀、纸张吃墨 */
  .seal-btn::before {
    content: "";
    position: absolute; inset: 0; border-radius: 50%;
    background-image:
      radial-gradient(circle at 30% 34%, rgba(255, 250, 240, .55) 0 1px, transparent 1.6px),
      radial-gradient(circle at 68% 62%, rgba(255, 250, 240, .45) 0 1.2px, transparent 1.9px),
      radial-gradient(circle at 56% 24%, rgba(255, 250, 240, .35) 0 1px, transparent 1.7px),
      radial-gradient(circle at 24% 70%, rgba(255, 250, 240, .4) 0 1.1px, transparent 1.8px),
      radial-gradient(circle at 78% 32%, rgba(255, 250, 240, .3) 0 .9px, transparent 1.5px);
    mix-blend-mode: screen;
    opacity: .85; pointer-events: none;
  }
  .seal-btn::after {
    content: "";
    position: absolute; inset: 0; border-radius: 50%;
    background-image: url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='120' height='120'%3E%3Cfilter id='n'%3E%3CfeTurbulence type='fractalNoise' baseFrequency='0.85' numOctaves='3' stitchTiles='stitch'/%3E%3C/filter%3E%3Crect width='120' height='120' filter='url(%23n)'/%3E%3C/svg%3E");
    background-size: 64px 64px;
    mix-blend-mode: multiply;
    opacity: .18; pointer-events: none;
  }
  .seal-btn:hover {
    filter: brightness(1.08);
    transform: rotate(calc(var(--seal-rot, -9deg) + 3deg)) scale(1.04);
    box-shadow:
      0 10px 16px -9px rgba(110, 42, 30, .95),
      inset 0 0 0 3px rgba(255, 245, 230, .18),
      inset 0 0 12px rgba(70, 25, 18, .35);
  }
  .seal-btn:active { transform: rotate(var(--seal-rot, -9deg)) scale(.93); }
  .heat-box {
    border: 1px solid rgba(206, 192, 162, .45);
    border-radius: 8px; padding: 10px 12px 8px; background: rgba(255, 253, 244, .55);
  }
  .heat-title {
    display: flex; justify-content: space-between; align-items: baseline;
    font-size: 12px; color: #a2977c; letter-spacing: .1em; margin-bottom: 6px;
  }
  .heat {
    display: grid;
    grid-template-rows: repeat(7, 14px);
    grid-auto-flow: column;
    grid-auto-columns: 14px;
    gap: 6px;
    justify-content: start;
    overflow-x: auto;
    padding: 2px 0 8px;
  }
  /* 暖色圆点，像用红笔点下的墨点 */
  .heat i {
    width: 14px; height: 14px; border-radius: 50%;
    background: #f4ead4; display: block; cursor: default;
    transition: transform .12s, box-shadow .12s;
    -webkit-mask-repeat: no-repeat; mask-repeat: no-repeat;
    -webkit-mask-position: center; mask-position: center;
    -webkit-mask-size: contain; mask-size: contain;
  }
  .heat i[data-l="1"] { background: #f2d3c2; }
  .heat i[data-l="2"] { background: #e8a88e; }
  .heat i[data-l="3"] { background: #d1735a; }
  .heat i[data-l="4"] { background: #a8412f; box-shadow: 0 0 0 1px rgba(120, 40, 25, .18) inset; }
  .heat i:hover { transform: scale(1.4); box-shadow: 0 2px 5px -2px rgba(90, 40, 25, .6); }
  .heat i.blank { background: transparent; }
  .heat i.blank:hover { transform: none; box-shadow: none; }
  .heat-legend {
    font-size: 11.5px; color: var(--ink-soft); display: flex; gap: 5px; align-items: center;
    justify-content: flex-end; padding-top: 4px;
  }
  .heat-legend i {
    width: 11px; height: 11px; border-radius: 50%; display: inline-block; background: #f4ead4;
    vertical-align: middle; flex: 0 0 auto;
    -webkit-mask-repeat: no-repeat; mask-repeat: no-repeat;
    -webkit-mask-position: center; mask-position: center;
    -webkit-mask-size: contain; mask-size: contain;
  }
  .heat-legend i[data-l="1"] { background: #f2d3c2; }
  .heat-legend i[data-l="2"] { background: #e8a88e; }
  .heat-legend i[data-l="3"] { background: #d1735a; }
  .heat-legend i[data-l="4"] { background: #a8412f; }
  .heat i.anim { animation: heatIn .32s ease both; }
  @keyframes heatIn {
    from { opacity: 0; transform: scale(.35); }
    to { opacity: 1; transform: scale(1); }
  }
  /* 弹窗从下方带弹性升起 */
  .modal.slide-up { animation: slideUp .42s cubic-bezier(.18, .9, .28, 1.16) both; }
  @keyframes slideUp {
    from {
      opacity: 0;
      transform: translateY(46px) rotate(-.4deg) scale(.97);
    }
    to {
      opacity: 1;
      transform: translate(var(--tx, 0px), var(--ty, 0px)) rotate(-.4deg);
    }
  }
  .heat-tip {
    position: fixed; z-index: 60; pointer-events: none;
    background: rgba(43, 42, 38, .93); color: #fff8ea;
    font: 12.5px/1.5 "Segoe UI", system-ui, sans-serif;
    padding: 4px 9px; border-radius: 5px; white-space: nowrap;
    box-shadow: 0 6px 14px -8px rgba(0, 0, 0, .8);
    opacity: 0; transform: translateY(4px);
    transition: opacity .12s, transform .12s;
  }
  .heat-tip.show { opacity: 1; transform: none; }

  /* ---------- 打卡印记形状 ---------- */
  body.marks-heart .heat i, body.marks-heart .heat-legend i {
    -webkit-mask-image: url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24'%3E%3Cpath d='M12 21C12 21 3 15.5 3 9.8 3 6.6 5.6 5 7.9 5c1.7 0 3.2 1 4.1 2.4C12.9 6 14.4 5 16.1 5 18.4 5 21 6.6 21 9.8 21 15.5 12 21 12 21z'/%3E%3C/svg%3E");
    mask-image: url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24'%3E%3Cpath d='M12 21C12 21 3 15.5 3 9.8 3 6.6 5.6 5 7.9 5c1.7 0 3.2 1 4.1 2.4C12.9 6 14.4 5 16.1 5 18.4 5 21 6.6 21 9.8 21 15.5 12 21 12 21z'/%3E%3C/svg%3E");
  }
  body.marks-clover .heat i, body.marks-clover .heat-legend i {
    -webkit-mask-image: url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24'%3E%3Ccircle cx='8' cy='8' r='5.2'/%3E%3Ccircle cx='16' cy='8' r='5.2'/%3E%3Ccircle cx='8' cy='16' r='5.2'/%3E%3Ccircle cx='16' cy='16' r='5.2'/%3E%3C/svg%3E");
    mask-image: url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24'%3E%3Ccircle cx='8' cy='8' r='5.2'/%3E%3Ccircle cx='16' cy='8' r='5.2'/%3E%3Ccircle cx='8' cy='16' r='5.2'/%3E%3Ccircle cx='16' cy='16' r='5.2'/%3E%3C/svg%3E");
  }
  body.marks-paw .heat i, body.marks-paw .heat-legend i {
    -webkit-mask-image: url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24'%3E%3Cellipse cx='12' cy='15.6' rx='5.3' ry='4.7'/%3E%3Ccircle cx='6' cy='9.4' r='2.4'/%3E%3Ccircle cx='10.2' cy='6.4' r='2.4'/%3E%3Ccircle cx='14.6' cy='6.4' r='2.4'/%3E%3Ccircle cx='18.8' cy='9.4' r='2.4'/%3E%3C/svg%3E");
    mask-image: url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24'%3E%3Cellipse cx='12' cy='15.6' rx='5.3' ry='4.7'/%3E%3Ccircle cx='6' cy='9.4' r='2.4'/%3E%3Ccircle cx='10.2' cy='6.4' r='2.4'/%3E%3Ccircle cx='14.6' cy='6.4' r='2.4'/%3E%3Ccircle cx='18.8' cy='9.4' r='2.4'/%3E%3C/svg%3E");
  }
  body.marks-star .heat i, body.marks-star .heat-legend i {
    -webkit-mask-image: url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24'%3E%3Cpath d='M12 2.4l3 6.2 6.8.9-4.9 4.7 1.2 6.7L12 17.6 5.9 20.9l1.2-6.7L2.2 9.5l6.8-.9z'/%3E%3C/svg%3E");
    mask-image: url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24'%3E%3Cpath d='M12 2.4l3 6.2 6.8.9-4.9 4.7 1.2 6.7L12 17.6 5.9 20.9l1.2-6.7L2.2 9.5l6.8-.9z'/%3E%3C/svg%3E");
  }

  .marks-row {
    display: flex; align-items: center; gap: 6px; justify-content: flex-start;
    margin-top: 12px; margin-bottom: 4px;
  }
  .marks-row .set-label { margin-right: 4px; }
  .mark-btn {
    width: 28px; height: 28px; border: 0; background: transparent; padding: 0;
    display: inline-flex; align-items: center; justify-content: center;
    font-size: 14px; line-height: 1; color: var(--ink-soft); cursor: pointer;
    opacity: .6; transition: opacity .15s, color .15s, transform .15s;
  }
  .mark-btn:hover { opacity: 1; color: var(--red); }
  /* 选中态像撕下来的纸胶带一角 */
  .mark-btn[aria-pressed="true"] {
    opacity: 1; color: var(--red);
    background: linear-gradient(90deg, rgba(244, 229, 175, .9), rgba(250, 240, 200, .72));
    clip-path: polygon(0 12%, 8% 0, 22% 8%, 40% 0, 58% 7%, 76% 0, 92% 9%, 100% 0,
                       100% 88%, 92% 100%, 76% 92%, 58% 100%, 40% 93%, 22% 100%, 8% 91%, 0 100%);
    transform: rotate(-3deg);
  }

  /* ---------- 到期提醒弹窗 ---------- */
  .remind-modal h2 { display: flex; align-items: center; gap: 8px; border-bottom-color: rgba(var(--red-rgb), .18); }
  .remind-modal h2.urgent { color: #b03a28; }
  .remind-icon { font-size: 18px; transform: rotate(-8deg); display: inline-block; }
  .remind-modal ul {
    max-height: 246px; overflow-y: auto; margin: 10px 0 4px; padding-right: 4px;
  }
  .remind-modal ul::-webkit-scrollbar { width: 6px; }
  .remind-modal ul::-webkit-scrollbar-thumb { background: #ded2b8; border-radius: 3px; }
  .remind-item {
    display: flex; align-items: center; gap: 12px;
    background: linear-gradient(180deg, #fff9e3, #fdf2cd);
    padding: 13px 15px 14px 16px; margin-bottom: 9px;
    box-shadow: 0 9px 15px -12px rgba(90, 74, 40, .95);
    transform: rotate(-.6deg);
    border-bottom: 0;
    cursor: pointer;
    transition: transform .18s, box-shadow .18s;
  }
  .remind-item:nth-child(even) {
    transform: rotate(.7deg);
    background: linear-gradient(180deg, #fffdf0, #f9f2d8);
  }
  .remind-item:hover {
    transform: translateY(-2px) rotate(-.2deg);
    box-shadow: 0 15px 22px -14px rgba(90, 74, 40, .95);
  }
  .remind-item.leaving { animation: remindLeave .42s ease forwards; }
  @keyframes remindLeave {
    60% { opacity: .45; transform: translateX(14px) scale(.99); }
    100% { opacity: 0; transform: translateX(22px) scale(.98); }
  }
  /* 手绘空心圆：有 .modal button 的样式，这里必须提高优先级 */
  .modal .remind-check {
    flex: 0 0 auto; width: 22px; height: 22px; margin: 0; padding: 0;
    border: 1.6px solid #b9ab8c; border-radius: 50%; background: transparent;
    color: transparent; font-size: 12px; line-height: 1; letter-spacing: 0;
    display: grid; place-items: center; cursor: pointer;
    transform: rotate(-4deg);
    transition: color .18s, border-color .18s, transform .18s;
    box-shadow: none;
  }
  .modal .remind-check:hover { border-color: var(--red); color: rgba(var(--red-rgb), .25); }
  .modal .remind-check.done {
    color: var(--red); border-color: var(--red);
    transform: rotate(-8deg) scale(1.06);
  }
  .remind-body { min-width: 0; flex: 1 1 auto; }
  .remind-title {
    position: relative; display: inline-block;
    font-size: 16.5px; font-weight: 600; line-height: 1.45;
    word-break: break-word; transition: color .2s;
  }
  .remind-title::after {
    content: ""; position: absolute; left: 0; top: 55%; width: 100%; height: 1.6px;
    background: rgba(var(--red-rgb), .72);
    transform: scaleX(0); transform-origin: left;
    transition: transform .34s cubic-bezier(.4, 0, .2, 1);
    pointer-events: none;
  }
  .remind-item.completed .remind-title { color: #b3a894; }
  .remind-item.completed .remind-title::after { transform: scaleX(1); }
  .remind-when {
    display: flex; align-items: center; gap: 4px;
    font-size: 12.5px; color: #96896d; margin-top: 3px; line-height: 1.4;
  }
  .remind-when .ico { font-size: 12px; opacity: .8; display: inline-flex; }
  .remind-when.overdue { color: var(--red); }
  .remind-more { font-size: 12px; color: #a2977c; text-align: center; margin-top: 2px; }

  /* 纸胶带按钮：同样要压过 .modal button 的默认样式 */
  .modal .tape-btn {
    font: inherit; font-size: 14px; letter-spacing: .1em; color: #4a4136;
    background: linear-gradient(180deg, #f9f1da, #efe0b6);
    border: 1px solid rgba(206, 192, 162, .85); border-radius: 2px;
    padding: 9px 22px 10px; cursor: pointer;
    transform: rotate(-2deg);
    clip-path: polygon(2% 8%, 30% 3%, 62% 6%, 98% 0, 100% 92%, 72% 97%, 40% 94%, 4% 100%);
    box-shadow: 0 7px 13px -10px rgba(90, 74, 40, .8);
    transition: transform .15s, color .15s, filter .15s;
  }
  .modal .tape-btn:hover { color: var(--red); filter: brightness(1.02); transform: rotate(-1deg) translateY(-1px); }
  .modal .tape-btn:active { transform: rotate(-2deg) scale(.97); }

  /* 弹窗像纸条飘落 */
  .modal.drop-in { animation: paperDrop .52s cubic-bezier(.2, .85, .3, 1.18) both; }
  @keyframes paperDrop {
    from { opacity: 0; transform: translateY(-46px) rotate(-2.4deg) scale(.97); }
    to { opacity: 1; transform: translate(var(--tx, 0px), var(--ty, 0px)) rotate(-.4deg); }
  }

  /* 跳到列表里的任务闪烁提示 */
  li.flash { animation: flashRow 1.1s ease 2; }
  @keyframes flashRow {
    0%, 100% { background: transparent; }
    50% { background: rgba(255, 236, 170, .9); }
  }

  /* 里程碑金印 */
  .milestone {
    display: none; margin: 16px auto 0; width: 112px; height: 112px; border-radius: 50%;
    align-items: center; justify-content: center; text-align: center;
    color: #7d5310; font-size: 12px; line-height: 1.5; letter-spacing: .06em;
    background: radial-gradient(circle at 34% 28%, #ffeba9, #f3ca6c 58%, #d7a13c 100%);
    border: 2px solid rgba(150, 105, 30, .55);
    box-shadow: 0 12px 20px -13px rgba(120, 80, 20, .95), inset 0 0 16px rgba(140, 95, 20, .3);
    transform: rotate(-7deg) scale(.6); opacity: 0;
    transition: transform .5s cubic-bezier(.2, .9, .3, 1.5), opacity .3s;
  }
  .milestone.show { display: flex; opacity: 1; transform: rotate(-7deg) scale(1); }
  .milestone b { display: block; font-size: 20px; letter-spacing: .05em; margin-bottom: 2px; }

  /* 纸屑庆祝 */
  .confetti {
    position: fixed; top: -14px; z-index: 70; width: 7px; height: 11px;
    pointer-events: none; opacity: .95;
    animation: confettiFall linear forwards;
  }
  @keyframes confettiFall {
    to {
      transform: translate3d(var(--dx, 0px), 108vh, 0) rotate(var(--rot, 540deg));
      opacity: .85;
    }
  }

  /* 贴纸 / 专注计时 */
  .stickers { display: flex; gap: 6px; flex-wrap: wrap; margin-top: 4px; }
  .stickers button {
    font-size: 18px; line-height: 1; padding: 4px 6px;
    background: transparent; border: 1px solid transparent; border-radius: 6px;
    cursor: pointer; filter: grayscale(.25); transition: all .15s;
  }
  .stickers button:hover { background: rgba(255, 246, 214, .8); }
  .stickers button[aria-pressed="true"] { border-color: var(--red); background: rgba(255, 246, 214, .9); filter: none; }
  .drawer-tools { display: flex; align-items: center; gap: 12px; margin-top: 16px; }
  .drawer-tools .muted { font-size: 12.5px; color: var(--ink-soft); }
  .sticker-mark { margin-right: 3px; }

  .pomo {
    position: fixed; inset: 0; z-index: 50;
    display: none; align-items: center; justify-content: center;
    background: rgba(40, 32, 20, .55);
    backdrop-filter: blur(2px);
  }
  .pomo.show { display: flex; }
  .pomo-card {
    background: var(--paper);
    border: 1px solid #e3d8bd;
    box-shadow: 0 30px 60px -30px rgba(0, 0, 0, .8);
    padding: 34px 46px 28px;
    text-align: center;
    transform: translate(var(--tx, 0px), var(--ty, 0px)) rotate(-.6deg);
    min-width: 300px;
    cursor: grab;
  }
  .pomo-label { font-size: 14px; letter-spacing: .2em; color: var(--ink-soft); }
  .pomo-title { font-size: 17px; margin: 6px 0 14px; color: var(--ink); }
  .pomo-time {
    font-family: "Consolas", "SF Mono", monospace;
    font-size: 56px; line-height: 1.1; letter-spacing: .04em;
    color: var(--red);
    font-variant-numeric: tabular-nums;
  }
  .pomo-actions { display: flex; gap: 10px; justify-content: center; margin-top: 22px; }
  .pomo-actions button {
    font: inherit; font-size: 13.5px; padding: 7px 16px;
    border-radius: 4px; cursor: pointer; border: 1px solid var(--red);
    background: var(--red); color: #fff6e6;
  }
  .pomo-actions button.ghost { background: transparent; color: var(--ink-soft); border-color: #cdbf9f; }

  .moods { display: flex; gap: 8px; margin: 4px 0 12px; }
  .moods button {
    font: inherit; font-size: 13.5px; padding: 4px 12px 5px;
    border: 1px solid rgba(207, 193, 161, .9); border-radius: 999px;
    background: transparent; cursor: pointer; color: var(--ink-soft);
  }
  .moods button[aria-pressed="true"] { background: var(--p2-bg); border-color: var(--p2-bg); color: var(--p2-fg); font-weight: 700; }

  /* 声音设置 */
  .sound-modal { width: min(420px, 92vw); }
  .set-row {
    display: flex; align-items: center; gap: 12px;
    padding: 13px 0; border-bottom: 1px solid rgba(206, 192, 162, .35);
  }
  .set-row:last-of-type { border-bottom: 0; }
  .set-row.column { flex-direction: column; align-items: stretch; gap: 10px; }
  .set-label {
    font-size: 12.5px; letter-spacing: .14em; color: var(--ink-soft);
    font-family: "Segoe UI", system-ui, sans-serif;
  }
  .set-row .state { font-size: 12px; color: #a89c80; margin-left: auto; }
  .set-row.sub { padding: 2px 0 12px; border-bottom: 1px solid rgba(206, 192, 162, .35); }
  .set-row.column .state { margin-left: 0; }
  .set-row.sub button {
    font: inherit; font-size: 12.5px; padding: 5px 15px;
    border: 1px solid #d8cbaa; background: #fffdf6; border-radius: 999px;
    color: var(--ink-soft); cursor: pointer; transition: border-color .15s, color .15s, background .15s;
  }
  .set-row.sub button:hover { border-color: var(--red); color: var(--red); background: #fffafa; }
  .set-row input[type=range] {
    width: 100%; accent-color: var(--red); height: 4px; cursor: pointer;
  }
  .modal .text-input {
    width: 100%; font: inherit; font-size: 14.5px; color: var(--ink);
    background: transparent; border: 0; border-bottom: 1px solid rgba(205,193,165,.7);
    padding: 4px 2px; outline: none;
  }
  .modal .text-input:focus { border-bottom: 1.5px solid var(--red); }
  .modal .msg { min-height: 18px; font-size: 12.5px; color: var(--red); margin-top: 4px; }
  .toggle { position: relative; width: 40px; height: 22px; margin-left: auto; flex: none; }
  .toggle input { opacity: 0; width: 100%; height: 100%; margin: 0; cursor: pointer; }
  .toggle span {
    position: absolute; inset: 0; background: #ded2b8; border-radius: 999px;
    transition: background .18s; pointer-events: none;
  }
  .toggle span::after {
    content: ""; position: absolute; top: 3px; left: 3px; width: 16px; height: 16px;
    background: #fffdf6; border-radius: 50%; transition: transform .18s;
    box-shadow: 0 1px 2px rgba(90,70,30,.25);
  }
  .toggle input:checked + span { background: var(--red); }
  .toggle input:checked + span::after { transform: translateX(18px); }

  /* 标签 */
  .tagchip {
    font: inherit; font-size: 12.5px; color: var(--red);
    background: rgba(255, 246, 214, .9);
    border: 1px solid rgba(var(--red-rgb), .45);
    border-radius: 999px; padding: 1px 10px; cursor: pointer;
  }
  .filterline[hidden] { display: none; }
  .filterline { font-size: 12.5px; color: var(--ink-soft); padding-top: 10px; display: flex; align-items: center; gap: 6px; }
  .taglist { list-style: none; margin: 0; padding: 0; }
  .taglist li { display: flex; align-items: center; gap: 10px; padding: 9px 0; border-bottom: 1px dashed var(--rule); }
  .taglist button {
    font: inherit; font-size: 14.5px; color: var(--ink);
    background: transparent; border: 0; cursor: pointer; padding: 0;
    border-bottom: 1px dashed rgba(160, 145, 115, .55);
  }
  .taglist button:hover { color: var(--red); }
  .taglist .tagcount { color: #a2977c; font-size: 12.5px; margin-left: auto; }
  .taglist .tagchip { color: var(--red); }
  .tag { font-size: 12px; color: #8a7c62; }

  /* ---------- 更多选项（默认收起，记住偏好） ---------- */
  var moreOptsBtn = $("moreOptsBtn");
  function setMoreOpts(open, remember) {
    if (!moreOptsBtn || !$("chips")) return;
    $("chips").hidden = !open;
    moreOptsBtn.setAttribute("aria-expanded", String(open));
    moreOptsBtn.classList.toggle("open", open);
    moreOptsBtn.innerHTML = (open ? "收起选项" : "更多选项") + ' <span class="mo-arrow">▾</span>';
    if (!open) closePops();
    if (remember) { try { localStorage.setItem("tj_moreopts", open ? "1" : "0"); } catch (err) {} }
  }
  if (moreOptsBtn) {
    moreOptsBtn.addEventListener("click", function () {
      setMoreOpts($("chips").hidden, true);
    });
  }
  setMoreOpts((function () { try { return localStorage.getItem("tj_moreopts") === "1"; } catch (err) { return false; } })(), false);

  /* ---------- 学生场景 placeholder 轮换 ---------- */
  var PLACEHOLDERS = ["背 50 个单词", "初会刷题 20 道", "去快递站取件", "11 点前放下手机", "整理一下书桌"];
  var phIndex = 0;
  function applyPlaceholder() {
    if ($("title")) $("title").placeholder = "写点什么…比如「" + PLACEHOLDERS[phIndex] + "」";
  }
  applyPlaceholder();
  setInterval(function () {
    if (window.__liteMode) return;
    if (document.activeElement === $("title")) return;
    phIndex = (phIndex + 1) % PLACEHOLDERS.length;
    applyPlaceholder();
  }, 4200);
  /* ---------- 列表 ---------- */
  ul { list-style: none; margin: 0; padding: 0; }
  li {
    display: flex; align-items: stretch; gap: 7px;
    padding: 12px 2px 12px 0;
    border-bottom: 1px solid var(--rule);
    position: relative;
  }
  li:hover::after {
    content: "";
    position: absolute; inset: 0 -6px 0 -10px;
    background: rgba(255, 246, 214, .55);
    z-index: -1; border-radius: 3px;
  }
  li.fresh { animation: drop .45s cubic-bezier(.2,.9,.3,1.2); }
  /* 勾选完成后：划线扫过，再缓缓沉下去（隐藏已完成时） */
  li.completing { animation: sink .62s cubic-bezier(.3,.7,.4,1) .42s both; }
  @keyframes sink {
    to { opacity: 0; transform: translateY(14px); }
  }
  @keyframes drop {
    0% { opacity: 0; transform: translateY(-12px) rotate(-.6deg); }
    70% { opacity: 1; transform: translateY(2px); }
    100% { transform: none; }
  }

  .prio-bar {
    flex: 0 0 3px; width: 3px; border-radius: 2px;
    background: #cfc4a9; margin: 2px 0;
  }
  .prio-bar.p3 { background: #b5534a; }
  .prio-bar.p2 { background: #b39143; }
  .prio-bar.p1 { background: #6f8f68; }

  .check {
    flex: 0 0 auto;
    width: 22px; height: 22px; margin-top: 4px;
    border: 1.6px solid #b9ab8c;
    border-radius: 50%;
    background: transparent;
    cursor: pointer;
    display: grid; place-items: center;
    font-size: 14px; line-height: 1;
    color: transparent;
    transition: all .18s;
  }
  .check:hover { border-color: var(--red); }
  .done .check { color: var(--red); border-color: var(--red); transform: rotate(-8deg); }
  /* 打勾后整行淡下去，鼠标移入恢复，方便再操作 */
  li.done { opacity: .5; transition: opacity .35s ease; }
  li.done:hover, li.done:focus-within { opacity: 1; }

  .body { flex: 1 1 auto; min-width: 0; }
  .row-top { display: flex; gap: 10px; align-items: baseline; }
  .title {
    position: relative;
    font-size: 18px; font-weight: 600; letter-spacing: .01em;
    word-break: break-word;
    transition: color .3s;
  }
  .title::after {
    content: "";
    position: absolute; left: 0; right: 0; top: 55%;
    height: 1.6px;
    background: rgba(var(--red-rgb), .5);
    transform: scaleX(0); transform-origin: left;
    transition: transform .38s cubic-bezier(.4,0,.2,1);
    pointer-events: none;
  }
  .done .title { color: #b3a894; }
  .done .title::after { transform: scaleX(1); }
  .done .meta { opacity: .5; }

  .due {
    margin-left: auto; flex: 0 0 auto;
    font-size: 13.5px; color: #7f745c; white-space: nowrap;
  }
  .due.late { color: var(--red); }

  .meta {
    display: flex; gap: 8px; align-items: center; flex-wrap: wrap;
    margin-top: 7px; font-size: 12.5px; color: #8d8369;
  }
  /* 子任务 */
  .subbtn {
    font: inherit; font-size: 12px; color: var(--ink-soft);
    background: transparent; border: 1px solid rgba(200, 190, 165, .85);
    border-radius: 999px; padding: 3px 10px 4px; cursor: pointer;
    transition: color .15s, border-color .15s;
  }
  .subbtn:hover { color: var(--red); border-color: var(--red); }
  .subs { margin: 6px 0 2px; padding: 4px 0 4px 8px; border-left: 2px solid rgba(200, 190, 165, .5); }
  .sub { display: flex; align-items: center; gap: 8px; padding: 2px 0; font-size: 14px; }
  .subitem { display: flex; align-items: center; gap: 8px; flex: 1; cursor: pointer; min-width: 0; }
  .subitem span { word-break: break-word; }
  .subitem input { accent-color: #9e4232; }
  .subitem.done span { text-decoration: line-through; color: #b9ad96; }
  .subdel {
    background: none; border: 0; color: #c0b295; cursor: pointer;
    font-size: 15px; line-height: 1; padding: 0 4px;
  }
  .subdel:hover { color: var(--red); }
  .subadd { margin-top: 4px; }
  .subadd input {
    width: 100%; font: inherit; font-size: 14px; color: var(--ink);
    background: transparent; border: 0;
    border-bottom: 1px dashed rgba(200, 190, 165, .7);
    padding: 3px 2px; outline: none;
  }
  .subadd input:focus { border-bottom-color: var(--red); }
  .actions { flex: 0 0 auto; align-self: center; opacity: 0; transition: opacity .18s; }
  li:hover .actions, li:focus-within .actions { opacity: 1; }
  .actions button {
    font: inherit; font-size: 13px;
    color: var(--ink-soft);
    background: transparent; border: 0;
    border-bottom: 1.5px solid #c9bb9b;
    padding: 0 2px; cursor: pointer;
  }
  .actions button:hover { color: var(--red); border-color: var(--red); }

  .empty { padding: 26px 0 28px; text-align: center; color: #a2977c; }
  .empty svg { display: block; margin: 0 auto 2px; color: #b8ab8b; }
  .empty .art { font-size: 14px; letter-spacing: .08em; }
  .empty button {
    font: inherit; font-size: 13.5px; color: var(--red);
    background: transparent; border: 0; cursor: pointer;
    border-bottom: 1px dashed rgba(var(--red-rgb),.6);
    margin-top: 6px;
  }

  .status { min-height: 18px; font-size: 13px; color: var(--ink-soft); padding-top: 8px; }
  .status.err { color: var(--red); }
  .status.ok { color: var(--p1-fg); }

  /* 弹窗 */
  .modal-backdrop {
    position: fixed; inset: 0; z-index: 30;
    background: rgba(58, 45, 28, .34);
    backdrop-filter: blur(2.5px);
    -webkit-backdrop-filter: blur(2.5px);
    display: none; align-items: center; justify-content: center;
    padding: 20px;
  }
  .modal-backdrop.show { display: flex; }
  .modal {
    position: relative;
    width: 100%; max-width: 430px;
    max-height: 86vh; overflow-y: auto;
    background: var(--paper);
    border: 1px solid #e6dcc2;
    border-radius: 10px;
    box-shadow: 0 1px 0 rgba(255, 255, 255, .8) inset,
                0 26px 52px -24px rgba(60, 48, 30, .8),
                0 4px 12px -6px rgba(60, 48, 30, .35);
    padding: 24px 26px 18px;
    scrollbar-width: thin;
    /* 拖动时改 --tx/--ty 即可，旋转不变 */
    transform: translate(var(--tx, 0px), var(--ty, 0px)) rotate(-.4deg);
    animation: pop .26s cubic-bezier(.2, .9, .3, 1.15) both;
  }
  .modal::-webkit-scrollbar { width: 6px; }
  .modal::-webkit-scrollbar-thumb { background: #ded2b8; border-radius: 3px; }
  .modal h2 { cursor: grab; user-select: none; }
  .dragging { cursor: grabbing; user-select: none; }
  .dragging h2 { cursor: grabbing; }
  @keyframes pop {
    from {
      opacity: 0;
      transform: translate(var(--tx, 0px), calc(var(--ty, 0px) - 10px)) rotate(-.4deg) scale(.97);
    }
    to { opacity: 1; transform: translate(var(--tx, 0px), var(--ty, 0px)) rotate(-.4deg); }
  }
  .modal h2 {
    margin: 0 0 6px; font-size: 20px; letter-spacing: .08em; color: var(--red);
    padding-bottom: 8px; border-bottom: 1px solid rgba(var(--red-rgb), .18);
  }
  .modal .hint { margin: 0 0 6px; font-size: 12.5px; line-height: 1.7; color: #9b9077; }
  .modal ul { margin: 6px 0 14px; max-height: 40vh; overflow: auto; }
  .modal li {
    display: flex; gap: 8px; align-items: baseline;
    padding: 7px 0; border-bottom: 1px dashed var(--rule); font-size: 15px;
  }
  .modal li:last-child { border-bottom: 0; }
  .modal li .when { color: var(--red); font-size: 13px; white-space: nowrap; }
  .modal .actions-row { display: flex; justify-content: flex-end; gap: 8px; margin-top: 16px; }
  .modal button {
    font: inherit; font-size: 14px; letter-spacing: .12em;
    color: #fff8ea; background: var(--red);
    border: 0; border-radius: 5px;
    padding: 7px 22px 8px; cursor: pointer;
    transition: filter .16s, transform .12s, border-color .16s, color .16s;
  }
  .modal button:hover { filter: brightness(1.06); }
  .modal button:active { transform: translateY(1px); }
  .modal button.cancel {
    background: transparent; color: var(--ink-soft);
    border: 1px solid #cdbf9f; margin-right: 0;
  }
  .modal button.cancel:hover { color: var(--red); border-color: var(--red); filter: none; }

  footer { color: #7f745c;
    text-align: center; color: #9d9179; font-size: 12px;
    letter-spacing: .18em; margin-top: 22px;
  }

  .doodle {
    position: fixed; right: 14px; bottom: 6px;
    width: 132px; height: 132px;
    color: #a4977a; opacity: .45;
    pointer-events: none; z-index: 0;
  }
  .doodle-left {
    position: fixed; left: 10px; bottom: 14px;
    width: 96px; height: 96px;
    color: #a4977a; opacity: .4;
    transform: rotate(-8deg);
    pointer-events: none; z-index: 0;
  }

  @media (max-width: 720px) { .doodle, .doodle-left { display: none; } }
  @media (max-width: 620px) {
    body { padding: 26px 10px 46px; }
    .sheet { padding: 22px 18px 20px 36px; }
    header { padding-right: 0; }
    h1 { font-size: 27px; }
    .note { position: static; display: inline-block; margin-top: 10px; transform: rotate(-2deg); }
    .tape { width: 110px; left: 30%; }
    .detail-grid, .viewbar { grid-template-columns: minmax(0, 1fr); }
    .details.open { max-height: 320px; }
    .actions { opacity: 1; }
  }
  /* 宽屏工作台侧栏 */
  .rail { display: none; }
  @media (min-width: 1360px) {
    .wrap {
      display: grid; grid-template-columns: 220px minmax(0, 1fr) 220px;
      gap: 26px; max-width: 1480px; align-items: start;
    }
    .sheet { grid-column: 2; }
    .rail { display: block; padding-top: 40px; position: sticky; top: 20px; }
  }
  .rail-card {
    background: rgba(255, 253, 244, .72); border: 1px solid #e6dcc2;
    border-radius: 6px; padding: 14px 14px 12px; margin-bottom: 14px;
    box-shadow: 0 10px 18px -16px rgba(90, 74, 40, .8); transform: rotate(-.6deg);
  }
  .rail-card.rail-lite { background: rgba(255, 253, 244, .5); }
  .rail-title {
    font-size: 11.5px; letter-spacing: .16em; color: #a2977c;
    font-family: "Segoe UI", system-ui, sans-serif; margin-bottom: 8px;
  }
  .rail-num { font-size: 30px; color: var(--red); line-height: 1.1; }
  .rail-label { font-size: 12px; color: #96896d; margin-bottom: 6px; }
  .rail-sub { font-size: 12.5px; color: #7b6f57; margin: 3px 0; line-height: 1.6; }
  .rail-btn {
    font: inherit; font-size: 12.5px; color: var(--ink-soft);
    background: transparent; border: 1px solid rgba(206, 192, 162, .8);
    border-radius: 999px; padding: 3px 10px; margin: 4px 4px 0 0; cursor: pointer;
  }
  .rail-btn:hover { color: var(--red); border-color: var(--red); }

  .moods { display: flex; gap: 8px; flex-wrap: wrap; margin: 6px 0 8px; }
  .moods button {
    display: inline-flex; align-items: center; gap: 5px; white-space: nowrap;
    font: inherit; font-size: 13px; color: var(--red);
    background: #fffdf4; border: 1px solid rgba(var(--red-rgb), .55);
    border-radius: 999px; padding: 5px 12px; cursor: pointer;
    transition: background .15s, color .15s, border-color .15s;
  }
  .moods button .mood-ico { font-size: 14px; line-height: 1; }
  .moods button:hover { border-color: var(--red); background: #fff7ea; }
  .moods button[aria-pressed="true"] {
    background: var(--red); color: #fff6e6; border-color: var(--red); font-weight: 700;
  }
  /* 首次引导 */
  .guide {
    position: fixed; inset: 0; z-index: 90; display: grid; place-items: center;
    background: rgba(60, 48, 30, .42); backdrop-filter: blur(1.5px);
  }
  .guide[hidden] { display: none; }
  .guide-card {
    background: var(--paper); border: 1px solid #e3d8bd; border-radius: 6px;
    padding: 26px 26px 18px; box-shadow: 0 20px 40px -24px rgba(60, 48, 30, .8);
    transform: rotate(-.8deg);
  }
  .guide-card h2 { margin: 0 0 8px; font-size: 20px; color: var(--red); }
  .guide-card p { margin: 0 0 8px; font-size: 14px; line-height: 1.8; color: var(--ink-soft); }
  .guide-card .actions-row { display: flex; justify-content: flex-end; gap: 8px; margin-top: 14px; }
  /* 账号弹窗补充 */
  .acct-group-title {
    font-size: 11.5px; letter-spacing: .16em; color: #a2977c;
    font-family: "Segoe UI", system-ui, sans-serif;
    margin: 14px 0 4px; padding-top: 10px; border-top: 1px solid rgba(206, 192, 162, .35);
  }
  .acct-group-title:first-of-type { border-top: 0; padding-top: 0; }
  .acct-group-title.danger { color: #b5534a; }
  .acct-inline { display: flex; align-items: stretch; gap: 8px; width: 100%; }
  .acct-inline .text-input { flex: 1 1 auto; min-width: 0; }
  .modal .acct-save {
    flex: 0 0 auto; align-self: stretch; white-space: nowrap;
    font: inherit; font-size: 12.5px; letter-spacing: .06em;
    padding: 0 14px; border-radius: 5px; border: 1px solid #cdbf9f;
    background: transparent; color: var(--ink-soft); cursor: pointer;
  }
  .modal .acct-save:hover { color: var(--red); border-color: var(--red); }

  /* 更多菜单：分组 + 危险态 */
  .more-menu { padding: 4px; }
  .more-menu .menu-group {
    display: flex; flex-direction: column; gap: 1px;
    padding: 4px 0; border-bottom: 1px dashed rgba(206, 192, 162, .5);
  }
  .more-menu .menu-group:last-child { border-bottom: 0; }
  .more-menu .menu-group .grp-title {
    font-size: 10.5px; letter-spacing: .16em; color: #b3a88e;
    padding: 2px 10px 4px; font-family: "Segoe UI", system-ui, sans-serif;
  }
  .more-menu button, .more-menu a { display: flex; align-items: center; gap: 8px; }
  .more-menu .ico { width: 14px; text-align: center; opacity: .85; }
  .more-menu .danger-item { color: #b5534a; }
  .more-menu .danger-item:hover { background: rgba(181, 83, 74, .1); color: #b5534a; }

  /* 顶部索引贴：提高对比与状态 */
  .icon-btn.tab-btn { color: #5f5340; border-color: #d8c9a6; }
  .icon-btn.tab-btn:hover, .icon-btn.tab-btn:focus-visible {
    color: #8a3a2b; background: #fff6d6; transform: translateY(-2px);
    outline: 2px solid rgba(var(--red-rgb), .45); outline-offset: 1px;
  }
  .icon-btn.tab-btn:active { transform: translateY(1px); }

  /* 任务详情抽屉补充 */
  .drawer-title-input {
    width: 100%; font: inherit; font-size: 19px; font-weight: 600; color: var(--ink);
    background: transparent; border: 0; border-bottom: 1px dashed rgba(205, 193, 165, .9);
    padding: 4px 2px; outline: none; margin-bottom: 8px;
  }
  .drawer-title-input:focus { border-bottom: 1.5px solid var(--red); }
  .drawer-attrs { display: flex; flex-wrap: wrap; gap: 6px; margin: 6px 0 10px; }
  .drawer-attrs .chip { font-size: 12px; padding: 3px 10px; }
  .dropzone {
    display: flex; align-items: center; justify-content: center; gap: 6px;
    border: 1px dashed rgba(var(--red-rgb), .45); border-radius: 6px;
    padding: 12px; margin: 8px 0 10px; font-size: 12.5px; color: #96896d;
    cursor: pointer; background: rgba(255, 246, 214, .35);
  }
  .dropzone:hover { color: var(--red); border-color: var(--red); }
  .sticker-row { display: flex; gap: 6px; flex-wrap: wrap; margin-bottom: 8px; }
  .sticker-row button {
    width: 30px; height: 30px; border-radius: 50%; border: 1px solid rgba(206, 192, 162, .8);
    background: #fffdf4; cursor: pointer; font-size: 15px; line-height: 1;
    display: grid; place-items: center;
  }
  .sticker-row button:hover { border-color: var(--red); transform: scale(1.08); }

  /* 引导：纸卡 + 聚光灯 */
  .guide { background: rgba(40, 32, 20, .55); }
  .guide-card {
    position: relative; z-index: 2; width: min(360px, 92vw);
    background: var(--paper); border: 1px solid #e3d8bd; border-radius: 8px;
    padding: 22px 24px 16px; box-shadow: 0 26px 50px -26px rgba(30, 22, 10, .9);
    transform: rotate(-.5deg);
  }
  .guide-card::before {
    content: ""; position: absolute; top: -7px; left: 50%; width: 54px; height: 15px;
    transform: translateX(-50%) rotate(-2deg);
    background: rgba(238, 219, 148, .85);
  }
  .guide-step { font-size: 11px; letter-spacing: .18em; color: #a2977c; }
  .guide-dots { display: flex; gap: 5px; margin: 8px 0 14px; }
  .guide-dots i {
    width: 7px; height: 7px; border-radius: 50%; background: #e0d3b0; display: block;
  }
  .guide-dots i.on { background: var(--red); }
  .guide-card .actions-row button {
    font: inherit; font-size: 13px; letter-spacing: .08em; cursor: pointer;
    border-radius: 5px; padding: 6px 16px; border: 1px solid var(--red);
    background: var(--red); color: #fff6e6;
  }
  .guide-card .actions-row button.cancel {
    background: transparent; color: var(--ink-soft); border-color: #cdbf9f;
  }
  .guide-spot {
    position: fixed; z-index: 91; pointer-events: none;
    border-radius: 8px; box-shadow: 0 0 0 3px rgba(255, 246, 214, .95), 0 0 0 2000px rgba(40, 32, 20, .28);
    transition: all .3s ease;
  }
  .guide[hidden] { display: none; }
  @media (max-width: 560px) {
    .drawer { width: 100vw; height: 88vh; top: auto; bottom: 0; border-radius: 14px 14px 0 0; }
    .icon-btn.tab-btn { font-size: 11.5px; padding: 0 7px; }
    .icon-btn.tab-btn .ti { display: none; }
    .modal { max-height: 92vh; }
  }
  /* 组件规范：按钮变体 */
  .btn-primary {
    font: inherit; font-size: var(--fs-md); letter-spacing: .1em; cursor: pointer;
    background: var(--red); color: #fff6e6; border: 1px solid var(--red);
    border-radius: var(--radius-sm); padding: 8px 18px; box-shadow: var(--shadow-1);
  }
  .btn-primary:hover { background: var(--red-deep); }
  .btn-primary:disabled { opacity: .55; cursor: default; }
  .btn-outline {
    font: inherit; font-size: var(--fs-sm); cursor: pointer; color: var(--red);
    background: transparent; border: 1px solid rgba(var(--red-rgb), .5);
    border-radius: var(--radius-sm); padding: 6px 14px;
  }
  .btn-outline:hover { background: var(--red-wash); }
  .btn-link {
    font: inherit; font-size: var(--fs-sm); cursor: pointer; color: var(--red);
    background: transparent; border: 0; padding: 0; text-decoration: none;
  }
  .btn-link:hover { text-decoration: underline; }

  /* 纸纹：弹窗 / 菜单 / 抽屉同一世界 */
  .modal, .more-menu, .drawer, .rail-card {
    background-image: repeating-linear-gradient(92deg, rgba(160, 140, 100, .035) 0 1px, transparent 1px 6px);
  }
  .modal { border-radius: var(--radius-md); box-shadow: var(--shadow-3); }
  .more-menu {
    border-radius: var(--radius-md); box-shadow: 0 16px 28px -18px rgba(60, 48, 30, .75);
    border: 1px solid var(--line); background-color: var(--paper);
  }
  .more-menu .menu-group button, .more-menu .menu-group a { border-radius: var(--radius-sm); }
  .modal::before {
    content: ""; position: absolute; top: -7px; left: 50%; width: 56px; height: 14px;
    transform: translateX(-50%) rotate(-2deg); background: var(--tape);
  }
  .sound-modal { position: relative; }

  /* 同步徽标 */
  .sync-badge {
    width: auto; height: 22px; border-radius: var(--radius-pill);
    padding: 0 9px; gap: 4px; font-size: var(--fs-xs);
    font-family: "Segoe UI", system-ui, sans-serif; letter-spacing: .04em;
    transition: background .2s, color .2s, box-shadow .2s;
  }
  .sync-badge .sync-text { display: inline; }
  .sync-badge:hover { background: rgba(111, 143, 92, .18); box-shadow: var(--shadow-1); }
  .sync-badge.bad { color: #b04a3a; }
  .sync-badge.busy { animation: syncPulse 1.2s ease-in-out infinite; }
  @keyframes syncPulse { 0%, 100% { opacity: 1; } 50% { opacity: .45; } }

  /* Toast */
  .toast {
    position: fixed; left: 50%; bottom: 28px; z-index: 95;
    transform: translate(-50%, 16px); opacity: 0; pointer-events: none;
    background: rgba(43, 42, 38, .92); color: #fff6e6;
    border-radius: var(--radius-pill); padding: 8px 18px;
    font-size: var(--fs-sm); letter-spacing: .04em; box-shadow: var(--shadow-2);
    transition: opacity .2s, transform .2s;
  }
  .toast.show { opacity: 1; transform: translate(-50%, 0); }
  .toast.ok { background: rgba(63, 97, 64, .95); }
  .toast.err { background: rgba(var(--red-rgb), .95); }

  /* 骨架屏与失败态 */
  .skeleton-row { padding: 14px 6px; border-bottom: 1px dashed var(--rule); }
  .skeleton-line {
    height: 11px; border-radius: 4px; margin: 6px 0;
    background: linear-gradient(90deg, #efe6cf 0%, #f8f0da 50%, #efe6cf 100%);
    background-size: 200% 100%; animation: shimmer 1.3s linear infinite;
  }
  .skeleton-line.w60 { width: 60%; }
  .skeleton-line.w30 { width: 30%; }
  @keyframes shimmer { 0% { background-position: 0 0; } 100% { background-position: -200% 0; } }
  .load-error { text-align: center; padding: 34px 10px; }
  .load-error .art { color: var(--ink-soft); margin-bottom: 10px; }
  .load-error button {
    font: inherit; font-size: var(--fs-sm); color: var(--red);
    background: transparent; border: 1px solid rgba(var(--red-rgb), .5);
    border-radius: var(--radius-sm); padding: 5px 14px; cursor: pointer;
  }

  /* 移动端：顶部索引贴横向滚动、属性胶囊换行 */
  @media (max-width: 640px) {
    html, body { overflow-x: hidden; }
    .wrap { padding-left: 14px; padding-right: 14px; }
    .sheet { width: 100%; max-width: 100%; }
    #openStats, #openBuddies, #openShared { display: none; }
    .more-menu .mobile-only { display: flex; }
    .composer form { flex-wrap: wrap; }
    .composer form button[type=submit] { flex: 1 0 100%; margin-top: 6px; }
    .attribs { overflow-x: auto; flex-wrap: nowrap; padding-bottom: 4px; }
  }
  .more-menu .mobile-only { display: none; }
  @media (max-width: 900px) {
    .corner-tools {
      max-width: calc(100vw - 28px); overflow-x: auto; overflow-y: hidden;
      justify-content: flex-end; scrollbar-width: none; padding-bottom: 2px;
    }
    .corner-tools::-webkit-scrollbar { display: none; }
    .composer-attrs, .chips { flex-wrap: wrap; }
  }
  @media (max-width: 640px) {
    html, body { overflow-x: hidden; max-width: 100vw; }
    .wrap { padding: 0 10px; }
    .sheet { padding: 20px 14px 18px 28px; }
    .corner-tools {
      position: static; max-width: 100%; margin: 0 0 6px;
      overflow-x: auto; overflow-y: hidden; justify-content: flex-end;
      padding: 2px 0; scrollbar-width: none;
    }
    .corner-tools::-webkit-scrollbar { display: none; }
    #openStats, #openBuddies, #openShared { display: none; }
    .composer, .quickrow, .quickrow .field, .quickrow form { max-width: 100%; min-width: 0; }
    .quickrow .field { flex: 1 0 100%; }
    .composer input, .composer textarea, #title { min-width: 0; width: 100%; }
    .composer form button[type=submit], .quickrow button[type=submit] {
      flex: 1 0 100%; margin: 6px 0 0; width: 100%;
    }
    .top, .masthead, .head, .titlebar { flex-wrap: wrap; }
    .moods { gap: 6px; }
    .moods button { flex: 1 1 calc(50% - 6px); justify-content: center; }
    .modal { width: calc(100vw - 20px); max-height: 88vh; overflow-y: auto; }
    .drawer { width: 100vw; height: 90vh; top: auto; bottom: 0; border-radius: 14px 14px 0 0; }
    .more-menu { right: 8px; max-width: calc(100vw - 16px); }
    .rail { display: none; }
  }
  /* 抽屉/弹窗按钮不换行、内容不横向溢出 */
  .drawer, .drawer-body, .modal, .modal-body { overflow-x: hidden; }
  .drawer .letter-form button, .drawer button, .modal button,
  .buddy-add button, .drawer .row button {
    white-space: nowrap; flex: 0 0 auto;
  }
  .buddy-add button, .drawer .letter-form button[type=submit] {
    min-width: 76px; padding-left: 12px; padding-right: 12px;
  }
  .set-row .set-label, .buddy-privacy label { line-height: 1.7; }
  .set-row { align-items: stretch; }
  .drawer .set-row { flex-direction: column; }
  .sync-badge {
    display: inline-flex; width: fit-content; max-width: 100%;
    align-self: flex-start; vertical-align: middle;
  }
  header .sync-badge { margin: 2px 0 6px; }
  /* 足迹点阵铺满、印记选择器、关闭按钮 */
  .heat { width: 100%; grid-auto-columns: minmax(0, 1fr); gap: 7px; }
  .heat i { width: 100% !important; height: auto !important; aspect-ratio: 1 / 1; }
  .marks-row { display: flex; align-items: center; gap: 8px; flex-wrap: wrap; }
  .mark-btn { width: 30px; height: 30px; border: 1px solid rgba(206, 192, 162, .8); border-radius: 50%; background: #fffdf4; font-size: 14px; }
  .mark-btn[aria-pressed="true"] { border-color: var(--red); color: var(--red); background: rgba(255, 246, 214, .85); }
  .stats-close { position: absolute; top: 12px; right: 14px; }
  .modal.wide { position: relative; }

  /* 顶部索引贴：更清晰的胶囊与状态 */
  .corner-tools { gap: 6px; }
  .icon-btn.tab-btn {
    background: #fffdf4; border: 1px solid #d8c9a6; color: #4f4534;
    border-radius: 999px; box-shadow: 0 4px 8px -6px rgba(90, 74, 40, .8);
    transform: none; height: 28px;
  }
  .icon-btn.tab-btn:hover { background: #fff6d6; transform: translateY(-1px); }
  .icon-btn.tab-btn.active {
    background: var(--red); color: #fff6e6; border-color: var(--red);
  }
  .icon-btn.tab-btn.active .ti { filter: none; }
  .icon-btn.tab-btn[aria-disabled="true"] { opacity: .55; }
  .drawer-hint {
    font-size: 12.5px; line-height: 1.8; color: var(--ink-soft);
    background: var(--red-wash); border-radius: var(--radius-sm);
    padding: 8px 10px; margin: 0 0 12px;
  }
  .btn-seal.seal-with-text {
    display: inline-flex; align-items: center; gap: 8px;
    width: auto; height: 44px; border-radius: 999px;
    padding: 0 18px 0 12px; font-size: 13.5px; letter-spacing: .06em;
    transform: none;
  }
  .btn-seal.seal-with-text .seal-ico { font-size: 18px; }
  .btn-seal.seal-with-text .seal-txt { white-space: nowrap; }
  .btn-seal.seal-with-text:hover { transform: scale(1.03); }
  .btn-seal.seal-with-text:active { transform: scale(.96); }
  /* 共享清单：去红砖化 */
  .sticky-note {
    background: linear-gradient(180deg, #fff8d9, #f7edc4);
    padding: 9px 12px; margin: 2px 0 12px; font-size: 12.5px; line-height: 1.75;
    color: #6f6249; transform: rotate(-1deg); box-shadow: var(--shadow-1);
    border-radius: 2px;
  }
  .inline-form {
    display: flex; align-items: center; gap: 6px; margin: 0 0 10px;
  }
  .inline-form input {
    flex: 1 1 auto; min-width: 0; font: inherit; font-size: 14px; color: var(--ink);
    background: transparent; border: 0; border-bottom: 1px dashed rgba(205, 193, 165, .9);
    padding: 5px 2px; outline: none;
  }
  .inline-form input:focus { border-bottom: 1.5px solid var(--red); }
  .dashed-create input { border-bottom-style: dashed; }
  .inline-icon-btn {
    flex: 0 0 auto; font: inherit; font-size: 12px; line-height: 1; white-space: nowrap;
    color: var(--red); background: #fffdf4; cursor: pointer;
    border: 1px solid rgba(var(--red-rgb), .45); border-radius: var(--radius-pill);
    padding: 5px 9px; transition: background .15s, transform .15s;
  }
  .inline-icon-btn:hover { background: var(--red-wash); transform: translateY(-1px); }
  .inline-feedback { font-size: 12.5px; color: #3f6140; margin: -4px 0 8px; }
  .back-link {
    font: inherit; font-size: 12.5px; color: var(--ink-soft); background: transparent;
    border: 0; padding: 0 0 6px; cursor: pointer; letter-spacing: .04em;
  }
  .back-link:hover { color: var(--red); }
  .shared-title {
    display: block; font-size: 17px; color: var(--ink); margin: 0 0 10px;
    border-bottom: 2px solid rgba(43, 42, 38, .18); padding-bottom: 4px;
  }
  .shared-item { display: flex; align-items: center; gap: 8px; padding: 10px 2px; }
  .shared-item .fold-icon { font-size: 13px; color: var(--red); opacity: .8; }
  .shared-item .name { font-size: 14.5px; font-weight: 600; }
  .shared-item .meta {
    margin-left: auto; font-size: 11px; color: var(--ink-muted);
    display: flex; gap: 6px; align-items: center;
  }
  .shared-item .meta i { font-style: normal; }
  .shared-item .mine-tag { color: var(--red); }
  .shared-task .by-text { font-size: 11.5px; color: #7a5b46; margin-left: 4px; }

  /* 抽屉打开时主界面后退 */
  .drawer-backdrop.show {
    background: rgba(40, 32, 20, .34);
    backdrop-filter: blur(2px);
  }
  /* 足迹点阵：小方点、居中、不拉伸成胶囊 */
  .heat-box { width: 100%; }
  .heat {
    display: grid; grid-auto-flow: column;
    grid-auto-columns: minmax(0, 1fr);
    grid-template-rows: repeat(7, auto);
    gap: 6px; width: 100%; max-width: 336px; margin: 4px auto 0;
    justify-content: center; align-items: center; overflow: visible; padding: 4px 0 10px;
  }
  .heat i {
    width: 100% !important; height: auto !important;
    max-width: 18px; max-height: 18px; aspect-ratio: 1 / 1;
    justify-self: center; border-radius: 50%;
  }

  /* 印记选择器：统一小圆点按钮，未选中纸色、选中砖红 */
  .marks-row { display: flex; align-items: center; gap: 10px; flex-wrap: wrap; margin-top: 12px; }
  .mark-btn {
    width: 30px; height: 30px; min-width: 30px; padding: 0;
    display: inline-flex; align-items: center; justify-content: center;
    border: 1px solid rgba(206, 192, 162, .9); border-radius: 50%;
    background: #fffdf4; color: var(--ink-soft);
    font-size: 13px; line-height: 1; cursor: pointer; opacity: 1;
    transition: background .15s, color .15s, border-color .15s, transform .15s;
  }
  .mark-btn:hover { color: var(--red); border-color: var(--red); transform: scale(1.06); }
  .mark-btn[aria-pressed="true"] {
    background: var(--red); border-color: var(--red); color: #fff6e6;
  }

  /* 弹窗关闭按钮统一尺寸 */
  .modal > .close, .modal .stats-close {
    position: absolute; top: 10px; right: 12px; z-index: 3;
    width: 30px; height: 30px; border-radius: 50%;
    display: inline-flex; align-items: center; justify-content: center;
    font-size: 18px; color: var(--ink-soft);
    background: rgba(255, 253, 244, .9); border: 1px solid rgba(206, 192, 162, .8);
  }
  .modal > .close:hover, .modal .stats-close:hover {
    color: var(--red); border-color: var(--red);
  }
  /* 拖拽排序 */
  li.dragging { opacity: .5; transform: scale(.99); }
  li.drop-above { box-shadow: 0 -3px 0 -1px var(--red); }
  li.drop-below { box-shadow: 0 3px 0 -1px var(--red); }
  body.custom-sort li[data-id] { cursor: grab; }
  body.custom-sort li[data-id]:active { cursor: grabbing; }
  li.drop-anim { animation: dropSettle .28s ease; }
  @keyframes dropSettle {
    0% { transform: scale(1.01) rotate(.4deg); box-shadow: 0 8px 16px -10px rgba(90, 74, 40, .9); }
    100% { transform: scale(1) rotate(0); }
  }

  /* 右键菜单 */
  .context-menu {
    position: fixed; z-index: 96; min-width: 168px; padding: 5px;
    background: var(--paper); border: 1px solid var(--line); border-radius: var(--radius-md);
    box-shadow: 0 18px 34px -20px rgba(60, 48, 30, .85); transform: rotate(-.6deg);
    background-image: repeating-linear-gradient(92deg, rgba(160, 140, 100, .035) 0 1px, transparent 1px 6px);
  }
  .context-menu[hidden] { display: none; }
  .context-menu button {
    display: flex; align-items: center; gap: 8px; width: 100%;
    font: inherit; font-size: 13px; color: var(--ink); background: transparent;
    border: 0; border-radius: var(--radius-sm); padding: 7px 10px; cursor: pointer; text-align: left;
  }
  .context-menu button:hover { background: var(--red-wash); color: var(--red); }
  .context-menu button.danger-item { color: #b5534a; }
  .drawer-attrs { display: flex; flex-wrap: wrap; gap: 6px; margin: 6px 0 14px; }
  .drawer-attrs .chip {
    border: 1px solid rgba(206, 192, 162, .9);
    background: #fffdf4;
    color: var(--ink-soft);
    box-shadow: 0 3px 6px -5px rgba(90, 74, 40, .8);
  }
  .drawer-attrs .chip:hover { border-color: var(--red); color: var(--red); background: #fff6d6; }
  /* 高优 + 今日到期：克制提醒 */
  li.urgent .t { color: #a33a2b; }
  li.urgent .prio-bar {
    animation: urgentPulse 2.8s ease-in-out infinite;
  }
  @keyframes urgentPulse {
    0%, 100% { opacity: 1; box-shadow: 0 0 0 rgba(var(--red-rgb), 0); }
    50% { opacity: .55; box-shadow: 0 0 6px rgba(var(--red-rgb), .55); }
  }

  /* 页脚：手写语录 + 清空金印 */
  footer {
    display: flex; flex-wrap: wrap; align-items: center; justify-content: center;
    gap: 10px; padding-top: 14px;
  }
  .footquote {
    font-size: 13.5px; color: #8a6a4a; letter-spacing: .06em;
    transform: rotate(-.8deg);
  }
  .footmeta { font-size: 11.5px; color: #7f745c; }
  .today-clear {
    font-size: 11.5px; color: #7a5a1e; letter-spacing: .18em;
    border: 1.5px solid rgba(154, 112, 34, .55); border-radius: 999px;
    padding: 2px 10px; background: rgba(247, 224, 150, .55);
    transform: rotate(-2deg); animation: clearStamp .5s ease;
  }
  .today-clear[hidden] { display: none; }
  @keyframes clearStamp {
    0% { transform: rotate(-2deg) scale(1.6); opacity: 0; }
    60% { transform: rotate(-2deg) scale(.94); opacity: 1; }
    100% { transform: rotate(-2deg) scale(1); }
  }

  /* 专注模式 */
  .focus-timer {
    position: fixed; top: 14px; left: 50%; transform: translateX(-50%);
    z-index: 99; display: none; align-items: center; gap: 12px;
    background: rgba(43, 42, 38, .92); color: #fff6e6;
    border-radius: 999px; padding: 8px 16px; box-shadow: var(--shadow-2);
    font-size: 15px; letter-spacing: .12em;
  }
  body.focus-mode .focus-timer { display: inline-flex; }
  body.focus-mode .corner-tools,
  body.focus-mode .appbar,
  body.focus-mode .rail,
  body.focus-mode .decor-fab,
  body.focus-mode .paper-menu,
  body.focus-mode .filterline,
  body.focus-mode .quickrow,
  body.focus-mode li.done,
  body.focus-mode .decor-layer,
  body.focus-mode .footquote { display: none !important; }
  body.focus-mode { background-image: none; background-color: #2f2a22; padding-top: 74px; }
  body.focus-mode .wrap {
    display: block; max-width: 720px; margin: 0 auto; padding: 0;
  }
  body.focus-mode .sheet { padding: 30px 34px 26px 44px; }
  body.focus-mode .sheet {
    box-shadow: 0 30px 60px -30px rgba(0, 0, 0, .9);
    border-color: #4a4136;
  }
  .focus-exit {
    font: inherit; font-size: 12.5px; color: #fff6e6; cursor: pointer;
    background: transparent; border: 1px solid rgba(255, 246, 230, .5);
    border-radius: 999px; padding: 3px 10px;
  }
  .focus-exit:hover { background: rgba(255, 246, 230, .16); }
  .mini-select {
    font: inherit; font-size: 13px; color: var(--ink);
    background: transparent; border: 1px solid rgba(206, 192, 162, .8);
    border-radius: var(--radius-sm); padding: 3px 8px;
  }
  /* 手动排序：手柄 / 升降按钮 / 提示条 */
  .drag-handle {
    display: none; flex: 0 0 auto; width: 16px; text-align: center;
    color: #c3b795; font-size: 15px; line-height: 1; cursor: grab;
    user-select: none; -webkit-user-select: none;
  }
  body.custom-sort .drag-handle { display: block; }
  body.custom-sort li[data-id] { cursor: grab; }
  body.custom-sort li[data-id]:active { cursor: grabbing; }
  body.custom-sort li[data-id]:focus-visible {
    outline: 2px solid var(--red); outline-offset: 2px;
  }
  .move-btns { display: none; gap: 2px; flex: 0 0 auto; }
  body.custom-sort .move-btns { display: inline-flex; }
  .move-btns button {
    width: 20px; height: 20px; padding: 0; border-radius: 50%;
    border: 1px solid rgba(206, 192, 162, .85); background: #fffdf4;
    color: var(--ink-soft); font-size: 10px; line-height: 1; cursor: pointer;
  }
  .move-btns button:hover { color: var(--red); border-color: var(--red); }
  .move-btns button:disabled { opacity: .35; cursor: default; }
  .sort-hint {
    display: flex; align-items: center; gap: 8px; margin: 6px 0 8px;
    font-size: 12px; color: #7a6c50; background: rgba(255, 246, 214, .8);
    border-left: 3px solid rgba(var(--red-rgb), .4); border-radius: 3px;
    padding: 6px 8px 6px 10px; transform: rotate(-.4deg);
  }
  .sort-hint[hidden] { display: none; }
  .sort-hint button {
    margin-left: auto; border: 0; background: transparent; cursor: pointer;
    color: var(--ink-muted); font-size: 14px; line-height: 1;
  }
  /* 顶部索引贴：更高对比、统一顶栏；禁用态 */
  .corner-tools {
    background: rgba(255, 253, 244, .92);
    padding: 4px 6px; border-radius: 0 0 8px 8px;
    border: 1px solid #e3d8bd; border-top: 0;
    box-shadow: 0 8px 16px -14px rgba(60, 48, 30, .8);
  }
  .icon-btn.tab-btn { color: #3f3628; font-size: 12.5px; }
  .icon-btn.tab-btn .ti { filter: none; opacity: .85; }
  .icon-btn.tab-btn[aria-disabled="true"] {
    color: #a99d85; opacity: 1; cursor: not-allowed;
  }
  .icon-btn.tab-btn[aria-disabled="true"]:hover { transform: none; background: #fffdf4; }

  /* 更多菜单：线性感图标 + 更清晰分组 */
  .more-menu .ico {
    filter: grayscale(1); opacity: .7; font-size: 12px;
    display: inline-flex; width: 14px; justify-content: center;
  }
  .more-menu .grp-title {
    color: #8a7f68; font-size: 10.5px; letter-spacing: .18em;
    border-bottom: 1px solid rgba(206, 192, 162, .45);
    margin: 2px 6px 4px; padding-bottom: 3px;
  }

  /* 抽屉里的长标签不折行 */
  .buddy-privacy, .set-row { align-items: center; }
  .buddy-privacy .set-label, .set-row .set-label {
    white-space: nowrap; flex: 0 0 auto; margin-right: 8px;
  }
  .buddy-privacy { display: flex; }

  /* 抽屉空状态：说明 + 主行动 */
  .empty-action {
    display: block; margin: 8px auto 4px; font: inherit; font-size: 12.5px;
    color: var(--red); background: #fffdf4; cursor: pointer;
    border: 1px solid rgba(var(--red-rgb), .45); border-radius: 999px;
    padding: 5px 14px;
  }
  .empty-action:hover { background: var(--red-wash); }
  /* 顶部导航恢复为最初的彩色索引贴样式 */
  .corner-tools {
    position: fixed; top: 14px; right: 18px; z-index: 20;
    display: flex; gap: 3px; align-items: flex-start;
    background: transparent; border: 0; box-shadow: none; padding: 0;
  }
  .corner-tools .icon-btn.tab-btn {
    width: auto; height: 30px; border-radius: 3px 3px 0 0;
    padding: 0 9px; font-size: 12.5px; letter-spacing: .04em;
    display: inline-flex; align-items: center; gap: 3px;
    background: #fdf4d8; border: 1px solid #e0d3b0; border-bottom: 0;
    box-shadow: 0 3px 6px -4px rgba(90, 74, 40, .7);
    color: #7a6d54; transform: translateY(3px);
    transition: transform .15s, background .15s, color .15s;
  }
  .corner-tools .icon-btn.tab-btn .ti { font-size: 12px; filter: grayscale(.25); }
  .corner-tools .icon-btn.tab-btn:hover {
    color: var(--red); background: #fff9e6; transform: translateY(-2px);
  }
  .corner-tools .icon-btn.tab-btn.active {
    color: var(--red); background: #fff6d6;
    border-color: #cdbf9f; box-shadow: 0 2px 0 rgba(var(--red-rgb), .35);
  }
  .corner-tools .icon-btn.tab-btn[aria-disabled="true"] {
    color: #b3a88e; background: #f6efdd; cursor: not-allowed;
  }
  .corner-tools .icon-btn.tab-btn[aria-disabled="true"]:hover { transform: translateY(3px); background: #f6efdd; }
  .corner-tools .icon-btn.tab-btn:nth-child(2) { background: #fbeede; }
  .corner-tools .icon-btn.tab-btn:nth-child(3) { background: #f6efe0; }
  .corner-tools .icon-btn.tab-btn:nth-child(4) { background: #f8f0d6; }
  .corner-tools .icon-btn.tab-btn:nth-child(5) { background: #f2eee1; }
  /* ---------- 侧栏小纸片 ---------- */
  .rail-card {
    background: #fffdf4; border: 1px solid #e3d8bd; border-radius: 6px;
    padding: 14px 15px 13px; margin-bottom: 12px; position: relative;
    box-shadow: 0 10px 18px -16px rgba(90, 74, 40, .55);
    transform: rotate(-.4deg);
  }
  .rail-card:nth-child(even) { transform: rotate(.35deg); }
  .rail-card::before {
    content: ""; position: absolute; top: -6px; left: 18px; width: 34px; height: 12px;
    background: var(--tape); transform: rotate(-3deg); border-radius: 1px;
  }
  .rail-title {
    font-size: 11.5px; letter-spacing: .16em; color: #8a7d63;
    font-family: "Segoe UI", system-ui, sans-serif; margin-bottom: 6px;
  }
  .rail-num {
    font-size: 28px; color: var(--red); line-height: 1.05;
    font-family: "KaiTi", "STKaiti", serif;
  }
  .rail-label { font-size: 12px; color: #6d6656; margin: 2px 0 8px; }
  .rail-sub { font-size: 12.5px; color: #6d6656; margin: 3px 0; line-height: 1.65; }
  .rail-btn {
    border-radius: 6px; border: 1px solid #d8cbb0; background: #fffdf4;
    color: var(--ink); padding: 5px 12px; font-size: 12.5px;
    margin: 6px 6px 0 0;
  }
  .rail-btn:hover { border-color: var(--red); color: var(--red); }

  /* ---------- 顶部书签导航：深色字 + 清晰状态 ---------- */
  .corner-tools .icon-btn.tab-btn {
    background: #fffdf4;
    border: 1px solid #d8c9a6;
    color: #4a4030;
    box-shadow: 0 3px 6px -5px rgba(90, 74, 40, .8);
  }
  .corner-tools .icon-btn.tab-btn .ti { filter: none; opacity: .9; }
  .corner-tools .icon-btn.tab-btn:hover { background: #fff6d6; color: var(--red); }
  .corner-tools .icon-btn.tab-btn.active {
    background: #f1d9d4; color: var(--red);
    border-color: #d9b3a9; box-shadow: inset 0 -2px 0 var(--red);
  }
  .corner-tools .icon-btn.tab-btn:focus-visible {
    outline: 2px solid var(--red); outline-offset: 2px;
  }

  /* ---------- 三级按钮体系统一 ---------- */
  .tape-btn, .stamp-btn, .seal-btn, .btn-paper, .btn-outline {
    border-radius: 7px;
  }
  .modal .cancel, .drawer .cancel, .acct-save, .buddy-remove {
    border-radius: 6px; border: 1px solid #d8cbb0; background: #fffdf4;
    color: var(--ink); padding: 6px 14px; font-size: 13px;
  }
  .modal .cancel:hover, .drawer .cancel:hover, .acct-save:hover, .buddy-remove:hover {
    border-color: var(--red); color: var(--red);
  }
  .buddy-remove { padding: 3px 9px; font-size: 11.5px; }

  /* ---------- 抽屉 / 弹窗纸感 ---------- */
  .drawer {
    background: #fffdf4;
    border-left: 1px solid #e3d8bd;
    box-shadow: -26px 0 52px -30px rgba(60, 48, 30, .75);
  }
  .drawer-head {
    position: relative;
    background-image: repeating-linear-gradient(92deg, rgba(160, 140, 100, .04) 0 1px, transparent 1px 7px);
  }
  .drawer-head::after {
    content: ""; position: absolute; top: 8px; right: 42px; width: 26px; height: 11px;
    background: var(--tape); transform: rotate(-4deg); border-radius: 1px; opacity: .9;
  }
  .modal {
    border-radius: 10px; background: #fffdf4;
    box-shadow: 0 30px 60px -34px rgba(40, 30, 14, .9);
    background-image: repeating-linear-gradient(92deg, rgba(160, 140, 100, .035) 0 1px, transparent 1px 6px);
  }

  /* 空状态手绘插画 */
  .empty-art-svg { display: block; margin: 4px auto 8px; width: 96px; height: 68px; color: #c9bb9c; }
  .empty-art-svg svg { width: 100%; height: 100%; }
  .empty-action { margin-top: 4px; }
  /* ---------- 统一顶栏（对齐概念稿） ---------- */
  body { padding: 0 18px 90px; }
  .appbar {
    position: sticky; top: 0; z-index: 40;
    display: flex; align-items: center; gap: 26px;
    margin: 0 -18px 22px; padding: 10px 26px;
    background: rgba(255, 253, 244, .97);
    border-bottom: 1px solid #e7ddc6;
    box-shadow: 0 8px 18px -16px rgba(90, 74, 40, .8);
  }
  .brand { display: flex; align-items: center; gap: 10px; flex: 0 0 auto; }
  .brand-stamp {
    font: 700 9.5px/1.2 "Segoe UI", system-ui, sans-serif;
    letter-spacing: .18em; color: var(--red);
    border: 1.5px solid var(--red); border-radius: 2px;
    padding: 4px 8px; transform: rotate(-2deg);
  }
  .brand-name { font-size: 17px; letter-spacing: .06em; color: var(--ink); }
  .appnav { display: flex; align-items: center; gap: 18px; flex: 1 1 auto; }
  .appnav .icon-btn.tab-btn {
    background: transparent; border: 0; box-shadow: none; transform: none;
    border-radius: 0; height: auto; padding: 4px 1px;
    font-size: 13.5px; color: #5f5340; gap: 5px;
  }
  .appnav .icon-btn.tab-btn .ti { font-size: 12.5px; filter: grayscale(.4); }
  .appnav .icon-btn.tab-btn:hover {
    color: var(--red); background: transparent; transform: none;
  }
  .appnav .icon-btn.tab-btn:hover .ti { filter: none; }
  .appnav .icon-btn.tab-btn.active {
    color: var(--red); background: transparent; box-shadow: inset 0 -2px 0 var(--red);
  }
  .appnav .icon-btn.tab-btn[aria-disabled="true"] { color: #b3a88e; background: transparent; }
  .appbar-right { margin-left: auto; display: flex; align-items: center; gap: 10px; }
  .appbar .sync-badge { margin: 0; }

  /* 概念稿风格的录入按钮与属性胶囊 */
  .composer .stamp-btn#addBtn {
    flex: 0 0 auto; width: auto; height: 42px; padding: 0 26px;
    border-radius: 9px; border: 1px solid rgba(120, 45, 32, .5);
    background: linear-gradient(180deg, #b5534a, #9e4232);
    color: #fff6e6; font-size: 15px; letter-spacing: .05em;
    box-shadow: 0 10px 18px -12px rgba(110, 42, 30, .95), inset 0 1px 0 rgba(255,255,255,.18);
  }
  .composer .stamp-btn#addBtn:hover { filter: brightness(1.05); }
  .chips .chip {
    background: #fbf3df; border: 1px solid #e6dcc2; border-radius: 999px;
    padding: 5px 12px; font-size: 12.5px; color: #5f5340;
  }
  .chips .chip:hover { background: #fff6d6; border-color: #d8c9a6; color: var(--red); }
  .chips .chip[aria-expanded="true"], .chips .chip.on {
    background: #f1d9d4; border-color: #d9b3a9; color: var(--red);
  }

  /* 排序：文本页签 + 砖红下划线 */
  .sortseg { display: flex; align-items: center; gap: 18px; }
  #sort button {
    background: transparent; border: 0; border-radius: 0; padding: 4px 1px;
    font-size: 13.5px; color: #6d6656; box-shadow: none;
  }
  #sort button:hover { color: var(--red); background: transparent; }
  #sort button[aria-pressed="true"] {
    color: var(--red); font-weight: 700; box-shadow: inset 0 -2px 0 var(--red);
  }

  /* 纸面孔洞列 */
  .sheet::before {
    content: ""; position: absolute; left: 12px; top: 22px; bottom: 22px; width: 10px;
    background-image: radial-gradient(circle, rgba(120, 100, 60, .28) 0 2.4px, transparent 2.6px);
    background-size: 10px 26px; background-repeat: repeat-y;
    pointer-events: none;
  }
  .meta { display: flex; align-items: center; gap: 8px; flex-wrap: wrap; margin-top: 4px; }
  .meta-id { font-size: 11.5px; color: #a2977c; letter-spacing: .04em; }
  .sub-pill {
    font: inherit; font-size: 11.5px; color: #8a7d63; background: #fbf3df;
    border: 1px solid #e6dcc2; border-radius: 999px; padding: 1px 8px; cursor: pointer;
  }
  .sub-pill:hover { color: var(--red); border-color: var(--red); }
  li .row-top { gap: 10px; }
  li .title { font-size: 15.5px; }
  .sound-preview { display: flex; flex-wrap: wrap; gap: 8px; }
  .sound-preview button {
    font: inherit; font-size: 12px; color: var(--ink-soft); cursor: pointer;
    background: #fffdf4; border: 1px solid #e0d3b0; border-radius: 999px;
    padding: 4px 12px;
  }
  .sound-preview button:hover { color: var(--red); border-color: var(--red); background: #fff6d6; }
  .form-err {
    font-size: 12.5px; color: #b5534a; background: rgba(181, 83, 74, .08);
    border-left: 3px solid rgba(181, 83, 74, .55); border-radius: 3px;
    padding: 6px 10px; margin: -4px 0 10px;
  }
  .form-err[hidden] { display: none; }
  /* ---------- 层级修正：抽屉/弹窗始终在顶栏之上 ---------- */
  .drawer-backdrop { z-index: 55; }
  .drawer { z-index: 60; }
  .modal-backdrop { z-index: 70; }
  .more-menu { z-index: 60; }

  /* ---------- 窄屏：单栏工作台 ---------- */
  @media (max-width: 860px) {
    body { padding: 0 10px 84px; overflow-x: hidden; }
    .appbar {
      margin: 0 -10px 14px; padding: 8px 12px; gap: 10px;
      flex-wrap: nowrap; overflow: hidden;
    }
    .brand { gap: 7px; flex: 0 0 auto; }
    .brand-name { font-size: 15px; white-space: nowrap; }
    .brand-stamp { font-size: 8px; padding: 3px 5px; white-space: nowrap; }
    .appnav { gap: 4px; flex: 1 1 auto; justify-content: flex-end; min-width: 0; overflow: hidden; }
    .appnav .icon-btn.tab-btn { display: none; }
    .appnav #moreBtn {
      display: inline-flex; font-size: 18px; padding: 2px 8px; margin-left: auto;
    }
    .appbar-right { margin-left: 0; flex: 0 0 auto; }
    .appbar .sync-text { display: none; }
    .appbar .sync-badge { padding: 0 7px; height: 22px; }

    .wrap { padding: 0; }
    .sheet { padding: 20px 14px 18px 30px; }
    .sheet::before { display: none; }
    .rail { display: none !important; }

    .quickrow { flex-wrap: wrap; gap: 8px; }
    .quickrow .field { flex: 1 1 100%; }
    .composer .stamp-btn#addBtn { flex: 1 1 100%; width: 100%; height: 42px; margin-top: 4px; }
    .chips { flex-wrap: wrap; }
    .chips .chip { font-size: 12px; padding: 4px 10px; }

    #tasks li { gap: 5px; }
    #tasks li .body { flex: 1 1 0; min-width: 0; }
    .row-top { flex-wrap: wrap; gap: 4px 8px; }
    .row-top .due { font-size: 11.5px; }
    .meta { flex-wrap: wrap; gap: 5px; }
    .actions { opacity: 1; align-self: flex-start; }
    .actions button { font-size: 12px; }
    .move-btns { align-self: center; }

    .drawer { width: 100vw; max-width: 100vw; border-left: 0; }
    .drawer-head { padding: 14px 16px 10px; }
    .more-menu { position: fixed; top: 54px; right: 8px; max-width: calc(100vw - 16px); }
    .modal { width: calc(100vw - 20px); max-height: 88vh; overflow-y: auto; }
    .moods button { flex: 1 1 calc(50% - 6px); justify-content: center; }
  }
  #lightboxImg:not([src]) { display: none; }
  #lightbox:not(.show) { display: none; }
  .tag-act {
    border: 0; background: transparent; cursor: pointer; color: #a2977c;
    font-size: 12px; padding: 0 3px; line-height: 1;
  }
  .tag-act:hover { color: var(--red); }
  .trash-foot {
    display: flex; align-items: center; justify-content: space-between; gap: 10px;
    padding: 12px 0 4px; font-size: 12px; border-bottom: 0 !important;
  }
  .trash-foot button {
    font: inherit; font-size: 12px; color: var(--red); background: transparent;
    border: 1px solid rgba(var(--red-rgb), .45); border-radius: 6px; padding: 4px 10px; cursor: pointer;
  }
  /* ---------- P0 统一与移动端收口 ---------- */
  .buddy-add button {
    color: var(--red); background: #fffdf4; border: 1px solid #d8cbb0;
    border-radius: 7px; padding: 6px 14px; box-shadow: var(--shadow-1);
  }
  .buddy-add button:hover { border-color: var(--red); background: #fff6d6; }
  .trash .t-meta { color: #7f745c; }
  .stats-empty-cta {
    display: block; margin: 4px auto 14px; font: inherit; font-size: 13px;
    color: #fff6e6; cursor: pointer; padding: 8px 22px; border-radius: 8px;
    border: 1px solid rgba(120,45,32,.5);
    background: linear-gradient(180deg, #b5534a, #9e4232);
  }
  @media (max-width: 860px) {
    .appbar { gap: 8px; }
    .brand-name { max-width: 42vw; overflow: hidden; text-overflow: ellipsis; }
    .sheet { padding-left: 26px; }
    #tasks li { padding-right: 0; }
    .row-top { align-items: baseline; }
    .chips { gap: 5px; }
  }
  @media (max-width: 420px) {
    .appbar { padding: 8px 10px; }
    .brand-stamp { display: none; }
    .brand-name { font-size: 14px; }
    .sheet { padding: 16px 10px 16px 24px; }
    .chips .chip { font-size: 11.5px; padding: 4px 8px; }
    .composer .stamp-btn#addBtn { height: 40px; }
    .actions button { font-size: 11.5px; }
    .footmeta { display: none; }
    .row-top .due { font-size: 11px; }
    .modal { width: calc(100vw - 12px); padding-left: 14px; padding-right: 14px; }
    .drawer { padding-left: 14px; padding-right: 14px; }
    .drawer-head::after { display: none; }
  }
  /* 长内容不撑破窄屏 */
  .title, .drawer-title-input { overflow-wrap: anywhere; }
  .row-top .title { flex: 1 1 auto; min-width: 0; }
  .meta .tag, .meta-chip, .row-top .due { overflow-wrap: anywhere; }
  .shared-item .name, .shared-task .t, .trash .t-title { overflow-wrap: anywhere; }
  @media (max-width: 420px) {
    .pomo-card { min-width: 0; width: calc(100vw - 24px); padding: 24px 16px 20px; }
    .lightbox { padding: 12px; }
    .quickrow { gap: 8px; }
    .meta { font-size: 11.5px; }
    .buddy-item.stamp { width: calc(50% - 8px); }
  }
  .tag-add { display: flex; gap: 8px; margin-bottom: 10px; }
  .tag-add input {
    flex: 1 1 auto; min-width: 0; font: inherit; font-size: 14px; color: var(--ink);
    background: transparent; border: 0; border-bottom: 1px dashed rgba(205, 193, 165, .9);
    padding: 5px 2px; outline: none;
  }
  .tag-add input:focus { border-bottom: 1.5px solid var(--red); }
  .tag-suggest { display: flex; flex-wrap: wrap; gap: 5px; margin-top: 8px; }
  .tag-suggest button {
    font: inherit; font-size: 11.5px; color: #6d6656; cursor: pointer;
    background: #fbf3df; border: 1px solid #e6dcc2; border-radius: 999px; padding: 2px 8px;
  }
  .tag-suggest button:hover { color: var(--red); border-color: var(--red); }
  /* 顶部导航悬停动效：恢复索引贴上浮 */
  .appnav .icon-btn.tab-btn {
    transition: transform .15s ease, color .15s ease;
  }
  .appnav .icon-btn.tab-btn:hover {
    transform: translateY(-2px);
  }
  .appnav .icon-btn.tab-btn:active {
    transform: translateY(0);
  }
  .appnav .icon-btn.tab-btn[aria-disabled="true"]:hover {
    transform: none;
  }
  /* 强调色主题（跨设备同步） */
  body[data-accent="blue"] {
    --red: #2f5d8a; --red-deep: #244b70;
    --red-wash: rgba(47, 93, 138, .10); --red-rgb: 47, 93, 138;
  }
  body[data-accent="green"] {
    --red: #3f6140; --red-deep: #33503a;
    --red-wash: rgba(63, 97, 64, .10); --red-rgb: 63, 97, 64;
  }
  .offline-banner {
    position: sticky; top: 58px; z-index: 18;
    margin: 0 0 12px; padding: 8px 12px; font-size: 12.5px; line-height: 1.7;
    color: #6b4a12; background: #fff3cf; border: 1px solid #ecd9a4;
    border-radius: 6px; box-shadow: var(--shadow-1);
  }
  .offline-banner[hidden] { display: none; }
  /* 周报卡片 */
  .weekly-preview { text-align: center; margin: 6px 0 12px; }
  #weeklyCanvas {
    width: 100%; max-width: 330px; height: auto; border-radius: 10px;
    box-shadow: 0 18px 34px -22px rgba(90, 74, 40, .8); border: 1px solid #e3d8bd;
  }
  .weekly-tools {
    display: flex; flex-direction: column; gap: 8px; font-size: 12.5px; color: var(--ink-soft);
  }
  .weekly-tools label { display: flex; flex-direction: column; gap: 4px; letter-spacing: 0; font-family: inherit; }
  .weekly-tools input {
    font: inherit; font-size: 13.5px; color: var(--ink); background: transparent;
    border: 0; border-bottom: 1px dashed rgba(205, 193, 165, .9); padding: 4px 2px; outline: none;
  }
  .weekly-tools input:focus { border-bottom: 1.5px solid var(--red); }
  .weekly-tools .tape-btn { align-self: flex-end; }
  .shared-summary { font-size: 12px; color: #7f745c; margin: -4px 0 8px; }
  .shared-filter { display: flex; gap: 6px; flex-wrap: wrap; margin-bottom: 8px; }
  .filter-chip {
    font: inherit; font-size: 11.5px; color: #6d6656; cursor: pointer;
    background: #fbf3df; border: 1px solid #e6dcc2; border-radius: 999px; padding: 2px 10px;
  }
  .filter-chip.on { background: var(--red); color: #fff6e6; border-color: var(--red); }
  .shared-empty { font-size: 12.5px; color: #8a7d63; padding: 8px 0; list-style: none; }
  .shared-actions { display: flex; justify-content: flex-end; margin: -2px 0 8px; }
  /* 搭子主页 */
  .buddy-profile-modal { position: relative; max-width: 420px; }
  .bp-head { display: flex; align-items: center; gap: 14px; margin-bottom: 14px; }
  .bp-face { width: 64px; height: 64px; font-size: 28px; border-radius: 10px; flex: 0 0 auto; }
  .bp-title h2 { margin: 0 0 2px; font-size: 20px; }
  .bp-title .hint { margin: 0; }
  .bp-stats { display: grid; grid-template-columns: repeat(3, 1fr); gap: 10px; margin-bottom: 12px; }
  .bp-stat {
    background: #fbf3df; border: 1px solid #e6dcc2; border-radius: 8px;
    padding: 10px 6px; text-align: center;
  }
  .bp-stat b { display: block; font-size: 22px; color: var(--red); line-height: 1.2; }
  .bp-stat span { font-size: 11.5px; color: #6d6656; }
  .bp-stamps { display: flex; gap: 8px; flex-wrap: wrap; align-items: center; }
  .bp-stamps .stamp-chip { font-size: 13px; padding: 6px 12px; }
  .bp-stamps .muted { font-size: 12.5px; color: #8a7d63; margin: 0; }
  .bp-stamps button:disabled, .actions-row button:disabled { opacity: .45; cursor: not-allowed; }
  .buddy-item.stamp .stamp-face, .buddy-item.stamp .buddy-name { cursor: pointer; }
  .weekly-nav {
    display: flex; align-items: center; justify-content: center; gap: 14px;
    margin: 2px 0 8px; font-size: 13px; color: var(--ink-soft);
  }
  .weekly-nav button {
    font: inherit; font-size: 12.5px; color: var(--red); cursor: pointer;
    background: #fffdf4; border: 1px solid #d8cbb0; border-radius: 999px; padding: 3px 12px;
  }
  .weekly-nav button:hover:not(:disabled) { background: #fff6d6; border-color: var(--red); }
  .weekly-nav button:disabled { opacity: .4; cursor: default; }
  /* 抽屉头部胶带移到按钮/标题上方，且不拦截点击 */
  .drawer-head { position: relative; }
  .drawer-head > * { position: relative; z-index: 1; }
  .drawer-head::after {
    top: -14px; right: 58px; width: 30px; height: 10px;
    transform: rotate(-3deg); opacity: .8; pointer-events: none; z-index: 0;
  }
  @media (max-width: 860px) {
    body { padding-bottom: 136px; }
    .decor-fab { right: 14px; bottom: 14px; }
    .toast { bottom: 76px; }
  }
  /* ---------- 集邮册重设计（对齐移动端原型） ---------- */
  .buddy-list { display: block; }
  .drawer-card {
    background: #fffdf4; border: 1px solid #e6dcc2; border-radius: 10px;
    padding: 12px 14px; margin-bottom: 12px; box-shadow: var(--shadow-1);
  }
  .dc-title {
    display: flex; align-items: center; gap: 6px;
    font-size: 13px; font-weight: 600; color: var(--ink); margin-bottom: 10px;
  }
  .dc-dot { width: 6px; height: 6px; border-radius: 50%; background: var(--red); display: inline-block; }
  .dc-note { font-size: 11.5px; color: #8a7d63; font-weight: 400; margin-left: 4px; }
  .seg-privacy {
    display: grid; grid-template-columns: repeat(3, 1fr); gap: 6px;
    background: #faf3e3; border: 1px solid #eee3c9; border-radius: 10px; padding: 4px;
  }
  .seg-privacy button {
    font: inherit; font-size: 13px; color: #6d6656; background: transparent; border: 0;
    border-radius: 7px; padding: 7px 0; cursor: pointer; text-align: center;
  }
  .seg-privacy button.on { background: var(--red); color: #fff6e6; font-weight: 700; box-shadow: var(--shadow-1); }
  .privacy-state {
    font-size: 12px; line-height: 1.7; color: #7a5b2a; background: #fff6d9;
    border: 1px dashed #ecd9a4; border-radius: 8px; padding: 8px 10px; margin-top: 10px;
  }
  .my-account { display: flex; align-items: center; gap: 10px; }
  .acct-id { flex: 1 1 auto; min-width: 0; display: flex; flex-direction: column; line-height: 1.4; }
  .acct-id span { font-size: 11px; color: #8a7d63; letter-spacing: .08em; }
  .acct-id strong { font-size: 16px; color: var(--ink); overflow-wrap: anywhere; }
  .my-account .btn-paper { flex: 0 0 auto; padding: 5px 14px; font-size: 12.5px; }
  .dc-help { font-size: 12px; color: #8a7d63; margin: 8px 0 0; line-height: 1.7; }
  .dc-section {
    display: flex; align-items: baseline; justify-content: space-between; gap: 8px;
    margin: 14px 2px 8px; font-size: 14px; font-weight: 600; color: var(--ink);
  }
  .buddy-card {
    background: #fffdf4; border: 1px solid #e6dcc2; border-radius: 12px;
    padding: 12px 14px 10px; margin-bottom: 12px; box-shadow: var(--shadow-1);
  }
  .buddy-card.dim { background: #fbf7ec; }
  .bc-top { display: flex; align-items: center; gap: 10px; }
  .bc-avatar {
    flex: 0 0 auto; width: 44px; height: 44px; border-radius: 12px;
    background: linear-gradient(160deg, #c98a5a, #a8673c); color: #fff7ea;
    font: 700 18px/1 "KaiTi","STKaiti",serif; display: grid; place-items: center;
    border: 1px solid rgba(120, 70, 30, .25); cursor: pointer; padding: 0;
  }
  .bc-avatar.me { background: linear-gradient(160deg, #b5534a, #8b3a2b); cursor: default; }
  .bc-info { flex: 1 1 auto; min-width: 0; }
  .bc-name-row { display: flex; align-items: center; gap: 6px; flex-wrap: wrap; }
  .bc-name {
    font: 700 15px/1.3 "KaiTi","STKaiti",serif; color: var(--ink);
    background: transparent; border: 0; padding: 0; cursor: pointer; text-align: left;
  }
  .bc-name:hover { color: var(--red); }
  .bc-badge {
    font-size: 10.5px; color: #3f6140; background: #e7f0dc; border: 1px solid #cfdec0;
    border-radius: 999px; padding: 1px 7px;
  }
  .bc-badge.off { color: #8a7d63; background: #f3ece0; border-color: #e6dcc2; }
  .bc-meta { font-size: 12px; color: #7f745c; margin-top: 3px; line-height: 1.6; }
  .bc-stats {
    display: grid; grid-template-columns: repeat(3, 1fr); gap: 6px; margin: 10px 0 8px;
    background: #fbf3df; border: 1px solid #efe4c8; border-radius: 8px; padding: 8px 4px;
  }
  .bc-stat { text-align: center; }
  .bc-stat b { display: block; font-size: 18px; color: var(--red); line-height: 1.2; }
  .bc-stat span { font-size: 11px; color: #7f745c; }
  .bc-actions { display: flex; align-items: center; gap: 6px; flex-wrap: wrap; }
  .buddy-card .stamp-chip { font-size: 12px; padding: 4px 9px; }
  .buddy-card .stamp-chip:disabled { opacity: .45; cursor: not-allowed; }
  .bc-links { margin-left: auto; display: inline-flex; gap: 8px; }
  .bc-link {
    font: inherit; font-size: 11.5px; color: #8a7d63; background: transparent; border: 0;
    border-bottom: 1px dashed #c9bb9b; padding: 0 1px; cursor: pointer;
  }
  .bc-link:hover { color: var(--red); border-color: var(--red); }
  .bc-link.danger { color: #b5534a; }
  .buddy-empty { text-align: center; padding: 18px 6px; color: #7f745c; font-size: 13px; list-style: none; }
  .seg-view {
    display: inline-flex; background: #faf3e3; border: 1px solid #eee3c9;
    border-radius: 999px; padding: 3px; gap: 2px; flex: 0 0 auto;
  }
  .seg-view button {
    font: inherit; font-size: 12.5px; color: #6d6656; background: transparent;
    border: 0; border-radius: 999px; padding: 4px 12px; cursor: pointer;
  }
  .seg-view button.on { background: #fffdf4; color: var(--ink); font-weight: 700; box-shadow: var(--shadow-1); }
  .buddy-add { margin-bottom: 0; }
  .buddy-add input {
    border: 1px solid #e6dcc2; border-radius: 8px; padding: 8px 10px; background: #fffef9;
  }
  .buddy-add input:focus { border-color: var(--red); }
  @media (max-width: 420px) {
    .drawer-card { padding: 10px 12px; }
    .buddy-card { padding: 10px 12px 8px; }
    .bc-links { margin-left: 0; width: 100%; justify-content: flex-end; margin-top: 4px; }
    .seg-privacy button { font-size: 12px; padding: 6px 0; }
  }
  /* ---------- 今日手账桌 v2（在场 / 收工） ---------- */
  .desk-modal { max-width: 640px; position: relative; }
  .desk-modal h2 { margin-bottom: 4px; }
  .desk-date { margin: 0 0 8px; }
  .desk-presence { display: flex; align-items: center; gap: 8px; font-size: 13.5px; color: #4a4438; margin: 0 0 12px; line-height: 1.6; }
  .desk-dot { width: 9px; height: 9px; border-radius: 50%; background: #b9ad93; display: inline-block; flex: 0 0 auto; }
  .desk-dot.on { background: #4c9a55; box-shadow: 0 0 0 3px rgba(76, 154, 85, .18); }
  .desk-dot.off { background: #b9ad93; }
  .desk-surface {
    min-height: 250px; padding: 26px 18px 22px; gap: 16px; align-items: flex-start;
    background:
      repeating-linear-gradient(90deg, rgba(70, 45, 20, .10) 0 1px, transparent 1px 22px),
      repeating-linear-gradient(90deg, rgba(255, 230, 180, .08) 0 2px, transparent 2px 44px),
      linear-gradient(180deg, #c99a5e, #b9864b 55%, #a9783f);
    border-radius: 12px;
    box-shadow: inset 0 0 34px rgba(60, 38, 18, .38), 0 12px 22px -16px rgba(50, 30, 10, .9);
  }
  .desk-card {
    position: relative; width: 232px; max-width: 100%; padding: 12px 12px 10px;
    border-radius: 4px; color: #3f3324;
    background: linear-gradient(180deg, #fbf1d6, #f4e6c2);
    box-shadow: 0 10px 16px -10px rgba(40, 25, 10, .85);
    transform: rotate(-1.2deg);
  }
  .desk-card:nth-of-type(even) { transform: rotate(1.2deg); }
  .desk-card.mine { background: linear-gradient(180deg, #fff3c2, #f6e4a0); }
  .desk-card.active { cursor: pointer; }
  .desk-card.active:hover { box-shadow: 0 12px 18px -10px rgba(40, 25, 10, .95); }
  .desk-card.selected { outline: 2px solid var(--red); outline-offset: 2px; }
  .desk-card.dim { opacity: .72; }
  .desk-card.curtain { background: linear-gradient(180deg, #e9e1cf, #ded4bd); color: #6f6652; }
  .desk-card::before {
    content: ""; position: absolute; top: -8px; left: 50%; width: 44px; height: 14px;
    transform: translateX(-50%) rotate(-2deg); background: rgba(238, 219, 148, .82); border-radius: 1px;
  }
  .dc-head { display: flex; align-items: center; gap: 7px; }
  .dc-avatar {
    width: 26px; height: 26px; border-radius: 8px; background: linear-gradient(160deg, #c98a5a, #a8673c);
    color: #fff7ea; font: 700 12px/1 "KaiTi","STKaiti",serif; display: grid; place-items: center; flex: 0 0 auto;
  }
  .dc-avatar.me { background: linear-gradient(160deg, #b5534a, #8b3a2b); }
  .dc-name { font-size: 14.5px; overflow-wrap: anywhere; }
  .dc-meta { font-size: 12px; color: #6d6350; margin: 6px 0 8px; line-height: 1.6; }
  .dc-chips { display: flex; flex-wrap: wrap; gap: 5px; }
  .dc-chip {
    font-size: 11px; color: #6d6350; background: rgba(255, 253, 244, .85);
    border: 1px solid rgba(180, 160, 120, .45); border-radius: 5px; padding: 2px 7px;
  }
  .dc-chip.on { color: #3f6140; border-color: #cfdec0; background: #eef5e4; }
  .dc-chip.off { color: #8a7d63; }
  .dc-actions { display: flex; gap: 6px; margin-top: 9px; }
  .dc-btn {
    font: inherit; font-size: 11.5px; color: #4a4438; cursor: pointer;
    background: rgba(255, 253, 244, .9); border: 1px solid rgba(180, 160, 120, .55);
    border-radius: 6px; padding: 4px 10px;
  }
  .dc-btn:hover { color: var(--red); border-color: var(--red); }
  .desk-empty { align-self: center; width: 100%; text-align: center; color: #fff3dd; font-size: 13px; padding: 52px 10px; }
  .desk-stamp-row { display: flex; align-items: center; gap: 8px; flex-wrap: wrap; margin: 14px 0 4px; border-radius: 8px; padding: 2px 0; }
  .desk-stamp-row.flash { animation: deskFlash .6s ease; }
  @keyframes deskFlash { 0% { background: rgba(255, 246, 214, .95); } 100% { background: transparent; } }
  .desk-stamp-label { font-size: 13px; color: var(--ink-soft); }
  .desk-stamp-hint { font-size: 12px; color: #8a7d63; }
  .desk-stamp-chip {
    font: inherit; font-size: 12.5px; color: #4a4438; cursor: pointer;
    background: #fffdf4; border: 1px solid #e0d4b8; border-radius: 999px; padding: 5px 14px;
    box-shadow: var(--shadow-1);
  }
  .desk-stamp-chip:hover { color: var(--red); border-color: var(--red); background: #fff6d6; }
  .desk-actions { display: flex; gap: 8px; margin-top: 14px; flex-wrap: wrap; align-items: stretch; }
  .desk-btn.ghost {
    font: inherit; font-size: 13px; color: #4a4438; cursor: pointer; background: #fffdf4;
    border: 1px solid #e0d4b8; border-radius: 8px; padding: 9px 16px;
  }
  .desk-btn.ghost:hover { border-color: var(--red); color: var(--red); }
  .desk-btn.primary {
    flex: 1 1 220px; font: inherit; font-size: 14px; font-weight: 700; color: #fff6e6; cursor: pointer;
    background: linear-gradient(180deg, #b5534a, #9e4232); border: 1px solid rgba(120, 45, 32, .5);
    border-radius: 8px; padding: 10px 18px; box-shadow: 0 8px 14px -10px rgba(120, 45, 32, .8);
  }
  .desk-btn.primary:hover { filter: brightness(1.05); }
  .desk-footnote { font-size: 11.5px; color: #8a7d63; margin: 10px 0 0; line-height: 1.7; }
  @media (max-width: 640px) {
    .desk-modal { max-width: 100%; }
    .desk-surface { padding: 22px 12px 16px; gap: 12px; }
    .desk-card { width: 100%; }
    .desk-actions { flex-direction: column; }
    .desk-btn.primary { flex: 0 0 auto; order: -1; }
    .desk-stamp-row { justify-content: center; }
  }
  /* ---------- 进度足迹 v2（对齐重设计原型） ---------- */
  .stats-modal { position: relative; max-width: 640px; padding-bottom: 16px; }
  .stats-modal .m-head { display: flex; align-items: flex-start; justify-content: space-between; gap: 10px; }
  .stats-modal .titles h2 { margin: 0 0 2px; }
  .stats-date { margin: 0; font-size: 12.5px; }
  .stats-modal .stats-close {
    position: static; flex: 0 0 auto; width: 34px; height: 34px; border-radius: 50%;
    display: grid; place-items: center; font-size: 18px; color: #6d6656;
    background: #fffdf4; border: 1px solid #e6dcc2; box-shadow: none; padding: 0;
  }
  .stats-modal .stats-close:hover { color: var(--red); border-color: var(--red); }
  .stats-summary { font-size: 13.5px; color: #4a4438; margin: 8px 0 12px; display: flex; align-items: center; gap: 8px; flex-wrap: wrap; }
  .stats-summary b { color: var(--red); font-size: 15px; }
  .progress { flex: 1 1 120px; height: 7px; background: #efe4c8; border-radius: 999px; overflow: hidden; min-width: 90px; }
  .progress i { display: block; height: 100%; background: linear-gradient(90deg, #d1735a, #b5534a); border-radius: 999px; transition: width .4s ease; }
  .foot-stats { display: grid; grid-template-columns: repeat(4, 1fr); gap: 10px; margin: 4px 0 14px; }
  .foot-stat {
    position: relative; text-align: center; padding: 14px 6px 10px;
    background: linear-gradient(180deg, #fff4c9, #fae5a2);
    border-radius: 3px; box-shadow: 0 12px 18px -13px rgba(90, 74, 40, .9), 0 3px 6px -3px rgba(90, 74, 40, .2);
    transform: rotate(-1.4deg);
  }
  .foot-stat:nth-child(2n) { transform: rotate(1.2deg); background: linear-gradient(180deg, #fff8d6, #f8e9ae); }
  .foot-tape { position: absolute; top: -6px; left: 50%; width: 34px; height: 10px; transform: translateX(-50%) rotate(-2deg); background: rgba(238, 219, 148, .85); border-radius: 1px; }
  .foot-stat .v { font-size: 26px; font-weight: 700; color: var(--red); line-height: 1.15; }
  .foot-stat .k { font-size: 12.5px; color: #4a4438; margin-top: 2px; }
  .foot-stat .sub { font-size: 10.5px; color: #8a7d63; margin-top: 1px; }
  .foot-stat.stat-soft { background: linear-gradient(180deg, #fbf7ea, #f3ecd7); }
  .foot-stat.stat-soft .v { font-size: 22px; color: #7a5b46; }
  .stats-secondary { text-align: center; font-size: 11.5px; color: var(--ink-muted); margin: -5px 0 12px; line-height: 1.6; }
  .stats-secondary b { color: var(--ink-soft); }
  .leave-card { background: #F7F8EC; border: 1px dashed #CBD3B8; border-radius: 10px; padding: 11px 12px; margin-bottom: 12px; }
  .leave-head { display: flex; align-items: center; justify-content: space-between; gap: 8px; flex-wrap: wrap; }
  .leave-title { font-size: 13px; font-weight: 700; color: #4f603d; }
  .leave-quota { font-size: 11.5px; font-weight: 700; color: #5f6b4d; background: #EEF2E2; border-radius: 999px; padding: 2px 10px; }
  .leave-hint { font-size: 11.5px; color: #6b735a; line-height: 1.7; margin: 5px 0 8px; }
  .leave-form { display: flex; flex-wrap: wrap; gap: 7px; align-items: center; }
  .leave-form input[type=date] { font: inherit; font-size: 12.5px; color: #4a4438; background: #FFFDF7; border: 1px solid #C9D2B4; border-radius: 8px; padding: 6px 8px; }
  .leave-form .tape-btn { font-size: 12px; padding: 6px 14px; background: #6C7D52; border-color: #55643F; color: #fff; }
  .leave-form .tape-btn:hover { filter: brightness(1.05); }
  .leave-date-hint { font-size: 11px; color: #7a8166; margin-top: 5px; }
  .leave-date-hint:empty { display: none; }
  .leave-list { margin-top: 7px; display: flex; flex-wrap: wrap; gap: 6px; }
  .leave-item { display: inline-flex; align-items: center; gap: 5px; font-size: 12px; color: #4f603d; background: #FFFDF7; border: 1px solid #CBD3B8; border-radius: 999px; padding: 3px 4px 3px 10px; }
  .leave-item.today { background: #EEF2E2; }
  .leave-item em { font-style: normal; color: #7a8166; font-size: 11px; }
  .leave-item button { font: inherit; font-size: 11px; color: #6b5a3e; background: #F7F0E3; border: 0; border-radius: 999px; padding: 2px 8px; cursor: pointer; }
  .leave-item button:hover { color: var(--red); }
  .leave-empty { font-size: 11.5px; color: #7a8166; }
  .leave-msg { margin-top: 7px; font-size: 11.5px; line-height: 1.65; color: #7a4a36; background: #FBF1EC; border: 1px dashed #E8C9B8; border-radius: 7px; padding: 5px 8px; }
  .leave-msg[hidden] { display: none; }
  .heat-card { background: #fffdf4; border: 1px solid #e6dcc2; border-radius: 10px; padding: 12px 14px; margin-bottom: 12px; box-shadow: var(--shadow-1); }
  .hc-head { display: flex; align-items: center; justify-content: space-between; gap: 8px; flex-wrap: wrap; margin-bottom: 8px; }
  .hc-title { font-size: 13.5px; font-weight: 700; color: var(--ink); }
  .hc-range { display: inline-flex; gap: 2px; background: #faf3e3; border: 1px solid #eee3c9; border-radius: 999px; padding: 2px; }
  .hc-range button { font: inherit; font-size: 11.5px; color: #6d6656; background: transparent; border: 0; border-radius: 999px; padding: 3px 10px; cursor: pointer; }
  .hc-range button.on { background: var(--red); color: #fff6e6; font-weight: 700; }
  .heat-scroll { overflow-x: auto; padding-bottom: 2px; }
  .heat { padding: 2px 0 6px; }
  .heat-legend .lab { margin-left: auto; color: #8a7d63; font-size: 10.5px; }
  .day-detail { margin-top: 6px; font-size: 12px; color: #7a5b2a; background: #fff6d9; border: 1px dashed #ecd9a4; border-radius: 7px; padding: 6px 9px; min-height: 20px; }
  .foot-marks { background: #fffdf4; border: 1px solid #e6dcc2; border-radius: 10px; padding: 12px 14px; margin-bottom: 12px; }
  .fm-row { display: flex; align-items: center; gap: 10px; flex-wrap: wrap; }
  .fm-label { font-size: 13px; color: var(--ink); font-weight: 600; }
  .foot-marks .marks { display: flex; gap: 6px; flex-wrap: wrap; }
  .foot-marks .mark-btn {
    display: inline-flex; align-items: center; gap: 5px; font: inherit; font-size: 12.5px; color: #5c503f;
    background: #fbf3df; border: 1px solid #e6dcc2; border-radius: 9px; padding: 6px 10px; cursor: pointer;
    width: auto; height: auto; min-width: 0; line-height: 1.2; opacity: 1;
    clip-path: none; transform: none; white-space: nowrap; flex: 0 0 auto;
  }
  .foot-marks .mark-btn .m-ico { font-size: 14px; line-height: 1; }
  .foot-marks .mark-btn[aria-pressed="true"] { background: #fff6d6; border-color: var(--red); color: var(--red); box-shadow: 0 0 0 2px rgba(var(--red-rgb), .12); opacity: 1; clip-path: none; transform: none; }
  .foot-marks .mark-btn:hover { border-color: var(--red); }
  .mark-preview { display: flex; align-items: center; gap: 6px; font-size: 12px; color: #7f745c; margin-top: 10px; }
  .mark-preview .pv {
    width: 26px; height: 26px; border-radius: 50%; background: #fbefd0; border: 1px solid #e6d8b6;
    display: grid; place-items: center; color: var(--red); font-size: 14px;
  }
  .stats-actions { display: flex; gap: 8px; margin-top: 14px; flex-wrap: wrap; }
  .stats-btn { font: inherit; font-size: 14px; border-radius: 10px; min-height: 44px; padding: 0 18px; cursor: pointer; display: inline-flex; align-items: center; justify-content: center; gap: 6px; }
  .stats-btn.ghost { background: #fffdf4; color: var(--red-deep); border: 1.5px solid #e0c9b6; }
  .stats-btn.ghost:hover { border-color: var(--red); background: #fff6d6; }
  .stats-btn.primary { flex: 1 1 180px; background: linear-gradient(180deg, #b5534a, #9e4232); color: #fff6e6; font-weight: 700; border: 1px solid rgba(120, 45, 32, .5); box-shadow: 0 8px 14px -10px rgba(120, 45, 32, .8); }
  .stats-btn.primary:hover { filter: brightness(1.05); }
  .stats-btn:active { transform: scale(.98); }
  .actions-hint { font-size: 11.5px; color: #8a7d63; margin: 9px 0 0; line-height: 1.6; text-align: center; }
  .stats-modal .actions-hint { margin-bottom: 4px; }
  .foot-empty { text-align: center; padding: 22px 12px 8px; }
  .foot-empty[hidden] { display: none; }
  .foot-empty .fe-ic { font-size: 42px; line-height: 1; margin-bottom: 10px; }
  .foot-empty .fe-t { font-size: 16px; font-weight: 700; color: #4a3a2c; margin-bottom: 6px; }
  .foot-empty .fe-d { font-size: 12.5px; color: #7f745c; line-height: 1.7; margin-bottom: 14px; }
  .foot-empty .fe-cta { font: inherit; font-size: 13.5px; font-weight: 700; color: #fff6e6; background: linear-gradient(180deg, #b5534a, #9e4232); border: 0; border-radius: 10px; padding: 10px 22px; cursor: pointer; box-shadow: 0 8px 14px -10px rgba(120, 45, 32, .8); }
  /* 保存印记确认层 + 撤销条 */
  .confirm-mask { position: absolute; inset: 0; z-index: 70; background: rgba(60, 48, 32, .42); display: none; align-items: flex-end; justify-content: center; border-radius: 10px; }
  .confirm-mask.show { display: flex; animation: fadeIn .18s ease; }
  .confirm-sheet { width: 100%; background: #fffdf4; border-radius: 16px 16px 10px 10px; padding: 18px 16px; animation: sheetUp2 .22s ease; }
  .confirm-sheet h3 { margin: 0 0 8px; font-size: 16px; }
  .confirm-sheet p { margin: 0 0 14px; font-size: 12.5px; color: #6d6656; line-height: 1.7; }
  .confirm-sheet .row { display: flex; gap: 8px; }
  .confirm-sheet .row .stats-btn { flex: 1; }
  .undo-bar {
    position: fixed; left: 50%; bottom: 18px; transform: translateX(-50%); z-index: 95;
    width: min(420px, calc(100vw - 24px)); display: flex; align-items: center; gap: 10px;
    background: #3f3427; color: #fff; border-radius: 13px; padding: 10px 12px;
    box-shadow: 0 10px 26px rgba(0, 0, 0, .3);
  }
  .undo-bar[hidden] { display: none; }
  .undo-bar .u-text { flex: 1; font-size: 12.5px; }
  .undo-bar button { background: #e8c56a; border: 0; color: #3f3427; font: inherit; font-weight: 700; font-size: 12.5px; border-radius: 9px; padding: 7px 14px; cursor: pointer; }
  @media (max-width: 640px) {
    .stats-modal { max-width: 100%; border-radius: 20px 20px 8px 8px; padding: 12px 14px calc(14px + env(safe-area-inset-bottom)); }
    .foot-stats { grid-template-columns: repeat(2, 1fr); gap: 9px; }
    .foot-stat .v { font-size: 22px; }
    .stats-actions .stats-btn { flex: 1 1 46%; }
    .heat { grid-auto-columns: 12px; grid-template-rows: repeat(7, 12px); gap: 5px; }
    .heat i { width: 12px; height: 12px; }
    .confirm-mask { border-radius: 20px 20px 8px 8px; }
    .undo-bar { bottom: 14px; }
  }
  /* 寄信选搭子 */
  .letter-pals { display: flex; align-items: flex-start; gap: 8px; margin-bottom: 10px; }
  .lp-label { flex: 0 0 auto; font-size: 12px; color: var(--ink-soft); padding-top: 6px; }
  .lp-list { display: flex; flex-wrap: wrap; gap: 6px; flex: 1 1 auto; min-width: 0; }
  .lp-chip {
    font: inherit; font-size: 12.5px; color: #5c503f; cursor: pointer;
    background: #fbf3df; border: 1px solid #e6dcc2; border-radius: 999px; padding: 4px 11px;
    max-width: 100%; overflow: hidden; text-overflow: ellipsis; white-space: nowrap;
  }
  .lp-chip:hover { border-color: var(--red); color: var(--red); }
  .lp-chip.on { background: var(--red); border-color: var(--red); color: #fff6e6; font-weight: 700; }
  .lp-chip.off { color: #a79c86; border-style: dashed; background: #f7f1e3; }
  .lp-empty { font-size: 12px; color: #8a7d63; padding-top: 5px; }
  /* ================= 墨印手账 · Ink & Paper 美术风格层 ================= */
  :root {
    --desk: #E4D9C0;
    --paper: #F2E9D6;
    --paper-2: #FBF6EA;
    --card: #FBF6EA;
    --ink: #2F2720;
    --ink-soft: #5F5446;
    --ink-muted: #7D6F5C;
    --rule: #DCD0B8;
    --line: #D9CDB4;
    --red: #A83A2A;
    --red-deep: #8A2C1E;
    --red-rgb: 168, 58, 42;
    --red-wash: rgba(168, 58, 42, .10);
    --gold: #D39A3C;
    --tape: rgba(211, 154, 60, .55);
    --blue: #33465C;
    --green: #6C7D52;
    --font-title: "Noto Serif SC", "Songti SC", "STSong", "SimSun", "宋体", Georgia, serif;
    --font-body: "Noto Sans SC", "PingFang SC", "Hiragino Sans GB", "Microsoft YaHei", "Segoe UI", system-ui, sans-serif;
    --font-hand: "KaiTi", "STKaiti", "楷体", Georgia, serif;
    --font-main: var(--font-body);
    --shadow-1: 2px 2px 0 rgba(47, 39, 32, .13);
    --shadow-2: 4px 4px 0 rgba(47, 39, 32, .15);
    --shadow-3: 6px 6px 0 rgba(47, 39, 32, .17);
    --radius-sm: 6px; --radius-md: 8px; --radius-lg: 12px;
  }
  body { color: var(--ink); }
  .mi { width: 16px; height: 16px; fill: none; stroke: currentColor; stroke-width: 1.8; stroke-linecap: round; stroke-linejoin: round; vertical-align: -3px; }
  .appnav .icon-btn.tab-btn .ti { display: inline-flex; align-items: center; filter: none; font-size: 0; }
  .appnav .icon-btn.tab-btn .ti .mi { width: 15px; height: 15px; }
  .more-menu .ico { display: inline-flex; align-items: center; justify-content: center; width: 18px; font-size: 0; flex: 0 0 auto; }
  .more-menu .ico .mi { width: 15px; height: 15px; }
  /* 纸面与硬偏移投影 */
  .appbar { background: rgba(251, 246, 234, .97); border-bottom: 1px solid var(--line); box-shadow: 0 2px 0 rgba(47, 39, 32, .07); }
  .sheet { background: var(--card); border: 1px solid var(--line); box-shadow: 5px 5px 0 rgba(47, 39, 32, .10); }
  .modal { background: var(--card); border: 1px solid var(--line); box-shadow: 6px 6px 0 rgba(47, 39, 32, .18); }
  .drawer { background: var(--card); border-left: 1px solid var(--line); box-shadow: -5px 5px 0 rgba(47, 39, 32, .10); }
  .modal-backdrop { background: rgba(47, 39, 32, .44); }
  .drawer-backdrop { background: rgba(47, 39, 32, .36); }
  /* 宋体标题 / 黑体正文 / 手写批注 */
  h1, h2, h3, .brand-name, .title, .rail-title, .stat-num, .foot-stat .v, .bc-name, .dc-name, .bp-stat b, .note strong, .buddy-name, .desk-note .who {
    font-family: var(--font-title); font-weight: 900; letter-spacing: .04em;
  }
  .sheet header h1 { letter-spacing: .08em; }
  .rail-num, .foot-stat .v, .bc-stat b, .bp-stat b, .stat-num { font-family: var(--font-title); font-weight: 900; letter-spacing: .02em; }
  .note, .footquote, #reviewText, .quote, .drawer-hint { font-family: var(--font-hand); }
  /* 藤黄胶带与便签 */
  .tape, .sheet .tape, .foot-tape, .stat-card .tape, .desk-card::before, .modal::before { background: var(--tape); }
  .stat-card, .foot-stat {
    background: #F3E2B8; border: 1px solid #DDC48C; border-radius: 4px;
    box-shadow: 3px 3px 0 rgba(47, 39, 32, .14);
  }
  .stat-card:nth-child(2), .foot-stat:nth-child(2n), .stat-card:nth-child(3) {
    background: #EFD9A4; border-color: #D9BD7E;
  }
  .note, .note:nth-child(n) {
    background: #F3E2B8; color: #6B4A12; border: 1px solid #DDC48C;
    box-shadow: 3px 3px 0 rgba(47, 39, 32, .14);
  }
  /* 首页日期：圆形朱砂日期戳 */
  .sheet header .note {
    top: 2px; right: 2px; width: 72px; height: 72px; padding: 0;
    display: flex; flex-direction: column; align-items: center; justify-content: center;
    background: transparent; border: 2px solid var(--red); border-radius: 50%;
    color: var(--red); transform: rotate(7deg); box-shadow: 2px 2px 0 rgba(168, 58, 42, .18);
  }
  .sheet header .note::after {
    content: ""; position: absolute; inset: 4px; border: 1px dashed rgba(168, 58, 42, .55); border-radius: 50%;
  }
  .sheet header .note span { font-size: 9px; letter-spacing: .2em; color: var(--red); }
  .sheet header .note strong { font-size: 19px; letter-spacing: .02em; font-family: var(--font-title); }
  /* 左侧概览与卡片 */
  .rail-card { background: var(--card); border: 1px solid var(--line); border-radius: 6px; box-shadow: 3px 3px 0 rgba(47, 39, 32, .12); }
  .rail-card.rail-lite { background: #F7F1E1; }
  .rail-title { color: var(--ink-muted); }
  .rail-num { color: var(--red); }
  .buddy-card, .drawer-card, .heat-card, .foot-marks, .bp-stat, .bc-stats, .buddy-item.stamp, .stat-card, .foot-stat {
    border-radius: 6px;
  }
  .buddy-card, .drawer-card, .heat-card, .foot-marks { border: 1px solid var(--line); box-shadow: 3px 3px 0 rgba(47, 39, 32, .10); }
  .buddy-card { background: var(--card); }
  /* 朱砂主按钮（平涂 + 硬投影 + 按下回弹） */
  .composer .stamp-btn#addBtn {
    background: var(--red); border: 1px solid var(--red-deep); border-radius: 8px;
    color: #FFF7EC; font-family: var(--font-body); font-weight: 700; letter-spacing: .1em;
    box-shadow: 3px 3px 0 rgba(47, 39, 32, .20); transition: transform .12s ease, box-shadow .12s ease, filter .12s ease;
  }
  .composer .stamp-btn#addBtn:hover { filter: brightness(1.07); transform: translateY(-1px); }
  .composer .stamp-btn#addBtn:active { transform: translate(2px, 2px); box-shadow: 1px 1px 0 rgba(47, 39, 32, .20); }
  .stats-btn.primary, .desk-btn.primary, .fe-cta, #reviewSave, .stamp-btn.small, .guide-card .actions-row button:not(.cancel), .confirm-sheet .stats-btn.primary {
    background: var(--red); color: #FFF7EC; border: 1px solid var(--red-deep); border-radius: 8px;
    font-family: var(--font-body); font-weight: 700;
    box-shadow: 3px 3px 0 rgba(47, 39, 32, .20); transition: transform .12s ease, box-shadow .12s ease, filter .12s ease;
  }
  .stats-btn.primary:hover, .desk-btn.primary:hover, .fe-cta:hover, #reviewSave:hover, .stamp-btn.small:hover, .guide-card .actions-row button:not(.cancel):hover { filter: brightness(1.07); }
  .stats-btn.primary:active, .desk-btn.primary:active, .fe-cta:active, #reviewSave:active, .stamp-btn.small:active,
  .guide-card .actions-row button:not(.cancel):active { transform: translate(2px, 2px); box-shadow: 1px 1px 0 rgba(47, 39, 32, .20); }
  /* 描边次按钮：墨色描边 + 硬投影 */
  .tape-btn, .btn-paper, .btn-ghost, .stats-btn.ghost, .desk-btn.ghost, .empty-action, .rail-btn, .modal .cancel, .drawer .cancel,
  .buddy-add button, .tag-suggest button, .lp-chip, .dc-btn, .guide-card .actions-row button.cancel {
    background: #FFFDF7; color: var(--ink); border: 1px solid #C9B99A; border-radius: 8px;
    box-shadow: 2px 2px 0 rgba(47, 39, 32, .12); transition: transform .12s ease, box-shadow .12s ease, color .12s ease, border-color .12s ease;
  }
  .tape-btn:hover, .btn-paper:hover, .btn-ghost:hover, .stats-btn.ghost:hover, .desk-btn.ghost:hover, .empty-action:hover,
  .rail-btn:hover, .modal .cancel:hover, .drawer .cancel:hover, .buddy-add button:hover, .dc-btn:hover, .lp-chip:hover {
    color: var(--red); border-color: var(--red); background: #FFF9EC;
  }
  .tape-btn:active, .btn-paper:active, .btn-ghost:active, .stats-btn.ghost:active, .desk-btn.ghost:active, .empty-action:active { transform: translate(2px, 2px); box-shadow: none; }
  .curtain-btn { border-radius: 6px; }
  .curtain-btn.on { background: var(--red); box-shadow: 2px 2px 0 rgba(47, 39, 32, .16); }
  /* 属性胶囊：标签/日期/优先级 */
  .chips .chip { border-radius: 6px; border-color: #D9CDB4; background: #FFFDF7; }
  .chips .chip:hover { background: #FFF6E0; border-color: var(--red); }
  #sort button[aria-pressed="true"] { color: var(--red); border-color: var(--red); background: #FFF6E0; }
  .task-tag, .chip.tag { background: #F3E2B8; border-color: #DDC48C; color: #6B4A12; }
  /* 更多菜单：分组 + 线性图标 + 右箭头 */
  .more-menu { background: var(--card); border: 1px solid var(--line); border-radius: 10px; box-shadow: 5px 5px 0 rgba(47, 39, 32, .18); }
  .more-menu button, .more-menu a { display: flex; align-items: center; gap: 8px; border-radius: 6px; }
  .more-menu button::after, .more-menu a::after { content: "›"; margin-left: auto; color: #B3A589; font-family: var(--font-body); }
  .more-menu .grp-title { font-family: var(--font-body); letter-spacing: .16em; color: var(--ink-muted); }
  .more-menu .danger-item { color: var(--red); }
  .more-menu .danger-item::after { display: none; }
  #logoutBtn { color: var(--red); }
  /* 标签管理：色点 + 计数 */
  .tag-dot { width: 8px; height: 8px; border-radius: 50%; flex: 0 0 auto; background: var(--red); opacity: .85; }
  .taglist li:nth-child(5n+2) .tag-dot { background: var(--gold); }
  .taglist li:nth-child(5n+3) .tag-dot { background: var(--blue); }
  .taglist li:nth-child(5n+4) .tag-dot { background: var(--green); }
  .taglist li:nth-child(5n+5) .tag-dot { background: #8A6A4A; }
  .taglist li:not(:has(.tag-dot)) .tag-dot { display: none; }
  .taglist button { border-bottom: 0; }
  .taglist button:hover { color: var(--red); }
  .taglist .tagcount { margin-left: auto; color: var(--ink-muted); font-size: 11.5px; }
  .tag-act { border: 1px solid transparent; border-radius: 5px; padding: 2px 4px; }
  .tag-act:hover { color: var(--red); border-color: #D9CDB4; background: #FFF6E0; }
  /* 今日复盘：印记式心情 + 手写横线纸 */
  .moods button { border-radius: 8px; border: 1px solid #D9CDB4; background: #FFFDF7; }
  .moods button[aria-pressed="true"] { background: var(--red-wash); border-color: var(--red); color: var(--red); box-shadow: 2px 2px 0 rgba(47, 39, 32, .12); }
  #reviewText { font-family: var(--font-hand); font-size: 15.5px; color: var(--ink); }
  /* 登录/注册页在 server.cpp 内，另行加墨印覆盖 */
  .sync-badge { border-radius: 6px; border: 1px solid var(--line); background: #FFFDF7; }
  .toast { background: #2F2720; border-radius: 8px; }
  .guide-card { background: var(--card); border: 1px solid var(--line); box-shadow: 4px 4px 0 rgba(47, 39, 32, .18); }
  .appbar .brand-stamp { border-color: var(--red); color: var(--red); }
  @media (max-width: 420px) {
    .sheet header .note { width: 62px; height: 62px; }
    .sheet header .note strong { font-size: 16px; }
    .sheet header h1 { font-size: 25px; }
  }
  /* ---------- 足迹优化版：1 周 / 6 月 / 1 年 ---------- */
  :root { --red-soft: #F4E2DB; --accent-shadow: rgba(168, 58, 42, .28); }
  body[data-accent="blue"] { --red: #33465C; --red-deep: #263749; --red-soft: #E3E8EE; --accent-shadow: rgba(51, 70, 92, .28); --red-wash: rgba(51, 70, 92, .10); --red-rgb: 51, 70, 92; }
  body[data-accent="green"] { --red: #6C7D52; --red-deep: #55643F; --red-soft: #E7ECDF; --accent-shadow: rgba(108, 125, 82, .28); --red-wash: rgba(108, 125, 82, .10); --red-rgb: 108, 125, 82; }
  .stats-modal { max-width: 720px; }
  .stats-modal .hc-range button { border-radius: 999px; }
  .stats-modal .hc-range button.on { background: var(--red); color: #FFF7EC; }
  /* 1 周：一日一格 */
  .week-view { display: block; }
  .week-view[hidden] { display: none; }
  .week-days { display: grid; grid-template-columns: repeat(7, 1fr); gap: 10px; }
  .wd-cell {
    border: 1.5px solid var(--line); background: var(--card); border-radius: 12px;
    padding: 10px 4px 9px; text-align: center; cursor: pointer;
    display: flex; flex-direction: column; align-items: center; gap: 5px;
    transition: transform .14s ease, box-shadow .14s ease; font-family: var(--font-body); color: var(--ink);
  }
  .wd-cell:hover { transform: translateY(-2px); box-shadow: 0 6px 12px rgba(120, 92, 50, .16); }
  .wd-cell .wd-dow { font-size: 11px; font-weight: 800; color: var(--ink-muted); }
  .wd-cell .wd-date { font-family: var(--font-title); font-size: 22px; font-weight: 900; color: var(--ink); line-height: 1; }
  .wd-cell .wd-count { font-size: 10.5px; font-weight: 700; color: var(--ink-muted); min-height: 14px; line-height: 1.2; }
  .wd-cell.l1 { background: #FDF3EC; border-color: #F0D3C2; }
  .wd-cell.l2 { background: #FBE7DC; border-color: #ECC0A8; }
  .wd-cell.l3 { background: #F8D9C8; border-color: #E6A988; }
  .wd-cell.l4 { background: var(--red-soft); border-color: var(--red); }
  .wd-cell.l1 .wd-count, .wd-cell.l2 .wd-count, .wd-cell.l3 .wd-count, .wd-cell.l4 .wd-count { color: var(--red-deep); }
  .wd-cell.today { border-color: var(--red); box-shadow: 0 0 0 3px var(--accent-shadow); }
  .wd-cell.today .wd-date { color: var(--red-deep); }
  .wd-cell.sel:not(.today) { border-color: var(--red); box-shadow: 0 2px 0 rgba(47, 39, 32, .12); }
  .wd-cell.future { opacity: .4; cursor: default; }
  .wd-cell.future:hover { transform: none; box-shadow: none; }
  /* 6 月 / 1 年：一格一周，按月份分行 */
  .year-view { display: block; }
  .year-view[hidden] { display: none; }
  .year-weeks { display: flex; flex-direction: column; gap: 8px; padding: 6px 2px 2px; }
  .yw-row { display: flex; align-items: center; gap: 10px; }
  .yw-lab { width: 34px; flex: 0 0 auto; font-size: 11.5px; font-weight: 800; color: var(--ink-muted); text-align: right; }
  .yw-cells { flex: 1 1 auto; display: flex; gap: 6px; flex-wrap: wrap; min-width: 0; }
  .yw-cell {
    width: 27px; height: 27px; border-radius: 7px; background: #F1E9D7; border: 1px solid #E7DDC7;
    cursor: pointer; padding: 0; transition: transform .12s ease, box-shadow .12s ease;
  }
  .yw-cell:hover { transform: scale(1.16); box-shadow: 0 3px 8px rgba(120, 92, 50, .22); }
  .yw-cell.l1 { background: #F6D9C8; border-color: #EFC6B0; }
  .yw-cell.l2 { background: #EFB39A; border-color: #E69A7C; }
  .yw-cell.l3 { background: #E0815F; border-color: #D46A47; }
  .yw-cell.l4 { background: var(--red); border-color: var(--red-deep); }
  .yw-cell.today { outline: 2px solid var(--gold); outline-offset: 1px; }
  .yw-cell.sel { outline: 2px solid var(--red); outline-offset: 1px; box-shadow: 0 4px 10px var(--accent-shadow); }
  .year-legend-note { margin-left: auto; font-size: 11.5px; color: var(--ink-soft); font-weight: 600; }
  /* 图例 */
  .heat-legend[hidden] { display: none; }
  .heat-legend i { width: 13px; height: 13px; border-radius: 4px; border: 1px solid transparent; }
  .heat-legend i.l0 { background: #F1E9D7; border-color: #E7DDC7; }
  .heat-legend i.l1 { background: #F6D9C8; }
  .heat-legend i.l2 { background: #EFB39A; }
  .heat-legend i.l3 { background: #E0815F; }
  .heat-legend i.l4 { background: var(--red); }
  .heat-legend .sp { flex: 1 1 auto; }
  .heat-legend .scale { margin-left: auto; color: var(--ink-soft); font-size: 11.5px; }
  /* 空态热力 */
  .heat-empty { display: none; text-align: center; padding: 26px 16px 22px; }
  .heat-empty:not([hidden]) { display: block; }
  .heat-empty .e-ic { font-size: 40px; line-height: 1; margin-bottom: 10px; }
  .heat-empty .e-t { font-family: var(--font-title); font-size: 16px; font-weight: 900; color: var(--ink); margin-bottom: 7px; }
  .heat-empty .e-d { font-size: 12.5px; color: var(--ink-soft); line-height: 1.75; margin-bottom: 14px; }
  .heat-empty-cta {
    font: inherit; font-size: 13px; font-weight: 700; color: #FFF7EC; cursor: pointer;
    background: var(--red); border: 1px solid var(--red-deep); border-radius: 8px; padding: 9px 20px;
    box-shadow: 2px 2px 0 rgba(47, 39, 32, .18);
  }
  /* 当日 / 当周详情条 */
  .day-detail {
    display: none; margin-top: 12px; align-items: center; gap: 10px;
    border: 1px dashed #E0D0A8; background: #FDF8EA; border-radius: 10px;
    padding: 9px 12px; font-size: 12.5px; color: var(--ink-soft); line-height: 1.6;
  }
  .day-detail.show { display: flex; animation: fadeIn .18s ease; }
  .day-detail .dd-ic { width: 28px; height: 28px; border-radius: 8px; background: #F3E6C2; display: grid; place-items: center; flex: 0 0 auto; font-size: 14px; }
  .day-detail b { color: var(--ink); font-family: var(--font-title); }
  .day-detail .dd-go {
    margin-left: auto; flex: 0 0 auto; font: inherit; font-size: 12px; font-weight: 800; color: #FFF7EC;
    background: var(--red); border: 0; border-radius: 999px; padding: 6px 13px; cursor: pointer;
  }
  .day-detail .dd-go:hover { filter: brightness(1.07); }
  @media (max-width: 640px) {
    .stats-modal { max-width: 100%; }
    .week-days { gap: 6px; }
    .wd-cell { padding: 8px 2px 7px; border-radius: 10px; gap: 4px; }
    .wd-cell .wd-date { font-size: 18px; }
    .wd-cell .wd-dow { font-size: 10px; }
    .wd-cell .wd-count { font-size: 9.5px; }
    .year-weeks { gap: 7px; }
    .yw-lab { width: 28px; font-size: 10.5px; }
    .yw-cell { width: 22px; height: 22px; border-radius: 6px; }
    .yw-cells { gap: 5px; }
    .year-legend-note { margin-left: 0; }
    .day-detail { flex-wrap: wrap; }
    .day-detail .dd-go { margin-left: 0; }
  }
  /* ================= 移动端可用性 & 体验反馈修补 ================= */
  .bottom-nav { display: none; }
  .mobile-quick { display: none; }
  /* 更多菜单常用功能组：移动端显示、桌面隐藏 */
  .more-menu .mobile-only { display: flex; }
  @media (min-width: 861px) {
    .more-menu .mobile-only { display: none; }
  }
  @media (max-width: 860px) {
    .bottom-nav {
      display: flex; position: fixed; left: 0; right: 0; bottom: 0; z-index: 22;
      background: rgba(251, 246, 234, .98); border-top: 1px solid var(--line);
      box-shadow: 0 -2px 0 rgba(47, 39, 32, .05);
      padding: 6px 6px calc(6px + env(safe-area-inset-bottom, 0px));
      gap: 2px;
    }
    .bn-item {
      flex: 1 1 0; min-width: 0; min-height: 52px; border: 0; background: transparent;
      display: flex; flex-direction: column; align-items: center; justify-content: center; gap: 3px;
      font: inherit; font-size: 11px; font-weight: 600; color: var(--ink-muted);
      border-radius: 10px; position: relative; cursor: pointer; padding: 4px 2px;
    }
    .bn-item .mi { width: 20px; height: 20px; stroke-width: 1.7; }
    .bn-item.on { color: var(--red); }
    .bn-item.on .mi { stroke-width: 2; }
    .bn-item.on::before {
      content: ""; position: absolute; top: 2px; left: 50%; width: 24px; height: 3px;
      transform: translateX(-50%); border-radius: 0 0 3px 3px; background: var(--red);
    }
    .bn-dot {
      position: absolute; top: 9px; left: calc(50% + 8px); width: 7px; height: 7px;
      border-radius: 50%; background: var(--red); border: 1.5px solid #FBF6EA;
    }
    .bn-dot[hidden] { display: none; }
    body { padding-bottom: calc(86px + env(safe-area-inset-bottom, 0px)) !important; }
    .decor-fab { bottom: calc(74px + env(safe-area-inset-bottom, 0px)); right: 12px; }
    .toast { bottom: calc(92px + env(safe-area-inset-bottom, 0px)); }
    .undo-bar { bottom: calc(78px + env(safe-area-inset-bottom, 0px)); }
    .mobile-quick {
      display: grid; grid-template-columns: repeat(3, 1fr); gap: 8px;
      margin: 14px 0 6px;
    }
    .mq-card {
      display: flex; flex-direction: column; align-items: flex-start; gap: 2px;
      background: var(--card); border: 1px solid var(--line); border-radius: 10px;
      padding: 10px 8px; font: inherit; color: var(--ink); cursor: pointer; text-align: left;
      box-shadow: 2px 2px 0 rgba(47, 39, 32, .10); min-height: 74px;
    }
    .mq-card:active { transform: translate(1px, 1px); box-shadow: none; }
    .mq-ico {
      width: 24px; height: 24px; border-radius: 7px; background: var(--red-wash);
      color: var(--red); display: grid; place-items: center; margin-bottom: 3px;
    }
    .mq-ico .mi { width: 14px; height: 14px; }
    .mq-card b { font-size: 12.5px; font-family: var(--font-body); font-weight: 700; }
    .mq-card > span:last-child { font-size: 10px; color: var(--ink-muted); line-height: 1.35; }
    .more-menu {
      position: fixed; left: 10px; right: 10px; bottom: calc(74px + env(safe-area-inset-bottom, 0px));
      top: auto; max-height: 68vh; overflow-y: auto; z-index: 46;
      box-shadow: 4px -4px 0 rgba(47, 39, 32, .14), 0 12px 26px rgba(47, 39, 32, .22);
      padding: 10px;
    }
    .more-menu button, .more-menu a { font-size: 14px; padding: 10px 12px; min-height: 42px; }
  }
  /* 逾期 / 到期轻提示条 */
  .due-banner {
    display: flex; align-items: center; gap: 6px;
    margin: 0 0 12px; padding: 6px 8px 6px 10px;
    background: #FBF3E2; border: 1px solid #EAD9B6; border-radius: 10px;
    font-size: 12.5px; color: #6B5632;
  }
  .due-banner[hidden] { display: none; }
  .due-banner.overdue { background: #FBF1EC; border-color: #EFD5C8; color: #7A4A3A; }
  .due-main {
    flex: 1 1 auto; min-width: 0; display: flex; align-items: center; gap: 7px;
    background: transparent; border: 0; padding: 2px 0; font: inherit; color: inherit;
    cursor: pointer; text-align: left;
  }
  .due-main .due-ic { font-size: 15px; flex: 0 0 auto; }
  .due-main .due-text { flex: 1 1 auto; min-width: 0; line-height: 1.5; }
  .due-main .due-go { flex: 0 0 auto; color: var(--red); font-weight: 700; font-size: 12px; }
  .due-x {
    flex: 0 0 auto; width: 28px; height: 28px; border: 0; background: transparent;
    color: #9a8a6c; font-size: 16px; line-height: 1; cursor: pointer; border-radius: 6px;
  }
  .due-x:hover { color: var(--red); background: rgba(168, 58, 42, .08); }
  /* 逾期弹窗：柔和、不砸红字 */
  .remind-modal h2 { font-size: 19px; }
  .remind-modal h2.urgent { color: var(--red-deep); }
  .remind-item .remind-when.overdue { color: #8a5a3a; }
  /* 今日复盘：共情开头 + 8 情绪 + 引导句 */
  .review-modal { max-width: 520px; position: relative; }
  .review-modal #reviewTitle { margin-bottom: 6px; }
  .review-empathy {
    font-family: var(--font-hand); font-size: 15px; color: #6B4A2A; line-height: 1.7;
    background: #FFF6E0; border: 1px dashed #E6D2A6; border-radius: 8px;
    padding: 9px 12px; margin: 0 0 8px;
  }
  .review-stat { margin: 0 0 12px; font-size: 11.5px; color: var(--ink-muted); }
  .review-label { font-size: 12px; font-weight: 700; color: var(--ink-soft); margin: 10px 0 7px; letter-spacing: .04em; }
  .review-modal .moods { display: grid; grid-template-columns: repeat(4, 1fr); gap: 7px; }
  .review-modal .moods button {
    display: flex; flex-direction: column; align-items: center; justify-content: center; gap: 2px;
    padding: 8px 4px 7px; border-radius: 10px; min-height: 58px; background: #FFFDF7;
    border: 1.5px solid #E2D5BA; color: var(--ink-soft); font-size: 11.5px;
  }
  .review-modal .moods button .mood-ico { font-size: 19px; line-height: 1.15; }
  .review-modal .moods button .mood-txt { font-size: 11px; }
  .review-modal .moods button[aria-pressed="true"] {
    background: var(--red-wash); border-color: var(--red); color: var(--red-deep);
    box-shadow: 2px 2px 0 rgba(47, 39, 32, .12);
  }
  .review-prompts { display: flex; flex-wrap: wrap; gap: 6px; margin: 0 0 8px; }
  .review-prompts button {
    font: inherit; font-size: 11.5px; color: #6d5a3a; cursor: pointer;
    background: #FBF3E2; border: 1px dashed #DFCBA4; border-radius: 999px; padding: 4px 10px;
  }
  .review-prompts button:hover { color: var(--red); border-color: var(--red); background: #FFF6E0; }
  .review-modal #reviewText { min-height: 96px; margin: 0 0 6px; }
  .review-modal .hint-err { margin: 0 0 6px; opacity: 1; }
  .review-modal .hint-err[hidden] { display: none; }
  .review-modal .review-actions { display: flex; justify-content: flex-end; gap: 8px; margin-top: 10px; }
  .review-modal .review-actions .cancel {
    font: inherit; font-size: 13.5px; color: var(--ink-soft); cursor: pointer;
    background: transparent; border: 1px solid transparent; padding: 8px 12px; border-radius: 8px;
  }
  .review-modal .review-actions .cancel:hover { color: var(--red); background: #FFF6E0; }
  .review-modal .review-actions #reviewSave {
    font: inherit; font-size: 14px; font-weight: 700; color: #FFF7EC; cursor: pointer;
    background: var(--red); border: 1px solid var(--red-deep); border-radius: 8px; padding: 9px 18px;
    box-shadow: 3px 3px 0 rgba(47, 39, 32, .20);
  }
  .review-modal .review-actions #reviewSave:active { transform: translate(2px, 2px); box-shadow: 1px 1px 0 rgba(47, 39, 32, .20); }
  /* 足迹：移动端 7 格等宽不溢出、0 项纸色、卡片留白与滚动 */
  .wd-cell { min-width: 0; }
  .wd-cell.l0 { background: #FBF6EA; border-color: #E2D5BA; }
  .week-days { min-width: 0; }
  .week-view { overflow: hidden; }
  .year-weeks { overflow: hidden; }
  .yw-cells { overflow: hidden; }
  .stats-modal { max-height: 92vh; overflow-y: auto; -webkit-overflow-scrolling: touch; }
  /* 移动端弹窗统一为底部弹层 */
  @media (max-width: 640px) {
    .modal-backdrop { align-items: flex-end; padding: 0; }
    .modal, .modal.wide {
      width: 100%; max-width: 100%; max-height: 92vh;
      border-radius: 18px 18px 0 0;
      padding: 18px 16px calc(18px + env(safe-area-inset-bottom, 0px));
    }
    .stats-modal { padding: 16px 14px calc(22px + env(safe-area-inset-bottom, 0px)); }
    .stats-modal .m-head h2 { font-size: 21px; }
    .stats-modal .foot-stats { padding: 6px 4px 2px; gap: 8px; }
    .stats-modal .heat-card { padding: 10px 10px; overflow: hidden; }
    .stats-modal .hc-head { gap: 6px; }
    .stats-modal .hc-title { font-size: 13px; }
    .stats-modal .hc-range button { padding: 3px 8px; font-size: 11px; }
    .week-days { gap: 4px; }
    .wd-cell { padding: 7px 1px 6px; border-radius: 9px; gap: 3px; min-width: 0; }
    .wd-cell .wd-dow { font-size: 9.5px; }
    .wd-cell .wd-date { font-size: 16px; }
    .wd-cell .wd-count { font-size: 8.5px; white-space: nowrap; letter-spacing: -.02em; }
    .yw-lab { width: 26px; font-size: 10px; }
    .yw-cell { width: 21px; height: 21px; border-radius: 5px; }
    .yw-cells { gap: 4px; }
    .heat-legend { font-size: 10.5px; gap: 4px; }
    .heat-legend i { width: 11px; height: 11px; }
    .day-detail { font-size: 12px; padding: 8px 10px; }
    .foot-marks { padding: 10px 10px; }
    .foot-marks .mark-btn { padding: 5px 8px; font-size: 11.5px; }
    .stats-actions .stats-btn { min-height: 42px; font-size: 13px; }
    .review-modal .moods { gap: 6px; }
    .review-modal .moods button { min-height: 54px; }
    .more-menu { left: 8px; right: 8px; }
  }
  /* 足迹色阶：0 项最浅纸色，完成越多越深（朱砂阶），未完成不再是告警红 */
  .wd-cell.l0 { background: #F1E9D7; border-color: #E7DDC7; }
  .wd-cell.l1 { background: #F6D9C8; border-color: #EFC6B0; }
  .wd-cell.l2 { background: #EFB39A; border-color: #E69A7C; }
  .wd-cell.l3 { background: #E0815F; border-color: #D46A47; }
  .wd-cell.l4 { background: var(--red); border-color: var(--red-deep); }
  .wd-cell.l4 .wd-date, .wd-cell.l4 .wd-dow, .wd-cell.l4 .wd-count { color: #FFF7EC; }
  .wd-cell.l1 .wd-count, .wd-cell.l2 .wd-count, .wd-cell.l3 .wd-count { color: var(--red-deep); }
  .wd-cell.l0 .wd-count { color: var(--ink-muted); }
  .wd-cell.l1 .wd-date, .wd-cell.l2 .wd-date, .wd-cell.l3 .wd-date { color: var(--ink); }
  .wd-cell.today .wd-date { color: var(--red-deep); }
  .wd-cell.l4.today .wd-date { color: #FFF7EC; }
  @media (max-width: 640px) {
    .stats-modal .foot-stats { margin: 6px 2px 14px; padding: 8px 6px 4px; }
    .stats-modal .heat-card { margin-left: 0; margin-right: 0; }
  }
  /* ================= 更轻的首屏、更暖的小细节 & 省电模式 ================= */
  /* 首屏：高级选项折叠 */
  .chips[hidden] { display: none !important; }
  .composer-tools { display: flex; align-items: center; gap: 8px; flex-wrap: wrap; margin-top: 8px; }
  .more-opts-btn {
    display: inline-flex; align-items: center; gap: 4px;
    font: inherit; font-size: 12px; font-weight: 600; color: var(--ink-soft);
    background: #FBF3E2; border: 1px dashed #DFCBA4; border-radius: 999px;
    padding: 4px 12px; cursor: pointer;
  }
  .more-opts-btn:hover { color: var(--red); border-color: var(--red); background: #FFF6E0; }
  .more-opts-btn .mo-arrow { display: inline-block; transition: transform .15s ease; }
  .more-opts-btn.open .mo-arrow { transform: rotate(180deg); }
  .composer-tip { font-size: 11px; color: var(--ink-muted); }
  .seg .prio-dot { width: 7px; height: 7px; border-radius: 50%; display: inline-block; margin-right: 5px; vertical-align: 1px; }
  .seg .prio-dot.p3 { background: var(--red); }
  .seg .prio-dot.p2 { background: var(--gold); }
  .seg .prio-dot.p1 { background: var(--green); }
  /* 引导手绘 + 渐进小提示 */
  .guide-doodle { display: block; width: 104px; height: 42px; color: #C9A87C; margin: 0 0 4px; }
  .tip-card {
    position: fixed; left: 50%; bottom: 22px; transform: translateX(-50%);
    z-index: 36; width: min(420px, calc(100vw - 24px));
    background: var(--card); border: 1px solid var(--line); border-radius: 12px;
    box-shadow: 4px 4px 0 rgba(47, 39, 32, .16);
    padding: 12px 14px 12px; animation: tipIn .22s ease;
  }
  .tip-card[hidden] { display: none; }
  @keyframes tipIn { from { opacity: 0; transform: translate(-50%, 10px); } to { opacity: 1; transform: translate(-50%, 0); } }
  .tip-card .tip-x {
    position: absolute; right: 6px; top: 6px; width: 28px; height: 28px;
    border: 0; background: transparent; color: #9a8a6c; font-size: 16px; cursor: pointer; border-radius: 6px;
  }
  .tip-card .tip-x:hover { color: var(--red); background: rgba(168, 58, 42, .08); }
  .tip-head { display: flex; align-items: center; gap: 6px; font-size: 14px; color: var(--ink); }
  .tip-head b { font-family: var(--font-title); font-weight: 900; letter-spacing: .02em; }
  .tip-doodle { font-size: 16px; }
  .tip-text { margin: 6px 0 10px; font-size: 12.5px; line-height: 1.7; color: var(--ink-soft); }
  .tip-actions { display: flex; gap: 8px; justify-content: flex-end; flex-wrap: wrap; }
  .tip-btn {
    font: inherit; font-size: 12.5px; color: var(--ink-soft); cursor: pointer;
    background: transparent; border: 1px solid transparent; border-radius: 8px; padding: 6px 12px;
  }
  .tip-btn:hover { color: var(--red); background: #FFF6E0; }
  .tip-btn.primary {
    color: #FFF7EC; background: var(--red); border: 1px solid var(--red-deep);
    font-weight: 700; box-shadow: 2px 2px 0 rgba(47, 39, 32, .18);
  }
  .tip-btn.primary:hover { filter: brightness(1.07); color: #FFF7EC; }
  /* 集邮减压 */
  .buddy-skip { display: inline-block; margin-top: 8px; }
  .buddy-stamp-note { font-size: 11.5px; color: var(--ink-muted); line-height: 1.75; margin: 10px 2px 0; }
  /* 信箱：写给自己 / 随机信纸 */
  .letter-mode {
    display: grid; grid-template-columns: 1fr 1fr; gap: 4px;
    background: #F2E9D6; border: 1px solid var(--line); border-radius: 10px;
    padding: 3px; margin-bottom: 8px;
  }
  .letter-mode button {
    font: inherit; font-size: 13px; color: var(--ink-soft); background: transparent;
    border: 0; border-radius: 7px; padding: 6px 0; cursor: pointer;
  }
  .letter-mode button.on { background: #FBF6EA; color: var(--ink); font-weight: 700; box-shadow: 2px 2px 0 rgba(47, 39, 32, .12); }
  .letter-self-hint {
    font-size: 12px; color: #7a6340; background: #FFF8E8; border: 1px dashed #E6D2A6;
    border-radius: 8px; padding: 7px 10px; margin: 0 0 10px; line-height: 1.6;
  }
  .letter-self-hint[hidden], .letter-pals[hidden], #letterTo[hidden] { display: none !important; }
  .letter-card.mine { background: #FFF9EC; border-color: #E6D2A6; }
  .letter-card.mine .letter-from { color: #8a6a3a; }
  /* 设置分层：危险操作单独一区，退出登录不再刺眼 */
  #logoutBtn { color: var(--ink-soft); }
  .more-menu .danger-zone { border-top: 1px dashed #E2D5BA; margin-top: 4px; padding-top: 6px; }
  .more-menu .danger-zone .grp-title { color: #B5534A; }
  /* 周报分享按钮排 */
  .weekly-share-row { display: flex; gap: 8px; justify-content: flex-end; flex-wrap: wrap; }
  .weekly-share-row .tape-btn { align-self: auto; }
  .weekly-share-row .tape-btn[hidden] { display: none; }
  /* 移动端：贴张纸收进「我的」，不再压任务行 */
  @media (max-width: 860px) {
    .decor-fab { display: none !important; }
    .paper-menu {
      left: 10px; right: 10px; bottom: calc(74px + env(safe-area-inset-bottom, 0px));
      min-width: 0; transform: none; z-index: 46;
      box-shadow: 4px -4px 0 rgba(47, 39, 32, .14), 0 12px 26px rgba(47, 39, 32, .22);
    }
    .paper-menu button { font-size: 14px; padding: 10px 12px; min-height: 42px; }
    .tip-card { bottom: calc(78px + env(safe-area-inset-bottom, 0px)); }
    .guide-doodle { width: 88px; height: 36px; }
    .composer-tip { display: none; }
  }
  /* 省电极简 / 安静白纸 */
  body.lite-mode { background-image: none !important; background-color: var(--desk) !important; }
  body.lite-mode *, body.lite-mode *::before, body.lite-mode *::after {
    animation: none !important; transition: none !important;
  }
  body.lite-mode .doodle, body.lite-mode .tape, body.lite-mode .clip,
  body.lite-mode .decor-layer, body.lite-mode .foot-tape, body.lite-mode .confetti,
  body.lite-mode .guide-doodle, body.lite-mode .sheet .tape,
  body.lite-mode .desk-card::before, body.lite-mode .modal::before { display: none !important; }
  body.lite-mode .sheet, body.lite-mode .appbar, body.lite-mode .stat-card, body.lite-mode .foot-stat { box-shadow: none !important; }
  body.lite-mode .sheet, body.lite-mode .modal, body.lite-mode .drawer { background: #FBF6EA; }
  .lite-hint { margin: -2px 0 10px; font-size: 11.5px; line-height: 1.7; }

  /* ---------- 分享手账 · 小红书卡片生成器 ---------- */
  .modal.sh-modal { max-width: 860px; position: relative; max-height: 92vh; overflow-y: auto; }
  .sh-head { display: flex; align-items: flex-start; gap: 10px; }
  .sh-head h2 { margin: 0 0 2px; }
  .sh-head .hint { margin: 0; }
  .sh-help { margin-left: auto; width: 30px; height: 30px; border-radius: 50%; border: 1px solid var(--line); background: #FFFDF7; color: var(--ink-soft); cursor: pointer; font: inherit; font-weight: 700; padding: 0; display: inline-flex; align-items: center; justify-content: center; flex: 0 0 auto; }
  .sh-steps { display: flex; gap: 6px; margin: 12px 0 14px; overflow-x: auto; padding-bottom: 2px; }
  .sh-step { display: inline-flex; align-items: center; gap: 6px; font: inherit; font-size: 12.5px; color: var(--ink-muted); background: transparent; border: 1px solid transparent; border-radius: 999px; padding: 5px 10px; cursor: pointer; white-space: nowrap; }
  .sh-step i { width: 20px; height: 20px; border-radius: 50%; display: grid; place-items: center; font-style: normal; font-size: 11px; font-weight: 800; background: #F2E9D6; color: var(--ink-soft); }
  .sh-step.on { color: var(--red); background: var(--red-wash); border-color: rgba(var(--red-rgb), .3); }
  .sh-step.on i { background: var(--red); color: #FFF7EC; }
  .sh-step.done i { background: var(--green); color: #FFF7EC; }
  .sh-panel { display: none; }
  .sh-panel.on { display: block; }
  .sh-sec { font-family: var(--font-title); font-weight: 900; font-size: 15px; color: var(--ink); letter-spacing: .03em; margin: 14px 0 6px; }
  .sh-panel > .sh-sec:first-child { margin-top: 2px; }
  .sh-panel .hint { margin: 0 0 8px; line-height: 1.7; }
  .sh-types { display: grid; grid-template-columns: 1fr 1fr; gap: 10px; margin: 4px 0 10px; }
  .sh-type { position: relative; text-align: left; font: inherit; background: #FFFDF7; border: 1.5px solid var(--line); border-radius: 12px; padding: 12px 12px 11px; cursor: pointer; color: var(--ink); box-shadow: 2px 2px 0 rgba(47, 39, 32, .08); }
  .sh-type b { display: block; font-size: 14px; margin-bottom: 4px; }
  .sh-type span { font-size: 11.5px; color: var(--ink-muted); line-height: 1.6; }
  .sh-type.on { border-color: var(--red); background: #FFF9EF; box-shadow: 2px 2px 0 rgba(168, 58, 42, .18); }
  .sh-type.on::after { content: "✓"; position: absolute; top: 8px; right: 10px; width: 20px; height: 20px; border-radius: 50%; background: var(--red); color: #FFF7EC; font-size: 11px; display: grid; place-items: center; font-weight: 800; }
  .sh-chips { display: flex; flex-wrap: wrap; gap: 6px; margin-bottom: 4px; }
  .sh-chip { font: inherit; font-size: 12.5px; color: var(--ink-soft); background: #FBF3E2; border: 1px solid #E6DCC2; border-radius: 999px; padding: 5px 12px; cursor: pointer; }
  .sh-chip.on { background: var(--red); border-color: var(--red); color: #FFF7EC; font-weight: 700; }
  .sh-field { margin-bottom: 10px; }
  .sh-field label { display: block; font-size: 11.5px; color: var(--ink-soft); letter-spacing: .04em; margin-bottom: 3px; font-weight: 600; }
  .sh-field input, .sh-field textarea { width: 100%; font: inherit; font-size: 14px; color: var(--ink); background: #FFFDF7; border: 1px solid var(--line); border-radius: 8px; padding: 8px 10px; outline: none; resize: vertical; line-height: 1.6; }
  .sh-field input:focus, .sh-field textarea:focus { border-color: var(--red); box-shadow: 0 0 0 2px rgba(var(--red-rgb), .10); }
  .sh-field[hidden] { display: none; }
  .sh-switch { display: flex; align-items: center; gap: 10px; background: #FFFDF7; border: 1px solid var(--line); border-radius: 10px; padding: 9px 11px; margin: 4px 0 10px; cursor: pointer; }
  .sh-switch > div { flex: 1 1 auto; }
  .sh-switch b { display: block; font-size: 12.5px; color: var(--ink); }
  .sh-switch span { display: block; font-size: 11px; color: var(--ink-muted); line-height: 1.55; margin-top: 2px; }
  .sh-sw { width: 38px; height: 22px; border-radius: 999px; background: #E2D5BA; position: relative; flex: 0 0 auto; transition: background .15s; }
  .sh-sw::after { content: ""; position: absolute; top: 2px; left: 2px; width: 18px; height: 18px; border-radius: 50%; background: #FFFDF7; box-shadow: 0 1px 2px rgba(0, 0, 0, .2); transition: left .15s; }
  .sh-switch.on .sh-sw { background: var(--red); }
  .sh-switch.on .sh-sw::after { left: 18px; }
  .sh-preview { display: flex; justify-content: center; padding: 8px 0 4px; }
  .sh-preview.small .share-card { width: 270px; }
  .sh-preview.tiny .share-card { width: 210px; }
  .sh-preview .share-card { width: min(340px, 100%); }
  .sh-meta { display: flex; justify-content: center; gap: 14px; flex-wrap: wrap; font-size: 11px; color: var(--ink-muted); margin: 6px 0 2px; }
  .sh-meta b { color: var(--ink-soft); }
  .sh-seg { display: flex; gap: 0; background: #F2E9D6; border: 1px solid var(--line); border-radius: 10px; padding: 3px; flex-wrap: wrap; }
  .sh-seg button { flex: 1 1 auto; font: inherit; font-size: 12.5px; color: var(--ink-soft); border: 0; background: transparent; border-radius: 7px; padding: 7px 10px; cursor: pointer; }
  .sh-seg button.on { background: #FBF6EA; color: var(--ink); font-weight: 700; box-shadow: 2px 2px 0 rgba(47, 39, 32, .10); }
  .sh-priv { display: flex; flex-direction: column; gap: 7px; }
  .sh-priv-opt { text-align: left; font: inherit; display: block; width: 100%; background: #FFFDF7; border: 1.5px solid var(--line); border-radius: 10px; padding: 9px 12px; cursor: pointer; color: var(--ink); }
  .sh-priv-opt b { display: block; font-size: 13px; margin-bottom: 2px; }
  .sh-priv-opt span { display: block; font-size: 11.5px; color: var(--ink-muted); line-height: 1.6; }
  .sh-priv-opt.on { border-color: var(--red); background: #FFF9EF; box-shadow: 2px 2px 0 rgba(168, 58, 42, .14); }
  .sh-scan { background: #FFF9EC; border: 1px dashed #E6D2A6; border-radius: 10px; padding: 10px 12px; margin: 12px 0; }
  .sh-scan-t { display: flex; align-items: center; gap: 8px; font-size: 12.5px; font-weight: 700; color: var(--ink); margin-bottom: 6px; }
  .sh-scan-t span { margin-left: auto; font-size: 11px; color: var(--ink-muted); font-weight: 600; }
  .sh-scan ul { list-style: none; margin: 0 0 8px; padding: 0; display: flex; flex-direction: column; gap: 4px; }
  .sh-scan li { font-size: 11.5px; line-height: 1.6; padding-left: 16px; position: relative; color: var(--ink-soft); }
  .sh-scan li::before { content: "·"; position: absolute; left: 5px; }
  .sh-scan li.ok { color: #55643F; }
  .sh-scan li.ok::before { content: "✓"; }
  .sh-scan li.hit { color: #9a3a2a; }
  .sh-scan li.hit::before { content: "⚠"; }
  .sh-scan li.warn { color: #8a6a2a; }
  .sh-mini { font: inherit; font-size: 12px; color: var(--red-deep); background: #FFFDF7; border: 1px solid #E0C9B6; border-radius: 8px; padding: 6px 12px; cursor: pointer; box-shadow: 2px 2px 0 rgba(47, 39, 32, .10); }
  .sh-mini:disabled { opacity: .55; cursor: default; }
  .sh-quick { display: flex; flex-direction: column; gap: 2px; width: 100%; text-align: left; font: inherit; background: #FBF3E2; border: 1px dashed #DFCBA4; border-radius: 10px; padding: 10px 12px; cursor: pointer; color: var(--ink); margin-top: 4px; }
  .sh-quick b { font-size: 12.5px; }
  .sh-quick span { font-size: 11.5px; color: var(--ink-muted); line-height: 1.6; }
  .sh-real { background: #FFFDF7; border: 1px solid var(--line); border-radius: 10px; padding: 10px 12px; margin: 8px 0 10px; }
  .sh-real-t { font-size: 12.5px; font-weight: 700; color: var(--ink); margin-bottom: 7px; }
  .sh-real-t span { font-weight: 400; color: var(--ink-muted); font-size: 11px; margin-left: 6px; }
  .sh-real-grid { display: flex; flex-direction: column; gap: 4px; }
  .rc-item { display: flex; gap: 6px; align-items: flex-start; font-size: 11.5px; line-height: 1.55; }
  .rc-item .ic { flex: 0 0 auto; width: 15px; height: 15px; border-radius: 50%; display: grid; place-items: center; font-size: 9.5px; font-weight: 800; margin-top: 1px; }
  .rc-item.ok { color: #55643F; }
  .rc-item.ok .ic { background: #E7ECDF; color: #55643F; }
  .rc-item.warn { color: #9a6a2a; }
  .rc-item.warn .ic { background: #F6E6C4; color: #9a6a2a; }
  .sh-copy-card { background: #FFFDF7; border: 1px solid var(--line); border-radius: 10px; padding: 10px 12px; margin-bottom: 8px; }
  .sh-copy-card.picked { border-color: var(--red); box-shadow: 2px 2px 0 rgba(168, 58, 42, .14); }
  .sh-copy-card .c-head { display: flex; align-items: center; gap: 6px; flex-wrap: wrap; }
  .c-no { width: 18px; height: 18px; border-radius: 50%; background: #F2E9D6; color: var(--ink-soft); font-size: 10.5px; font-weight: 800; display: grid; place-items: center; flex: 0 0 auto; }
  .c-title { font-size: 12.5px; font-weight: 700; color: var(--ink); flex: 1 1 auto; min-width: 0; line-height: 1.5; }
  .c-pick, .c-copy { font: inherit; font-size: 11px; cursor: pointer; border-radius: 999px; padding: 3px 9px; flex: 0 0 auto; }
  .c-pick { color: var(--red-deep); background: #FFF9EF; border: 1px solid #E0C9B6; }
  .c-copy { color: var(--ink-soft); background: #FBF3E2; border: 1px solid #E6DCC2; }
  .c-body { font-size: 12px; color: var(--ink-soft); line-height: 1.75; margin: 6px 0 4px; white-space: pre-wrap; }
  .c-tags { font-size: 11px; color: #7b5f3c; margin-bottom: 6px; }
  .sh-copy-edit { display: flex; flex-direction: column; gap: 4px; }
  .sh-copy-edit textarea { font: inherit; font-size: 12px; color: var(--ink); background: #FFFDF9; border: 1px solid var(--line); border-radius: 6px; padding: 6px 8px; line-height: 1.6; resize: vertical; outline: none; }
  .sh-copy-edit textarea:focus { border-color: var(--red); }
  .sh-actions { display: flex; gap: 8px; flex-wrap: wrap; margin-top: 8px; }
  .sh-btn { font: inherit; font-size: 13px; border-radius: 8px; padding: 8px 14px; cursor: pointer; border: 1px solid #C9B99A; background: #FFFDF7; color: var(--ink); box-shadow: 2px 2px 0 rgba(47, 39, 32, .12); display: inline-flex; align-items: center; justify-content: center; text-decoration: none; }
  .sh-btn.block { width: 100%; }
  .sh-btn.primary { background: var(--red); color: #FFF7EC; border-color: var(--red-deep); font-weight: 700; }
  .sh-btn.blue { background: var(--blue); color: #FFF7EC; border-color: #26374a; font-weight: 700; }
  .sh-btn.green { background: var(--green); color: #FFF7EC; border-color: #55643F; font-weight: 700; }
  .sh-btn.ghost { background: #FFFDF7; color: var(--ink); }
  .sh-btn.ghost:hover { color: var(--red); border-color: var(--red); }
  .sh-btn:active { transform: translate(1px, 1px); box-shadow: none; }
  .sh-btn:disabled { opacity: .6; cursor: default; }
  .sh-btn[hidden] { display: none; }
  .sh-export { margin-top: 10px; text-align: center; }
  .sh-export[hidden] { display: none; }
  .sh-export img { max-width: min(340px, 100%); border-radius: 10px; border: 1px solid var(--line); box-shadow: 4px 4px 0 rgba(47, 39, 32, .14); margin: 6px 0; }
  .sh-export .sh-actions { justify-content: center; }
  .sh-buddy-box { margin: 12px 0 4px; border-top: 1px dashed var(--line); padding-top: 10px; }
  .sh-buddy-list { display: flex; flex-wrap: wrap; gap: 6px; margin: 2px 0 8px; }
  .sh-buddy { display: inline-flex; align-items: center; gap: 6px; font: inherit; font-size: 12.5px; color: var(--ink-soft); background: #FBF3E2; border: 1px solid #E6DCC2; border-radius: 999px; padding: 4px 10px 4px 4px; cursor: pointer; }
  .sh-buddy .av { width: 24px; height: 24px; border-radius: 50%; background: linear-gradient(160deg, #c98a5a, #a8673c); color: #FFF7EA; font: 700 11px/1 var(--font-title); display: grid; place-items: center; }
  .sh-buddy.on { background: var(--red-wash); border-color: var(--red); color: var(--red-deep); font-weight: 700; }
  .sh-buddy-empty { font-size: 11.5px; color: var(--ink-muted); line-height: 1.6; }
  .sh-post { background: #FFFDF7; border: 1px solid var(--line); border-radius: 10px; padding: 10px 12px; }
  .sh-post .hint { margin-bottom: 8px; }
  .sh-mood { display: flex; gap: 6px; align-items: stretch; margin-top: 8px; }
  .sh-mood textarea { flex: 1 1 auto; font: inherit; font-size: 12.5px; color: var(--ink); background: #FFFDF9; border: 1px solid var(--line); border-radius: 8px; padding: 6px 9px; line-height: 1.6; resize: vertical; outline: none; }
  .sh-mood textarea:focus { border-color: var(--red); }
  .sh-mood .sh-btn { flex: 0 0 auto; font-size: 12px; padding: 6px 12px; }
  .sh-posted { margin-top: 8px; font-size: 12px; color: #55643F; font-weight: 700; line-height: 1.6; }
  .sh-posted[hidden] { display: none; }
  .sh-gentle { background: #FBF3E2; border: 1px dashed #DFCBA4; border-radius: 10px; padding: 10px 12px; margin-top: 12px; }
  .sh-gentle b { display: block; font-size: 12.5px; color: #6b4a2a; margin-bottom: 5px; }
  .sh-gentle p { margin: 0 0 4px; font-size: 11.5px; color: #7a6340; line-height: 1.7; }
  .sh-empty { text-align: center; padding: 14px 10px 6px; }
  .sh-empty[hidden] { display: none; }
  .sh-empty .e-ic { font-size: 34px; line-height: 1; margin-bottom: 8px; }
  .sh-empty b { display: block; font-family: var(--font-title); font-size: 15px; color: var(--ink); margin-bottom: 5px; }
  .sh-empty p { font-size: 12px; color: var(--ink-soft); line-height: 1.7; margin: 0 0 10px; }
  .sh-bottom { display: flex; justify-content: space-between; gap: 8px; margin-top: 14px; padding-top: 10px; border-top: 1px dashed var(--line); }
  .sh-bottom #shNext { min-width: 130px; }
  /* 卡片本体（HTML 预览） */
  .share-card { position: relative; background: #faf3e3; color: #2f2720; border: 1px solid #e2d5ba; border-radius: 14px; padding: 16px 16px 12px; box-shadow: 4px 4px 0 rgba(47, 39, 32, .12); overflow: hidden; font-family: var(--font-body); }
  .share-card::before { content: ""; position: absolute; inset: 10px; border: 1px solid rgba(168, 58, 42, .22); border-radius: 9px; pointer-events: none; }
  .share-card .sc-tape { position: absolute; top: -2px; left: 50%; width: 74px; height: 16px; transform: translateX(-50%) rotate(-2deg); background: rgba(211, 154, 60, .45); border-radius: 2px; }
  .share-card .sc-top { position: relative; display: flex; align-items: center; gap: 6px; flex-wrap: wrap; padding-top: 8px; }
  .share-card .sc-date { font-size: 10px; color: #857660; font-weight: 700; letter-spacing: .02em; }
  .share-card .sc-tagchip { font-size: 9.5px; color: #fff; font-weight: 800; border-radius: 999px; padding: 2px 8px; }
  .share-card .sc-deco { width: 26px; height: 26px; margin-left: auto; }
  .share-card .sc-title { font-family: var(--font-title); font-weight: 900; font-size: 20px; line-height: 1.35; letter-spacing: .02em; color: #8c2f22; width: 100%; margin-top: 4px; overflow-wrap: anywhere; }
  .share-card .sc-hand { font-family: var(--font-hand); font-size: 13px; color: #c08a2e; width: 100%; margin-top: -2px; }
  .share-card .sc-body { position: relative; margin-top: 10px; }
  .share-card .sc-highlight { background: #fdf6e6; border: 1px solid #ecdcb8; border-radius: 9px; padding: 9px 10px; }
  .share-card .sc-highlight .h-lab { font-size: 10px; font-weight: 800; color: #a83a2a; letter-spacing: .08em; margin-bottom: 4px; }
  .share-card .sc-highlight .h-txt { font-family: var(--font-title); font-weight: 800; font-size: 14px; line-height: 1.7; color: #2f2720; overflow-wrap: anywhere; }
  .share-card .sc-quote { font-size: 12px; color: #6f6250; line-height: 1.7; margin-top: 9px; padding-left: 8px; border-left: 3px solid #d39a3c; overflow-wrap: anywhere; }
  .share-card .sc-cover { border-radius: 9px; padding: 14px 12px; color: #fff; margin-top: 2px; }
  .share-card .sc-cover .cv-tag { font-size: 10px; font-weight: 800; opacity: .85; margin-bottom: 6px; }
  .share-card .sc-cover .cv-line { font-family: var(--font-title); font-weight: 900; font-size: 21px; line-height: 1.3; }
  .share-card .sc-cover .cv-line.hl { color: #ffe3a3; }
  .share-card .sc-cover .cv-hand { font-family: var(--font-hand); font-size: 12.5px; margin-top: 8px; opacity: .92; }
  .share-card .sc-stats { display: grid; grid-template-columns: repeat(3, 1fr); gap: 6px; }
  .share-card .sc-stat { background: #f6eeda; border-radius: 8px; padding: 8px 4px; text-align: center; }
  .share-card .sc-stat .v { font-family: var(--font-title); font-weight: 900; font-size: 20px; color: #8c2f22; line-height: 1.2; }
  .share-card .sc-stat .k { font-size: 9.5px; color: #857660; font-weight: 700; }
  .share-card .sc-week { display: flex; align-items: flex-end; justify-content: space-between; gap: 4px; margin-top: 10px; padding: 0 4px; height: 72px; }
  .share-card .sc-week .w { flex: 1 1 0; display: flex; flex-direction: column; align-items: center; justify-content: flex-end; gap: 3px; height: 100%; }
  .share-card .sc-week .w i { width: 14px; border-radius: 3px; display: block; background: #efe7d4; }
  .share-card .sc-week .w i.l1 { background: #f6d9c8; }
  .share-card .sc-week .w i.l2 { background: #efb39a; }
  .share-card .sc-week .w i.l3 { background: #e0815f; }
  .share-card .sc-week .w i.l4 { background: #a83a2a; }
  .share-card .sc-week .w span { font-size: 9px; color: #857660; font-weight: 700; }
  .share-card .sc-private-list { background: #f6eeda; border-radius: 9px; padding: 9px 10px; font-size: 11.5px; line-height: 1.8; color: #463a2c; overflow-wrap: anywhere; }
  .share-card .sc-foot { display: flex; align-items: center; gap: 6px; margin-top: 12px; padding-top: 8px; border-top: 1px dashed #e2d5ba; }
  .share-card .sc-foot .wm { font-size: 9.5px; color: #857660; font-weight: 700; }
  .share-card .sc-foot .sp { flex: 1 1 auto; }
  .share-card .sc-foot .stamp { width: 28px; height: 28px; border: 1.5px solid #a83a2a; border-radius: 6px; color: #a83a2a; font-family: var(--font-title); font-weight: 900; font-size: 10px; display: grid; place-items: center; transform: rotate(-8deg); }
  .share-card .sc-mask-tag { display: none; position: absolute; left: 0; right: 0; bottom: 0; background: rgba(47, 39, 32, .55); color: #fff; font-size: 8.5px; text-align: center; padding: 3px; }
  .share-card .sc-mask-tag.show { display: block; }
  @media (max-width: 640px) {
    .sh-modal { padding: 16px 12px calc(16px + env(safe-area-inset-bottom, 0px)); }
    .sh-types { grid-template-columns: 1fr; }
    .sh-preview .share-card { width: min(300px, 100%); }
    .sh-preview.small .share-card { width: 240px; }
    .sh-preview.tiny .share-card { width: 190px; }
    .sh-head h2 { font-size: 21px; }
    .sh-step { font-size: 11.5px; padding: 4px 8px; }
    .sh-copy-card .c-title { font-size: 12px; }
  }


  .pop .pop-hint { font-size: 11px; color: var(--ink-muted); line-height: 1.55; margin-top: 5px; max-width: 200px; }\n  .chip[hidden] { display: none !important; }

  /* ---------- 备考计划 / 倒计时 / 情绪安全 / 情绪洞察 / 轻连接 ---------- */
  .rail-exam .rail-num { color: var(--red); }
  .exam-bar {
    display: none; align-items: center; gap: 8px; width: 100%;
    font: inherit; font-size: 12.5px; color: #6b4a2a; text-align: left;
    background: #FFF9EC; border: 1px dashed #E2CBA0; border-radius: 10px;
    padding: 7px 12px; margin: 0 0 8px; cursor: pointer;
  }
  .exam-bar .eb-ic { font-size: 14px; }
  .exam-bar .eb-text { flex: 1 1 auto; }
  .exam-bar .eb-text b { color: #8c2f22; }
  .exam-bar .eb-text em { font-style: normal; font-weight: 900; color: var(--red); font-size: 15px; }
  .exam-bar .eb-edit { font-size: 11px; color: var(--ink-muted); border: 1px solid #E6DCC2; border-radius: 999px; padding: 1px 8px; }
  .exam-bar.done { background: #F3F0E4; border-color: #DDD6BE; color: #6b6a58; }
  .exam-bar.done .eb-text b { color: #55643f; }
  .exam-bar.done .eb-text em { color: #55643f; }
  @media (max-width: 1100px) { .exam-bar { display: flex; } }
  @media (min-width: 1101px) { .exam-bar { display: none !important; } }

  /* 情绪安全开关 */
  body.gentle-hide-stats #railStreak { display: none; }
  body.gentle-hide-stats .foot-stat.stat-soft, body.gentle-hide-stats .stats-secondary { display: none !important; }
  body.gentle-hide-stats .foot-stats { grid-template-columns: repeat(3, 1fr); }
  body.gentle-hide-stats .rate-wrap { display: none; }
  body.gentle-hide-stats .milestone { display: none; }
  body.gentle-hide-stats #statTodaySub { color: var(--ink-muted); }

  /* 备考计划模板弹窗 */
  .modal.plan-modal { max-width: 760px; }
  .plan-tpls { display: grid; grid-template-columns: repeat(2, 1fr); gap: 8px; margin: 10px 0 12px; }
  .plan-tpl { text-align: left; font: inherit; background: #FFFDF7; border: 1.5px solid var(--line); border-radius: 11px; padding: 10px 12px; cursor: pointer; color: var(--ink); display: flex; flex-direction: column; gap: 3px; box-shadow: 2px 2px 0 rgba(47, 39, 32, .07); }
  .plan-tpl b { font-size: 13.5px; display: flex; align-items: center; gap: 5px; }
  .plan-tpl .pt-e { font-size: 15px; }
  .plan-tpl span { font-size: 11.5px; color: var(--ink-muted); line-height: 1.6; }
  .plan-tpl i { font-style: normal; font-size: 11px; color: var(--red-deep); font-weight: 700; margin-top: 2px; }
  .plan-tpl.on { border-color: var(--red); background: #FFF9EF; box-shadow: 2px 2px 0 rgba(168, 58, 42, .16); }
  .plan-set { display: flex; align-items: center; gap: 10px; flex-wrap: wrap; background: #FBF6EA; border: 1px solid var(--line); border-radius: 10px; padding: 9px 12px; margin-bottom: 8px; }
  .plan-set label { font-size: 12.5px; font-weight: 700; color: var(--ink); }
  .plan-set input[type="date"] { font: inherit; font-size: 13.5px; color: var(--ink); background: #FFFDF7; border: 1px solid var(--line); border-radius: 7px; padding: 5px 8px; outline: none; }
  .plan-set input[type="date"]:focus { border-color: var(--red); }
  .plan-set .hint { flex: 1 1 240px; margin: 0; font-size: 11.5px; }
  .plan-preview { font-size: 12px; color: #7a6340; margin: 4px 0 10px; line-height: 1.7; }
  .plan-preview:empty { display: none; }
  .plan-actions { margin-top: 6px; }
  .plan-tips { margin-top: 10px; padding-top: 8px; border-top: 1px dashed var(--line); font-size: 11.5px; color: var(--ink-muted); display: flex; align-items: center; gap: 8px; flex-wrap: wrap; }
  .plan-tips .bc-link { font: inherit; font-size: 11.5px; color: var(--red-deep); background: transparent; border: 0; padding: 0; cursor: pointer; text-decoration: underline; text-underline-offset: 2px; }

  /* 复盘：手账回信 */
  .review-reply { display: flex; align-items: flex-start; gap: 8px; background: #FFF9EC; border: 1px dashed #E2CBA0; border-radius: 10px; padding: 8px 11px; margin: 8px 0 2px; }
  .review-reply[hidden] { display: none; }
  .review-reply .rr-ic { font-size: 20px; line-height: 1.3; flex: 0 0 auto; }
  .review-reply b { display: block; font-size: 11.5px; color: #8a6a2a; letter-spacing: .04em; }
  .review-reply p { margin: 2px 0 0; font-size: 12.5px; color: #5d4a30; line-height: 1.7; }

  /* 足迹：最近 30 天心情 */
  .mood-trend { background: #FFFDF7; border: 1px solid var(--line); border-radius: 12px; padding: 11px 13px; margin: 12px 0 4px; }
  .mood-trend[hidden] { display: none; }
  .mt-head { display: flex; align-items: baseline; gap: 8px; flex-wrap: wrap; margin-bottom: 7px; }
  .mt-head b { font-family: var(--font-title); font-size: 14px; color: var(--ink); }
  .mt-head span { font-size: 11px; color: var(--ink-muted); line-height: 1.6; }
  .mt-strip { display: flex; flex-wrap: wrap; gap: 4px; }
  .mt-day { width: 22px; height: 22px; border-radius: 6px; display: grid; place-items: center; font-size: 12px; background: #F3EDDC; color: #C9BFA6; line-height: 1; }
  .mt-day.has { background: #FFF4E0; border: 1px solid #EFD9B4; font-size: 13px; }
  .mt-legend { display: flex; justify-content: space-between; gap: 8px; flex-wrap: wrap; font-size: 10.5px; color: var(--ink-muted); margin-top: 6px; }

  /* 邀请 & 共写模板 */
  .invite-hint { font-size: 11px; color: var(--ink-muted); line-height: 1.6; margin-top: 7px; }
  .my-account { flex-wrap: wrap; }
  .shared-tpls { display: flex; flex-wrap: wrap; gap: 5px; align-items: center; margin: 2px 0 8px; }
  .shared-tpls .stp-label { width: 100%; font-size: 11px; color: var(--ink-muted); }
  .shared-tpls button { font: inherit; font-size: 11.5px; color: var(--ink-soft); background: #FBF3E2; border: 1px solid #E6DCC2; border-radius: 999px; padding: 3px 10px; cursor: pointer; }
  .shared-tpls button.on { background: var(--red); color: #FFF7EC; border-color: var(--red); font-weight: 700; }

  /* 分享手账：备考版 / 长图 / 水印 / 发布引导 */
  .share-card .sc-exam { background: #fdf6e6; border: 1px solid #ecdcb8; border-radius: 9px; padding: 9px 11px; margin-bottom: 8px; }
  .share-card .sc-exam .ex-lab { font-size: 10px; font-weight: 800; color: #a83a2a; letter-spacing: .08em; margin-bottom: 2px; }
  .share-card .sc-exam .ex-main { font-family: var(--font-title); font-weight: 900; font-size: 16px; color: #8c2f22; line-height: 1.5; }
  .share-card .sc-exam .ex-main b { font-size: 21px; color: var(--red); }
  .share-card .sc-plan-list { background: #f6eeda; border-radius: 9px; padding: 9px 11px; }
  .share-card .sc-plan-list .pl-lab { font-size: 10px; font-weight: 800; color: #a83a2a; letter-spacing: .08em; margin-bottom: 4px; }
  .share-card .sc-plan-list .pl-line { font-size: 12px; color: #463a2c; line-height: 1.75; overflow-wrap: anywhere; }
  .sh-opts { display: flex; flex-wrap: wrap; gap: 6px 14px; margin: 2px 0 9px; }
  .sh-check { display: inline-flex; align-items: center; gap: 5px; font-size: 12px; color: var(--ink-soft); cursor: pointer; }
  .sh-check input { accent-color: var(--red); width: 14px; height: 14px; }
  .sh-post-guide { background: #FFF9EC; border: 1px dashed #E2CBA0; border-radius: 10px; padding: 10px 12px; margin-top: 10px; text-align: left; }
  .sh-post-guide b { display: block; font-size: 12.5px; color: #6b4a2a; margin-bottom: 3px; }
  .sh-post-guide p { margin: 0 0 7px; font-size: 11.5px; color: #7a6340; line-height: 1.7; }
  @media (max-width: 640px) {
    .plan-tpls { grid-template-columns: 1fr; }
    .plan-set { padding: 8px 10px; }
    .mt-day { width: 20px; height: 20px; font-size: 11px; }
    .exam-bar { margin-bottom: 6px; }
  }


  /* ---------- 搭子 2.0：搭子名片 / 同目标 / 一起写 / 拉黑 ---------- */
  .bk-row { display: flex; align-items: center; gap: 8px; margin-bottom: 7px; }
  .bk-row label { font-size: 11.5px; color: var(--ink-soft); width: 58px; flex: 0 0 auto; font-weight: 600; }
  .bk-row select, .bk-row input {
    flex: 1 1 auto; min-width: 0; font: inherit; font-size: 12.5px; color: var(--ink);
    background: #FFFDF7; border: 1px solid var(--line); border-radius: 8px; padding: 6px 8px; outline: none;
  }
  .bk-row select:focus, .bk-row input:focus { border-color: var(--red); }
  .bk-switch { margin: 6px 0 8px; padding: 8px 10px; }
  .bk-switch b { font-size: 12px; }
  .bk-switch span { font-size: 10.5px; }
  .buddy-card-edit .btn-paper { font-size: 12px; padding: 6px 14px; }
  .discover-goals { display: flex; flex-wrap: wrap; gap: 5px; margin: 2px 0 8px; }
  .discover-goals button { font: inherit; font-size: 11.5px; color: var(--ink-soft); background: #FBF3E2; border: 1px solid #E6DCC2; border-radius: 999px; padding: 3px 10px; cursor: pointer; }
  .discover-goals button.on { background: var(--red); color: #FFF7EC; border-color: var(--red); font-weight: 700; }
  .discover-list { display: flex; flex-direction: column; gap: 7px; }
  .discover-empty { font-size: 11.5px; color: var(--ink-muted); line-height: 1.7; padding: 4px 2px 2px; }
  .discover-item { display: flex; align-items: center; gap: 8px; background: #FFFDF7; border: 1px solid var(--line); border-radius: 10px; padding: 7px 9px; }
  .discover-item .di-av { width: 30px; height: 30px; border-radius: 8px; background: linear-gradient(160deg, #c98a5a, #a8673c); color: #FFF7EA; font: 900 13px/1 var(--font-title); display: grid; place-items: center; flex: 0 0 auto; }
  .discover-item .di-main { flex: 1 1 auto; min-width: 0; }
  .discover-item .di-name { font-size: 12.5px; font-weight: 700; color: var(--ink); display: flex; align-items: center; gap: 5px; flex-wrap: wrap; }
  .discover-item .di-goal { font-size: 10px; color: var(--red-deep); background: #FBF1E4; border: 1px solid #EBD8C0; border-radius: 999px; padding: 0 7px; font-weight: 700; }
  .discover-item .di-desk { font-size: 10px; color: #55643f; background: #EDF1E4; border-radius: 999px; padding: 0 7px; font-weight: 700; }
  .discover-item .di-bio { font-size: 11px; color: var(--ink-muted); line-height: 1.5; margin-top: 1px; overflow-wrap: anywhere; }
  .discover-item .di-add { flex: 0 0 auto; font: inherit; font-size: 11.5px; font-weight: 700; color: var(--red-deep); background: #FFF9EF; border: 1px solid #E0C9B6; border-radius: 8px; padding: 5px 10px; cursor: pointer; box-shadow: 1px 1px 0 rgba(47, 39, 32, .10); }
  .discover-item .di-add:disabled { opacity: .55; cursor: default; }
  .bc-goal { display: flex; align-items: center; gap: 5px; flex-wrap: wrap; margin-top: 3px; }
  .bc-goal .bc-goal-pill { font-size: 10.5px; font-weight: 700; color: var(--red-deep); background: #FBF1E4; border: 1px solid #EBD8C0; border-radius: 999px; padding: 0 7px; }
  .bc-goal .bc-bio { font-size: 11px; color: var(--ink-muted); line-height: 1.5; overflow-wrap: anywhere; }
  /* 自习桌 · 一起写 */
  .desk-together { font-size: 12px; color: #6b5a3e; background: #FFF9EC; border: 1px dashed #E2CBA0; border-radius: 9px; padding: 7px 10px; margin: 0 0 10px; line-height: 1.65; }
  .desk-together b { color: #8c2f22; }
  .desk-actions { flex-wrap: wrap; }
  #deskFocus { background: var(--blue); border-color: #26374a; }
  /* 月报与情绪报告 */
  .modal.report-modal { max-width: 820px; }
  .report-head { display: flex; align-items: flex-start; gap: 10px; flex-wrap: wrap; }
  .report-nav { display: inline-flex; align-items: center; gap: 4px; margin-left: auto; background: #F2E9D6; border: 1px solid var(--line); border-radius: 999px; padding: 3px; }
  .report-nav button { width: 28px; height: 28px; border: 0; border-radius: 50%; background: transparent; color: var(--ink-soft); font-size: 16px; cursor: pointer; }
  .report-nav button:hover { background: #FBF6EA; color: var(--red); }
  .report-nav button:disabled { opacity: .35; cursor: default; }
  .report-nav span { font-size: 12.5px; font-weight: 700; color: var(--ink); padding: 0 6px; min-width: 92px; text-align: center; }
  .report-lead { font-family: var(--font-title); font-size: 15px; line-height: 1.85; color: #4a3b2a; background: #FFF9EC; border: 1px dashed #E2CBA0; border-radius: 11px; padding: 10px 13px; margin: 10px 0 12px; }
  .report-stats { display: grid; grid-template-columns: repeat(4, 1fr); gap: 8px; margin-bottom: 12px; }
  .report-stat { background: #FFFDF7; border: 1px solid var(--line); border-radius: 11px; padding: 10px 8px; text-align: center; }
  .report-stat b { display: block; font-family: var(--font-title); font-weight: 900; font-size: 24px; color: #8c2f22; line-height: 1.2; }
  .report-stat span { font-size: 11px; color: var(--ink-muted); }
  .report-grid { display: grid; grid-template-columns: 1fr 1fr; gap: 10px; margin-bottom: 10px; }
  .report-card { background: #FFFDF7; border: 1px solid var(--line); border-radius: 12px; padding: 11px 13px; margin-bottom: 10px; }
  .report-grid .report-card { margin-bottom: 0; }
  .report-card h3 { font-family: var(--font-title); font-size: 14px; font-weight: 900; color: var(--ink); margin: 0 0 8px; letter-spacing: .02em; }
  .report-empty { text-align: center; padding: 18px 10px 12px; }
  .report-empty[hidden] { display: none; }
  .report-empty .re-ic { font-size: 34px; margin-bottom: 6px; }
  .report-empty b { display: block; font-family: var(--font-title); font-size: 15px; color: var(--ink); margin-bottom: 4px; }
  .report-empty p { font-size: 12px; color: var(--ink-soft); line-height: 1.7; margin: 0 0 10px; }
  .rm-bars { display: flex; flex-direction: column; gap: 6px; margin-bottom: 10px; }
  .rm-row { display: flex; align-items: center; gap: 7px; font-size: 12px; }
  .rm-row .rm-e { width: 22px; text-align: center; font-size: 15px; flex: 0 0 auto; }
  .rm-row .rm-n { width: 42px; flex: 0 0 auto; color: var(--ink-soft); }
  .rm-row .rm-track { flex: 1 1 auto; height: 9px; border-radius: 999px; background: #F1E9D7; overflow: hidden; }
  .rm-row .rm-fill { height: 100%; border-radius: 999px; background: linear-gradient(90deg, #efb39a, #a83a2a); }
  .rm-row.top .rm-n { font-weight: 800; color: var(--ink); }
  .rm-row .rm-c { width: 30px; text-align: right; color: var(--ink-muted); font-size: 11px; flex: 0 0 auto; }
  .report-mood-strip { display: flex; flex-wrap: wrap; gap: 3px; margin: 4px 0 8px; }
  .report-mood-strip .rm-day { width: 20px; height: 20px; border-radius: 5px; background: #F4EEDE; color: #c9bfa6; display: grid; place-items: center; font-size: 9px; line-height: 1; }
  .report-mood-strip .rm-day.has { background: #FFF4E0; border: 1px solid #EFD9B4; font-size: 12px; color: var(--ink); }
  .report-insight { font-size: 11.5px; color: #6b5a3e; line-height: 1.75; margin: 4px 0 0; }
  .report-muted { font-size: 11.5px; color: var(--ink-muted); line-height: 1.7; margin: 0; }
  .rw-chips { display: flex; flex-wrap: wrap; gap: 5px; margin-bottom: 8px; }
  .rw-chip { font-size: 12px; color: var(--ink-soft); background: #FBF3E2; border: 1px solid #E6DCC2; border-radius: 999px; padding: 2px 9px; }
  .rw-chip b { color: var(--red-deep); font-weight: 700; }
  .rw-sub { font-size: 10.5px; color: var(--ink-muted); margin: 8px 0 3px; font-weight: 700; letter-spacing: .04em; }
  .rq-list { display: flex; flex-direction: column; gap: 7px; max-height: 240px; overflow-y: auto; padding-right: 3px; }
  .rq-item { background: #FFF9EC; border: 1px solid #F0E2C8; border-radius: 9px; padding: 7px 10px; }
  .rq-item .rq-meta { font-size: 10.5px; color: #9a8664; display: flex; gap: 6px; align-items: center; margin-bottom: 2px; }
  .rq-item .rq-text { font-size: 12px; color: #4a3b2a; line-height: 1.75; white-space: pre-wrap; overflow-wrap: anywhere; }
  .report-note { font-size: 10.5px; color: var(--ink-muted); line-height: 1.7; margin: 6px 0 0; }
  .report-actions { justify-content: flex-end; margin-top: 12px; }
  /* 分享手账：本月小结类型 */
  .sh-types.three { grid-template-columns: repeat(3, 1fr); }
  @media (max-width: 640px) {
    .report-stats { grid-template-columns: repeat(2, 1fr); }
    .report-grid { grid-template-columns: 1fr; }
    .report-nav { margin-left: 0; }
    .sh-types, .sh-types.three { grid-template-columns: 1fr; }
  }



  /* ================= 日历/足迹视图 · 规划与情绪安全 ================= */
  /* 逾期：低饱和暖石色，不用告警红和 ⚠ */
  .due.late { color: #806a4f; background: #F7F0E3; border: 1px solid #E7DAC2; border-radius: 999px; padding: 1px 8px; font-weight: 600; }
  .due-banner .due-go { color: #806a4f; }
  .day-detail .dd-go.dd-report { background: #FFFDF7; color: var(--ink); border: 1px solid #D9CDB4; box-shadow: none; }
  .day-detail .dd-go.dd-report:hover { color: var(--red); border-color: var(--red); }
  .day-detail .dd-go[hidden] { display: none; }
  /* 1 周：未来也可点，提前看安排 */
  .wd-cell.future { opacity: .62; cursor: pointer; border-style: dashed; }
  .wd-cell.future:hover { transform: translateY(-2px); box-shadow: 0 6px 12px rgba(120, 92, 50, .12); }
  .wd-cell .wd-count.plan { color: #9a7a3e; }
  .wd-cell.rest { background: #EEF3E3; border-color: #C9D5B4; border-style: dashed; }
  .wd-cell.rest .wd-date, .wd-cell.rest .wd-dow, .wd-cell.rest .wd-count { color: #55643F; }
  .wd-cell.future.rest { opacity: .92; }
  .wd-cell.sel.future { opacity: 1; border-style: solid; }
  /* 年视图：未来周 & 已安排截止任务的小金点 */
  .yw-cell.future { background: #FBF7EE; border: 1px dashed #D8CBB0; opacity: .9; }
  .yw-cell.future:hover { transform: scale(1.1); box-shadow: none; }
  .yw-cell.has-plan { position: relative; }
  .yw-cell.has-plan::after { content: ""; position: absolute; right: -3px; bottom: -3px; width: 7px; height: 7px; border-radius: 50%; background: #C9A65A; border: 1.5px solid #fffdf4; }
  .yw-cell.has-leave { position: relative; }
  .yw-cell.has-leave::before { content: ""; position: absolute; left: -3px; top: -3px; width: 6px; height: 6px; border-radius: 50%; background: #7d9460; border: 1.5px solid #fffdf4; }
  .yw-cell.future.sel { background: #F4EBD8; }
  .yw-lab { width: 46px; }
  .heat-plan-note { margin: 8px 2px 0; font-size: 12px; color: #7c6c52; text-align: center; line-height: 1.6; }
  .heat-plan-note[hidden] { display: none; }
  /* 足迹空态/留白引导：保留日历格，不把整张卡变成空白 */
  .heat-empty { padding: 15px 14px 14px; margin-top: 12px; border: 1px dashed #E1D3B5; border-radius: 12px; background: #FCF8EE; }
  .heat-empty .e-ic { font-size: 26px; margin-bottom: 4px; }
  .heat-empty .e-t { font-size: 14px; margin-bottom: 4px; }
  .heat-empty .e-d { font-size: 12px; margin-bottom: 10px; }
  .heat-empty-actions { display: flex; justify-content: center; flex-wrap: wrap; gap: 8px; }
  .heat-empty-cta { font-size: 12.5px; padding: 7px 16px; box-shadow: 2px 2px 0 rgba(47,39,32,.14); }
  .heat-empty-cta.ghost { background: #FFFDF7; color: var(--ink); border: 1px solid #D9CDB4; box-shadow: none; }
  .heat-empty-cta.ghost:hover { color: var(--red); border-color: var(--red); }
  /* 任务列表：折叠 / 少量任务引导 / 空态按钮组 */
  .task-fold { text-align: center; padding: 12px 0 2px; }
  .task-fold[hidden] { display: none; }
  .task-fold .fold-note { font-size: 12px; color: var(--ink-soft); margin-bottom: 7px; line-height: 1.6; }
  .task-fold button { font: inherit; font-size: 12.5px; font-weight: 700; color: var(--ink); background: #FFFDF7; border: 1px dashed #C9B99A; border-radius: 999px; padding: 7px 18px; cursor: pointer; }
  .task-fold button:hover { color: var(--red); border-color: var(--red); background: #FFF6E0; }
  .few-hint { margin: 16px 0 2px; padding: 14px 16px; border: 1px dashed #DDCFB0; border-radius: 12px; background: rgba(253, 248, 234, .72); text-align: center; }
  .few-hint[hidden] { display: none; }
  .few-hint b { display: block; font-family: var(--font-title); font-size: 15px; color: var(--ink); margin-bottom: 4px; }
  .few-hint > span { font-size: 12.5px; color: var(--ink-soft); line-height: 1.7; }
  .few-hint .few-actions { display: flex; justify-content: center; gap: 8px; flex-wrap: wrap; margin-top: 10px; }
  .few-hint button { font: inherit; font-size: 12.5px; font-weight: 700; color: var(--ink); background: #FFFDF7; border: 1px solid #D9CDB4; border-radius: 999px; padding: 6px 14px; cursor: pointer; }
  .few-hint button:hover { color: var(--red); border-color: var(--red); }
  .few-hint button.primary { color: #FFF7EC; background: var(--red); border-color: var(--red-deep); }
  .few-hint button.primary:hover { color: #FFF7EC; filter: brightness(1.06); }
  .empty .empty-actions { display: flex; flex-wrap: wrap; justify-content: center; gap: 8px; margin: 10px 0 4px; }
  .empty .empty-actions button { margin-top: 0; border: 1px solid #D9CDB4; border-radius: 999px; padding: 7px 16px; background: #FFFDF7; color: var(--ink); }
  .empty .empty-actions button.primary { background: var(--red); color: #FFF7EC; border-color: var(--red-deep); }
  .empty .empty-actions button:hover { color: var(--red); border-color: var(--red); }
  .empty .empty-actions button.primary:hover { color: #FFF7EC; }
  .empty .empty-sample { margin-top: 8px; }
  .stats-cal-tag { display: inline-block; margin-left: 6px; padding: 1px 8px; border: 1px solid #E0D2B4; border-radius: 999px; font-family: var(--font-body); font-size: 10.5px; font-weight: 700; color: #8a7b60; letter-spacing: .08em; vertical-align: middle; }
  @media (max-width: 640px) {
    .yw-lab { width: 38px; font-size: 9px; }
    .heat-plan-note { font-size: 11.5px; }
  }

  /* ================= 完成反馈 / 自动保存 / 子任务 / 随手记 ================= */
  .task-stamp {
    position: absolute; right: 46px; top: 6px; z-index: 2; pointer-events: none;
    padding: 2px 8px; border: 1.5px solid var(--red); border-radius: 6px;
    color: var(--red); background: rgba(255, 253, 244, .94);
    font-family: var(--font-title); font-size: 12px; font-weight: 900; letter-spacing: .08em;
    transform: rotate(-8deg); animation: taskStampIn 1.1s ease forwards;
  }
  @keyframes taskStampIn {
    0% { opacity: 0; transform: scale(1.55) rotate(-8deg); }
    26% { opacity: 1; transform: scale(.94) rotate(-8deg); }
    42% { transform: scale(1) rotate(-8deg); }
    100% { opacity: 0; transform: scale(1) rotate(-8deg); }
  }
  #tasks li { position: relative; }

  /* 编辑自动保存状态 / 本机草稿提示 */
  .drawer-foot { flex-wrap: wrap; row-gap: 6px; }
  .drawer-foot .save-state {
    font: inherit; font-size: 11.5px; font-weight: 600; color: var(--ink-soft);
    background: transparent; border: 0; padding: 2px 3px; cursor: pointer; text-align: left; line-height: 1.5;
  }
  .drawer-foot .save-state[hidden] { display: none; }
  .drawer-foot .save-state.dirty, .drawer-foot .save-state.saving { color: #8a7a5c; }
  .drawer-foot .save-state.saved { color: #5f7a4c; }
  .drawer-foot .save-state.warn { color: #8a6f52; }
  .drawer-foot .save-state.error { color: #9a5b45; text-decoration: underline dotted; text-underline-offset: 2px; }

  /* ================= 标签筛选 / 分组 / 子任务编辑 ================= */
  .tag-bar { display: flex; flex-wrap: wrap; gap: 6px; margin: 2px 0 10px; align-items: center; }
  .tag-bar[hidden] { display: none; }
  .tag-bar .tag-pick { font: inherit; font-size: 12px; font-weight: 600; color: #6d6250; background: #FBF5E7; border: 1px solid #E3D6BA; border-radius: 999px; padding: 4px 10px; cursor: pointer; }
  .tag-bar .tag-pick:hover { color: var(--red); border-color: var(--red); }
  .tag-bar .tag-pick.on { background: var(--red-wash); color: var(--red-deep); border-color: var(--red); }
  .tag-bar .tag-all { background: transparent; border-style: dashed; }
  .tag-bar .tag-note { font-size: 11px; color: var(--ink-muted); margin-left: 2px; }
  .meta .tag { cursor: pointer; }
  .meta .tag:hover { text-decoration: underline; }
  #tasks li.group-head { list-style: none; display: flex !important; align-items: baseline; gap: 8px; padding: 12px 2px 4px !important; border: 0 !important; background: transparent !important; box-shadow: none !important; }
  #tasks li.group-head .group-name { font-family: var(--font-title); font-size: 14px; font-weight: 900; color: var(--ink); }
  #tasks li.group-head .group-count { font-size: 11.5px; color: var(--ink-muted); }
  #tasks li.group-head .group-rule { flex: 1 1 auto; height: 1px; background: #E7DDC8; align-self: center; }
  .subtools { display: inline-flex; align-items: center; gap: 1px; flex: 0 0 auto; }
  .subedit, .submove { background: none; border: 0; color: #b7aa8d; cursor: pointer; font-size: 12px; line-height: 1; padding: 2px 3px; }
  .subedit:hover, .submove:hover { color: var(--red); }
  #drawerSubs .subs { margin: 4px 0 6px; }
  #drawerSubs .subadd input { font-size: 13.5px; }

  /* ================= 随手记 / 碎碎念（轻量情绪笔记） ================= */
  .memo-modal { max-width: 560px; }
  .memo-modal h2 { display: flex; align-items: baseline; gap: 8px; flex-wrap: wrap; }
  .memo-modal .memo-sub { font-family: var(--font-body); font-size: 12px; font-weight: 600; color: var(--ink-muted); letter-spacing: .08em; }
  .memo-moods { display: flex; flex-wrap: wrap; gap: 6px; margin: 8px 0 10px; }
  .memo-moods button { font: inherit; font-size: 12px; color: #6d6250; background: #FBF5E7; border: 1px solid #E3D6BA; border-radius: 999px; padding: 5px 11px; cursor: pointer; }
  .memo-moods button:hover { color: var(--red); border-color: var(--red); }
  .memo-moods button.on { background: var(--red-wash); color: var(--red-deep); border-color: var(--red); font-weight: 700; }
  .memo-modal #memoText { width: 100%; box-sizing: border-box; min-height: 104px; resize: vertical; font-family: var(--font-hand); font-size: 15px; line-height: 1.75; color: var(--ink); background: #FFFDF7; border: 1px solid #E3D6BA; border-radius: 8px; padding: 10px 12px; }
  .memo-modal #memoText:focus { outline: none; border-color: var(--red); box-shadow: 0 0 0 3px var(--red-wash); }
  .memo-row { display: flex; align-items: center; justify-content: space-between; gap: 10px; margin: 8px 0 12px; }
  .memo-row .muted { font-size: 12px; color: var(--ink-soft); min-height: 16px; }
  .memo-row .muted.err { color: #9a5b45; }
  .memo-row .muted.ok { color: #5f7a4c; }
  .memo-list-head { display: flex; align-items: baseline; justify-content: space-between; gap: 8px; border-top: 1px dashed #E0D2B4; padding-top: 10px; font-size: 13px; color: var(--ink); }
  .memo-list-head .muted { font-size: 11.5px; color: var(--ink-muted); }
  .memo-list { max-height: 32vh; overflow-y: auto; margin-top: 8px; display: flex; flex-direction: column; gap: 8px; }
  .memo-item { position: relative; padding: 9px 28px 9px 12px; background: #FBF6EA; border: 1px solid #E9DDC6; border-radius: 10px; }
  .memo-item .memo-meta { display: flex; gap: 8px; align-items: center; font-size: 11.5px; color: var(--ink-muted); margin-bottom: 4px; }
  .memo-item .memo-mood { padding: 1px 7px; background: #FFFDF7; border: 1px solid #E3D6BA; border-radius: 999px; color: #7d6d54; }
  .memo-item .memo-body { font-family: var(--font-hand); font-size: 14px; line-height: 1.75; color: var(--ink); white-space: pre-wrap; overflow-wrap: anywhere; }
  .memo-item .memo-del { position: absolute; right: 6px; top: 3px; border: 0; background: transparent; color: #b9aa8c; cursor: pointer; font-size: 15px; padding: 2px 6px; }
  .memo-item .memo-del:hover { color: var(--red); }
  .memo-empty { font-size: 12.5px; color: var(--ink-soft); text-align: center; padding: 18px 10px; line-height: 1.85; }

  /* 查看栏第三项（分组）与底栏按钮：窄屏换行，不挤压搜索 */
  .viewbar > .field:nth-child(3) { grid-column: 1 / -1; display: flex; align-items: center; gap: 10px; }
  #groupSeg button { font-size: 13px; padding: 4px 9px; }
  .foot-actions { flex-wrap: wrap; row-gap: 4px; }

  /* ================= 导出前确认 / 临时有效期链接 / 批量导出 ================= */
  .ec-modal { max-width: 520px; }
  .ec-list { margin: 8px 0 10px; padding: 0; list-style: none; }
  .ec-list li { position: relative; padding: 6px 0 6px 18px; font-size: 13px; line-height: 1.65; color: #463a2c; border-bottom: 1px dashed #ece2cc; }
  .ec-list li::before { content: "·"; position: absolute; left: 4px; color: var(--red); font-weight: 900; }
  .ec-risk { margin: 8px 0 10px; padding: 9px 12px; border: 1px dashed #E3C7AD; border-radius: 9px; background: #FBF3E7; font-size: 12.5px; color: #7a5636; line-height: 1.7; }
  .ec-risk[hidden] { display: none; }
  .ec-risk b { display: block; margin-bottom: 2px; color: #7a4a2a; }
  .ec-risk ul { margin: 3px 0 0; padding-left: 18px; }
  .ec-risk li { margin: 2px 0; }
  .ec-tick { margin: 8px 0 4px; font-size: 13px; line-height: 1.65; align-items: flex-start; }
  .ec-tick input { margin-top: 4px; }
  .ec-actions { margin-top: 12px; }
  .ec-actions .stats-btn { min-height: 38px; }
  .sh-temp { margin-top: 14px; padding-top: 10px; border-top: 1px dashed #E0D2B4; }
  .sh-temp .hint { font-size: 12px; margin: 4px 0 6px; }
  .sh-temp-row { display: flex; align-items: center; gap: 8px; flex-wrap: wrap; }
  .sh-temp-row select { font: inherit; font-size: 12.5px; color: #5c503f; background: #FFFDF7; border: 1px solid #D9CDB4; border-radius: 8px; padding: 6px 8px; flex: 1 1 0; width: auto; min-width: 0; max-width: 100%; }
  .sh-link-box { margin-top: 8px; padding: 8px 10px; border: 1px dashed #D8C9A8; border-radius: 9px; background: #FBF6EA; }
  .sh-link-box[hidden] { display: none; }
  .sh-link-box input { width: 100%; box-sizing: border-box; font: inherit; font-size: 12px; color: #463a2c; background: #FFFDF7; border: 1px solid #E3D6BA; border-radius: 7px; padding: 6px 8px; margin-bottom: 6px; }
  .sh-link-box .hint { margin: 4px 0 0; }
  .sh-btn.danger { color: #9a4a35; border-color: #E3C4B6; }
  .sh-link-list { margin-top: 8px; display: flex; flex-direction: column; gap: 6px; }
  .sh-link-item { display: flex; align-items: center; gap: 6px; flex-wrap: wrap; font-size: 12px; color: #6d6250; background: #FBF6EA; border: 1px solid #EDE2CB; border-radius: 8px; padding: 6px 8px; }
  .sh-link-item .sl-meta { flex: 1 1 auto; min-width: 0; line-height: 1.5; }
  .sh-link-item button { font: inherit; font-size: 11.5px; color: var(--ink); background: #FFFDF7; border: 1px solid #D9CDB4; border-radius: 999px; padding: 2px 9px; cursor: pointer; }
  .sh-link-item button:hover { color: var(--red); border-color: var(--red); }
  .weekly-batch, .weekly-text-row { display: flex; align-items: center; gap: 8px; flex-wrap: wrap; margin-top: 8px; font-size: 12px; color: var(--ink-soft); }
  .weekly-batch label { display: inline-flex; align-items: center; gap: 5px; }
  .weekly-text-row .tape-btn { font-size: 12px; padding: 4px 10px; }
  .report-export-row { display: flex; align-items: center; gap: 7px; flex-wrap: wrap; margin-top: 10px; font-size: 12px; color: var(--ink-soft); }
  .report-export-row .re-label { font-size: 11.5px; color: var(--ink-muted); letter-spacing: .08em; }
  .report-export-row .tape-btn { font-size: 12px; padding: 4px 10px; }
  @media (max-width: 640px) {
  .sh-temp-row select { flex: 1 1 0; width: auto; min-width: 0; max-width: 100%; }
    .report-export-row .tape-btn { font-size: 11.5px; }
  }

  /* ================= 手账质感加固 / 低负担主题 / 字号留白 / 移动触控 ================= */
  /* 新增低饱和配色：暖棕 / 雾蓝（更安静、不刺眼） */
  body[data-accent="warm"] { --red: #8C6A4F; --red-deep: #6F533D; --red-soft: #EFE4D6; --accent-shadow: rgba(140, 106, 79, .26); --red-wash: rgba(140, 106, 79, .10); --red-rgb: 140, 106, 79; --gold: #C49A5C; --tape: rgba(196, 154, 92, .42); }
  body[data-accent="mist"] { --red: #5E6F7D; --red-deep: #485663; --red-soft: #E4EAED; --accent-shadow: rgba(94, 111, 125, .25); --red-wash: rgba(94, 111, 125, .10); --red-rgb: 94, 111, 125; --gold: #B79B6A; --tape: rgba(183, 155, 106, .42); }

  /* 手账纸感：纸张纤维噪点 + 虚线内框 + 叠页硬边 + 和纸胶带；省电极简/关闭纹理时不生效 */
  :root {
    --paper-grain: url("data:image/svg+xml;utf8,<svg xmlns='http://www.w3.org/2000/svg' width='120' height='120'><filter id='p'><feTurbulence type='fractalNoise' baseFrequency='0.9' numOctaves='3' stitchTiles='stitch'/></filter><rect width='120' height='120' filter='url(%23p)' opacity='0.11'/></svg>");
  }
  body:not(.lite-mode):not(.no-texture) .sheet { background-image: var(--paper-grain); }
  body:not(.lite-mode):not(.no-texture).theme-lined .sheet { background-image: var(--paper-grain), repeating-linear-gradient(to bottom, transparent 0 30px, rgba(140, 120, 80, .16) 30px 31px); }
  body:not(.lite-mode):not(.no-texture).theme-grid .sheet { background-image: var(--paper-grain), repeating-linear-gradient(to bottom, transparent 0 23px, rgba(140, 120, 80, .13) 23px 24px), repeating-linear-gradient(to right, transparent 0 23px, rgba(140, 120, 80, .13) 23px 24px); }
  body:not(.lite-mode):not(.no-texture) .modal { background-image: var(--paper-grain), repeating-linear-gradient(92deg, rgba(160, 140, 100, .035) 0 1px, transparent 1px 6px); }
  body:not(.lite-mode):not(.no-texture) .drawer { background-image: var(--paper-grain), repeating-linear-gradient(92deg, rgba(160, 140, 100, .035) 0 1px, transparent 1px 6px); }
  body:not(.lite-mode):not(.no-texture) .sheet { outline: 1px dashed rgba(120, 100, 60, .22); outline-offset: -8px; }
  body:not(.lite-mode):not(.no-texture) .composer::before {
    content: ""; position: absolute; left: 28px; top: -8px; width: 94px; height: 18px; z-index: 2; pointer-events: none;
    background: var(--tape); opacity: .9; transform: rotate(-2.4deg); border-radius: 2px;
    border-left: 2px dashed rgba(255, 253, 244, .45); border-right: 2px dashed rgba(255, 253, 244, .45);
  }
  @media (min-width: 861px) {
    body:not(.lite-mode):not(.no-texture) .sheet {
      box-shadow: 5px 5px 0 rgba(47, 39, 32, .10), 9px 9px 0 -2px #EADFC9, 9px 9px 0 -1px #D8CBB0, 13px 13px 0 -3px #E5DAC2, 13px 13px 0 -2px #D2C4A8;
    }
  }
  /* 纸质手账的小装饰：页眉手写便签、章节手绘分隔 */
  body:not(.lite-mode):not(.no-texture) header h1::after {
    content: "· 手账"; font-family: var(--font-hand); font-size: .42em; font-weight: 400; color: var(--ink-muted);
    letter-spacing: .08em; margin-left: 8px; vertical-align: middle; opacity: .75;
  }

  /* ---------- 字号（标准 / 大 / 特大） ---------- */
  body[data-fs="l"] .title { font-size: 20px !important; line-height: 1.55; }
  body[data-fs="xl"] .title { font-size: 23px !important; line-height: 1.5; }
  body[data-fs="l"] .meta { font-size: 13.5px; }
  body[data-fs="xl"] .meta { font-size: 14.5px; }
  body[data-fs="l"] #title, body[data-fs="l"] #search { font-size: 18px; }
  body[data-fs="xl"] #title, body[data-fs="xl"] #search { font-size: 20px; }
  body[data-fs="l"] #notes { font-size: 16px; line-height: 1.9; }
  body[data-fs="xl"] #notes { font-size: 17.5px; line-height: 1.95; }
  body[data-fs="l"] .hint, body[data-fs="l"] .drawer-hint, body[data-fs="l"] .hint.lite-hint { font-size: 13.5px; }
  body[data-fs="xl"] .hint, body[data-fs="xl"] .drawer-hint, body[data-fs="xl"] .hint.lite-hint { font-size: 14.5px; }
  body[data-fs="l"] .sub, body[data-fs="l"] .subadd input { font-size: 15px; }
  body[data-fs="xl"] .sub, body[data-fs="xl"] .subadd input { font-size: 16.5px; }
  body[data-fs="l"] .modal li, body[data-fs="l"] .modal p { font-size: 15.5px; line-height: 1.8; }
  body[data-fs="xl"] .modal li, body[data-fs="xl"] .modal p { font-size: 17px; line-height: 1.85; }
  body[data-fs="l"] .tag-pick, body[data-fs="l"] .chip { font-size: 13.5px; }
  body[data-fs="xl"] .tag-pick, body[data-fs="xl"] .chip { font-size: 14.5px; }
  body[data-fs="l"] .memo-body { font-size: 15px; }
  body[data-fs="xl"] .memo-body { font-size: 16.5px; }
  body[data-fs="l"] .memo-modal #memoText { font-size: 16px; }
  body[data-fs="xl"] .memo-modal #memoText { font-size: 17.5px; }
  body[data-fs="l"] .day-detail { font-size: 13.5px; }
  body[data-fs="xl"] .day-detail { font-size: 14.5px; }
  body[data-fs="l"] .sh-priv-opt b, body[data-fs="l"] .sh-type b { font-size: 14.5px; }
  body[data-fs="xl"] .sh-priv-opt b, body[data-fs="xl"] .sh-type b { font-size: 16px; }
  body[data-fs="l"] .sh-field input, body[data-fs="l"] .sh-field textarea { font-size: 14.5px; }
  body[data-fs="xl"] .sh-field input, body[data-fs="xl"] .sh-field textarea { font-size: 15.5px; }
  body[data-fs="l"] .set-label, body[data-fs="l"] .sh-check { font-size: 14.5px; }
  body[data-fs="xl"] .set-label, body[data-fs="xl"] .sh-check { font-size: 15.5px; }

  /* ---------- 宽松排版（留白） ---------- */
  body.roomy .sheet { padding: 34px 38px 32px 56px; }
  body.roomy header { margin-bottom: 28px; }
  body.roomy .composer { margin-bottom: 16px; }
  body.roomy .chips { gap: 8px; margin-top: 14px; }
  body.roomy .viewbar { margin-top: 24px; padding-top: 18px; gap: 16px 20px; }
  body.roomy #tasks li { padding-top: 16px; padding-bottom: 16px; }
  body.roomy .title { line-height: 1.75; }
  body.roomy .meta { margin-top: 11px; gap: 10px; }
  body.roomy .sub { padding: 6px 0; }
  body.roomy .subs { margin: 8px 0 4px; padding: 6px 0 6px 10px; }
  body.roomy .empty { padding: 40px 0 42px; }
  body.roomy .rail-card { padding: 18px 18px 16px; margin-bottom: 16px; }
  body.roomy .modal { padding: 30px 32px 24px; }
  body.roomy .modal li { padding: 10px 0; }
  body.roomy .drawer { padding-left: 34px; padding-right: 34px; }
  body.roomy .drawer-foot { padding-top: 18px; }
  body.roomy .sh-field { margin-bottom: 16px; }
  body.roomy .sh-sec { margin: 18px 0 8px; }
  body.roomy .day-detail { padding: 12px 14px; }
  body.roomy .wd-cell { padding: 14px 6px 12px; gap: 7px; }
  body.roomy .yw-row { margin-bottom: 5px; }
  body.roomy .memo-item { padding: 13px 30px 13px 16px; }
  body.roomy .memo-list { gap: 11px; }
  body.roomy .foot-actions { gap: 18px; }
  @media (max-width: 640px) {
    body.roomy .sheet { padding: 28px 16px 24px 34px; }
    body.roomy .modal { padding: 24px 18px 20px; }
    body.roomy .drawer { padding-left: 20px; padding-right: 20px; }
  }

  /* ---------- 滑动手势提示 ---------- */
  .swipe-hint { display: none; }
  @media (max-width: 860px), (pointer: coarse) {
    .swipe-hint { display: block; text-align: center; font-size: 11px; color: var(--ink-muted); margin: 7px 0 2px; letter-spacing: .03em; line-height: 1.5; }
  }

  /* ---------- 移动端 / 触控：扩大热区、保留视觉轻巧 ---------- */
  @media (max-width: 860px), (pointer: coarse) {
    button, a, select, input[type="checkbox"], [role="button"] { touch-action: manipulation; }
    .check { width: 40px; height: 40px; min-width: 40px; font-size: 18px; }
    .actions { opacity: 1; }
    .actions button { min-height: 38px; min-width: 40px; padding: 0 8px; font-size: 13px; display: inline-flex; align-items: center; justify-content: center; }
    .tag-act, .subdel, .subedit, .submove { min-width: 38px; min-height: 38px; padding: 6px; font-size: 15px; display: inline-flex; align-items: center; justify-content: center; }
    .sub { gap: 4px; }
    .chip { min-height: 38px; padding: 7px 12px; }
    .sortseg button { min-height: 40px; padding: 8px 10px; }
    .hc-range button { min-height: 38px; padding: 7px 10px; }
    .sh-mini, .sh-help, .sh-quick { min-height: 40px; }
    .sh-help { min-width: 40px; display: inline-flex; align-items: center; justify-content: center; }
    .sh-mini { display: inline-flex; align-items: center; justify-content: center; padding: 8px 14px; }
    .due-x { width: 40px; height: 40px; }
    .memo-del { min-width: 38px; min-height: 38px; font-size: 18px; top: 1px; right: 2px; display: inline-flex; align-items: center; justify-content: center; }
    .day-detail .dd-go { min-height: 38px; padding: 8px 14px; }
    .foot-actions { gap: 6px 16px; }
    .foot-actions button, .foot-actions a { min-height: 40px; padding: 8px 2px; display: inline-flex; align-items: center; }
    .tag-bar .tag-pick { min-height: 38px; padding: 8px 12px; font-size: 13px; }
    .weekly-nav button, .report-nav button { min-height: 40px; min-width: 40px; }
    .yw-cell { width: 30px; height: 30px; }
    .wd-cell { min-height: 84px; }
    .memo-moods button { min-height: 38px; padding: 8px 12px; }
    .sh-seg button, .sh-step, .sh-btn, .sh-type { min-height: 40px; }
    .taglist button { min-height: 42px; }
    .mark-btn { min-height: 38px; }
    .bn-item { min-height: 54px; }
    .more-menu button, .more-menu a { min-height: 44px; }
    .modal .cancel, .drawer .cancel, .stats-btn, .tape-btn, .stamp-btn, .btn-paper, .btn-ghost { min-height: 40px; }
    .memo-item .memo-body { line-height: 1.85; }
  }

  /* ================= 分级加载 / 备份提醒与备份中心 / 省流量 ================= */
  .load-state {
    display: flex; align-items: center; gap: 8px; flex-wrap: wrap;
    margin: 0 0 10px; padding: 8px 12px; border: 1px dashed #E3D2AE; border-radius: 9px;
    background: #FBF6EA; font-size: 12.5px; line-height: 1.6; color: #7c6c52;
  }
  .load-state[hidden] { display: none; }
  .load-state.slow { background: #FBF2DE; border-color: #E3C99B; color: #7a5a32; }
  .load-state.error { background: #FBF1EC; border-color: #E8C9B8; color: #7a4a36; }
  .load-spin { width: 14px; height: 14px; border-radius: 50%; border: 2px solid rgba(var(--red-rgb), .25); border-top-color: var(--red); animation: loadSpin .8s linear infinite; flex: 0 0 auto; }
  @keyframes loadSpin { to { transform: rotate(360deg); } }
  .load-state.error .load-spin { display: none; }
  .load-retry { font: inherit; font-size: 12px; color: var(--red); background: #FFFDF7; border: 1px solid rgba(var(--red-rgb), .4); border-radius: 999px; padding: 4px 12px; cursor: pointer; margin-left: auto; }
  .load-retry[hidden] { display: none; }
  #tasks .skeleton-row { list-style: none; }
  .load-error .hint { font-size: 12px; color: var(--ink-muted); margin: 4px 0 10px; line-height: 1.7; }
  .load-error .actions-row { display: flex; justify-content: center; gap: 8px; flex-wrap: wrap; }
  .backup-reminder {
    display: flex; flex-wrap: wrap; align-items: center; gap: 6px 10px;
    margin: 0 0 12px; padding: 9px 12px; border: 1px dashed #D9C7A4; border-radius: 10px;
    background: #FBF6EA; font-size: 12.5px; line-height: 1.65; color: #6e5c42;
  }
  .backup-reminder[hidden] { display: none; }
  .backup-reminder b { font-family: var(--font-title); color: #5a4430; }
  .backup-reminder .br-text { flex: 1 1 240px; min-width: 0; }
  .backup-reminder button { font: inherit; font-size: 12px; font-weight: 700; color: var(--ink); background: #FFFDF7; border: 1px solid #D9CDB4; border-radius: 999px; padding: 5px 12px; cursor: pointer; }
  .backup-reminder button.primary { color: #FFF7EC; background: var(--red); border-color: var(--red-deep); }
  .backup-reminder button:hover { border-color: var(--red); color: var(--red); }
  .backup-reminder button.primary:hover { color: #FFF7EC; filter: brightness(1.05); }
  .backup-modal { max-width: 580px; }
  .backup-auto, .backup-last { margin: 9px 0; padding: 10px 12px; border: 1px dashed #E1D3B5; border-radius: 10px; background: #FCF8EE; font-size: 13px; line-height: 1.7; color: #544735; }
  .backup-auto b, .backup-last b { display: block; font-family: var(--font-title); font-size: 13.5px; color: #4a3626; margin-bottom: 2px; }
  .backup-auto .hint { display: block; font-size: 11.5px; color: var(--ink-muted); margin-top: 3px; line-height: 1.65; }
  .backup-grid { display: grid; grid-template-columns: repeat(2, minmax(0, 1fr)); gap: 8px; margin: 10px 0; }
  .backup-grid a { display: flex; align-items: center; justify-content: center; text-align: center; text-decoration: none; min-height: 44px; padding: 8px 10px; font-size: 12.5px; line-height: 1.5; }
  .backup-actions { display: flex; flex-wrap: wrap; gap: 8px; align-items: center; margin-top: 12px; }
  .backup-actions .stats-btn { min-height: 38px; font-size: 13px; padding: 0 16px; }
  .backup-actions a.tape-btn { text-decoration: none; display: inline-flex; align-items: center; min-height: 38px; padding: 0 12px; font-size: 12.5px; }
  /* 省流量模式：不显示装饰/贴纸/纸屑，骨架屏不闪动 */
  body.data-saver .decor-layer, body.data-saver .sticker-mark, body.data-saver .stickers,
  body.data-saver .decor-fab, body.data-saver .paper-menu, body.data-saver .stamp-pop,
  body.data-saver .confetti { display: none !important; }
  body.data-saver .skeleton-line { animation: none; background: #efe6cf; }
  body.data-saver .load-spin { animation-duration: 1.6s; }
  @media (max-width: 640px) {
    .backup-grid { grid-template-columns: 1fr; }
    .backup-actions .tape-btn, .backup-actions a.tape-btn { flex: 1 1 auto; justify-content: center; }
  }

  /* ================= 休息小事 / 复盘模板 / 周复盘速览 / 场景模板 ================= */
  .rest-quick { margin-top: 5px; }
  .rest-quick .more-toggle { font-size: 12px; color: #6b7a56; border-bottom-color: rgba(107,122,86,.45); }
  .rest-quick .more-toggle:hover { color: #4f603d; }
  .rest-panel { margin-top: 7px; padding: 9px 11px; border: 1px dashed #CBD3B8; border-radius: 10px; background: #F7F8EC; }
  .rest-panel[hidden] { display: none; }
  .rest-title { font-size: 12px; color: #5f6b4d; margin-bottom: 6px; line-height: 1.65; }
  .rest-chips { display: flex; flex-wrap: wrap; gap: 6px; margin-bottom: 5px; }
  .rest-chips button { font: inherit; font-size: 12px; color: #546044; background: #FFFDF7; border: 1px solid #CBD3B8; border-radius: 999px; padding: 5px 11px; cursor: pointer; }
  .rest-chips button:hover { background: #EEF2E2; border-color: #8d9c72; }
  .rest-panel .hint { font-size: 11px; color: #8a8f72; line-height: 1.6; margin: 0; }
  .review-tpls { display: flex; flex-wrap: wrap; gap: 5px; margin: 0 0 7px; }
  .review-tpls button { font: inherit; font-size: 11.5px; color: #6d6250; background: #FBF5E7; border: 1px dashed #D9C7A4; border-radius: 999px; padding: 4px 10px; cursor: pointer; }
  .review-tpls button:hover { color: var(--red); border-color: var(--red); background: #FFF6E0; }
  .weekly-review { margin: 10px 0 2px; padding: 10px 12px; border: 1px dashed #E1D3B5; border-radius: 10px; background: #FCF8EE; font-size: 12.5px; color: #544735; }
  .weekly-review .wr-title { font-family: var(--font-title); font-size: 13.5px; font-weight: 900; color: var(--ink); margin-bottom: 6px; }
  .weekly-review .wr-grid { display: grid; grid-template-columns: repeat(4, minmax(0, 1fr)); gap: 7px; margin-bottom: 7px; }
  .weekly-review .wr-stat { background: #FFFDF7; border: 1px solid #EADFC8; border-radius: 9px; padding: 6px 5px; text-align: center; }
  .weekly-review .wr-stat b { display: block; font-family: var(--font-title); font-size: 17px; color: var(--red); line-height: 1.25; }
  .weekly-review .wr-stat span { font-size: 10.5px; color: var(--ink-muted); line-height: 1.4; }
  .weekly-review .wr-note { font-size: 11.5px; color: var(--ink-muted); line-height: 1.7; margin: 4px 0 2px; }
  .weekly-review .wr-sub { font-size: 11.5px; font-weight: 700; color: #6d5b43; margin: 7px 0 3px; }
  .weekly-review .wr-row { display: flex; align-items: center; gap: 7px; margin: 3px 0; font-size: 11.5px; }
  .weekly-review .wr-lab { flex: 0 0 82px; overflow: hidden; text-overflow: ellipsis; white-space: nowrap; }
  .weekly-review .wr-bar { flex: 1 1 auto; height: 8px; background: #EFE6D2; border-radius: 999px; overflow: hidden; }
  .weekly-review .wr-bar i { display: block; height: 100%; background: var(--red); opacity: .68; border-radius: 999px; }
  .weekly-review .wr-val { flex: 0 0 auto; color: var(--ink-muted); min-width: 50px; text-align: right; }
  .weekly-review .wr-rest { margin-top: 6px; padding: 5px 8px; border-radius: 7px; background: #EEF3E3; color: #566344; font-size: 11.5px; line-height: 1.6; }
  .weekly-review .wr-actions { display: flex; flex-wrap: wrap; align-items: center; gap: 6px 10px; margin-top: 8px; padding-top: 7px; border-top: 1px dashed #E6DAC2; }
  .weekly-review .wr-actions .bc-link { font-size: 12px; }
  .weekly-review .wr-action-tip { font-size: 11px; color: var(--ink-muted); line-height: 1.6; }
  .weekly-review .wr-moods { margin-top: 6px; font-size: 11.5px; color: #6d5b43; line-height: 1.7; }
  .weekly-mode { display: flex; justify-content: center; flex-wrap: wrap; gap: 6px; margin: 2px 0 8px; }
  .weekly-mode button { font: inherit; font-size: 12px; color: #6d6656; background: #FBF5E7; border: 1px solid #E3D5B8; border-radius: 999px; padding: 4px 14px; cursor: pointer; }
  .weekly-mode button.on { background: var(--red); color: #FFF7EC; border-color: var(--red); font-weight: 700; }
  @media (max-width: 640px) {
    .weekly-review .wr-grid { grid-template-columns: repeat(2, minmax(0, 1fr)); }
    .weekly-review { padding: 9px 9px; }
  }

  /* ================= 桌角纸花 · 今日一页 ================= */
  .nook-modal { max-width: 760px; }
  .nook-grid { display: grid; grid-template-columns: minmax(0, 1fr) minmax(0, 1.05fr); gap: 16px; align-items: start; margin: 12px 0 8px; }
  .nook-plant { background: linear-gradient(180deg, #f9f4e6, #f3ead4); border: 1px dashed #d9c9a8; border-radius: 14px; padding: 12px 14px 14px; text-align: center; position: relative; overflow: hidden; }
  .nook-plant::before { content: ""; position: absolute; inset: 7px; border: 1px solid rgba(158, 66, 50, .08); border-radius: 10px; pointer-events: none; }
  .plant-art { width: 210px; max-width: 80%; margin: 0 auto 4px; }
  .plant-art svg { display: block; width: 100%; height: auto; overflow: visible; }
  .plant-sway { transform-origin: 120px 188px; animation: plantSway 7s ease-in-out infinite; }
  @keyframes plantSway { 0%, 100% { transform: rotate(-1.6deg); } 50% { transform: rotate(1.8deg); } }
  .plant-stage { font-family: var(--font-title); font-size: 17px; font-weight: 900; color: var(--ink); }
  .plant-note { font-size: 12px; color: var(--ink-soft); line-height: 1.7; margin: 3px 0 8px; min-height: 20px; }
  .plant-chips { display: flex; justify-content: center; flex-wrap: wrap; gap: 6px; margin-bottom: 8px; }
  .plant-chips .pc { font-size: 11.5px; color: #5e6b4d; background: #fffdf7; border: 1px solid #d9dcc9; border-radius: 999px; padding: 3px 10px; }
  .plant-chips .pc b { color: #4f603d; font-family: var(--font-title); font-size: 14px; }
  .plant-next { font-size: 11.5px; color: #7a6a50; background: #fff8e6; border: 1px dashed #e3d2ae; border-radius: 8px; padding: 6px 9px; line-height: 1.6; }
  .nook-day { min-width: 0; }
  .day-page { position: relative; background: #fffdf4; border: 1px solid #e2d5ba; border-radius: 12px; padding: 14px 15px 11px; box-shadow: 4px 4px 0 rgba(47, 39, 32, .10); overflow: hidden; }
  .day-page::before { content: ""; position: absolute; inset: 6px; border: 1px dashed rgba(158, 66, 50, .20); border-radius: 8px; pointer-events: none; }
  .day-page .dp-tape { position: absolute; top: -1px; left: 50%; transform: translateX(-50%) rotate(-2deg); width: 74px; height: 15px; background: rgba(238, 219, 148, .85); border-radius: 2px; }
  .day-page .dp-top { display: flex; align-items: center; gap: 8px; font-size: 11.5px; color: #8a7d63; font-weight: 700; padding-top: 6px; position: relative; }
  .day-page .dp-tag { margin-left: auto; font-size: 10.5px; color: #fff; background: var(--red); border-radius: 999px; padding: 2px 8px; font-weight: 800; }
  .day-page .dp-title { font-family: var(--font-title); font-size: 20px; line-height: 1.45; color: #8c2f22; margin: 8px 0 6px; font-weight: 900; position: relative; }
  .day-page .dp-line { font-size: 12.5px; color: var(--ink-soft); line-height: 1.75; position: relative; }
  .day-page .dp-mood { display: inline-flex; align-items: center; gap: 4px; margin-top: 5px; font-size: 12px; color: #6d5b43; background: #fbf3e2; border-radius: 999px; padding: 2px 9px; }
  .day-page .dp-note { position: relative; margin-top: 8px; font-family: var(--font-title); font-size: 13px; line-height: 1.75; color: #4a4438; background: #fbf3df; border-left: 3px solid #d39a3c; border-radius: 0 8px 8px 0; padding: 7px 9px; min-height: 20px; }
  .day-page .dp-foot { display: flex; align-items: center; margin-top: 10px; padding-top: 7px; border-top: 1px dashed #e2d5ba; font-size: 10.5px; color: #9d9179; position: relative; }
  .day-page .dp-seal { margin-left: auto; width: 42px; height: 42px; border: 1.5px solid var(--red); border-radius: 8px; color: var(--red); font: 900 11px/1.2 var(--font-title); display: grid; place-items: center; text-align: center; transform: rotate(-7deg); opacity: .5; }
  .day-page .dp-seal.on { opacity: 1; background: rgba(158, 66, 50, .06); }
  .nook-actions { display: flex; flex-wrap: wrap; gap: 7px; margin-top: 9px; }
  .nook-actions .tape-btn.primary { background: var(--red); border-color: var(--red-deep); color: #fff7ec; }
  .nook-actions .tape-btn[disabled] { opacity: .65; cursor: default; }
  .nook-pages-head { display: flex; justify-content: space-between; gap: 8px; align-items: center; margin-top: 12px; font-size: 12px; color: #5b503f; font-weight: 700; }
  .nook-pages-count { font-weight: 500; font-size: 11px; color: var(--ink-muted); }
  .nook-pages { display: flex; flex-wrap: wrap; gap: 6px; margin-top: 6px; min-height: 24px; }
  .nook-pages .dp-chip { font-size: 11.5px; color: #6d5b43; background: #fbf3e2; border: 1px solid #ead9b6; border-radius: 999px; padding: 2px 9px; }
  .nook-pages .dp-empty { font-size: 11.5px; color: var(--ink-muted); line-height: 1.7; }
  .nook-foot { text-align: center; font-size: 11.5px; color: #8a7d63; line-height: 1.7; margin: 10px 0 0; }
  body.lite-mode .plant-sway, body.data-saver .plant-sway { animation: none; }
  @media (max-width: 660px) {
    .nook-grid { grid-template-columns: 1fr; gap: 10px; }
    .nook-plant { padding: 8px 10px 10px; }
    .plant-art { width: 170px; }
    .day-page { padding: 12px 12px 9px; }
  }
  @media (prefers-reduced-motion: reduce) { .plant-sway { animation: none; } }

  /* ================= 纸花组件 / 卡片系统（按设计稿） ================= */
  .pf-icon { display: inline-block; width: 30px; height: 30px; flex: 0 0 auto; vertical-align: middle; }
  .pf-icon.pf-sm { width: 22px; height: 22px; }
  .pf-icon.pf-lg { width: 54px; height: 54px; }
  .nook-modal { max-width: 780px; background: #fdf8f1; border: 1px solid #eedbd2; border-radius: 24px; }
  .nook-modal .hint { color: #8a766a; }
  .nook-plant { background: linear-gradient(180deg, #f9eee8, #f4e5dd); border: 1px solid #ecd7cd; border-radius: 22px; padding: 8px 12px 14px; }
  .plant-art { width: 248px; max-width: 94%; }
  .plant-stage { color: #5b4038; font-size: 19px; letter-spacing: .02em; }
  .plant-note { color: #8a766a; min-height: 22px; }
  .plant-chips .pc { background: #fffaf4; border-color: #ead9cd; color: #7c6156; }
  .plant-chips .pc b { color: #b26e5b; }
  .plant-next { background: #fbf1e8; border-color: #ecd6c8; color: #83695a; }
  .nook-actions .tape-btn.primary { background: #d99887; border-color: #c98674; color: #fffaf4; }
  .nook-actions .tape-btn { font: inherit; font-size: 12.5px; letter-spacing: normal; color: var(--ink); background: #FFFDF7; border: 1px solid #D9CDB4; border-radius: 999px; padding: 6px 14px; cursor: pointer; box-shadow: 2px 2px 0 rgba(47, 39, 32, .12); }
  .nook-foot { color: #9a8376; }
  .task-card { position: relative; background: #fefbf6; border: 1px solid #eadacf; border-radius: 20px; padding: 15px 15px 11px; box-shadow: 0 14px 30px -22px rgba(120, 80, 60, .45); overflow: hidden; }
  .task-card::before { content: ""; position: absolute; inset: 7px; border: 1px solid rgba(214, 176, 160, .22); border-radius: 14px; pointer-events: none; }
  .tc-head { display: flex; align-items: flex-start; gap: 10px; position: relative; }
  .tc-date { flex: 0 0 auto; width: 62px; height: 62px; border-radius: 50%; background: #f8ebe4; border: 1.5px solid #e7c9bb; display: flex; flex-direction: column; align-items: center; justify-content: center; color: #6b4b40; }
  .tc-date b { font-family: var(--font-title); font-size: 19px; line-height: 1.1; font-weight: 900; }
  .tc-date span { font-size: 10px; color: #a18476; margin-top: 2px; }
  .tc-main { flex: 1 1 auto; min-width: 0; padding-top: 1px; }
  .tc-kicker { font-size: 10px; color: #b18d7c; letter-spacing: .12em; margin-bottom: 2px; }
  .tc-title { font-family: var(--font-title); font-size: 17px; line-height: 1.4; font-weight: 900; color: #4f3c35; word-break: break-word; display: -webkit-box; -webkit-line-clamp: 2; -webkit-box-orient: vertical; overflow: hidden; }
  .tc-meta { display: flex; flex-wrap: wrap; align-items: center; gap: 5px; margin-top: 5px; }
  .tc-mood, .tc-tag { font-size: 11px; line-height: 1.5; border-radius: 999px; padding: 1px 8px; }
  .tc-mood { color: #7a5a4a; background: #fbf0e8; font-size: 13px; padding: 1px 7px; }
  .tc-tag { color: #7b6a55; background: #f5efe4; border: 1px solid #eadccd; }
  .tc-leaf { width: 42px; height: 42px; opacity: .92; flex: 0 0 auto; margin-left: auto; margin-top: -3px; }
  .tc-line { font-size: 12px; color: #8a7266; margin: 9px 0 7px; line-height: 1.65; position: relative; }
  .tc-chips { display: flex; flex-wrap: wrap; gap: 6px; align-items: center; }
  .tc-chip { font-size: 11px; color: #7a5c4e; background: #f8eee6; border: 1px solid #edd9cd; border-radius: 8px; padding: 3px 9px; line-height: 1.4; }
  .tc-check { margin-left: auto; width: 24px; height: 24px; flex: 0 0 auto; border-radius: 6px; border: 1.5px solid #dcc3b5; background: #fffaf4; display: grid; place-items: center; color: #b67866; font-weight: 900; font-size: 14px; }
  .tc-check.on { background: #f8e5dc; border-color: #d5a391; }
  .tc-note { position: relative; margin-top: 9px; font-family: var(--font-title); font-size: 12.5px; line-height: 1.75; color: #5b473e; background: #fbf3e9; border-left: 3px solid #e0a996; border-radius: 0 10px 10px 0; padding: 7px 9px; min-height: 18px; word-break: break-word; }
  .tc-foot { display: flex; align-items: center; margin-top: 9px; padding-top: 7px; border-top: 1px dashed #eadacf; font-size: 10.5px; color: #a48c7f; position: relative; }
  .tc-foot .dp-seal {
    flex: 0 0 auto; margin-left: auto; display: inline-flex; align-items: center; justify-content: center;
    min-width: 40px; height: 28px; padding: 2px 8px; box-sizing: border-box;
    border: 1.5px solid #d6a18f; border-radius: 8px; background: transparent;
    color: #b06e5c; font: 900 10.5px/1.2 var(--font-title); letter-spacing: .04em;
    white-space: nowrap; text-align: center; transform: rotate(-4deg); opacity: .6;
  }
  .tc-foot .dp-seal.on { opacity: 1; background: rgba(216, 153, 135, .10); }
  .wr-card { background: #fbf4ec; border: 1px solid #ead8cd; border-radius: 16px; padding: 9px; margin: 6px 0 10px; display: flex; flex-direction: column; gap: 7px; }
  .rc-row { display: flex; align-items: center; gap: 9px; background: #f6ece3; border: 1px solid #ecdbcf; border-radius: 12px; padding: 8px 10px; color: #5b443b; }
  .rc-row .rc-ico { width: 30px; height: 30px; flex: 0 0 auto; }
  .rc-txt { flex: 1 1 auto; min-width: 0; line-height: 1.5; }
  .rc-lab { display: block; font-size: 10.5px; color: #9a7f71; letter-spacing: .04em; }
  .rc-main { display: block; font-family: var(--font-title); font-size: 13px; font-weight: 800; color: #573f36; word-break: break-word; }
  .rc-side { flex: 0 0 auto; font-size: 10.5px; color: #a0806f; background: #fcf7f1; border: 1px solid #eadacf; border-radius: 999px; padding: 2px 8px; }
  .rc-deco { width: 34px; height: 34px; flex: 0 0 auto; margin-left: auto; opacity: .95; }
  .weekplan-modal { max-width: 900px; background: #fdf8f1; border: 1px solid #eedbd2; border-radius: 24px; }
  .wp-head { display: flex; align-items: center; gap: 10px; margin-bottom: 4px; }
  .wp-head .pf-icon { width: 50px; height: 50px; }
  .wp-head h2 { margin: 0; }
  .wp-scroll { overflow-x: auto; -webkit-overflow-scrolling: touch; margin-top: 8px; }
  .wp-table { min-width: 640px; border: 1px solid #e8d9d0; border-radius: 16px; overflow: hidden; background: #fdfaf5; }
  .wp-week + .wp-week { border-top: 1px solid #eadcd3; }
  .wp-headrow { display: grid; grid-template-columns: repeat(7, minmax(0, 1fr)); background: #f6ece5; color: #7b665d; font-size: 12px; font-weight: 700; text-align: center; }
  .wp-headrow span { padding: 7px 4px; border-right: 1px dashed #ecdcd2; }
  .wp-headrow span:last-child { border-right: 0; }
  .wp-row { display: grid; grid-template-columns: repeat(7, minmax(0, 1fr)); }
  .wp-cell { min-height: 104px; padding: 6px 6px 7px; border-right: 1px dashed #eadcd3; border-top: 1px dashed #eadcd3; font-size: 11.5px; min-width: 0; }
  .wp-cell:last-child { border-right: 0; }
  .wp-cell.today { background: #fdf3ee; box-shadow: inset 0 0 0 1.5px #e3b4a4; }
  .wp-cell.rest { background: #f3f6ec; }
  .wp-cell.past { opacity: .72; }
  .wp-date { display: block; font-size: 10px; color: #a18e80; margin-bottom: 4px; }
  .wp-chip { display: block; background: #f5ece2; border: 1px solid #eadccd; border-radius: 7px; padding: 2px 5px; margin: 3px 0; color: #5b4a41; font-size: 11px; line-height: 1.35; overflow: hidden; text-overflow: ellipsis; white-space: nowrap; }
  .wp-chip.done { opacity: .62; text-decoration: line-through; }
  .wp-chip.rest { background: #e9f0df; border-color: #cfdabd; color: #5b6a4b; text-decoration: none; opacity: 1; }
  .wp-more { font-size: 10px; color: #a18e80; padding-left: 2px; }
  .wp-foot { text-align: center; font-size: 11.5px; color: #8a766a; line-height: 1.7; margin: 10px 0 0; }
  @media (max-width: 660px) {
    .nook-modal, .weekplan-modal { border-radius: 18px; }
    .tc-date { width: 56px; height: 56px; }
    .tc-title { font-size: 16px; }
  }

  /* ================= 分享弹窗按钮作用域：不被通用 .modal button 红按钮样式覆盖 ================= */
  .sh-modal .sh-help {
    margin-left: auto; width: 30px; height: 30px; border-radius: 50%;
    border: 1px solid var(--line); background: #FFFDF7; color: var(--ink-soft);
    cursor: pointer; font: inherit; font-weight: 700; padding: 0; letter-spacing: normal;
    display: inline-flex; align-items: center; justify-content: center; flex: 0 0 auto;
  }
  .sh-modal .sh-step {
    display: inline-flex; align-items: center; gap: 6px; font: inherit; font-size: 12.5px;
    color: var(--ink-muted); background: transparent; border: 1px solid transparent;
    border-radius: 999px; padding: 5px 10px; cursor: pointer; white-space: nowrap; letter-spacing: normal;
  }
  .sh-modal .sh-step.on { color: var(--red); background: var(--red-wash); border-color: rgba(var(--red-rgb), .3); }
  .sh-modal .sh-type {
    position: relative; text-align: left; font: inherit; letter-spacing: normal;
    background: #FFFDF7; border: 1.5px solid var(--line); border-radius: 12px;
    padding: 12px 12px 11px; cursor: pointer; color: var(--ink);
    box-shadow: 2px 2px 0 rgba(47, 39, 32, .08);
  }
  .sh-modal .sh-type.on { border-color: var(--red); background: #FFF9EF; box-shadow: 2px 2px 0 rgba(168, 58, 42, .18); }
  .sh-modal .sh-priv-opt {
    text-align: left; font: inherit; display: block; width: 100%;
    background: #FFFDF7; border: 1.5px solid var(--line); border-radius: 10px;
    padding: 9px 12px; cursor: pointer; color: var(--ink); letter-spacing: normal;
  }
  .sh-modal .sh-priv-opt.on { border-color: var(--red); background: #FFF9EF; box-shadow: 2px 2px 0 rgba(168, 58, 42, .14); }
  .sh-modal .sh-mini {
    font: inherit; font-size: 12px; color: var(--red-deep); background: #FFFDF7;
    border: 1px solid #E0C9B6; border-radius: 8px; padding: 6px 12px; cursor: pointer;
    box-shadow: 2px 2px 0 rgba(47, 39, 32, .10); letter-spacing: normal;
  }
  .sh-modal .sh-mini:disabled { opacity: .55; cursor: default; }
  .sh-modal .sh-quick {
    display: flex; flex-direction: column; gap: 2px; width: 100%; text-align: left;
    font: inherit; background: #FBF3E2; border: 1px dashed #DFCBA4; border-radius: 10px;
    padding: 10px 12px; cursor: pointer; color: var(--ink); margin-top: 4px; letter-spacing: normal;
  }
  .sh-modal .sh-btn {
    font: inherit; font-size: 13px; letter-spacing: normal; border-radius: 8px; padding: 8px 14px;
    cursor: pointer; border: 1px solid #C9B99A; background: #FFFDF7; color: var(--ink);
    box-shadow: 2px 2px 0 rgba(47, 39, 32, .12); display: inline-flex; align-items: center;
    justify-content: center; text-decoration: none;
  }
  .sh-modal .sh-btn.primary { background: var(--red); color: #FFF7EC; border-color: var(--red-deep); font-weight: 700; }
  .sh-modal .sh-btn.blue { background: var(--blue); color: #FFF7EC; border-color: #26374a; font-weight: 700; }
  .sh-modal .sh-btn.green { background: var(--green); color: #FFF7EC; border-color: #55643F; font-weight: 700; }
  .sh-modal .sh-btn.ghost { background: #FFFDF7; color: var(--ink); }
  .sh-modal .sh-btn.ghost:hover { color: var(--red); border-color: var(--red); }
  .sh-modal .sh-btn.danger { color: #9a4a35; border-color: #E3C4B6; }
  .sh-modal .sh-btn.block { width: 100%; }
  .sh-modal .sh-btn:disabled { opacity: .6; cursor: default; }
  .sh-modal .sh-btn[hidden] { display: none; }
  .sh-modal .sh-buddy {
    display: inline-flex; align-items: center; gap: 6px; font: inherit; font-size: 12.5px;
    color: var(--ink-soft); background: #FBF3E2; border: 1px solid #E6DCC2;
    border-radius: 999px; padding: 4px 10px 4px 4px; cursor: pointer; letter-spacing: normal;
  }
  .sh-modal .sh-buddy.on { background: var(--red-wash); border-color: var(--red); color: var(--red-deep); font-weight: 700; }
  .sh-modal .sh-link-item button { letter-spacing: normal; }
  .sh-modal .sh-mood .sh-btn { flex: 0 0 auto; font-size: 12px; padding: 6px 12px; align-self: flex-start; }
</style>
</head>
<body>
<svg class="icon-sprite" aria-hidden="true" focusable="false" style="position:absolute;width:0;height:0;overflow:hidden">
  <symbol id="i-tag" viewBox="0 0 24 24"><path d="M20.6 13.4 13.4 20.6a2 2 0 0 1-2.8 0L3 13V3h10l7.6 7.6a2 2 0 0 1 0 2.8z"/><circle cx="7.6" cy="7.6" r="1.4"/></symbol>
  <symbol id="i-pin" viewBox="0 0 24 24"><path d="M12 21s7-5.4 7-11a7 7 0 1 0-14 0c0 5.6 7 11 7 11z"/><circle cx="12" cy="10" r="2.6"/></symbol>
  <symbol id="i-users" viewBox="0 0 24 24"><circle cx="9" cy="8" r="3.2"/><path d="M2.5 20a6.5 6.5 0 0 1 13 0"/><path d="M16.5 5.2a3.2 3.2 0 0 1 0 6"/><path d="M18 14.6c2.2.6 3.4 2.2 3.5 4.4"/></symbol>
  <symbol id="i-mail" viewBox="0 0 24 24"><rect x="3" y="5" width="18" height="14" rx="2"/><path d="m3.5 7.5 8.5 6 8.5-6"/></symbol>
  <symbol id="i-share" viewBox="0 0 24 24"><circle cx="6" cy="12" r="2.6"/><circle cx="17" cy="6" r="2.6"/><circle cx="17" cy="18" r="2.6"/><path d="m8.3 10.8 6.4-3.6M14.7 16.8l-6.4-3.6"/></symbol>
  <symbol id="i-more" viewBox="0 0 24 24"><circle cx="5" cy="12" r="1.7"/><circle cx="12" cy="12" r="1.7"/><circle cx="19" cy="12" r="1.7"/></symbol>
  <symbol id="i-trash" viewBox="0 0 24 24"><path d="M4 7h16M9 7V4.5h6V7M6.5 7l1 13h9l1-13M10 11v6M14 11v6"/></symbol>
  <symbol id="i-inbox" viewBox="0 0 24 24"><path d="M4 13 6.5 5h11L20 13v6H4z"/><path d="M4 13h5l1.2 2.4h3.6L15 13h5"/></symbol>
  <symbol id="i-chart" viewBox="0 0 24 24"><path d="M4 20V4M4 20h16"/><path d="M8 17v-5M12 17V8M16 17v-8M20 17V7"/></symbol>
  <symbol id="i-file" viewBox="0 0 24 24"><path d="M6 3h8l4 4v14H6z"/><path d="M14 3v4h4M9 12h6M9 16h6"/></symbol>
  <symbol id="i-save" viewBox="0 0 24 24"><path d="M5 4h11l3 3v13H5z"/><path d="M8 4v5h7V4M8 20v-6h8v6"/></symbol>
  <symbol id="i-clock" viewBox="0 0 24 24"><circle cx="12" cy="12" r="8.5"/><path d="M12 7v5l3.5 2"/></symbol>
  <symbol id="i-user" viewBox="0 0 24 24"><circle cx="12" cy="8" r="3.6"/><path d="M4.5 20a7.5 7.5 0 0 1 15 0"/></symbol>
  <symbol id="i-candle" viewBox="0 0 24 24"><path d="M12 3c1.6 2 2.4 3.4 2.4 4.6a2.4 2.4 0 0 1-4.8 0C9.6 6.4 10.4 5 12 3z"/><path d="M8 11h8v9H8z"/></symbol>
  <symbol id="i-bell" viewBox="0 0 24 24"><path d="M6 17V11a6 6 0 1 1 12 0v6l1.5 2h-15z"/><path d="M10 21a2.2 2.2 0 0 0 4 0"/></symbol>
  <symbol id="i-key" viewBox="0 0 24 24"><circle cx="7.5" cy="15.5" r="3.5"/><path d="m10 13 9-9M15 8l2.5 2.5M12.5 10.5 15 13"/></symbol>
  <symbol id="i-logout" viewBox="0 0 24 24"><path d="M10 4H5v16h5M14 8l4 4-4 4M9 12h9"/></symbol>
  <symbol id="i-alert" viewBox="0 0 24 24"><path d="M12 3.5 21.5 20h-19z"/><path d="M12 9.5v5M12 17.2v.4"/></symbol>
  <symbol id="i-calendar" viewBox="0 0 24 24"><rect x="3.5" y="5" width="17" height="15" rx="2"/><path d="M3.5 10h17M8 3v4M16 3v4"/></symbol>
  <symbol id="i-flag" viewBox="0 0 24 24"><path d="M6 21V4M6 5h11l-2 3.5L17 12H6"/></symbol>
  <symbol id="i-copy" viewBox="0 0 24 24"><rect x="8" y="8" width="12" height="12" rx="2"/><path d="M16 8V6a2 2 0 0 0-2-2H6a2 2 0 0 0-2 2v8a2 2 0 0 0 2 2h2"/></symbol>
  <symbol id="i-lock" viewBox="0 0 24 24"><rect x="5" y="10" width="14" height="10" rx="2"/><path d="M8 10V7.5a4 4 0 0 1 8 0V10"/></symbol>
  <symbol id="i-home" viewBox="0 0 24 24"><path d="M3.5 11.5 12 4l8.5 7.5"/><path d="M5.5 10v9.5h13V10"/><path d="M10 19.5v-5h4v5"/></symbol>
  <symbol id="i-paw" viewBox="0 0 24 24"><circle cx="7" cy="9" r="1.8"/><circle cx="11" cy="5.8" r="1.8"/><circle cx="15.5" cy="8" r="1.8"/><path d="M7.5 15.5c0-3 2.2-5 4.7-5s4.8 2 4.8 5c0 2-1.6 3.3-3.2 3.3-1 0-1.4-.5-1.6-.9-.2.4-.6.9-1.6.9-1.7 0-3.1-1.3-3.1-3.3z"/></symbol>
  <!-- 纸花 SVG 组件（按设计稿）：中心主花 / 角花 / 小碎花 / 纸艺叠花 / 枝叶 -->
  <symbol id="pf-flower-01" viewBox="0 0 100 100">
    <g fill="#F4B6A3" stroke="#DE927F" stroke-width="2.4" stroke-linejoin="round">
      <path d="M50 55 C 42 49 30 40 29 27 C 28 16 38 10 46 15 C 49 17 50 19 50 19 C 50 19 51 17 54 15 C 62 10 72 16 71 27 C 70 40 58 49 50 55 Z"/>
      <path d="M50 55 C 42 49 30 40 29 27 C 28 16 38 10 46 15 C 49 17 50 19 50 19 C 50 19 51 17 54 15 C 62 10 72 16 71 27 C 70 40 58 49 50 55 Z" transform="rotate(72 50 50)"/>
      <path d="M50 55 C 42 49 30 40 29 27 C 28 16 38 10 46 15 C 49 17 50 19 50 19 C 50 19 51 17 54 15 C 62 10 72 16 71 27 C 70 40 58 49 50 55 Z" transform="rotate(144 50 50)"/>
      <path d="M50 55 C 42 49 30 40 29 27 C 28 16 38 10 46 15 C 49 17 50 19 50 19 C 50 19 51 17 54 15 C 62 10 72 16 71 27 C 70 40 58 49 50 55 Z" transform="rotate(216 50 50)"/>
      <path d="M50 55 C 42 49 30 40 29 27 C 28 16 38 10 46 15 C 49 17 50 19 50 19 C 50 19 51 17 54 15 C 62 10 72 16 71 27 C 70 40 58 49 50 55 Z" transform="rotate(288 50 50)"/>
    </g>
    <g fill="#FBEFE2" stroke="#E8C5AF" stroke-width="1.5" stroke-linejoin="round">
      <path d="M50 54 C 46 50 41 45 42 39 C 43 34 48 33 50 37 C 52 33 57 34 58 39 C 59 45 54 50 50 54 Z"/>
      <path d="M50 54 C 46 50 41 45 42 39 C 43 34 48 33 50 37 C 52 33 57 34 58 39 C 59 45 54 50 50 54 Z" transform="rotate(72 50 50)"/>
      <path d="M50 54 C 46 50 41 45 42 39 C 43 34 48 33 50 37 C 52 33 57 34 58 39 C 59 45 54 50 50 54 Z" transform="rotate(144 50 50)"/>
      <path d="M50 54 C 46 50 41 45 42 39 C 43 34 48 33 50 37 C 52 33 57 34 58 39 C 59 45 54 50 50 54 Z" transform="rotate(216 50 50)"/>
      <path d="M50 54 C 46 50 41 45 42 39 C 43 34 48 33 50 37 C 52 33 57 34 58 39 C 59 45 54 50 50 54 Z" transform="rotate(288 50 50)"/>
    </g>
    <circle cx="50" cy="50" r="4.8" fill="#F8E7CB" stroke="#D8B77E" stroke-width="1.6"/>
    <g fill="#CEAD72"><circle cx="50" cy="43.5" r="1.5"/><circle cx="56.2" cy="48" r="1.5"/><circle cx="53.8" cy="55.4" r="1.5"/><circle cx="46.2" cy="55.4" r="1.5"/><circle cx="43.8" cy="48" r="1.5"/></g>
  </symbol>
  <symbol id="pf-flower-02" viewBox="0 0 100 100">
    <g stroke-linejoin="round">
      <path d="M48 56 C 34 46 25 27 36 12 C 48 5 60 18 57 35 Z" fill="#F4B69A" stroke="#D98F72" stroke-width="2.2"/>
      <path d="M50 56 C 55 38 68 20 87 19 C 84 38 70 53 50 56 Z" fill="#A9B88D" stroke="#7E9064" stroke-width="2.2"/>
      <path d="M48 58 C 34 60 16 53 8 40 C 24 34 42 40 48 58 Z" fill="#B8C7A0" stroke="#7E9064" stroke-width="2.2"/>
      <path d="M50 89 C 48 77 49 65 51 55" fill="none" stroke="#8FA273" stroke-width="2.2" stroke-linecap="round"/>
    </g>
  </symbol>
  <symbol id="pf-flower-03" viewBox="0 0 100 100">
    <g transform="translate(56 25)">
      <g fill="#AFC8DD" stroke="#84A4BC" stroke-width="1.6">
        <ellipse cx="0" cy="-8.5" rx="6.2" ry="8.8"/><ellipse cx="0" cy="-8.5" rx="6.2" ry="8.8" transform="rotate(72)"/><ellipse cx="0" cy="-8.5" rx="6.2" ry="8.8" transform="rotate(144)"/><ellipse cx="0" cy="-8.5" rx="6.2" ry="8.8" transform="rotate(216)"/><ellipse cx="0" cy="-8.5" rx="6.2" ry="8.8" transform="rotate(288)"/>
      </g><circle r="3.1" fill="#F2D58E"/>
    </g>
    <g transform="translate(31 57)">
      <g fill="#C0B0D6" stroke="#9785B5" stroke-width="1.6">
        <ellipse cx="0" cy="-8.5" rx="6.2" ry="8.8"/><ellipse cx="0" cy="-8.5" rx="6.2" ry="8.8" transform="rotate(72)"/><ellipse cx="0" cy="-8.5" rx="6.2" ry="8.8" transform="rotate(144)"/><ellipse cx="0" cy="-8.5" rx="6.2" ry="8.8" transform="rotate(216)"/><ellipse cx="0" cy="-8.5" rx="6.2" ry="8.8" transform="rotate(288)"/>
      </g><circle r="3.1" fill="#F2D58E"/>
    </g>
    <g transform="translate(70 55)">
      <g fill="#F7E5C8" stroke="#DDC39E" stroke-width="1.6">
        <ellipse cx="0" cy="-8.5" rx="6.2" ry="8.8"/><ellipse cx="0" cy="-8.5" rx="6.2" ry="8.8" transform="rotate(72)"/><ellipse cx="0" cy="-8.5" rx="6.2" ry="8.8" transform="rotate(144)"/><ellipse cx="0" cy="-8.5" rx="6.2" ry="8.8" transform="rotate(216)"/><ellipse cx="0" cy="-8.5" rx="6.2" ry="8.8" transform="rotate(288)"/>
      </g><circle r="3.1" fill="#F2D58E"/>
    </g>
  </symbol>
  <symbol id="pf-flower-04" viewBox="0 0 100 100">
    <g fill="#D9C5CD" stroke="#B69EA9" stroke-width="1.5">
      <ellipse cx="50" cy="27" rx="12" ry="21"/><ellipse cx="50" cy="27" rx="12" ry="21" transform="rotate(45 50 50)"/><ellipse cx="50" cy="27" rx="12" ry="21" transform="rotate(90 50 50)"/><ellipse cx="50" cy="27" rx="12" ry="21" transform="rotate(135 50 50)"/><ellipse cx="50" cy="27" rx="12" ry="21" transform="rotate(180 50 50)"/><ellipse cx="50" cy="27" rx="12" ry="21" transform="rotate(225 50 50)"/><ellipse cx="50" cy="27" rx="12" ry="21" transform="rotate(270 50 50)"/><ellipse cx="50" cy="27" rx="12" ry="21" transform="rotate(315 50 50)"/>
    </g>
    <g fill="#EFE1C7" stroke="#D8C5A7" stroke-width="1.5">
      <ellipse cx="50" cy="32" rx="10.5" ry="17.5" transform="rotate(22.5 50 50)"/><ellipse cx="50" cy="32" rx="10.5" ry="17.5" transform="rotate(67.5 50 50)"/><ellipse cx="50" cy="32" rx="10.5" ry="17.5" transform="rotate(112.5 50 50)"/><ellipse cx="50" cy="32" rx="10.5" ry="17.5" transform="rotate(157.5 50 50)"/><ellipse cx="50" cy="32" rx="10.5" ry="17.5" transform="rotate(202.5 50 50)"/><ellipse cx="50" cy="32" rx="10.5" ry="17.5" transform="rotate(247.5 50 50)"/><ellipse cx="50" cy="32" rx="10.5" ry="17.5" transform="rotate(292.5 50 50)"/><ellipse cx="50" cy="32" rx="10.5" ry="17.5" transform="rotate(337.5 50 50)"/>
    </g>
    <g fill="#F6E9C9" stroke="#E3D1A9" stroke-width="1.4">
      <ellipse cx="50" cy="38" rx="8" ry="12.5"/><ellipse cx="50" cy="38" rx="8" ry="12.5" transform="rotate(60 50 50)"/><ellipse cx="50" cy="38" rx="8" ry="12.5" transform="rotate(120 50 50)"/><ellipse cx="50" cy="38" rx="8" ry="12.5" transform="rotate(180 50 50)"/><ellipse cx="50" cy="38" rx="8" ry="12.5" transform="rotate(240 50 50)"/><ellipse cx="50" cy="38" rx="8" ry="12.5" transform="rotate(300 50 50)"/>
    </g>
    <g fill="#FBF3E0" stroke="#E9D6B4" stroke-width="1.2">
      <ellipse cx="50" cy="42" rx="5" ry="8"/><ellipse cx="50" cy="42" rx="5" ry="8" transform="rotate(72 50 50)"/><ellipse cx="50" cy="42" rx="5" ry="8" transform="rotate(144 50 50)"/><ellipse cx="50" cy="42" rx="5" ry="8" transform="rotate(216 50 50)"/><ellipse cx="50" cy="42" rx="5" ry="8" transform="rotate(288 50 50)"/>
    </g>
    <circle cx="50" cy="50" r="4.6" fill="#F8E9D0" stroke="#D5B681" stroke-width="1.5"/>
    <circle cx="50" cy="50" r="1.6" fill="#D5B681"/>
  </symbol>
  <symbol id="pf-leaf-01" viewBox="0 0 100 100">
    <path d="M52 94 C 48 72 51 46 61 16" fill="none" stroke="#7E9064" stroke-width="2.4" stroke-linecap="round"/>
    <g stroke="#7E9064" stroke-width="2" stroke-linejoin="round">
      <path d="M58 26 C 65 11 80 6 92 8 C 86 23 73 31 58 26 Z" fill="#A9B88D"/>
      <path d="M50 52 C 35 48 25 36 22 20 C 39 22 52 33 50 52 Z" fill="#9FAF80"/>
      <path d="M53 76 C 69 72 82 61 86 46 C 69 46 56 55 53 76 Z" fill="#B5C39A"/>
    </g>
  </symbol>
</svg>

<svg class="doodle" viewBox="0 0 120 120" fill="none" stroke="currentColor" stroke-width="1.8"
     stroke-linecap="round" stroke-linejoin="round" aria-hidden="true">
  <path d="M28 48h50v28a17 17 0 0 1-17 17H45a17 17 0 0 1-17-17z"/>
  <path d="M78 56h9a8 8 0 0 1 0 16h-9"/>
  <path d="M41 36c0-5 4-5 4-10"/><path d="M53 36c0-5 4-5 4-10"/><path d="M65 36c0-5 4-5 4-10"/>
  <path d="M22 102h62"/>
</svg>
<svg class="doodle-left" viewBox="0 0 100 100" fill="none" stroke="currentColor" stroke-width="1.8"
     stroke-linecap="round" stroke-linejoin="round" aria-hidden="true">
  <path d="M32 62h36l-4 26H36z"/><path d="M50 62V34"/>
  <path d="M50 42c-9 0-14-5-14-13 9 0 14 5 14 13z"/>
  <path d="M50 50c9 0 14-5 14-13-9 0-14 5-14 13z"/>
</svg>

<header class="appbar">
  <div class="brand"><span class="brand-stamp">TO-DO DIARY</span><strong class="brand-name">任务手账</strong></div>
  <nav class="appnav" aria-label="主导航">
    <button type="button" id="openTags" class="icon-btn tab-btn" title="标签：给任务分类，也能按标签筛选" aria-label="标签"><span class="ti"><svg class="mi"><use href="#i-tag"/></svg></span>标签</button>
    <button type="button" id="openStats" class="icon-btn tab-btn" title="进度足迹：完成情况统计与热力图" aria-label="进度足迹"><span class="ti"><svg class="mi"><use href="#i-pin"/></svg></span>足迹</button>
    <button type="button" id="openBuddies" class="icon-btn tab-btn" title="集邮册：手账搭子社交，互相盖章" aria-label="集邮册"><span class="ti"><svg class="mi"><use href="#i-users"/></svg></span>集邮</button>
    <button type="button" id="openLetters" class="icon-btn tab-btn" title="信箱：给搭子寄明信片" aria-label="信箱"><span class="ti"><svg class="mi"><use href="#i-mail"/></svg></span>信箱<span class="mail-dot" id="mailDot" hidden></span></button>
    <button type="button" id="openShared" class="icon-btn tab-btn" title="共写：联名共享清单，一起完成任务" aria-label="共享清单"><span class="ti"><svg class="mi"><use href="#i-share"/></svg></span>共写</button>
    <button type="button" id="moreBtn" class="icon-btn tab-btn" title="更多" aria-label="更多"><span class="ti"><svg class="mi"><use href="#i-more"/></svg></span></button>
    <div class="more-menu" id="moreMenu" hidden>
      <div class="menu-group mobile-only">
        <span class="grp-title">常用</span>
        <button type="button" id="menuPlan"><span class="ico"><svg class="mi"><use href="#i-candle"/></svg></span>计划与场景模板 / 倒计时</button>
        <button type="button" id="menuReview"><span class="ico"><svg class="mi"><use href="#i-file"/></svg></span>写今日回顾</button>
        <button type="button" id="menuMemo"><span class="ico"><svg class="mi"><use href="#i-copy"/></svg></span>随手记 / 碎碎念</button>
        <button type="button" id="menuTags"><span class="ico"><svg class="mi"><use href="#i-tag"/></svg></span>标签管理</button>
        <button type="button" id="menuStats"><span class="ico"><svg class="mi"><use href="#i-pin"/></svg></span>进度足迹</button>
        <button type="button" id="menuWeekPlan"><span class="ico"><svg class="mi"><use href="#i-calendar"/></svg></span>周计划卡</button>
        <button type="button" id="menuBuddies"><span class="ico"><svg class="mi"><use href="#i-users"/></svg></span>集邮册</button>
        <button type="button" id="menuNook"><span class="ico">🌿</span>桌角纸花 / 今日一页</button>
        <button type="button" id="menuLetters"><span class="ico"><svg class="mi"><use href="#i-mail"/></svg></span>信箱</button>
        <button type="button" id="menuShared"><span class="ico"><svg class="mi"><use href="#i-share"/></svg></span>共写清单</button>
        <button type="button" id="menuDecor"><span class="ico"><svg class="mi"><use href="#i-copy"/></svg></span>换纸面 / 贴张纸</button>
      </div>
      <div class="menu-group">
        <span class="grp-title">手账与生活</span>
        <button type="button" id="openPlan"><span class="ico"><svg class="mi"><use href="#i-candle"/></svg></span>计划与场景模板 / 倒计时</button>
        <button type="button" id="openShareCard"><span class="ico"><svg class="mi"><use href="#i-copy"/></svg></span>分享手账（做张卡片）</button>
        <button type="button" id="openReport"><span class="ico"><svg class="mi"><use href="#i-chart"/></svg></span>月报与情绪报告</button>
        <button type="button" id="openWeekly"><span class="ico"><svg class="mi"><use href="#i-chart"/></svg></span>本周周报 / 周复盘</button>
        <button type="button" id="openWeekPlan"><span class="ico"><svg class="mi"><use href="#i-calendar"/></svg></span>周计划卡</button>
        <button type="button" id="openNook"><span class="ico">🌿</span>桌角纸花 / 今日一页</button>
        <button type="button" id="openMemo"><span class="ico"><svg class="mi"><use href="#i-copy"/></svg></span>随手记 / 碎碎念</button>
        <button type="button" id="focusBtn"><span class="ico"><svg class="mi"><use href="#i-candle"/></svg></span>专注模式</button>
        <button type="button" id="openSound"><span class="ico"><svg class="mi"><use href="#i-bell"/></svg></span>外观与声音</button>
        <button type="button" id="installApp" hidden><span class="ico"><svg class="mi"><use href="#i-save"/></svg></span>安装到桌面</button>
        <button type="button" id="openTrash"><span class="ico"><svg class="mi"><use href="#i-trash"/></svg></span>回收站</button>
      </div>
      <div class="menu-group">
        <span class="grp-title">备份与导出</span>
        <button type="button" id="openImport"><span class="ico"><svg class="mi"><use href="#i-inbox"/></svg></span>导入任务</button>
        <a href="/api/export.md"><span class="ico"><svg class="mi"><use href="#i-file"/></svg></span>导出文字稿（.md）</a>
        <a href="/api/export.json"><span class="ico"><svg class="mi"><use href="#i-save"/></svg></span>导出备份文件（.json）</a>
        <a href="/api/export.txt"><span class="ico"><svg class="mi"><use href="#i-file"/></svg></span>导出纯文本备份（.txt）</a>
        <button type="button" id="openBackup"><span class="ico"><svg class="mi"><use href="#i-save"/></svg></span>备份与恢复（自动快照 / 导出）</button>
        <a href="/api/backup.txt"><span class="ico"><svg class="mi"><use href="#i-clock"/></svg></span>下载每日快照历史（.txt）</a>
        <a href="/api/export.ics"><span class="ico"><svg class="mi"><use href="#i-clock"/></svg></span>导入到系统日历（.ics）</a>
      </div>
      <div class="menu-group">
        <span class="grp-title">账号</span>
        <button type="button" id="openAccount"><span class="ico"><svg class="mi"><use href="#i-user"/></svg></span>账号设置</button>
        <a href="/privacy" target="_blank" rel="noreferrer"><span class="ico"><svg class="mi"><use href="#i-file"/></svg></span>隐私与数据说明</a>
        <button type="button" id="openRecovery" hidden><span class="ico"><svg class="mi"><use href="#i-key"/></svg></span>密保</button>
        <button type="button" id="logoutBtn" hidden><span class="ico"><svg class="mi"><use href="#i-logout"/></svg></span>退出登录</button>
      </div>
      <div class="menu-group danger-zone">
        <span class="grp-title">危险操作</span>
        <button type="button" id="deleteAccount" class="danger-item" hidden><span class="ico"><svg class="mi"><use href="#i-alert"/></svg></span>删除账号（需密码确认）</button>
      </div>
    </div>
  
  </nav>
  <div class="appbar-right">
    <div class="sub sync-badge" id="syncBadge" title="已同步到云端"><span class="cloud">☁</span><span class="sync-text" id="syncText">已同步</span></div>
  </div>
</header>

<div class="wrap">
  
  <aside class="rail" id="railLeft">
    <div class="rail-card">
      <div class="rail-title">今日概览</div>
      <div class="rail-num" id="railDone">0</div>
      <div class="rail-label">今天完成</div>
      <div class="rail-sub" id="railStreak">这周写了 0 天</div>
      <div class="rail-sub" id="railTotal">一共 0 条</div>
    </div>
    <div class="rail-card rail-lite">
      <div class="rail-title">提醒</div>
      <div class="rail-sub" id="railRemind">明天没有到期任务</div>
    </div>
    <div class="rail-card rail-exam" id="railExamCard" hidden>
      <div class="rail-title">考试倒计时</div>
      <div class="rail-num" id="railExamDays">--</div>
      <div class="rail-label" id="railExamName">—</div>
      <div class="rail-sub" id="railExamDate"></div>
    </div>
  </aside>
  <section class="sheet">
    <div class="offline-banner" id="offlineBanner" hidden role="status"></div>
    <div class="load-state" id="loadState" role="status" aria-live="polite" hidden>
      <span class="load-spin" aria-hidden="true"></span>
      <span class="load-state-text" id="loadStateText">正在翻开今天的手账…</span>
      <button type="button" class="load-retry" id="loadRetry" hidden>重试</button>
    </div>
    <div class="backup-reminder" id="backupReminder" hidden role="status"></div>
    <div class="due-banner" id="dueBanner" hidden role="status"></div>
    <button type="button" class="exam-bar" id="examBar" hidden aria-label="考试倒计时，点击修改"></button>
    <div class="decor-layer" id="decorLayer" aria-hidden="true"></div>
    <span class="tape" aria-hidden="true"></span>
    <svg class="clip" viewBox="0 0 34 64" fill="none" stroke="currentColor" stroke-width="2.4"
         stroke-linecap="round" aria-hidden="true">
      <path d="M22 15v31a7.5 7.5 0 0 1-15 0V18a5.5 5.5 0 0 1 11 0v26"/>
    </svg>

    <header>
      <span class="eyebrow">to-do diary</span>
      <h1>任务手账</h1>
      <div class="note"><span>今日</span><strong id="noteDate">--/--</strong></div>
    </header>

    <form id="addForm" class="composer">
      <div class="quickrow">
        <label class="field">
          <input type="text" id="title" placeholder="写点什么…比如「背 50 个单词」或「散步 10 分钟」"
                 maxlength="200" autocomplete="off" aria-label="任务内容">
        </label>
        <button class="stamp-btn" type="submit" id="addBtn">＋ 记下</button>
      </div>
      <div class="hint-err" id="hint">请写下任务内容</div>
      <div class="parsed" id="parsed"></div>

      <div class="composer-tools">
        <button type="button" class="more-opts-btn" id="moreOptsBtn" aria-expanded="false" aria-controls="chips">更多选项 <span class="mo-arrow">▾</span></button>
        <span class="composer-tip">只写内容也能记下，日期、标签以后再补</span>
      </div>

      <div class="chips" id="chips" hidden>
        <button type="button" class="chip" data-pop="popDue" id="chipDue" aria-expanded="false">
          <span class="chip-ico">📅</span><span id="chipDueText">今天</span>
        </button>
        <button type="button" class="chip" data-pop="popPriority" id="chipPriority" aria-expanded="false">
          <span class="chip-ico">🚩</span><span id="chipPriorityText">正常</span>
        </button>
        <button type="button" class="chip" data-pop="popTags" id="chipTags" aria-expanded="false">
          <span class="chip-ico">🏷️</span><span id="chipTagsText">标签</span>
        </button>
        <button type="button" class="chip" data-pop="popRepeat" id="chipRepeat" aria-expanded="false">
          <span class="chip-ico">🔄</span><span id="chipRepeatText">不重复</span>
        </button>
        <button type="button" class="chip" data-pop="popTarget" id="chipTarget" aria-expanded="false">
          <span class="chip-ico">🎯</span><span id="chipTargetText">目标日</span>
        </button>
      </div>

      <div class="rest-quick">
        <button type="button" class="more-toggle" id="restToggle" aria-expanded="false">🌿 休息也是手账的一部分 · 记一件休息小事</button>
        <div class="rest-panel" id="restPanel" hidden>
          <div class="rest-title">休息不是奖励，是手账的一部分。选一件，今天就算数：</div>
          <div class="rest-chips" id="restChips">
            <button type="button" data-rest="散步 10 分钟，不数步数">散步 10 分钟</button>
            <button type="button" data-rest="看一集想看的综艺，不带着愧疚">看一集综艺</button>
            <button type="button" data-rest="发呆 / 晒太阳 10 分钟">发呆 10 分钟</button>
            <button type="button" data-rest="早点睡，把手机放远一点">早点睡</button>
            <button type="button" data-rest="给自己泡杯热的，慢慢喝">泡杯热的</button>
            <button type="button" data-rest="和朋友聊两句，不谈进度">聊两句</button>
          </div>
          <div class="hint">会加进「休息」标签、优先级「不急」，不设截止日；不想加任务，就只是歇一会儿。</div>
        </div>
      </div>

      <div class="pop" id="popDue" hidden>
        <span class="pop-label">截止日（可选）</span>
        <input type="date" id="due" aria-label="截止日期">
        <div class="pop-hint">不填就是无期限。随手想到的事，先记下来也可以。</div>
      </div>
      <div class="pop" id="popPriority" hidden>
        <span class="pop-label">轻重缓急</span>
        <div class="seg" id="priority" role="group" aria-label="优先级">
          <button type="button" data-v="3" aria-pressed="false"><span class="prio-dot p3"></span>重要</button>
          <button type="button" data-v="2" aria-pressed="true"><span class="prio-dot p2"></span>正常</button>
          <button type="button" data-v="1" aria-pressed="false"><span class="prio-dot p1"></span>不急</button>
        </div>
      </div>
      <div class="pop" id="popTags" hidden>
        <span class="pop-label">标签（空格分隔）</span>
        <input type="text" id="tags" placeholder="工作 生活" maxlength="60" aria-label="标签">
        <div class="tag-suggest" id="tagSuggest"></div>
      </div>
      <div class="pop" id="popRepeat" hidden>
        <span class="pop-label">重复</span>
        <select id="repeat" aria-label="重复规则">
          <option value="">不重复</option>
          <option value="daily">每天</option>
          <option value="weekly">每周</option>
          <option value="monthly">每月</option>
        </select>
        <div class="pop-hint">周期任务不需要截止日期和目标日期；完成后下一次会在第二天 / 下周 / 下月出现</div>
      </div>
      <div class="pop" id="popTarget" hidden>
        <span class="pop-label">目标完成日（可选）</span>
        <input type="date" id="target" aria-label="目标完成日">
        <div class="pop-hint">想给自己一个方向时再填；不填也可以。</div>
      </div>
    </form>

    <div class="viewbar">
      <label class="field">
        <span class="field-label">搜索</span>
        <input type="search" id="search" placeholder="搜索任务…" aria-label="搜索现有任务">
      </label>
      <div class="field">
        <span class="field-label">排列</span>
        <div class="sortseg" id="sort" role="group" aria-label="排序方式">
          <button type="button" data-sort="id" aria-pressed="true">编号</button>
          <button type="button" data-sort="priority" aria-pressed="false">轻重</button>
          <button type="button" data-sort="date" aria-pressed="false">日期</button>
          <button type="button" data-sort="custom" aria-pressed="false">手动</button>
        </div>
      </div>
      <div class="field">
        <span class="field-label">分组</span>
        <div class="sortseg" id="groupSeg" role="group" aria-label="任务分组方式">
          <button type="button" data-group="" aria-pressed="true">平铺</button>
          <button type="button" data-group="tag" aria-pressed="false">按标签分组</button>
        </div>
      </div>
    </div>

    <div class="sort-hint" id="sortHint" hidden>
      <span>拖动任务左侧的 ⠿ 手柄调整顺序；手机上用每行的 ▲▼，键盘可 Alt+↑/↓</span>
      <button type="button" id="sortHintClose" aria-label="关闭提示">×</button>
    </div>
    <div class="tag-bar" id="tagBar" hidden aria-label="按标签快速筛选"></div>
    <ul id="tasks" aria-busy="true">
      <li class="skeleton-row" aria-hidden="true"><div class="skeleton-line w60"></div><div class="skeleton-line w30"></div></li>
      <li class="skeleton-row" aria-hidden="true"><div class="skeleton-line w60"></div><div class="skeleton-line w30"></div></li>
      <li class="skeleton-row" aria-hidden="true"><div class="skeleton-line w60"></div><div class="skeleton-line w30"></div></li>
      <li class="skeleton-row" aria-hidden="true"><div class="skeleton-line w60"></div><div class="skeleton-line w30"></div></li>
    </ul>
    <div class="task-fold" id="taskFold" hidden></div>
    <div class="few-hint" id="fewHint" hidden></div>
    <div class="filterline" id="filterLine" hidden>
      当前任务：<button type="button" class="tagchip" id="tagFilter"></button>
    </div>
    <div class="listfoot">
      <div class="foot-actions">
        <button type="button" id="openReview">今日回顾</button>
        <button type="button" id="footMemo">随手记</button>
        <button type="button" id="clearDone">清空已完成</button>
        <button type="button" id="toggleDone">隐藏已完成</button>
      </div>
      <span class="count" id="count"></span>
    </div>
    <div class="status" id="status"></div>
    <input type="file" id="decorInput" accept="image/*" multiple hidden>

    <footer>
      <span class="footquote" id="footQuote">慢慢来，比较快</span>
      <span class="footmeta">— 数据保存在服务器，默认仅自己可见，可在集邮册调整 —</span>
      <span class="today-clear" id="todayClear" hidden>今日已清空</span>
    </footer>

    <div class="mobile-quick" id="mobileQuick" aria-label="快捷入口">
      <button type="button" class="mq-card" id="mqReview">
        <span class="mq-ico"><svg class="mi"><use href="#i-file"/></svg></span>
        <b>写今日回顾</b><span>花一分钟记一句</span>
      </button>
      <button type="button" class="mq-card" id="mqStats">
        <span class="mq-ico"><svg class="mi"><use href="#i-pin"/></svg></span>
        <b>看进度足迹</b><span>这周的脚印</span>
      </button>
      <button type="button" class="mq-card" id="mqBuddies">
        <span class="mq-ico"><svg class="mi"><use href="#i-users"/></svg></span>
        <b>去集邮册</b><span>给搭子盖个章</span>
      </button>
    </div>
  </section>
    <aside class="rail" id="railRight">
      <div class="rail-card">
        <div class="rail-title">手账搭子</div>
        <div class="rail-sub" id="railBuddies">还没有搭子</div>
        <button type="button" class="rail-btn" id="railOpenBuddies">去集邮册</button>
      </div>
      <div class="rail-card rail-lite">
        <div class="rail-title">快捷</div>
        <button type="button" class="rail-btn" id="railReview">写今日回顾</button>
        <button type="button" class="rail-btn" id="railStats">看进度足迹</button>
        <button type="button" class="rail-btn" id="railShare">做张分享卡片</button>
        <button type="button" class="rail-btn" id="railNook">🌿 桌角纸花 / 今日一页</button>
      </div>
    </aside>
</div>

<nav class="bottom-nav" id="bottomNav" aria-label="移动端导航">
  <button type="button" class="bn-item on" data-btab="home" aria-current="page">
    <svg class="mi" aria-hidden="true"><use href="#i-home"/></svg><span>首页</span>
  </button>
  <button type="button" class="bn-item" data-btab="stats">
    <svg class="mi" aria-hidden="true"><use href="#i-pin"/></svg><span>足迹</span>
  </button>
  <button type="button" class="bn-item" data-btab="buddies">
    <svg class="mi" aria-hidden="true"><use href="#i-users"/></svg><span>集邮</span>
  </button>
  <button type="button" class="bn-item" data-btab="letters">
    <svg class="mi" aria-hidden="true"><use href="#i-mail"/></svg><span>信箱</span><em class="bn-dot" id="bnMailDot" hidden></em>
  </button>
  <button type="button" class="bn-item" data-btab="more">
    <svg class="mi" aria-hidden="true"><use href="#i-more"/></svg><span>我的</span>
  </button>
</nav>
<button class="decor-fab" id="decorFab" type="button" title="换纸面或贴一张图片">🖼 贴张纸</button>
<div class="paper-menu" id="paperMenu" hidden>
  <button type="button" data-paper="plain">默认</button>
  <button type="button" data-paper="lined">横线本</button>
  <button type="button" data-paper="grid">方格本</button>
  <button type="button" data-paper="kraft">牛皮纸</button>
  <button type="button" data-paper="white">纯白手绘</button>
  <button type="button" id="decorPick" class="sep">贴一张图片…</button>
</div>

<div class="curtain" id="curtain"><span></span><span></span></div>
<div class="curtain-label" id="curtainLabel">已隐身</div>

<div class="focus-timer" id="focusTimer" role="timer" aria-live="off">
  <span>专注中</span><strong id="focusClock">25:00</strong>
  <button type="button" class="focus-exit" id="focusExit">收工</button>
</div>
<div class="toast" id="toast" role="status" aria-live="polite"></div>
<div class="context-menu" id="contextMenu" hidden>
  <button type="button" data-act="due"><span class="ico"><svg class="mi"><use href="#i-calendar"/></svg></span>修改日期</button>
  <button type="button" data-act="priority"><span class="ico"><svg class="mi"><use href="#i-flag"/></svg></span>更改优先级</button>
  <button type="button" data-act="copy"><span class="ico"><svg class="mi"><use href="#i-copy"/></svg></span>复制标题</button>
  <button type="button" data-act="delete" class="danger-item"><span class="ico"><svg class="mi"><use href="#i-trash"/></svg></span>删除</button>
</div>

<div class="lightbox" id="lightbox" aria-hidden="true"></div>

<div class="toast" id="toast">
  <span id="toastText"></span>
  <button type="button" id="toastUndo">撤销</button>
</div>

<div class="drawer-backdrop" id="drawerBack"></div>
<aside class="drawer" id="drawer" aria-hidden="true" aria-label="任务详情">
  <div class="drawer-head">
    <h2 id="drawerTitle">任务详情</h2>
    <button class="close" id="drawerClose" type="button" aria-label="关闭">×</button>
  </div>
  <div class="drawer-body">
    <input class="drawer-title-input" id="drawerTitleInput" maxlength="200" aria-label="任务标题">
    <div class="drawer-attrs">
      <button type="button" class="chip" id="drawerPriority">优先级</button>
      <button type="button" class="chip" id="drawerDue">日期</button>
      <button type="button" class="chip" id="drawerRepeat">重复</button>
      <button type="button" class="chip" id="drawerTags">标签</button>
    </div>
    <span class="field-label">备注</span>
    <textarea id="notes" placeholder="写点细节、贴个链接…"></textarea>
    <div class="links" id="links"></div>
    <span class="field-label" style="display:block;margin-top:14px">子任务 <span class="muted" style="font-weight:400">（大目标可以拆小；可重命名、上下移动）</span></span>
    <div id="drawerSubs"></div>

    <span class="field-label" style="display:block;margin-top:14px">照片 / 附件</span>
    <div class="dropzone" id="dropzone">📎 点这里或把文件拖进来（图片、PDF、文本、音频）</div>
    <div class="photos large" id="photos"></div>
    <ul class="files" id="files"></ul>
    <input type="file" id="fileInput" multiple hidden>

    <span class="field-label" style="display:block;margin-top:14px">贴纸</span>
    <div class="sticker-row" id="stickerRow"></div>
    <div class="stickers" id="stickers"></div>

    <div class="drawer-tools">
      <button class="stamp-btn small" id="startFocus" type="button">开始专注</button>
      <span class="muted" id="spentText"></span>
    </div>
  </div>
  <div class="drawer-foot">
    <span class="muted" id="drawerStatus"></span>
    <button type="button" class="save-state" id="drawerSaveState" hidden aria-live="polite">已保存</button>
    <button class="stamp-btn small" id="saveNotes" type="button" disabled>保存修改</button>
  </div>
</aside>

<div class="drawer-backdrop" id="tagBack"></div>
<aside class="drawer" id="tagDrawer" aria-hidden="true" aria-label="标签">
  <div class="drawer-head">
    <h2>标签</h2>
    <button class="close" id="tagClose" type="button" aria-label="关闭">×</button>
  </div>
  <div class="drawer-body">
    <form class="tag-add" id="tagAddForm">
      <input type="text" id="newTag" placeholder="新建标签，比如 读书" maxlength="12" aria-label="新标签名">
      <button type="submit" class="btn-paper">新建</button>
    </form>
    <div class="form-err" id="tagErr" role="alert" hidden></div>
    <ul class="taglist" id="tagList"></ul>
    <p class="drawer-hint" id="tagHint">标签会出现在任务行上，点标签可以筛出同类任务；右边的 ✎ ⤳ ✕ 可以重命名、合并或删除。</p>
  </div>
</aside>

<div class="drawer-backdrop" id="trashBack"></div>
<aside class="drawer" id="trashDrawer" aria-hidden="true" aria-label="回收站">
  <div class="drawer-head">
    <h2>回收站</h2>
    <button class="close" id="trashClose" type="button" aria-label="关闭">×</button>
  </div>
  <div class="drawer-body">
    <ul class="trash" id="trashList"></ul>
  </div>
</aside>

<div class="drawer-backdrop" id="buddyBack"></div>
<aside class="drawer" id="buddyDrawer" aria-hidden="true" aria-label="集邮册">
  <div class="drawer-head">
    <h2>集邮册</h2>
    <div class="seg-view" role="group" aria-label="视图切换">
      <button type="button" id="deskBtn" title="看看今天的搭子手账桌">手账桌</button>
      <button type="button" id="viewStampBtn" class="on" aria-pressed="true">邮票</button>
    </div>
    <button type="button" class="curtain-btn" id="curtainBtn" title="拉上窗帘：隐藏我的打卡">拉窗帘</button>
    <button type="button" id="buddyViewBtn" hidden></button>
    <button class="close" id="buddyClose" type="button" aria-label="关闭">×</button>
  </div>
  <div class="drawer-body">
    <div class="drawer-card">
      <div class="dc-title"><span class="dc-dot"></span>谁可以看到我的打卡</div>
      <div class="seg-privacy" id="privacyBtns" role="group" aria-label="隐私等级">
        <button type="button" data-privacy="buddies">仅搭子</button>
        <button type="button" data-privacy="private">完全私密</button>
      </div>
      <div class="privacy-state" id="privacyState"></div>
    </div>

    <div class="drawer-card">
      <div class="dc-title"><span class="dc-dot"></span>我的账号 <span class="dc-note">发给朋友即可加你</span></div>
      <div class="my-account">
        <div class="bc-avatar me">我</div>
        <div class="acct-id"><span>账号 ID</span><strong id="myAccountName">—</strong></div>
        <button type="button" class="btn-paper" id="copyAccount">复制</button>
        <button type="button" class="btn-paper" id="copyInvite">邀请链接</button>
      </div>
      <div class="invite-hint">发邀请链接给朋友：TA 登录后打开链接，就能在集邮册里加你。</div>
    </div>

    <div class="drawer-card buddy-card-edit">
      <div class="dc-title"><span class="dc-dot"></span>搭子名片 <span class="dc-note">可选 · 只给同目标的人看</span></div>
      <div class="bk-row">
        <label for="buddyGoalSel">我的目标</label>
        <select id="buddyGoalSel" aria-label="搭子目标">
          <option value="">先不设置</option>
          <option value="四级">四级</option>
          <option value="六级">六级</option>
          <option value="初会">初会</option>
          <option value="考研">考研</option>
          <option value="期末周">期末周</option>
          <option value="长期目标">长期目标</option>
        </select>
      </div>
      <div class="bk-row"><label for="buddyBioInput">一句话</label><input type="text" id="buddyBioInput" maxlength="20" placeholder="比如：想每天背 20 个单词"></div>
      <div class="sh-switch bk-switch" id="discoverRow" role="switch" aria-checked="false" tabindex="0">
        <div><b>愿意出现在「同目标搭子」里</b><span>只展示昵称、目标、一句话和是否在写，不展示任务与统计；完全私密时不会出现；可随时关闭。</span></div>
        <i class="sh-sw"></i>
      </div>
      <button type="button" class="btn-paper" id="saveBuddyCard">保存名片</button>
    </div>

    <div class="drawer-card">
      <div class="dc-title"><span class="dc-dot"></span>添加搭子</div>
      <form class="buddy-add" id="buddyForm">
        <input type="text" id="buddyName" placeholder="输入对方账号，如 w3602623512" maxlength="20" autocomplete="off">
        <button type="submit" class="btn-paper">贴上去</button>
      </form>
      <div class="form-err" id="buddyErr" role="alert" hidden></div>
      <p class="dc-help">先自己用也完全没问题，以后想加再加。加搭子后可以互相盖章、写信、共写清单；默认只有你自己能看到打卡，随时可改。</p>
      <button type="button" class="bc-link buddy-skip" id="buddySkip">先自己用，以后再加</button>
    </div>

    <div class="dc-section">
      <span>我的搭子</span>
      <span class="dc-note" id="buddyPresence">还没有搭子，加一个一起写手账</span>
    </div>
    <ul class="buddy-list" id="buddyList"></ul>
    <p class="buddy-stamp-note">盖章只是给搭子的一句加油（🌱 太棒了 / ☕ 辛苦了 / 🫶 加油），没有排行榜，也不会比较谁更卷。</p>

    <div class="drawer-card discover-card">
      <div class="dc-title"><span class="dc-dot"></span>同目标搭子 <span class="dc-note">可选 · 只展示名片与在写状态</span></div>
      <p class="dc-help">想找人一起备考/打卡时看看。只有打开名片开关的人才会出现在这里；不想加也完全没关系。</p>
      <div class="discover-goals" id="discoverGoals"></div>
      <div class="discover-list" id="discoverList"></div>
    </div>
  </div>
</aside>
<div class="modal-backdrop" id="weekPlanModal" role="dialog" aria-modal="true" aria-labelledby="weekPlanTitle">
  <div class="modal weekplan-modal">
    <button class="close stats-close" id="weekPlanClose" type="button" aria-label="关闭周计划卡">×</button>
    <div class="wp-head">
      <svg class="pf-icon" viewBox="0 0 100 100" aria-hidden="true"><use href="#pf-flower-01"></use></svg>
      <div>
        <h2 id="weekPlanTitle">周计划卡</h2>
        <p class="hint" id="weekPlanRange"></p>
      </div>
    </div>
    <div class="wp-scroll"><div class="wp-table" id="weekPlanTable"></div></div>
    <p class="wp-foot">从本周起三周 · 已完成的会划掉，休息日会提前标出来；没有安排的日子，留白也很好。</p>
  </div>
</div>

<div class="modal-backdrop" id="nookModal" role="dialog" aria-modal="true" aria-labelledby="nookTitle">
  <div class="modal nook-modal">
    <button class="close stats-close" id="nookClose" type="button" aria-label="关闭桌角纸花">×</button>
    <h2 id="nookTitle">桌角纸花 · 今日一页</h2>
    <p class="hint">它靠你写下的每件小事长大；不浇水、不喂食、不会枯萎。</p>
    <div class="nook-grid">
      <section class="nook-plant" aria-labelledby="plantStage">
        <div class="plant-art" id="plantArt" role="img" aria-label="桌角纸花"></div>
        <div class="plant-stage" id="plantStage">小种子</div>
        <div class="plant-note" id="plantNote"></div>
        <div class="plant-chips">
          <span class="pc"><b id="plantInkNum">0</b> 件小事</span>
          <span class="pc"><b id="plantLeafNum">0</b> 片叶子</span>
          <span class="pc"><b id="plantFlowerNum">0</b> 朵纸花</span>
        </div>
        <div class="plant-next" id="plantNext"></div>
      </section>
      <section class="nook-day">
        <div id="dayCard"></div>
        <div class="nook-actions">
          <button type="button" class="tape-btn primary" id="dayCollect">收下今日一页</button>
          <button type="button" class="tape-btn" id="dayShare">做成日卡图</button>
        </div>
        <div class="nook-pages-head"><span>日卡册</span><span class="nook-pages-count" id="nookPageCount">本机已收下 0 页</span></div>
        <div class="nook-pages" id="nookPages"></div>
      </section>
    </div>
    <p class="nook-foot">每完成 3 件小事，长一片叶子；每 25 件，开一朵纸花。它只陪你记录，不会催你。</p>
  </div>
</div>

<div class="modal-backdrop" id="deskModal" role="dialog" aria-modal="true" aria-labelledby="deskTitle">
  <div class="modal desk-modal drop-in">
    <button class="close stats-close" id="deskClose" type="button" aria-label="关闭手账桌">×</button>
    <h2 id="deskTitle">今日手账桌</h2>
    <p class="hint desk-date" id="deskDate"></p>
    <p class="desk-presence"><span class="desk-dot" id="deskDot"></span><span id="deskPresenceText"></span></p>
    <div class="desk-together" id="deskTogether"></div>
    <div class="desk-surface" id="deskSurface"></div>
    <div class="desk-stamp-row" id="deskStampRow"></div>
    <div class="desk-actions">
      <button type="button" class="desk-btn primary" id="deskFocus">一起写 25 分钟</button>
      <button type="button" class="desk-btn ghost" id="deskInvite">邀请搭子</button>
      <button type="button" class="desk-btn ghost" id="deskToStamps">查看邮票</button>
      <button type="button" class="desk-btn primary" id="deskLeave">收工 · 结束今日在场</button>
    </div>
    <p class="desk-footnote" id="deskFootnote">「收工」会结束你今天在桌上的在场状态并自动保存手账；仅关闭弹窗不会结束在场。</p>
  </div>
</div><div class="drawer-backdrop" id="letterBack"></div>
<aside class="drawer" id="letterDrawer" aria-hidden="true" aria-label="信箱">
  <div class="drawer-head">
    <h2>信箱</h2>
    <button class="close" id="letterClose" type="button" aria-label="关闭">×</button>
  </div>
  <div class="drawer-body">
    <div class="letter-mode" id="letterMode" role="group" aria-label="寄给谁">
      <button type="button" data-mode="self" class="on" aria-pressed="true">写给自己</button>
      <button type="button" data-mode="buddy" aria-pressed="false">写给搭子</button>
    </div>
    <p class="letter-self-hint" id="letterSelfHint">写给自己的信只有你能看到，像一页私密日记；写给自己不限次数。</p>
    <div class="letter-pals" id="letterPals" hidden>
      <span class="lp-label">选搭子</span>
      <div class="lp-list" id="lpList"></div>
    </div>
    <form class="letter-form" id="letterForm">
      <input type="text" id="letterTo" placeholder="点上面的搭子，或直接输入对方账号" maxlength="20">
      <select id="letterStyle" aria-label="信纸样式">
        <option value="" selected>随机 / 都行</option>
        <option value="postcard">复古明信片</option>
        <option value="kraft">牛皮纸信纸</option>
        <option value="letter">素白信纸</option>
      </select>
      <textarea id="letterText" placeholder="写一句话给自己…（写给搭子每天一封，写给自己不限）" maxlength="400" required></textarea>
      <button type="submit" class="btn-seal seal-with-text" title="盖上火漆寄出"><span class="seal-ico">◉</span><span class="seal-txt">盖上火漆寄出</span></button>
    </form>
    <div class="form-err" id="letterErr" role="alert" hidden></div>
    <div class="letter-sub">收到的信</div>
    <ul class="letter-list" id="letterList"></ul>
  </div>
</aside>
<div class="drawer-backdrop" id="sharedBack"></div>
<aside class="drawer" id="sharedDrawer" aria-hidden="true" aria-label="共享清单">
  <div class="drawer-head">
    <h2>共享清单</h2>
    <button class="close" id="sharedClose" type="button" aria-label="关闭">×</button>
  </div>
  <div class="drawer-body">
    <div id="sharedListView">
      <div class="sticky-note">联名清单：和搭子共用一份待办，谁完成都记在清单上。</div>
      <form class="inline-form dashed-create" id="sharedCreate">
        <input type="text" id="sharedName" placeholder="新清单名，比如「周末大扫除」" maxlength="24" required>
        <button type="submit" class="inline-icon-btn" title="新建联名清单" aria-label="新建联名清单">＋建</button>
      </form>
      <div class="form-err" id="sharedErr" role="alert" hidden></div>
      <div class="shared-tpls" id="sharedTpls">
        <span class="stp-label">从模板开始：</span>
        <button type="button" data-stpl="group">小组作业</button>
        <button type="button" data-stpl="trip">周末出游</button>
        <button type="button" data-stpl="party">朋友聚会</button>
        <button type="button" data-stpl="final">期末周复习</button>
        <button type="button" data-stpl="home">合租生活</button>
      </div>
      <ul class="shared-list" id="sharedList"></ul>
    </div>
    <div class="shared-detail" id="sharedDetail" hidden>
      <button type="button" class="back-link" id="sharedBackBtn">‹ 返回列表</button>
      <strong class="shared-title" id="sharedTitle">清单</strong>
      <div class="shared-summary" id="sharedSummary"></div>
      <div class="shared-filter" id="sharedFilter"></div>
      <div class="shared-actions">
        <button type="button" class="inline-icon-btn" id="sharedRemind">提醒未完成搭子</button>
      </div>
      <ul class="shared-tasks" id="sharedTasks"></ul>
      <form class="inline-form" id="sharedAddForm">
        <input type="text" id="sharedTaskTitle" placeholder="往清单里加一条…" maxlength="120" required>
        <button type="submit" class="inline-icon-btn" title="添加任务" aria-label="添加任务">✈</button>
      </form>
      <form class="inline-form" id="sharedInviteForm">
        <input type="text" id="sharedInviteName" placeholder="输入搭子的账号…" maxlength="20">
        <button type="submit" class="inline-icon-btn" title="邀请搭子" aria-label="邀请搭子">✉</button>
      </form>
      <div class="inline-feedback" id="sharedInviteMsg" hidden></div>
      <ul class="shared-notes" id="sharedNotes"></ul>
    </div>
  </div>
</aside>
<div class="pomo" id="pomo" aria-hidden="true">
  <div class="pomo-card">
    <div class="pomo-label">FOCUS</div>
    <div class="pomo-title" id="pomoTitle">专注</div>
    <div class="pomo-time" id="pomoTime">25:00</div>
    <div class="pomo-actions">
      <button type="button" id="pomoToggle">开始</button>
      <button type="button" id="pomoRecord">结束并记录</button>
      <button type="button" class="ghost" id="pomoClose">关闭</button>
    </div>
  </div>
</div>

<div class="modal-backdrop" id="accountModal" role="dialog" aria-modal="true" aria-labelledby="accountTitle">
  <div class="modal sound-modal drop-in">
    <h2 id="accountTitle">账号设置</h2>
    <p class="hint">改密码后，当前设备保持登录，其它设备全部退出</p>
    <form id="pwdForm">
      <div class="acct-group-title">修改密码</div>
      <div class="set-row column">
        <span class="set-label">旧密码</span>
        <input class="text-input" id="oldPass" type="password" autocomplete="current-password" required>
      </div>
      <div class="set-row column">
        <span class="set-label">新密码（至少 8 位）</span>
        <input class="text-input" id="newPass" type="password" autocomplete="new-password" minlength="8" required>
      </div>
      <div class="set-row column">
        <span class="set-label">确认新密码</span>
        <input class="text-input" id="newPass2" type="password" autocomplete="new-password" minlength="8" required>
      </div>
      <div class="msg" id="pwdMsg"></div>
      <div class="actions-row">
        <button type="button" class="cancel" id="accountCancel">关闭</button>
        <button type="submit">改密码</button>
      </div>
    </form>

    <div class="acct-group-title">绑定邮箱</div>
    <div class="set-row column">
      <span class="set-label">找回密码时备用</span>
      <div class="acct-inline">
        <input class="text-input" id="emailInput" type="email" placeholder="you@example.com">
        <button type="button" class="acct-save" id="saveEmail">保存</button>
      </div>
      <span class="state" id="emailState"></span>
    </div>

    <div class="acct-group-title danger">危险操作</div>
    <div class="actions-row">
      <button type="button" class="cancel" id="logoutAll">退出所有设备</button>
    </div>
  </div>
</div>

<div class="guide-spot" id="guideSpot" hidden></div>
<div class="guide" id="guide" hidden>
  <div class="guide-card">
    <svg class="guide-doodle" viewBox="0 0 120 46" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true">
      <path d="M22 32c-7 0-12-4.6-12-10.4S15 11 22 11c2.6-4.6 7.4-7 12.8-7 7.6 0 13.6 4.8 15.4 11.2 1-.4 2.2-.7 3.4-.7 5.6 0 10.4 4.2 10.4 9.4S59 32 53 32z"/>
      <path d="M88 34c0-5 4.6-9 10.4-9 1.4-4 5.4-6.6 9.6-6.6 5.4 0 9.6 3.4 10.6 8.2"/>
      <path d="M76 36c0-3.4 2.4-6 5.8-6s5.8 2.6 5.8 6c0 2.2-1.6 3.6-3.4 3.6-1 0-1.6-.5-2-.9-.4.4-1 .9-2 .9-1.8 0-4.2-1.4-4.2-3.6z"/>
      <circle cx="79" cy="27" r="1.6"/><circle cx="84" cy="25" r="1.6"/><circle cx="88" cy="27" r="1.6"/>
    </svg>
    <div class="guide-step" id="guideStep">STEP 1 / 3</div>
    <h2 id="guideTitle">欢迎来到手账</h2>
    <p id="guideText"></p>
    <div class="guide-dots" id="guideDots"><i class="on"></i><i></i><i></i></div>
    <div class="actions-row">
      <button type="button" class="cancel" id="guideSkip">跳过</button>
      <button type="button" id="guideNext">下一步</button>
    </div>
  </div>
</div>
<div class="modal-backdrop" id="soundModal" role="dialog" aria-modal="true" aria-labelledby="soundTitle">
  <div class="modal sound-modal">
    <h2 id="soundTitle">外观与声音</h2>
    <p class="hint">字体、强调色与音频都会同步到你的账号</p>

    <div class="set-row">
      <span class="set-label">省电极简</span>
      <label class="toggle"><input type="checkbox" id="liteOn"><span></span></label>
    </div>
    <p class="hint lite-hint">关掉手绘装饰、彩纸动效和后台轮询，留一张安静的白纸；电量低或想专注时很好用。</p>

    <div class="set-row">
      <span class="set-label">隐藏连续与完成率</span>
      <label class="toggle"><input type="checkbox" id="hideStatsOn"><span></span></label>
    </div>
    <p class="hint lite-hint">不想被数字催着走时打开：足迹里的「连着写」、最佳连续与完成率会收起来，只留下近 12 周的完成/记录天数和今天做了几件。</p>
    <div class="set-row">
      <span class="set-label">关闭到期提醒</span>
      <label class="toggle"><input type="checkbox" id="hideDueOn"><span></span></label>
    </div>
    <p class="hint lite-hint">不显示顶部「已过原定日期」提示条与侧栏到期提醒；任务与日期仍在，想处理时再处理。</p>
    <div class="set-row">
      <span class="set-label">完成时反馈</span>
      <select id="fxSel" class="mini-select" aria-label="完成反馈">
        <option value="calm">轻轻划掉（默认）</option>
        <option value="full">盖一枚小印 + 小纸屑</option>
        <option value="off">关闭动画，只更新状态</option>
      </select>
    </div>
    <p class="hint lite-hint">默认只是轻轻划掉 + 一句“记下了”；想要仪式感可选盖章；不想被打扰就关掉动画——完成本身仍会被记录。按钮音效由上方「按钮音效」单独控制。</p>

    <div class="set-row">
      <span class="set-label">字体</span>
      <select id="fontSel" class="mini-select" aria-label="字体">
        <option value="hand">手写体</option>
        <option value="print">印刷体</option>
        <option value="round">圆体</option>
      </select>
    </div>

    <div class="set-row">
      <span class="set-label">配色</span>
      <select id="accentSel" class="mini-select" aria-label="配色">
        <option value="red">砖红（默认）</option>
        <option value="blue">黛蓝</option>
        <option value="green">墨绿</option>
        <option value="warm">暖棕 · 低饱和</option>
        <option value="mist">雾蓝 · 低饱和</option>
      </select>
    </div>
    <p class="hint lite-hint">低负担配色：暖棕 / 雾蓝饱和度更低，长时间看更安静；可以和下面的纸面风格自由搭配。</p>

    <div class="set-row">
      <span class="set-label">字号</span>
      <select id="fsSel" class="mini-select" aria-label="字号">
        <option value="m">标准</option>
        <option value="l">大一点</option>
        <option value="xl">特大（看得更清楚）</option>
      </select>
    </div>
    <div class="set-row">
      <span class="set-label">排版留白</span>
      <select id="roomSel" class="mini-select" aria-label="排版留白">
        <option value="0">标准</option>
        <option value="1">宽松（更疏朗）</option>
      </select>
    </div>
    <p class="hint lite-hint">字号和留白会一起作用于任务、备注、弹窗与手账卡片；视力偏弱或喜欢宽松排版时可以调大。</p>

    <div class="set-row">
      <span class="set-label">手账纸感纹理</span>
      <label class="toggle"><input type="checkbox" id="textureOn" checked><span></span></label>
    </div>
    <p class="hint lite-hint">纸纹、装订线、和纸胶带和叠页边是手账的质感来源；想安静一点可以关掉纹理，或用上面的「省电极简」。</p>
    <div class="set-row">
      <span class="set-label">省流量模式</span>
      <label class="toggle"><input type="checkbox" id="datasaverOn"><span></span></label>
    </div>
    <p class="hint lite-hint">弱网或流量少时打开：不加载音效与背景音乐、不加载贴纸装饰，也减少非必要请求；首次使用会参考浏览器的「省流量」偏好自动判断。加载后会显示轻量加载提示。</p>

    <div class="set-row">
      <span class="set-label">按钮音效</span>
      <label class="toggle"><input type="checkbox" id="sfxOn"><span></span></label>
    </div>
    <div class="set-row sub">
      <button type="button" id="pickSfx">更换音效</button>
      <span class="state" id="sfxState">未自定义</span>
    </div>

    <div class="set-row">
      <span class="set-label">背景音乐</span>
      <label class="toggle"><input type="checkbox" id="bgmOn"><span></span></label>
    </div>
    <div class="set-row sub">
      <button type="button" id="pickBgm">更换音乐</button>
      <span class="state" id="bgmState">未自定义</span>
    </div>

    <div class="set-row column">
      <span class="set-label">音量</span>
      <input type="range" id="vol" min="0" max="100" step="5">
    </div>

    <input type="file" id="sfxFile" accept="audio/*" hidden>
    <input type="file" id="bgmFile" accept="audio/*" hidden>

    <div class="actions-row">
      <button type="button" class="cancel" id="soundClose">关闭</button>
    </div>
  </div>
</div>

<div class="modal-backdrop" id="recoveryModal" role="dialog" aria-modal="true" aria-labelledby="recoveryTitle">
  <div class="modal sound-modal">
    <h2 id="recoveryTitle">设置密保</h2>
    <p class="hint">忘记密码时用这组问答找回，答案不区分大小写</p>
    <form id="recoveryForm">
      <div class="set-row column">
        <span class="set-label">密保问题</span>
        <input class="text-input" id="recQuestion" maxlength="40" placeholder="例如：我小学的名字" required>
      </div>
      <div class="set-row column">
        <span class="set-label">答案</span>
        <input class="text-input" id="recAnswer" maxlength="64" autocomplete="off" required>
      </div>
      <div class="msg" id="recMsg"></div>
      <div class="actions-row">
        <button type="button" class="cancel" id="recoveryCancel">取消</button>
        <button type="submit">保存</button>
      </div>
    </form>
  </div>
</div>

<div class="modal-backdrop" id="importModal" role="dialog" aria-modal="true" aria-labelledby="importTitle">
  <div class="modal">
    <h2 id="importTitle">导入任务</h2>
    <p class="hint">每行一条，字段用制表符分隔：标题　优先级　截止日　目标完成日　标签（后四项可省略）；也可以直接粘贴导出的 JSON 备份</p>
    <textarea id="importText" placeholder="写周报&#9;高&#9;2026-12-05&#9;2026-12-03&#9;工作 汇报&#10;买菜&#9;低&#9;2026-12-02&#10;- [ ] 只有标题也可以"></textarea>
    <label class="upload">选择 .txt / .md 文件<input type="file" id="importFile" accept=".txt,.md,.json,application/json,text/plain" hidden></label>
    <div class="actions-row">
      <button type="button" class="cancel" id="importCancel">取消</button>
      <button type="button" id="importDo">导入</button>
    </div>
  </div>
</div>

<div class="modal-backdrop" id="reviewModal" role="dialog" aria-modal="true" aria-labelledby="reviewTitle">
  <div class="modal review-modal">
    <button class="close stats-close" id="reviewCloseX" type="button" aria-label="关闭今日复盘">×</button>
    <h2 id="reviewTitle">今日复盘</h2>
    <p class="review-empathy">今天也辛苦了，哪怕只完成一件小事，也值得记下来。</p>
    <p class="hint review-stat" id="reviewStat">今天勾掉了 0 件小事 · 本周已复盘 0 天</p>
    <div class="review-label">今天的心情（可选）</div>
    <div class="moods" id="moods">
      <button type="button" data-mood="😄" aria-pressed="false"><span class="mood-ico">😄</span><span class="mood-txt">开心</span></button>
      <button type="button" data-mood="🙂" aria-pressed="false"><span class="mood-ico">🙂</span><span class="mood-txt">还不错</span></button>
      <button type="button" data-mood="😪" aria-pressed="false"><span class="mood-ico">😪</span><span class="mood-txt">疲惫</span></button>
      <button type="button" data-mood="😢" aria-pressed="false"><span class="mood-ico">😢</span><span class="mood-txt">难过</span></button>
      <button type="button" data-mood="😰" aria-pressed="false"><span class="mood-ico">😰</span><span class="mood-txt">焦虑</span></button>
      <button type="button" data-mood="😶" aria-pressed="false"><span class="mood-ico">😶</span><span class="mood-txt">迷茫</span></button>
      <button type="button" data-mood="😣" aria-pressed="false"><span class="mood-ico">😣</span><span class="mood-txt">愧疚</span></button>
      <button type="button" data-mood="✨" aria-pressed="false"><span class="mood-ico">✨</span><span class="mood-txt">小确幸</span></button>
    </div>
    <div class="review-reply" id="reviewReply" hidden></div>
    <div class="review-label">写一句就好（选填）· 不知道写什么？点一句就成文，也可以改</div>
    <div class="review-prompts" id="reviewPrompts">
      <button type="button" data-prompt="今天有一件小事，值得记下来。">今天有一件小事，值得记下来</button>
      <button type="button" data-prompt="今天没能全部完成，但我做到这里已经够了。">做到这里，已经够了</button>
      <button type="button" data-prompt="明天只做一件最小的事，不贪多。">明天先做一件最小的事</button>
    </div>
    <div class="review-label">不知道写什么？套一个复盘模板</div>
    <div class="review-tpls" id="reviewTplChips">
      <button type="button" data-rtpl="daily">轻量 · 今天</button>
      <button type="button" data-rtpl="week">周复盘</button>
      <button type="button" data-rtpl="final">期末复盘</button>
      <button type="button" data-rtpl="exam">考证 / 备考</button>
      <button type="button" data-rtpl="rest">休息周</button>
    </div>
    <textarea id="reviewText" placeholder="写一句就好，哪怕只有几个字…"></textarea>
    <div class="hint-err" id="reviewHint" hidden>选个心情，或者写一句，都可以</div>
    <div class="actions-row review-actions">
      <button type="button" class="cancel" id="reviewCancel">先不写</button>
      <button type="button" id="reviewSave">保存今天的小记</button>
    </div>
  </div>
</div>
<div class="modal-backdrop" id="statsModal" role="dialog" aria-modal="true" aria-labelledby="statsTitle">
  <div class="modal wide slide-up stats-modal">
    <div class="m-head">
      <div class="titles">
        <h2 id="statsTitle">进度足迹<span class="stats-cal-tag">日历</span></h2>
        <p class="hint stats-date" id="statsDate"></p>
      </div>
      <button class="close stats-close" id="statsCloseX" type="button" aria-label="关闭进度足迹">×</button>
    </div>

    <div id="statsData">
      <p class="stats-summary" id="statsHint"></p>

      <div class="foot-stats">
        <div class="foot-stat"><span class="foot-tape"></span><div class="v" id="statTotal">0</div><div class="k">近 12 周完成</div><div class="sub">件件都算数</div></div>
        <div class="foot-stat"><span class="foot-tape"></span><div class="v" id="statActive">0</div><div class="k">有记录的天</div><div class="sub">近 12 周</div></div>
        <div class="foot-stat"><span class="foot-tape"></span><div class="v" id="statToday">0</div><div class="k">今日完成</div><div class="sub" id="statTodaySub">共 0 项</div></div>
        <div class="foot-stat stat-soft"><span class="foot-tape"></span><div class="v" id="statStreak">0</div><div class="k">连着写</div><div class="sub" id="statStreakSub">断了也没关系</div></div>
      </div>
      <div class="stats-secondary" id="statsSecondary">最佳连续 <b id="statBest">0</b> 天 · 假条会帮忙衔接，不用硬撑</div>

      <div class="heat-card">
        <div class="hc-head">
          <span class="hc-title" id="heatTitle">最近 1 周的足迹</span>
          <div class="hc-range" id="heatRange" role="group" aria-label="时间范围">
            <button type="button" data-range="1" class="on" title="一日一格 · 看本周每天">1 周 · 日格</button>
            <button type="button" data-range="26" title="一格一周 · 最近 6 个月">6 月 · 周格</button>
            <button type="button" data-range="52" title="一格一周 · 今年含未来周，可提前安排">1 年 · 周格</button>
          </div>
        </div>

        <div class="week-view" id="weekView">
          <div class="week-days" id="weekDays" role="grid" aria-label="本周每日足迹"></div>
        </div>

        <div class="year-view" id="yearView" hidden>
          <div class="year-weeks" id="yearWeeks" role="grid" aria-label="按周完成热力图，一格一周"></div>
        </div>

        <div class="heat-legend" id="heatLegend">
          <span>少</span><i class="l0"></i><i class="l1"></i><i class="l2"></i><i class="l3"></i><i class="l4"></i><span>多</span>
          <span class="sp"></span><span class="year-legend-note">一日一格 · 点格子看这天</span>
        </div>
        <div class="heat-legend" id="yearLegend" hidden>
          <span>少</span><i class="l0"></i><i class="l1"></i><i class="l2"></i><i class="l3"></i><i class="l4"></i><span>多</span>
          <span class="sp"></span><span class="year-legend-note">一格一周 · 点格子看该周（可按周复盘）</span>
        </div>
        <div class="heat-plan-note" id="heatExamNote" hidden></div>

        <div class="day-detail" id="dayDetail" aria-live="polite">
          <span class="dd-ic">🗓️</span>
          <span id="ddText"></span>
          <button type="button" class="dd-go dd-report" id="ddReport" hidden>看周报</button>
          <button type="button" class="dd-go" id="ddGo">去完成</button>
        </div>

        <div class="heat-empty" id="heatEmpty" hidden>
          <div class="e-ic">🐾</div>
          <div class="e-t" id="heatEmptyTitle">这里还空着，没关系</div>
          <div class="e-d" id="heatEmptyDesc">完成一件小事，就会点亮一格。不用连续，也不用补卡。</div>
          <div class="heat-empty-actions">
            <button class="heat-empty-cta" id="heatEmptyCta" type="button">去写一件小事</button>
            <button class="heat-empty-cta ghost" id="heatEmptyPlan" type="button">看看备考计划</button>
          </div>
        </div>
        <div class="swipe-hint" id="heatSwipeHint">← 左右滑动切换：1 周 / 6 月 / 1 年 →</div>
      </div>

      <div class="leave-card" id="leaveCard">
        <div class="leave-head">
          <div class="leave-title">🌿 假条 · 提前计划休息日</div>
          <div class="leave-quota" id="leaveQuota">本月还有 2 张</div>
        </div>
        <p class="leave-hint">每月 2 张。只能提前贴给未来的某一天：休息日当天不用完成，也不算断签；过了那天就不能补，也不能当天补。</p>
        <div class="leave-form">
          <input type="date" id="leaveDate" aria-label="选择休息日">
          <button type="button" class="tape-btn" id="leaveAdd">贴一张假条</button>
        </div>
        <div class="leave-date-hint" id="leaveDateHint"></div>
        <div class="leave-list" id="leaveList"></div>
        <div class="leave-msg" id="leaveMsg" hidden></div>
      </div>

      <div class="foot-marks">
        <div class="fm-row">
          <span class="fm-label">印记</span>
          <div class="marks" id="marksRow" role="radiogroup" aria-label="足迹印记样式">
            <button type="button" class="mark-btn" data-mark="dot" data-name="圆点" aria-pressed="true"><span class="m-ico">●</span><span class="m-name">圆点</span></button>
            <button type="button" class="mark-btn" data-mark="heart" data-name="爱心" aria-pressed="false"><span class="m-ico">♥</span><span class="m-name">爱心</span></button>
            <button type="button" class="mark-btn" data-mark="clover" data-name="花朵" aria-pressed="false"><span class="m-ico">✿</span><span class="m-name">花朵</span></button>
            <button type="button" class="mark-btn" data-mark="paw" data-name="爪印" aria-pressed="false"><span class="m-ico">爪</span><span class="m-name">爪印</span></button>
            <button type="button" class="mark-btn" data-mark="star" data-name="星星" aria-pressed="false"><span class="m-ico">★</span><span class="m-name">星星</span></button>
          </div>
        </div>
        <div class="mark-preview"><span class="pv" id="markPreview">●</span><span>预览：<b id="markName">圆点</b> · 用于足迹标记</span></div>
      </div>

      <div class="milestone" id="milestone"><div><b>连续 7 天</b>好习惯纪念印</div></div>
    </div>

    <div class="mood-trend" id="moodTrend" hidden></div>

    <div class="stats-actions">
      <button type="button" class="stats-btn ghost" id="statsMonthly">本月报告</button>
      <button type="button" class="stats-btn ghost" id="statsWeekly">本周周报 / 复盘</button>
      <button type="button" class="stats-btn primary" id="statsSave">保存并关闭</button>
    </div>
    <p class="actions-hint">印记选择保存在账号偏好中；「保存并关闭」与右上角 × 均可关闭，Esc / 点击遮罩同样有效。</p>

    <div class="confirm-mask" id="markConfirmMask">
      <div class="confirm-sheet" role="dialog" aria-modal="true" aria-label="保存印记确认">
        <h3>保存印记并关闭？</h3>
        <p>将把当前选择的「<b id="confirmMark">圆点</b>」印记保存为足迹标记样式；足迹数据本身无需手动保存。</p>
        <div class="row">
          <button type="button" class="stats-btn ghost" id="markCancel">继续看看</button>
          <button type="button" class="stats-btn primary" id="markConfirm">保存并关闭</button>
        </div>
      </div>
    </div>
  </div>
</div>

<div class="undo-bar" id="undoBar" hidden>
  <span class="u-text" id="undoText"></span>
  <button type="button" id="undoBtn">撤销</button>
</div>

<div class="tip-card" id="tipCard" hidden role="status" aria-live="polite">
  <button type="button" class="tip-x" id="tipClose" aria-label="关闭小提示">×</button>
  <div class="tip-head"><span class="tip-doodle" aria-hidden="true">🐾</span><b id="tipTitle"></b></div>
  <p class="tip-text" id="tipText"></p>
  <div class="tip-actions" id="tipActions"></div>
</div>
<div class="modal-backdrop" id="buddyProfileModal" role="dialog" aria-modal="true" aria-labelledby="buddyProfileName">
  <div class="modal drop-in buddy-profile-modal">
    <button class="close stats-close" id="buddyProfileClose" type="button" aria-label="关闭搭子主页">×</button>
    <div class="bp-head">
      <div class="stamp-face bp-face" id="buddyProfileFace">A</div>
      <div class="bp-title">
        <h2 id="buddyProfileName">搭子</h2>
        <p class="hint" id="buddyProfileMeta"></p>
      </div>
    </div>
    <div class="bp-stats" id="buddyProfileStats"></div>
    <div class="bp-stamps" id="buddyProfileStamps"></div>
    <div class="actions-row" style="margin-top:14px">
      <button type="button" class="tape-btn" id="buddyProfileLetter">寄信</button>
      <button type="button" class="tape-btn" id="buddyProfileDispatch">派活</button>
      <button type="button" class="bc-link danger" id="buddyProfileBlock">不再联系</button>
      <button type="button" class="cancel" id="buddyProfileDone">收起</button>
    </div>
  </div>
</div>
<div class="modal-backdrop" id="weeklyModal" role="dialog" aria-modal="true" aria-labelledby="weeklyTitle">
  <div class="modal wide">
    <button class="close stats-close" id="weeklyClose" type="button" aria-label="关闭周报">×</button>
    <h2 id="weeklyTitle">本周手账周报 · 周复盘</h2>
    <p class="hint" id="weeklyHint"></p>
    <div class="weekly-nav">
      <button type="button" id="weeklyPrev">‹ 上一周</button>
      <span id="weeklyRange"></span>
      <button type="button" id="weeklyNext">下一周 ›</button>
    </div>
    <div class="swipe-hint">← 左右滑动切换上一周 / 下一周 →</div>
    <div class="weekly-mode" id="weeklyMode" role="group" aria-label="周报图片样式">
      <button type="button" data-wmode="summary" class="on" aria-pressed="true">导出分享卡</button>
      <button type="button" data-wmode="story" aria-pressed="false">手账体 · 叙事</button>
      <button type="button" data-wmode="data" aria-pressed="false">数据版</button>
    </div>
    <div class="weekly-preview"><canvas id="weeklyCanvas" width="720" height="960" aria-label="本周周报卡片预览"></canvas></div>
    <div class="weekly-review" id="weeklyReview"></div>
    <div class="weekly-tools">
      <label>这周我想留下的理由（选填，会出现在手账体图片里；本机记住）
        <input type="text" id="weeklyReason" maxlength="60" placeholder="例如：这周虽然只做了几件，但睡得更好了">
      </label>
      <label>遮挡词（空格分隔，含这些词的行会被涂黑）
        <input type="text" id="weeklyMask" placeholder="例如：公司名 客户名">
      </label>
      <div class="weekly-share-row">
        <button type="button" class="tape-btn" id="weeklyShare" hidden>分享给朋友</button>
        <button type="button" class="tape-btn" id="weeklyDownload">保存图片</button>
      </div>
      <div class="weekly-batch">
        <label>批量导出 <select id="weeklyBatchN" class="mini-select" aria-label="批量导出周数"><option value="4">最近 4 周</option><option value="8">最近 8 周</option><option value="12">最近 12 周</option></select></label>
        <button type="button" class="tape-btn" id="weeklyBatchBtn">导出 ZIP</button>
        <label class="sh-check"><input type="checkbox" id="weeklyBatchSafe" checked> 批量不含复盘原文</label>
      </div>
      <div class="weekly-text-row">
        <button type="button" class="tape-btn" id="weeklyPlanBtn">看看周计划卡</button>
        <button type="button" class="tape-btn" id="weeklyCopyText">复制文字版周报</button>
        <button type="button" class="tape-btn" id="weeklyExportTxt">下载文字稿</button>
      </div>
    </div>
    <div class="actions-row center" style="margin-top:12px">
      <button type="button" class="tape-btn" id="weeklyDone">收好</button>
    </div>
  </div>
</div>
<div class="modal-backdrop" id="reportModal" role="dialog" aria-modal="true" aria-labelledby="reportTitle">
  <div class="modal wide report-modal">
    <button class="close stats-close" id="reportCloseX" type="button" aria-label="关闭月报">×</button>
    <div class="m-head report-head">
      <div class="titles">
        <h2 id="reportTitle">月报与情绪报告</h2>
        <p class="hint" id="reportSub">这个月，慢慢来</p>
      </div>
      <div class="report-nav" role="group" aria-label="选择月份">
        <button type="button" id="reportPrev" aria-label="上个月">‹</button>
        <span id="reportMonthLabel">—</span>
        <button type="button" id="reportNext" aria-label="下个月">›</button>
      </div>
    </div>
    <div class="swipe-hint">← 左右滑动切换月份 →</div>
    <div id="reportBody">
      <p class="report-lead" id="reportLead"></p>
      <div class="report-stats" id="reportStats"></div>
      <div class="report-empty" id="reportEmpty" hidden>
        <div class="re-ic">🐾</div>
        <b>这个月还没有记录</b>
        <p>没关系，断更不用补卡。想写的时候，从今天的一件小事开始就好。</p>
        <button type="button" class="tape-btn" id="reportEmptyCta">先记今天的一件事</button>
      </div>
      <div id="reportContent">
        <div class="report-grid">
          <section class="report-card">
            <h3>这个月的心情</h3>
            <div id="reportMood"></div>
          </section>
          <section class="report-card">
            <h3>最常提到的词</h3>
            <div id="reportWords"></div>
          </section>
        </div>
        <section class="report-card">
          <h3>这个月写下的句子</h3>
          <div id="reportQuotes"></div>
        </section>
        <p class="report-note">这些只是你自己的记录，不是心理测评。如果持续很难受，可以找信任的人聊聊，或联系学校心理中心。</p>
      </div>
    </div>
    <div class="report-export-row" id="reportExportRow">
      <span class="re-label">导出</span>
      <button type="button" class="tape-btn" id="reportPng">导出本月图片</button>
      <select id="reportBatchN" class="mini-select" aria-label="批量月数"><option value="3">最近 3 个月</option><option value="6">最近 6 个月</option></select>
      <button type="button" class="tape-btn" id="reportBatch">批量导出月报 ZIP</button>
      <button type="button" class="tape-btn" id="reportCopyText">复制文字版月报</button>
    </div>    <div class="actions-row report-actions">
      <button type="button" class="stats-btn ghost" id="reportShare">做成月报卡片</button>
      <button type="button" class="stats-btn primary" id="reportDone">收好</button>
    </div>
  </div>
</div>

<div class="modal-backdrop" id="planModal" role="dialog" aria-modal="true" aria-labelledby="planTitle">
  <div class="modal wide plan-modal">
    <button class="close stats-close" id="planCloseX" type="button" aria-label="关闭计划与场景模板">×</button>
    <h2 id="planTitle">计划与场景模板</h2>
    <p class="hint">备考、学期计划、期末复习、考证打卡、休息充电、周复盘——选一个场景，一键排进手账，之后随时可改可删。不用排满，先每天碰一下。</p>
    <div class="plan-tpls" id="planTpls"></div>
    <div class="plan-set">
      <label for="planExamDate">目标日期（考试 / 学期结束）</label>
      <input type="date" id="planExamDate">
      <span class="hint" id="planExamHint">设置后会在首页显示倒计时（学期 / 休息 / 复盘模板可不设）；也可以只生成任务不设倒计时。</span>
    </div>
    <p class="plan-preview" id="planPreview"></p>
    <div class="form-err" id="planErr" role="alert" hidden></div>
    <div class="actions-row plan-actions">
      <button type="button" class="cancel" id="planCancel">先不用</button>
      <button type="button" id="planApply">套用到我的手账</button>
    </div>
    <div class="plan-tips">
      <span>不想用模板？</span>
      <button type="button" class="bc-link" id="planSetOnly">只设考试倒计时</button>
      <button type="button" class="bc-link" id="planClearExam">清除倒计时</button>
    </div>
  </div>
</div>

<div class="modal-backdrop" id="memoModal" role="dialog" aria-modal="true" aria-labelledby="memoTitle">
  <div class="modal memo-modal">
    <button class="close stats-close" id="memoCloseX" type="button" aria-label="关闭随手记">×</button>
    <h2 id="memoTitle">随手记 <span class="memo-sub">碎碎念 / 小情绪</span></h2>
    <p class="hint">不用是任务，也不用有结论。此刻的心情、这周的焦虑、突然想到的一句话，都可以先放这里；只保存在你自己的账号里。</p>
    <div class="memo-moods" id="memoMoods" role="group" aria-label="此刻心情（可选）">
      <button type="button" data-mood="焦虑">😣 焦虑</button>
      <button type="button" data-mood="累">😮‍💨 累</button>
      <button type="button" data-mood="平静">🍃 平静</button>
      <button type="button" data-mood="开心">☀️ 开心</button>
      <button type="button" data-mood="期待">✨ 期待</button>
      <button type="button" data-mood="烦">🌀 烦</button>
    </div>
    <textarea id="memoText" maxlength="2000" placeholder="比如：这周有点焦虑，怕六级来不及…（写下来就好，不用解决）"></textarea>
    <div class="memo-row">
      <span class="muted" id="memoState" aria-live="polite"></span>
      <button type="button" class="stamp-btn small" id="memoSave">记下来</button>
    </div>
    <div class="memo-list-head"><b>最近写下的</b><span class="muted" id="memoCount"></span></div>
    <div class="memo-list" id="memoList"><div class="memo-empty">还没有写下的小情绪或碎碎念。<br>不一定要有事才写，写一句“今天有点累”也可以。</div></div>
  </div>
</div>
<div class="modal-backdrop" id="backupModal" role="dialog" aria-modal="true" aria-labelledby="backupTitle">
  <div class="modal backup-modal">
    <button class="close stats-close" id="backupCloseX" type="button" aria-label="关闭备份与恢复">×</button>
    <h2 id="backupTitle">备份与恢复</h2>
    <p class="hint">手账记录只在本站服务器上，自动快照也在同一台服务器；把一份备份放到你自己手里，才更安心。</p>
    <div class="backup-auto">
      <b>服务端自动快照</b>
      <span id="backupAutoInfo">正在读取…</span>
      <span class="hint" id="backupAutoHint">每次保存前自动留一份，每天最多一份，最多保留 14 份；与你的数据同服务器，不能替代你自己的离线备份。</span>
    </div>
    <div class="backup-last">
      <b>上次手动导出（本机记录）</b>
      <span id="backupLastInfo">还没有导出过</span>
    </div>
    <div class="backup-grid">
      <a class="tape-btn" id="bkJson" href="/api/export.json" download>下载 JSON 备份（可恢复）</a>
      <a class="tape-btn" id="bkTxt" href="/api/export.txt" download>下载纯文本备份（.txt）</a>
      <a class="tape-btn" id="bkMd" href="/api/export.md" download>下载 Markdown（.md）</a>
      <a class="tape-btn" id="bkSnap" href="/api/backup.txt" download>下载每日快照历史（.txt）</a>
    </div>
    <p class="hint">JSON 备份可以通过「导入任务」恢复；每日快照历史和纯文本备份是留档/排查用，暂不能一键还原。附件和图片不包含在文字备份里，重要图片请另存。</p>
    <div class="backup-actions">
      <button type="button" class="tape-btn" id="backupRestoreBtn">导入 JSON 备份恢复…</button>
      <a class="tape-btn" href="/privacy" target="_blank" rel="noreferrer">隐私与数据说明</a>
      <button type="button" class="stats-btn primary" id="backupDone">知道了</button>
    </div>
    <p class="hint" id="backupSnoozeNote">会按最后导出时间在首页轻提醒；也可以让提醒晚 7 天再来。</p>
  </div>
</div>
<div class="modal-backdrop" id="exportConfirm" role="dialog" aria-modal="true" aria-labelledby="ecTitle">
  <div class="modal ec-modal">
    <button class="close stats-close" id="ecClose" type="button" aria-label="取消导出">×</button>
    <h2 id="ecTitle">导出前，再确认一次</h2>
    <p class="hint" id="ecLead"></p>
    <ul class="ec-list" id="ecList"></ul>
    <div class="ec-risk" id="ecRisk" hidden></div>
    <label class="sh-check ec-tick"><input type="checkbox" id="ecAgree"> <span id="ecAgreeText">我已看过要导出的内容，确认里面没有不想让别人看到的信息</span></label>
    <div class="form-err" id="ecErr" hidden></div>
    <div class="actions-row ec-actions">
      <button type="button" class="cancel" id="ecCancel">返回再改改</button>
      <button type="button" class="stats-btn primary" id="ecGo" disabled>确认导出</button>
    </div>
  </div>
</div>
<div class="modal-backdrop" id="shareModal" role="dialog" aria-modal="true" aria-labelledby="shareTitle">
  <div class="modal wide sh-modal">
    <button class="close stats-close" id="shareCloseX" type="button" aria-label="关闭分享手账">×</button>
    <div class="sh-head">
      <div>
        <h2 id="shareTitle">分享手账</h2>
        <p class="hint">把普通日子，做成想发的卡片</p>
      </div>
      <button type="button" class="sh-help" id="shareHelp" aria-label="流程说明">?</button>
    </div>
    <div class="sh-steps" id="shareSteps">
      <button type="button" class="sh-step on" data-sstep="1"><i>1</i>选卡片</button>
      <button type="button" class="sh-step" data-sstep="2"><i>2</i>模板·隐私</button>
      <button type="button" class="sh-step" data-sstep="3"><i>3</i>文案</button>
      <button type="button" class="sh-step" data-sstep="4"><i>4</i>分享</button>
    </div>

    <section class="sh-panel on" data-spanel="1">
      <div class="sh-sec">今天想记录哪一种？</div>
      <p class="hint">不用写得很完美，先选一个最省力的：日常碎片选「今日 Plog」，一周总结选「本周周报」。</p>
      <div class="sh-types three">
        <button type="button" class="sh-type on" data-kind="today"><b>今日 Plog</b><span>一张日常碎片：完成的小事 + 一句心情</span></button>
        <button type="button" class="sh-type" data-kind="week"><b>本周周报</b><span>一周完成、复盘金句与节奏</span></button>
        <button type="button" class="sh-type" data-kind="month"><b>本月小结</b><span>一个月的完成、心情与关键词</span></button>
      </div>
      <div id="shTagWrap">
        <div class="sh-sec">今天发什么板块？</div>
        <div class="sh-chips" id="shTagChips"></div>
      </div>
      <div class="sh-sec">改一改，更像你</div>
      <p class="hint">标题、小事和心情都能改，卡片会实时更新；草稿只保存在这台设备上。</p>
      <div class="sh-field"><label for="shTitleInput">卡片标题</label><input type="text" id="shTitleInput" maxlength="24" placeholder="今天完成的一件小事"></div>
      <div class="sh-field"><label for="shHlInput" id="shHlLabel">今天完成的一件小事</label><textarea id="shHlInput" rows="2" maxlength="80" placeholder="写下今天完成的一件小事…"></textarea></div>
      <div class="sh-field"><label for="shQuoteInput">一句心情 / 金句</label><input type="text" id="shQuoteInput" maxlength="48" placeholder="算了，能坐下来就不错了"></div>
      <div class="sh-switch" id="shAnonRow" role="switch" aria-checked="true" tabindex="0">
        <div><b>匿名署名（推荐）</b><span>公开版不显示账号名，用一句普通身份代替，减少被认出的压力。</span></div>
        <i class="sh-sw"></i>
      </div>
      <div class="sh-field" id="shNickField" hidden><label for="shNickInput">公开署名昵称</label><input type="text" id="shNickInput" maxlength="16" placeholder="普通的一天"></div>
      <div class="sh-sec">预览</div>
      <div class="sh-preview"><div class="share-card" id="shCardMain"></div></div>
      <div class="sh-meta"><span>比例 <b>3:4</b></span><span>导出 <b>1080×1440</b></span><span>默认 <b>不显示定位</b></span></div>
    </section>

    <section class="sh-panel" data-spanel="2">
      <div class="sh-sec">选一个你敢发的模板</div>
      <div class="sh-seg" id="shTplSeg">
        <button type="button" class="on" data-tpl="highlight">亮点版</button>
        <button type="button" data-tpl="cover">封面大字</button>
        <button type="button" data-tpl="data">数据版</button>
        <button type="button" data-tpl="plan">备考版</button>
        <button type="button" data-tpl="private">私密版</button>
      </div>
      <p class="hint">亮点版只突出完成的小事和金句，不展示连续与完成率；封面大字版适合信息流里被点开；备考版会带上考试倒计时和待办清单。</p>
      <div class="sh-preview small"><div class="share-card" id="shCardSm"></div></div>
      <div class="sh-sec">谁可以看到？</div>
      <div class="sh-priv" id="shPrivList">
        <button type="button" class="sh-priv-opt on" data-priv="public"><b>公开版 · 匿名</b><span>默认匿名署名、不展示账号与任务明细；不显示定位。发布前请自行检查文字与照片背景。</span></button>
        <button type="button" class="sh-priv-opt" data-priv="buddy"><b>仅搭子可见（提示标签）</b><span>只是卡片上的提示，不会限制图片转发，也不会自动发给搭子；卡片不展示任务明细。</span></button>
        <button type="button" class="sh-priv-opt" data-priv="private"><b>完全私密</b><span>导出私密版卡片（含完整任务与复盘），关闭隐私扫描，不会自动发布；任务数据仍在你自己的账号里。底部小字可在下方关闭。</span></button>
      </div>
      <div class="sh-scan">
        <div class="sh-scan-t">发布前隐私扫描 <span id="shScanCount"></span></div>
        <ul id="shScanList"></ul>
        <button type="button" class="sh-mini" id="shMaskBtn">一键打码命中内容</button>
      </div>
      <button type="button" class="sh-quick" id="shQuickPick"><b>懒得选？用推荐搭配</b><span>今日 Plog · 亮点版 · 公开版 · 匿名署名，先敢发再说，之后随时能改。</span></button>
    </section>

    <section class="sh-panel" data-spanel="3">
      <div class="sh-sec">帮你写好小红书文案</div>
      <p class="hint">选一条最像你平时说话的，标题、正文、话题都能直接改；不用硬凹精致博主感。标题尽量 20 字内。</p>
      <div class="sh-preview tiny"><div class="share-card" id="shCardXs"></div></div>
      <div class="sh-real" id="shRealCheck">
        <div class="sh-real-t">像真人吗？<span>参考随手发的习惯，不是爆款公式</span></div>
        <div class="sh-real-grid" id="shRcGrid"></div>
      </div>
      <div id="shCopyList"></div>
      <div class="sh-actions">
        <button type="button" class="sh-btn ghost" id="shRegen">换一批说法</button>
        <button type="button" class="sh-btn primary" id="shCopyAll">复制选中这条</button>
      </div>
    </section>

    <section class="sh-panel" data-spanel="4">
      <div class="sh-sec">保存或发给搭子</div>
      <p class="hint" id="shSaveHint">保存为 1080×1440 高清图（或勾选长图 1080×2160）；也可以把文案寄给搭子。不强制公开，也没有排行榜。</p>
      <div class="sh-opts">
        <label class="sh-check"><input type="checkbox" id="shLongOn"> 长图（加一页清单）</label>
        <label class="sh-check"><input type="checkbox" id="shWmOn" checked> 保留底部「任务手账」小字</label>
      </div>
      <button type="button" class="sh-btn primary block" id="shSaveImg">生成并保存高清图</button>
      <div class="sh-export" id="shExportWrap" hidden>
        <img id="shExportImg" alt="生成的分享卡片">
        <p class="hint">手机上可长按图片保存到相册；电脑端点下面的按钮下载 PNG。</p>
        <div class="sh-actions">
          <a class="sh-btn green block" id="shDownloadLink" download="分享手账.png">下载 PNG（1080×1440）</a>
          <button type="button" class="sh-btn ghost" id="shShareLink" hidden>分享给朋友</button>
        </div>
        <div class="sh-post-guide">
          <b>想发小红书？</b>
          <p>① 点下面复制文案（标题+正文+话题）；② 保存图片；③ 打开小红书 → 发布 → 选图 → 粘贴文案。</p>
          <button type="button" class="sh-btn ghost" id="shCopyPost">复制文案，准备发布</button>
        </div>
      </div>
      <div class="sh-temp" id="shTempBox">
        <div class="sh-sec">临时链接（可选，会自动过期）</div>
        <p class="hint">想把图发给别人、又不想留在对方相册里？可以把<strong>刚生成的这张图</strong>临时放到一个链接上：到期自动失效，也可以随时撤回。不生成链接就只保存在你的设备上，不上传。</p>
        <div class="sh-temp-row">
          <select id="shTtl" aria-label="链接有效期">
            <option value="3600">1 小时后失效</option>
            <option value="86400" selected>24 小时后失效</option>
            <option value="604800">7 天后失效</option>
          </select>
          <button type="button" class="sh-btn ghost" id="shMakeLink">生成临时链接</button>
        </div>
        <div class="sh-link-box" id="shLinkBox" hidden>
          <input type="text" id="shLinkUrl" readonly aria-label="临时分享链接">
          <div class="sh-actions">
            <button type="button" class="sh-btn ghost" id="shCopyLink">复制链接</button>
            <button type="button" class="sh-btn danger" id="shRevokeLink">撤回这个链接</button>
          </div>
          <p class="hint" id="shLinkMeta"></p>
        </div>
        <div class="sh-link-list" id="shLinkList"></div>
      </div>      <div class="sh-buddy-box">
        <div class="sh-sec">发给搭子（可选）</div>
        <p class="hint">只发给你选的搭子，不会公开；<b>图片不会随信寄出</b>，需要你自己保存后发送。同一搭子每天一封。</p>
        <div class="sh-buddy-list" id="shBuddyList"></div>
        <button type="button" class="sh-btn blue block" id="shSendBuddy">把文案寄给搭子</button>
      </div>
      <div class="sh-sec">发布后（可选）</div>
      <div class="sh-post">
        <p class="hint">不自动抓取点赞数，避免越刷越焦虑。你可以手动标记「已发布」，只记录当时的心情。</p>
        <div class="sh-actions">
          <button type="button" class="sh-btn ghost" id="shMarkPosted">标记已发布</button>
          <button type="button" class="sh-btn ghost" id="shClearDraft">清空草稿</button>
        </div>
        <div class="sh-mood">
          <textarea id="shMoodInput" rows="2" maxlength="80" placeholder="发完有点紧张，但很喜欢这张…"></textarea>
          <button type="button" class="sh-btn ghost" id="shSaveMood">记心情</button>
        </div>
        <div class="sh-posted" id="shPostedState" hidden></div>
      </div>
      <div class="sh-gentle">
        <b>发完先去做别的 🌿</b>
        <p>发完别一直刷小眼睛啦，数字高低说明不了什么。先把手机放下一小时，去倒杯水、走两步。</p>
        <p>要是数据很差、手痒想删，先忍 24 小时，或者先设成仅自己可见。喜欢的一页，别急着删。</p>
      </div>
      <div class="sh-empty" id="shEmptyNote" hidden>
        <div class="e-ic">🐾</div>
        <b>这周也辛苦了</b>
        <p>哪怕只写一句话也能做成卡片。断更不用补卡，回来接着写就行。</p>
        <button type="button" class="sh-btn primary" id="shEmptyCta">先记今天的一件事</button>
      </div>
    </section>

    <div class="sh-bottom">
      <button type="button" class="sh-btn ghost" id="shPrev">上一步</button>
      <button type="button" class="sh-btn primary" id="shNext">下一步</button>
    </div>
  </div>
</div>

<div class="modal-backdrop" <div class="modal-backdrop" id="reminder" role="dialog" aria-modal="true" aria-labelledby="remindTitle">
  <div class="modal remind-modal drop-in">
    <h2 id="remindTitle"><span class="remind-icon" id="remindIcon">🌤</span><span id="remindTitleText">有任务在等你</span></h2>
    <p class="hint" id="remindHint"></p>
    <ul id="remindList"></ul>
    <div class="remind-more" id="remindMore" hidden></div>
    <div class="actions-row center" style="margin-top:16px">
      <button type="button" class="cancel" id="remindLater">先缓缓</button>
      <button type="button" class="tape-btn" id="remindClose">知道了，去处理</button>
    </div>
  </div>
</div>

<script>
window.addEventListener("error", function (event) {
  try {
    fetch("/api/client-error", {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({
        message: String(event.message || "").slice(0, 200),
        source: String(event.filename || "").slice(0, 120),
        line: event.lineno || 0,
        page: location.pathname
      })
    });
  } catch (err) {}
});
(function () {
  "use strict";
  var PRIORITY_TEXT = { 1: "不急", 2: "正常", 3: "重要" };
  var SORT_TEXT = { id: "编号", priority: "轻重", date: "日期", custom: "手动" };
  var state = {
    priority: 2, sort: "id", dir: "asc", tags: [],
    groupBy: localStorage.getItem("tj_group") || "",
    hideDone: localStorage.getItem("tj_hidedone") === "1"
  };
  var $ = function (id) { return document.getElementById(id); };
  var tasksEl = $("tasks"), statusEl = $("status"), countEl = $("count");
  // 多标签筛选：选中的标签之间是「任一命中」（可同时选 专业课 + 考证）；当前任务只按一个标签分组
  function tagFilterActive() { return !!(state.tags && state.tags.length); }
  function taskMatchesTags(task) {
    if (!tagFilterActive()) return true;
    var tt = task.tags || [];
    return state.tags.some(function (tag) { return tt.indexOf(tag) >= 0; });
  }

  function pad(n) { return String(n).padStart(2, "0"); }
  function fmt(d) { return d.getFullYear() + "-" + pad(d.getMonth() + 1) + "-" + pad(d.getDate()); }
  function today() { return fmt(new Date()); }
  function tomorrow() { var d = new Date(); d.setDate(d.getDate() + 1); return fmt(d); }
  function addDays(n) { var d = new Date(); d.setDate(d.getDate() + n); return fmt(d); }

  // 未登录（401）时直接跳去登录页，不用每个调用点自己判断
  function redirectIfUnauthorized(res) {
    if (res.status === 401) {
      location.href = "/login";
      throw new Error("login required");
    }
    // 只有「CSRF 失效」的 403 才回登录页；业务 403（对方拉窗帘、密码不对等）按普通错误内联提示
    if (res.status === 403 && res.headers && res.headers.get("X-CSRF-Failed") === "1") {
      location.href = "/login";
      throw new Error("csrf expired");
    }
    return res;
  }

  function csrfToken() {
    var match = document.cookie.match(/(?:^|;\s*)tj_csrf=([^;]+)/);
    return match ? decodeURIComponent(match[1]) : "";
  }

  function api(path) {
    syncState("busy");
    // 所有写操作走 POST，并带上 CSRF 令牌（双提交 Cookie）；12 秒超时避免弱网一直等
    var controller = (typeof AbortController !== "undefined") ? new AbortController() : null;
    var timer = controller ? setTimeout(function () { controller.abort(); }, 12000) : null;
    function settle() { if (timer) { clearTimeout(timer); timer = null; } }
    return fetch(path, {
      method: "POST",
      headers: { "X-CSRF": csrfToken() },
      signal: controller ? controller.signal : undefined
    })
      .then(redirectIfUnauthorized)
      .then(function (res) {
        // 不直接 res.json()：502/网关错误页可能是 HTML；按状态码给出可排查的说明
        return res.text().then(function (text) {
          var data = {};
          try { data = text ? JSON.parse(text) : {}; } catch (e) { data = {}; }
          if (!res.ok) {
            var msg;
            if (res.status === 401) msg = data.error || "登录已过期，请重新登录";
            else if (res.status === 403) msg = data.error || "没有权限做这件事（可能登录已过期）";
            else if (res.status === 404) msg = data.error || "没找到要操作的内容（可能已被删除）";
            else if (res.status === 409) msg = data.error || "内容已存在或发生冲突，请刷新后再试";
            else if (res.status === 413) msg = data.error || "内容太大了，超过了服务器限制";
            else if (res.status === 429) msg = data.error || "操作太频繁，请稍后再试";
            else if (res.status >= 500) msg = "服务器暂时忙不过来（HTTP " + res.status + "），不是你操作的问题；请稍后重试，已输入的修改会留在本机草稿里";
            else msg = data.error || ("这次操作没成功（HTTP " + res.status + "），请检查内容后再试");
            var bizErr = new Error(msg);
            bizErr.business = res.status < 500;
            bizErr.status = res.status;
            bizErr.code = data.code || "";
            syncState(res.status >= 500 ? "bad" : "ok", res.status >= 500 ? "服务异常" : "");
            settle();
            throw bizErr;
          }
          syncState("ok");
          settle();
          return data;
        });
      })
      .catch(function (err) {
        settle();
        if (err && (err.business === true || err.business === false)) throw err;
        if (err && (err.message === "login required" || err.message === "csrf expired")) throw err;
        if (err && err.name === "AbortError") {
          syncState("bad", "请求超时");
          var te = new Error("请求超时了（12 秒没等到服务器回应）：网络可能不稳，请稍后重试；已输入的修改存在本机草稿里，不会丢。");
          te.code = "timeout";
          throw te;
        }
        syncState("bad", "连不上服务器");
        var ne = new Error("连不上服务器：请检查网络/Wi-Fi 后重试；如果网络正常，可能是服务暂时不可达。已输入的修改存在本机草稿里，不会丢。");
        ne.code = "network";
        throw ne;
      });
  }  // 右上角云朵：绿色已同步、灰色同步中、红色失败（悬停看文字）
  function syncState(mode, text) {
    var badge = $("syncBadge");
    if (!badge) return;
    badge.classList.toggle("bad", mode === "bad");
    badge.classList.toggle("busy", mode === "busy");
    badge.title = text || (mode === "bad" ? "同步失败" : mode === "busy" ? "同步中…" : "已同步到云端");
    var label = $("syncText");
    if (label) label.textContent = text || (mode === "bad" ? "同步失败" : mode === "busy" ? "同步中" : "已同步");
  }

  function setStatus(text, kind) {
    statusEl.textContent = text || "";
    statusEl.className = "status" + (kind ? " " + kind : "");
  }

  function el(tag, className, text) {
    var node = document.createElement(tag);
    if (className) node.className = className;
    if (text !== undefined) node.textContent = text;
    return node;
  }

  /* ---------- 一句话识别 ---------- */
  function parseQuick(text) {
    var rest = text;
    var due = "";
    var priority = null;

    var wordDays = [["大后天", 3], ["后天", 2], ["明天", 1], ["今天", 0]];
    for (var i = 0; i < wordDays.length; i++) {
      if (rest.indexOf(wordDays[i][0]) >= 0) {
        due = addDays(wordDays[i][1]);
        rest = rest.replace(wordDays[i][0], " ");
        break;
      }
    }
    if (!due) {
      var m = rest.match(/(\d+)\s*天后/);
      if (m) { due = addDays(Number(m[1])); rest = rest.replace(m[0], " "); }
    }
    if (!due) {
      var iso = rest.match(/(\d{4})-(\d{1,2})-(\d{1,2})/);
      if (iso) {
        due = iso[1] + "-" + pad(Number(iso[2])) + "-" + pad(Number(iso[3]));
        rest = rest.replace(iso[0], " ");
      }
    }

    var p = rest.match(/[!！]{1,2}\s*(重要|正常|不急|高|中|低)?/);
    if (p) {
      var word = p[1];
      priority = (word === "中" || word === "正常") ? 2 : (word === "低" || word === "不急") ? 1 : 3;
      rest = rest.replace(p[0], " ");
    } else {
      var pw = rest.match(/(高优先|中优先|低优先)/);
      if (pw) {
        priority = pw[1].charAt(0) === "高" ? 3 : pw[1].charAt(0) === "中" ? 2 : 1;
        rest = rest.replace(pw[0], " ");
      }
    }

    var title = rest.replace(/\s+/g, " ").replace(/^[\s,，。;；]+|[\s,，。;；]+$/g, "");
    return { title: title, due: due, priority: priority };
  }

  /* ---------- 搜索高亮 / 提示条 ---------- */
  var currentQuery = "";
  var undoAction = null;
  var toastTimer = null;

  function highlight(text, needle) {
    if (!needle) return document.createTextNode(text);
    var lowerText = text.toLowerCase();
    var lowerNeedle = needle.toLowerCase();
    var frag = document.createDocumentFragment();
    var from = 0;
    while (from < text.length) {
      var at = lowerText.indexOf(lowerNeedle, from);
      if (at < 0) break;
      if (at > from) frag.appendChild(document.createTextNode(text.slice(from, at)));
      var mark = document.createElement("mark");
      mark.textContent = text.slice(at, at + lowerNeedle.length);
      frag.appendChild(mark);
      from = at + lowerNeedle.length;
    }
    if (from < text.length) frag.appendChild(document.createTextNode(text.slice(from)));
    return frag;
  }

  function hideToast() {
    $("toast").classList.remove("show");
    undoAction = null;
  }

  function showToast(message, onUndo) {
    $("toastText").textContent = message;
    $("toastUndo").hidden = !onUndo;
    undoAction = onUndo || null;
    $("toast").classList.add("show");
    clearTimeout(toastTimer);
    toastTimer = setTimeout(hideToast, 5000);
  }

  $("toastUndo").addEventListener("click", function () {
    var action = undoAction;
    hideToast();
    if (action) action();
  });

  /* ---------- 子任务 ---------- */
  var expandedSubs = {};

  function afterSubChange(taskId) {
    return refresh().then(function () {
      if (drawerTask && drawerTask.id === taskId) return reloadDrawer();
    }).catch(function (err) { setStatus(err.message, "err"); });
  }

  function renderDrawerSubs(task) {
    var box = $("drawerSubs");
    if (!box) return;
    box.innerHTML = "";
    box.appendChild(renderSubs(task));
  }

  function renderSubs(task) {
    var box = el("div", "subs");

    task.subs.forEach(function (sub, index) {
      var row = el("div", "sub");
      var label = el("label", "subitem" + (sub.done ? " done" : ""));

      var tick = document.createElement("input");
      tick.type = "checkbox";
      tick.checked = sub.done;
      tick.addEventListener("change", function () {
        api("/api/subtoggle?id=" + task.id + "&index=" + index)
          .then(function () { return afterSubChange(task.id); })
          .catch(function (err) { setStatus(err.message, "err"); });
      });
      label.appendChild(tick);
      label.appendChild(el("span", "", sub.title));
      row.appendChild(label);

      var tools = el("span", "subtools");
      var edit = el("button", "subedit", "✎");
      edit.type = "button";
      edit.title = "重命名子任务";
      edit.setAttribute("aria-label", "重命名子任务「" + sub.title + "」");
      edit.addEventListener("click", function () {
        var next = window.prompt("子任务改名（留空或取消则不改）", sub.title);
        if (next === null) return;
        next = next.trim();
        if (!next || next === sub.title) return;
        api("/api/subrename?id=" + task.id + "&index=" + index + "&title=" + encodeURIComponent(next))
          .then(function () { return afterSubChange(task.id); })
          .catch(function (err) { setStatus(err.message, "err"); });
      });
      tools.appendChild(edit);
      if (index > 0) {
        var up = el("button", "submove", "↑");
        up.type = "button";
        up.title = "子任务上移";
        up.setAttribute("aria-label", "把子任务「" + sub.title + "」上移");
        up.addEventListener("click", function () {
          api("/api/submove?id=" + task.id + "&index=" + index + "&delta=-1")
            .then(function () { return afterSubChange(task.id); })
            .catch(function (err) { setStatus(err.message, "err"); });
        });
        tools.appendChild(up);
      }
      if (index < task.subs.length - 1) {
        var down = el("button", "submove", "↓");
        down.type = "button";
        down.title = "子任务下移";
        down.setAttribute("aria-label", "把子任务「" + sub.title + "」下移");
        down.addEventListener("click", function () {
          api("/api/submove?id=" + task.id + "&index=" + index + "&delta=1")
            .then(function () { return afterSubChange(task.id); })
            .catch(function (err) { setStatus(err.message, "err"); });
        });
        tools.appendChild(down);
      }
      row.appendChild(tools);

      var kill = el("button", "subdel", "×");
      kill.type = "button";
      kill.title = "删除子任务";
      kill.setAttribute("aria-label", "删除子任务「" + sub.title + "」");
      kill.addEventListener("click", function () {
        api("/api/subremove?id=" + task.id + "&index=" + index)
          .then(function () { return afterSubChange(task.id); })
          .catch(function (err) { setStatus(err.message, "err"); });
      });
      row.appendChild(kill);
      box.appendChild(row);
    });

    var form = document.createElement("form");
    form.className = "subadd";
    var input = document.createElement("input");
    input.type = "text";
    input.placeholder = "添加子任务…（回车）";
    input.maxLength = 120;
    input.setAttribute("aria-label", "添加子任务");
    form.appendChild(input);
    form.addEventListener("submit", function (event) {
      event.preventDefault();
      var value = input.value.trim();
      if (!value) return;
      expandedSubs[task.id] = true;
      api("/api/subadd?id=" + task.id + "&title=" + encodeURIComponent(value))
        .then(function () { return afterSubChange(task.id); })
        .catch(function (err) { setStatus(err.message, "err"); });
    });
    box.appendChild(form);
    return box;
  }
  var parsedOverrode = false;
  function showParsed(parsed) {
    var bits = [];
    if (parsed.due && !($("repeat") && $("repeat").value)) bits.push("时间 <b>" + relativeDay(parsed.due) + "</b>");
    if (parsed.priority) bits.push("优先级 <b>" + PRIORITY_TEXT[parsed.priority] + "</b>");
    var box = $("parsed");
    if (!bits.length) { box.className = "parsed"; box.innerHTML = ""; return; }
    box.innerHTML = "已识别：" + bits.join(" · ") + (parsedOverrode ? "（已覆盖手动选择）" : "");
    box.className = "parsed show";
  }

  // 把日期说成人话：今天 / 明天 / 后天 / 具体日期
  function relativeDay(dateStr) {
    if (dateStr === today()) return "今天";
    if (dateStr === tomorrow()) return "明天";
    if (dateStr === addDays(2)) return "后天";
    if (dateStr === addDays(-1)) return "昨天";
    return dateStr.slice(5);
  }

  function applyParsed(parsed) {
    var hasRep = !!($("repeat") && $("repeat").value);
    parsedOverrode = false;
    if (!hasRep && parsed.due && $("due").value && $("due").value !== parsed.due) parsedOverrode = true;
    if (parsed.priority && state.priority !== parsed.priority) parsedOverrode = true;
    if (!hasRep && parsed.due) { $("due").value = parsed.due; syncDateStyle($("due")); }
    if (parsed.priority) setPriority(parsed.priority);
    if (!hasRep && parsed.due) flashChip("chipDue");
    if (parsed.priority) flashChip("chipPriority");
  }

  function flashChip(id) {
    var chip = $(id);
    if (!chip) return;
    chip.classList.remove("flash");
    void chip.offsetWidth;
    chip.classList.add("flash");
  }

  /* ---------- 参数胶囊 ---------- */
  var chips = $("chips");
  function closePops() {
    Array.prototype.forEach.call(chips.querySelectorAll(".chip"), function (chip) {
      chip.setAttribute("aria-expanded", "false");
    });
    Array.prototype.forEach.call(document.querySelectorAll(".pop"), function (pop) {
      pop.hidden = true;
    });
  }
  function togglePop(chip) {
    var pop = $(chip.dataset.pop);
    var willOpen = pop.hidden;
    closePops();
    if (willOpen) {
      pop.hidden = false;
      chip.setAttribute("aria-expanded", "true");
      var input = pop.querySelector("input, select");
      if (input) input.focus();
    }
  }
  chips.addEventListener("click", function (event) {
    var chip = event.target.closest(".chip");
    if (chip) togglePop(chip);
  });
  document.addEventListener("click", function (event) {
    if (!event.target.closest("#chips") && !event.target.closest(".pop")) closePops();
  });

  // 胶囊上显示当前选中的值
  function syncChipTexts() {
    var due = $("due").value;
    $("chipDueText").textContent = due ? (due === today() ? "今天" : due.slice(5)) : "截止日";
    var pri = state.priority;
    $("chipPriorityText").textContent = PRIORITY_TEXT[pri] || "正常";
    var tag = $("tags").value.trim();
    $("chipTagsText").textContent = tag ? tag.split(/\s+/).slice(0, 2).join(" ") : "标签";
    var rep = $("repeat").value;
    $("chipRepeatText").textContent = rep === "daily" ? "每天" : rep === "weekly" ? "每周" :
                                      rep === "monthly" ? "每月" : "不重复";
    var target = $("target").value;
    $("chipTargetText").textContent = target ? target.slice(5) : "目标日";
    $("chipDue").classList.toggle("on", !!due);
    $("chipPriority").classList.toggle("on", pri !== 2);
    $("chipTags").classList.toggle("on", !!tag);
    $("chipRepeat").classList.toggle("on", !!rep);
    $("chipTarget").classList.toggle("on", !!target);
  }
  ["due", "tags", "repeat", "target"].forEach(function (id) {
    $(id).addEventListener("input", syncChipTexts);
    $(id).addEventListener("change", syncChipTexts);
  });

  // 周期任务没有截止日期和目标日期：选「重复」后隐藏并清空这两个选项，取消重复再恢复
  function syncRepeatFields() {
    var hasRep = !!($("repeat") && $("repeat").value);
    ["chipDue", "chipTarget"].forEach(function (id) {
      var node = $(id);
      if (node) node.hidden = hasRep;
    });
    if (hasRep) {
      if ($("due")) $("due").value = "";
      if ($("target")) $("target").value = "";
      if (typeof closePops === "function") closePops();
      if ($("title") && $("title").value.trim()) {
        var pp = parseQuick($("title").value);
        showParsed(pp);
        applyParsed(pp);
      }
    } else if ($("due")) {
      syncDateStyle($("due"));
    }
    syncChipTexts();
  }
  if ($("repeat")) $("repeat").addEventListener("change", syncRepeatFields);

  $("title").addEventListener("focus", function () { syncChipTexts(); });
  $("title").addEventListener("input", function () {
    $("hint").classList.remove("show");
    $("title").classList.remove("bad");
    var parsed = parseQuick(this.value);
    showParsed(parsed);
    applyParsed(parsed);
    syncDateStyle($("due"));
    syncChipTexts();
  });

  function setPriority(value) {
    state.priority = value;
    Array.prototype.forEach.call($("priority").querySelectorAll("button"), function (btn) {
      btn.setAttribute("aria-pressed", String(Number(btn.dataset.v) === value));
    });
    syncChipTexts();
  }

  /* ---------- 更多选项（默认收起，记住偏好） ---------- */
  var moreOptsBtn = $("moreOptsBtn");
  function setMoreOpts(open, remember) {
    if (!moreOptsBtn || !$("chips")) return;
    $("chips").hidden = !open;
    moreOptsBtn.setAttribute("aria-expanded", String(open));
    moreOptsBtn.classList.toggle("open", open);
    moreOptsBtn.innerHTML = (open ? "收起选项" : "更多选项") + ' <span class="mo-arrow">▾</span>';
    if (!open) closePops();
    if (remember) { try { localStorage.setItem("tj_moreopts", open ? "1" : "0"); } catch (err) {} }
  }
  if (moreOptsBtn) {
    moreOptsBtn.addEventListener("click", function () {
      setMoreOpts($("chips").hidden, true);
    });
  }
  setMoreOpts((function () { try { return localStorage.getItem("tj_moreopts") === "1"; } catch (err) { return false; } })(), false);

  /* ---------- 学生场景 placeholder 轮换 ---------- */
  var PLACEHOLDERS = ["背 50 个单词", "初会刷题 20 道", "去快递站取件", "11 点前放下手机", "整理一下书桌"];
  var phIndex = 0;
  function applyPlaceholder() {
    if ($("title")) $("title").placeholder = "写点什么…比如「" + PLACEHOLDERS[phIndex] + "」";
  }
  applyPlaceholder();
  setInterval(function () {
    if (window.__liteMode) return;
    if (document.activeElement === $("title")) return;
    phIndex = (phIndex + 1) % PLACEHOLDERS.length;
    applyPlaceholder();
  }, 4200);
  /* ---------- 列表 ---------- */
  function emptyArt() {
    var NS = "http://www.w3.org/2000/svg";
    var svg = document.createElementNS(NS, "svg");
    svg.setAttribute("width", "104");
    svg.setAttribute("height", "74");
    svg.setAttribute("viewBox", "0 0 132 92");
    svg.setAttribute("fill", "none");
    svg.setAttribute("stroke", "currentColor");
    svg.setAttribute("stroke-width", "1.8");
    svg.setAttribute("stroke-linecap", "round");
    svg.setAttribute("stroke-linejoin", "round");
    [
      "M14 12h72a6 6 0 0 1 6 6v58a6 6 0 0 1-6 6H14a6 6 0 0 1-6-6V18a6 6 0 0 1 6-6z",
      "M20 28h44", "M20 40h56", "M20 52h34", "M20 64h48",
      "M104 20l14 14-40 40-16 2 2-16z", "M104 20l14 14"
    ].forEach(function (d) {
      var path = document.createElementNS(NS, "path");
      path.setAttribute("d", d);
      svg.appendChild(path);
    });
    return svg;
  }

  function row(task) {
    var li = el("li", task.done ? "done" : "");
    li.dataset.id = task.id;

    var handle = el("span", "drag-handle", "⠿");
    handle.title = "按住拖动调整顺序";
    handle.setAttribute("aria-hidden", "true");
    li.appendChild(handle);

    var bar = el("span", "prio-bar p" + task.priority);
    bar.title = "优先级：" + (PRIORITY_TEXT[task.priority] || "正常");
    li.appendChild(bar);

    var check = el("button", "check", "✓");
    check.type = "button";
    check.title = task.done ? "取消完成" : "标为完成";
    check.setAttribute("aria-label", check.title);
    check.addEventListener("click", function () {
      if (task.done) {
        mutate("/api/done?id=" + task.id, "已恢复为待做，没关系");
        return;
      }
      if (fxMode === "off") { // 关闭完成动画：立即生效，只留一条轻状态
        mutate("/api/done?id=" + task.id, "完成一件，记下了 ✎");
        return;
      }
      li.classList.add("done"); // 先划线扫过，再写入
      if (state.hideDone) li.classList.add("completing");
      if (fxMode === "full") showTaskStamp(li);
      setTimeout(function () { mutate("/api/done?id=" + task.id, "完成一件，记下了 ✎"); }, 460);
    });
    li.appendChild(check);

    var body = el("div", "body");
    var top = el("div", "row-top");
    var titleEl = el("div", "title");
    if (task.sticker) {
      var sticker = el("span", "sticker-mark", task.sticker);
      titleEl.appendChild(sticker);
    }
    titleEl.appendChild(highlight(task.title, currentQuery));
    titleEl.title = "点击查看详情";
    titleEl.style.cursor = "pointer";
    titleEl.addEventListener("click", function () { openDrawer(task); });
    top.appendChild(titleEl);

    if (task.due && !task.repeat) {
      var late = !task.done && task.due < today();
      var dueLabel = task.due === today() ? "今天" : (task.due === addDays(1) ? "明天" : task.due);
      var due = el("span", "due" + (late ? " late" : ""), (late ? "已过 · " : "") + dueLabel);
      due.title = late ? "已过原定日期，慢慢来，想做时再做" : "截止日期";
      top.appendChild(due);
    }
    body.appendChild(top);

    var meta = el("div", "meta");
    if (task.repeat) {
      var repeatText = task.repeat === "daily" ? "每天" : task.repeat === "weekly" ? "每周" : "每月";
      var repChip = el("span", "meta-chip", "↻ " + repeatText);
      repChip.title = "周期任务：不需要截止日期；完成后下一次会在下一天 / 下周 / 下月出现";
      meta.appendChild(repChip);
    }
    if (task.spent > 0) {
      meta.appendChild(el("span", "", "⏱ " + Math.max(1, Math.round(task.spent / 60)) + " 分"));
    }
    (task.tags || []).forEach(function (tag) {
      var tagNode = el("span", "tag", "#" + tag);
      tagNode.title = "点一下，只看这个标签的任务";
      tagNode.addEventListener("click", function (event) { event.stopPropagation(); toggleTagFilter(tag); });
      meta.appendChild(tagNode);
    });
    if (task.target && !task.repeat) meta.appendChild(el("span", "", "🎯 " + task.target));
    meta.appendChild(el("span", "", "#" + task.id));

    var subBtn = el("button", "subbtn",
                    task.subTotal ? "☑ " + task.subDone + "/" + task.subTotal : "＋ 子任务");
    subBtn.type = "button";
    subBtn.title = "子任务清单";
    subBtn.addEventListener("click", function () {
      expandedSubs[task.id] = !expandedSubs[task.id];
      refresh().catch(function (err) { setStatus(err.message, "err"); });
    });
    meta.appendChild(subBtn);
    body.appendChild(meta);

    var strip = el("div", "photos small");
    renderPhotos(strip, task, "small");
    if (strip.children.length) body.appendChild(strip);

    if (expandedSubs[task.id]) body.appendChild(renderSubs(task));
    li.appendChild(body);

    var moveBtns = el("span", "move-btns");
    var up = el("button", "", "▲");
    up.type = "button";
    up.title = "上移";
    up.setAttribute("aria-label", "把「" + task.title + "」上移一位");
    up.addEventListener("click", function (event) { event.stopPropagation(); moveTaskBy(task.id, -1); });
    var down = el("button", "", "▼");
    down.type = "button";
    down.title = "下移";
    down.setAttribute("aria-label", "把「" + task.title + "」下移一位");
    down.addEventListener("click", function (event) { event.stopPropagation(); moveTaskBy(task.id, 1); });
    moveBtns.appendChild(up);
    moveBtns.appendChild(down);
    li.appendChild(moveBtns);
    var actions = el("div", "actions");
    var del = el("button", "", "划掉");
    del.type = "button";
    del.addEventListener("click", function () {
      api("/api/remove?id=" + task.id).then(function () {
        return refresh();
      }).then(function () {
        showToast("已删除「" + task.title + "」", function () {
          api("/api/undo").then(function () { return refresh(); })
            .catch(function (err) { setStatus(err.message, "err"); });
        });
      }).catch(function (err) { setStatus(err.message, "err"); });
    });
    actions.appendChild(del);
    li.appendChild(actions);
    return li;
  }

  var lastList = [];

  var taskFoldExpanded = false;
  var TASK_FOLD_LIMIT = 8;
  function render(tasks, freshId) {
    lastList = tasks;
    if (freshId) taskFoldExpanded = true; // 刚新加的任务要能立刻看到
    tasksEl.innerHTML = "";
    var foldBox = $("taskFold"), fewBox = $("fewHint");
    if (foldBox) { foldBox.hidden = true; foldBox.innerHTML = ""; }
    if (fewBox) { fewBox.hidden = true; fewBox.innerHTML = ""; }
    var visible = tasks;
    var hidden = 0;
    if (state.hideDone) {
      visible = tasks.filter(function (task) { return !task.done; });
      hidden = tasks.length - visible.length;
    }
    countEl.textContent = tasks.length
      ? "共 " + tasks.length + " 条" + (hidden ? " · 已完成 " + hidden + " 条已隐藏" : "")
      : "";
    syncDoneToggle();

    var q = ($("search") && $("search").value.trim()) || "";
    if (!visible.length) {
      var empty = el("div", "empty");
      empty.appendChild(emptyArt());
      if (q) {
        empty.appendChild(el("div", "art", "没有找到相关的任务，换个词试试？"));
        var clear = el("button", "", "清除筛选");
        clear.type = "button";
        clear.addEventListener("click", function () {
          $("search").value = "";
          refresh().catch(function (err) { setStatus(err.message, "err"); });
        });
        empty.appendChild(clear);
      } else if (hidden) {
        empty.appendChild(el("div", "art", "已完成的 " + hidden + " 条都收起来了"));
        var show = el("button", "", "显示已完成");
        show.type = "button";
        show.addEventListener("click", function () { toggleDone(); });
        empty.appendChild(show);
      } else if (tagFilterActive()) {
        empty.appendChild(el("div", "art", "这个标签下还没有任务"));
        var clearTag = el("button", "", "清除标签筛选");
        clearTag.type = "button";
        clearTag.addEventListener("click", function () {
          state.tags = [];
          refresh().catch(function (err) { setStatus(err.message, "err"); });
        });
        empty.appendChild(clearTag);
      } else {
        // 空态：不只留白，给两条低门槛的路（写一件 / 套计划）+ 示例
        empty.appendChild(el("div", "art", "这一页还空着，从一件很小的事开始吧"));
        var acts = el("div", "empty-actions");
        var first = el("button", "primary", "写第一件小事");
        first.type = "button";
        first.addEventListener("click", function () {
          if ($("title")) { $("title").focus(); window.scrollTo({ top: 0, behavior: "smooth" }); }
        });
        acts.appendChild(first);
        var planBtn = el("button", "", "套一份备考计划");
        planBtn.type = "button";
        planBtn.addEventListener("click", function () { openPlanModal(); });
        acts.appendChild(planBtn);
        empty.appendChild(acts);
        var example = el("button", "empty-sample", "试试示例任务");
        example.type = "button";
        example.addEventListener("click", function () {
          var chain = Promise.resolve();
          [["写今天的三个小目标", "3"], ["睡前读十分钟", "2"], ["周末整理桌面", "1"]].forEach(function (item) {
            chain = chain.then(function () {
              return api("/api/add?title=" + encodeURIComponent(item[0]) + "&priority=" + item[1]);
            });
          });
          chain.then(function () { return refresh(); })
            .catch(function (err) { setStatus(err.message, "err"); });
        });
        empty.appendChild(example);
      }
      tasksEl.appendChild(empty);
      return;
    }

    // 按标签分组：每个任务归到它的第一个标签下（未打标签的归「未分组」）；搜索/手动拖拽时自动回到平铺
    var grouped = state.groupBy === "tag" && state.sort !== "custom" && !q;
    if (grouped) {
      var gOrder = [];
      (customTags || []).forEach(function (tag) { if (tag && gOrder.indexOf(tag) < 0) gOrder.push(tag); });
      visible.forEach(function (task) {
        var key = (task.tags && task.tags[0]) || "";
        if (gOrder.indexOf(key) < 0) gOrder.push(key);
      });
      var looseAt = gOrder.indexOf("");
      if (looseAt >= 0) { gOrder.splice(looseAt, 1); gOrder.push(""); }
      gOrder.forEach(function (tag) {
        var items = visible.filter(function (task) { return ((task.tags || [])[0] || "") === tag; });
        if (!items.length) return;
        var head = el("li", "group-head");
        head.appendChild(el("span", "group-name", tag ? "#" + tag : "未分组"));
        head.appendChild(el("span", "group-count", items.length + " 件"));
        head.appendChild(el("span", "group-rule"));
        tasksEl.appendChild(head);
        items.forEach(function (task) {
          var node = row(task);
          if (freshId && task.id === freshId) node.classList.add("fresh");
          tasksEl.appendChild(node);
        });
      });
    } else {
      // 信息密度：任务多时默认只展示前 8 件，其余折叠；搜索/手动排序时不折叠（避免藏起搜索结果、拖拽缺项）
      var canFold = !q && state.sort !== "custom" && visible.length > TASK_FOLD_LIMIT;
      var folded = canFold && !taskFoldExpanded;
      var shown = folded ? visible.slice(0, TASK_FOLD_LIMIT) : visible;
      shown.forEach(function (task) {
        var node = row(task);
        if (freshId && task.id === freshId) node.classList.add("fresh");
        tasksEl.appendChild(node);
      });
      if (canFold && foldBox) {
        foldBox.hidden = false;
        foldBox.appendChild(el("div", "fold-note", folded
          ? "任务有点多，一次只看前 " + TASK_FOLD_LIMIT + " 件也没关系，剩下的不会丢。"
          : "已展开全部 " + visible.length + " 件。"));
        var fb = el("button", "", folded ? ("展开其余 " + (visible.length - TASK_FOLD_LIMIT) + " 件") : "收起，先只看前 " + TASK_FOLD_LIMIT + " 件");
        fb.type = "button";
        fb.setAttribute("aria-expanded", String(!folded));
        fb.addEventListener("click", function () {
          taskFoldExpanded = !taskFoldExpanded;
          render(lastList, null);
          updateFilterLine();
        });
        foldBox.appendChild(fb);
      }
    }
    // 任务少时：不把空白留给用户猜，给一点轻引导（不做成压力）
    if (fewBox && !q && visible.length <= 3) {
      fewBox.hidden = false;
      fewBox.appendChild(el("b", "", "今天只有 " + visible.length + " 件小事，留白也很好。"));
      fewBox.appendChild(el("span", "", "做完可以写一句今日回顾，或者把今天做成一张手账卡片。"));
      var fa = el("div", "few-actions");
      var rb = el("button", "primary", "写今日回顾");
      rb.type = "button";
      rb.addEventListener("click", function () { if ($("openReview")) $("openReview").click(); });
      fa.appendChild(rb);
      var sb = el("button", "", "做张手账卡片");
      sb.type = "button";
      sb.addEventListener("click", function () { openShareCard(); });
      fa.appendChild(sb);
      fewBox.appendChild(fa);
    }
  }
  function syncDoneToggle() {
    var btn = $("toggleDone");
    if (!btn) return;
    btn.textContent = state.hideDone ? "显示已完成" : "隐藏已完成";
    btn.setAttribute("aria-pressed", String(state.hideDone));
  }

  function toggleDone() {
    state.hideDone = !state.hideDone;
    localStorage.setItem("tj_hidedone", state.hideDone ? "1" : "0");
    refresh().catch(function (err) { setStatus(err.message, "err"); });
  }

  function sortButtons() {
    Array.prototype.forEach.call($("sort").querySelectorAll("button"), function (btn) {
      var active = btn.dataset.sort === state.sort;
      btn.setAttribute("aria-pressed", String(active));
      var label = SORT_TEXT[btn.dataset.sort] || "排序";
      btn.textContent = label + (active && state.sort !== "custom"
        ? (state.dir === "asc" ? " ↑" : " ↓")
        : (active ? " ✥" : ""));
      btn.setAttribute("aria-label", btn.dataset.sort === "custom"
        ? "按手动顺序排列，可拖拽任务调整"
        : "按" + label + "排列");
    });
  }

  /* ---------- 离线只读快照 ---------- */
  function saveSnapshot(tasks) {
    try {
      var payload = JSON.stringify({ at: Date.now(), tasks: tasks || [] });
      if (payload.length <= 600000) localStorage.setItem("tj_snapshot", payload);
    } catch (err) {}
  }
  function loadSnapshot() {
    try {
      var raw = localStorage.getItem("tj_snapshot");
      if (!raw) return null;
      var data = JSON.parse(raw);
      if (!data || !Array.isArray(data.tasks)) return null;
      return data;
    } catch (err) { return null; }
  }
  function applySnapshotOffline(preview) {
    var snap = loadSnapshot();
    if (!snap) return false;
    var list = snap.tasks.slice();
    if (tagFilterActive()) list = list.filter(taskMatchesTags);
    if (state.dir === "desc") list = list.slice().reverse();
    render(list);
    applyCustomMode();
    updateFilterLine();
    tasksEl.setAttribute("aria-busy", "false");
    var banner = $("offlineBanner");
    if (banner) {
      var at = new Date(snap.at || Date.now());
      var stamp = (at.getMonth() + 1) + "/" + at.getDate() + " " +
        String(at.getHours()).padStart(2, "0") + ":" + String(at.getMinutes()).padStart(2, "0");
      banner.hidden = false;
      banner.textContent = preview
        ? "网络有点慢 · 先显示上次同步的手账（" + stamp + "），正在更新…（离线时无法修改）"
        : "离线 / 服务暂时不可达 · 正在显示 " + stamp + " 同步的手账，恢复后会自动刷新（离线时无法修改）";
    }
    if (!preview) setStatus("离线：先看看上次同步的手账", "err");
    return true;
  }
  function clearOfflineBanner() {
    if ($("offlineBanner")) $("offlineBanner").hidden = true;
  }
  window.addEventListener("online", function () {
    refresh().catch(function () {});
  });
  // 首屏聚合加载（一次请求拿齐任务 + 统计 + 装饰）；骨架屏 → 慢网先用离线快照 → 任务优先渲染 → 次级信息下一帧再铺
  var loadSeq = 0;
  var loadSlowTimer = null;
  var loadHardTimer = null;
  function bootstrapLoad() {
    var seq = ++loadSeq;
    if (!tasksEl.children.length || tasksEl.querySelector(".load-error")) showSkeleton();
    tasksEl.setAttribute("aria-busy", "true");
    var q = $("search").value.trim();
    currentQuery = q;
    var snapshotPreview = false;
    setLoadState("正在翻开今天的手账…", "", false);
    clearTimeout(loadSlowTimer); clearTimeout(loadHardTimer);
    loadSlowTimer = setTimeout(function () {
      if (seq !== loadSeq) return;
      if (!snapshotPreview && loadSnapshot()) {
        snapshotPreview = applySnapshotOffline(true);
        setLoadState("网络有点慢，先显示上次同步的手账，正在更新…", "slow", false);
      } else {
        setLoadState("网络有点慢，还在加载…" + (snapshotPreview ? "" : "（首次打开需要多等一会儿）"), "slow", false);
      }
    }, 1800);
    loadHardTimer = setTimeout(function () {
      if (seq !== loadSeq) return;
      setLoadState("还在等服务器回应…可以点「重试」，或检查网络", "slow", true);
    }, 7500);
    return api("/api/bootstrap?sort=" + encodeURIComponent(state.sort) + "&q=" + encodeURIComponent(q) +
               "&today=" + localTodayISO())
      .then(function (data) {
        if (seq !== loadSeq) return;
        clearTimeout(loadSlowTimer); clearTimeout(loadHardTimer);
        hideLoadState();
        snapshotPreview = false;
        var list = data.tasks;
        if (tagFilterActive()) list = list.filter(taskMatchesTags);
        if (state.dir === "desc") list = list.slice().reverse();
        // 第一阶段：先把任务和输入区域点亮
        render(list);
        tasksEl.setAttribute("aria-busy", "false");
        updateFilterLine();
        // 第二阶段：下一帧再铺统计、装饰、到期提醒、引导等非阻塞内容
        setTimeout(function () {
          if (seq !== loadSeq) return;
          applyCustomMode();
          loadRails(data.tasks, data.stats);
          if (!window.__dataSaver && data.decor && data.decor.items) {
            decorItems = data.decor.items;
            renderDecor();
          }
          lastAllDone = list.length > 0 && list.every(function (task) { return task.done; });
          saveSnapshot(data.tasks);
          clearOfflineBanner();
          updateDueBanner(data.tasks);
          maybeProgressiveTip(data.stats);
          maybeGentleNudges(data.stats);
          renderExam();
          maybeBackupReminder(data.tasks);
        }, 0);
      })
      .catch(function (err) {
        if (seq !== loadSeq) return;
        clearTimeout(loadSlowTimer); clearTimeout(loadHardTimer);
        if (applySnapshotOffline(false)) {
          hideLoadState();
          tasksEl.setAttribute("aria-busy", "false");
          return;
        }
        hideLoadState();
        tasksEl.setAttribute("aria-busy", "false");
        showLoadError((err && err.message) || "网络开了小差");
        setStatus("首次加载失败：可以点任务列表里的「再试一次」；持续失败请检查网络或稍后再来", "err");
      });
  }  function refresh(freshId) {
    var q = $("search").value.trim();
    currentQuery = q;
    var statsPromise = api("/api/stats?today=" + localTodayISO()).catch(function () { return null; });
    return Promise.all([
      api("/api/tasks?sort=" + encodeURIComponent(state.sort) + "&q=" + encodeURIComponent(q) + "&today=" + localTodayISO()),
      statsPromise
    ])
      .then(function (results) {
        var data = results[0];
        var stats = results[1];
        var list = data.tasks;
        if (tagFilterActive()) list = list.filter(taskMatchesTags);
        if (state.dir === "desc") list = list.slice().reverse();
        render(list, freshId);
        applyCustomMode();
        updateFilterLine();
        if (typeof loadRails === "function") loadRails(data.tasks, stats);
        setStatus(q ? "找到 " + list.length + " 条" : "");
        if (!q) updateDueBanner(data.tasks);
        maybeProgressiveTip(stats);
        maybeGentleNudges(stats);

        // 全部勾完时，自动弹出今日复盘
        var allDone = list.length > 0 && list.every(function (task) { return task.done; });
        if (lastAllDone === false && allDone) {
          celebrateClear();
          setTimeout(openReview, 900);
        }
        lastAllDone = allDone;
        saveSnapshot(data.tasks);
        clearOfflineBanner();
      })
      .catch(function (err) {
        if (err && err.business) throw err;
        if (applySnapshotOffline()) return;
        throw err;
      });
  }

  function mutate(path, okText) {
    return api(path).then(function () { return refresh(); })
      .then(function () { if (okText) setStatus(okText, "ok"); })
      .catch(function (err) { setStatus(err.message, "err"); });
  }

  function flashHint(message) {
    var hint = $("hint");
    if (!hint) return;
    hint.textContent = message;
    hint.classList.add("show");
    $("title").classList.remove("bad");
  }
  /* ---------- 表单 ---------- */
  $("addForm").addEventListener("submit", function (event) {
    event.preventDefault();
    var raw = $("title").value.trim();
    if (!raw) {
      $("hint").classList.add("show");
      $("title").classList.add("bad");
      $("title").classList.remove("shake");
      void $("title").offsetWidth;
      $("title").classList.add("shake");
      $("title").focus();
      return;
    }

    var parsed = parseQuick(raw);
    var title = parsed.title || raw;
    var priority = parsed.priority || state.priority;
    var addedRepeat = $("repeat").value;
    var isRepeat = !!addedRepeat;
    var due = parsed.due || $("due").value || ""; // 截止日可选：不填就是无期限
    var target = $("target").value;
    if (!isRepeat && due && target && target > due) {
      flashHint("目标完成日不能晚于截止日");
      return;
    }

    var button = $("addBtn");
    button.classList.remove("busy");
    void button.offsetWidth;
    button.classList.add("busy");

    var path = "/api/add?title=" + encodeURIComponent(title) +
               "&priority=" + priority +
               "&due=" + encodeURIComponent(isRepeat ? "" : due) +
               "&target=" + encodeURIComponent(isRepeat ? "" : target) +
               "&repeat=" + encodeURIComponent(addedRepeat) +
               "&tags=" + encodeURIComponent($("tags").value);
    api(path).then(function (data) {
      $("title").value = "";
      $("tags").value = "";
      $("due").value = "";
      $("target").value = "";
      $("repeat").value = "";
      setPriority(2);
      syncDateStyle($("due"));
      $("parsed").className = "parsed";
      $("parsed").innerHTML = "";
      closePops();
      syncChipTexts();
      syncRepeatFields();
      return refresh(data.id);
    }).then(function () {
      $("hint").classList.remove("show");
      if (addedRepeat) setStatus("记下了，周期任务不需要截止日期；完成后下一次会在明天 / 下周 / 下月出现 ✎", "ok");
      else setStatus("记下了，先做最小一步吧 ✎", "ok");
    }).catch(function (err) { flashHint(err.message || "没能记下，请再试一次"); });
  });

  $("title").addEventListener("keydown", function (event) {
    if (event.key === "Escape") {
      this.value = "";
      closePops();
      $("parsed").className = "parsed";
      this.blur();
    }
  });

  $("priority").addEventListener("click", function (event) {
    var button = event.target.closest("button[data-v]");
    if (!button) return;
    setPriority(Number(button.dataset.v));
  });

  $("sort").addEventListener("click", function (event) {
    var button = event.target.closest("button[data-sort]");
    if (!button) return;
    if (button.dataset.sort === state.sort) {
      state.dir = state.dir === "asc" ? "desc" : "asc"; // 再点一次切换正/倒序
    } else {
      state.sort = button.dataset.sort;
      state.dir = "asc";
    }
    if (state.sort === "custom" && state.groupBy) { // 手动拖拽需要完整平铺列表
      state.groupBy = "";
      try { localStorage.setItem("tj_group", ""); } catch (err) {}
    }
    sortButtons();
    syncGroupButtons();
    refresh().catch(function (err) { setStatus(err.message, "err"); });
  });

  function syncGroupButtons() {
    if (!$("groupSeg")) return;
    Array.prototype.forEach.call($("groupSeg").querySelectorAll("button[data-group]"), function (btn) {
      var on = (btn.dataset.group || "") === (state.groupBy || "");
      btn.setAttribute("aria-pressed", String(on));
      btn.classList.toggle("on", on);
    });
  }
  if ($("groupSeg")) {
    $("groupSeg").addEventListener("click", function (event) {
      var btn = event.target.closest("button[data-group]");
      if (!btn) return;
      var next = btn.dataset.group || "";
      if (next === "tag" && state.sort === "custom") {
        state.sort = "id";
        state.dir = "asc";
        sortButtons();
        toast("按标签分组时已切回编号排序；要拖拽请选「平铺」", "ok");
      }
      state.groupBy = next;
      try { localStorage.setItem("tj_group", state.groupBy); } catch (err) {}
      syncGroupButtons();
      refresh().catch(function (err) { setStatus(err.message, "err"); });
    });
  }

    var searchTimer = null;
  $("search").addEventListener("input", function () {
    // 搜索时把排序弱化；输入做 180ms 防抖，避免每敲一个字都刷新
    $("sort").classList.toggle("dim", this.value.trim().length > 0);
    clearTimeout(searchTimer);
    searchTimer = setTimeout(function () {
      refresh().catch(function (err) { setStatus(err.message, "err"); });
    }, 180);
  });

  $("clearDone").addEventListener("click", function () {
    var doneCount = (lastList || []).filter(function (task) { return task.done; }).length;
    if (!doneCount) { setStatus("没有已完成的任务", "ok"); return; }
    if (!window.confirm("永久清空 " + doneCount + " 条已完成任务？它们不会进入回收站。")) return;
    api("/api/clear-done").then(function (data) {
      return refresh().then(function () {
        setStatus(data.removed ? "已清空 " + data.removed + " 条已完成任务" : "没有已完成的任务", "ok");
      });
    }).catch(function (err) { setStatus(err.message, "err"); });
  });

  // 快捷键：Ctrl/Cmd+Enter 记下，N 新建，Esc 退出输入（输入框内）/关闭弹窗
  document.addEventListener("keydown", function (event) {
    var tag = (event.target.tagName || "").toLowerCase();
    var typing = tag === "input" || tag === "textarea" || tag === "select";

    if ((event.ctrlKey || event.metaKey) && (event.key === "Enter" || event.keyCode === 10)) {
      event.preventDefault();
      if ($("addForm").requestSubmit) $("addForm").requestSubmit();
      else $("addForm").dispatchEvent(new Event("submit", { cancelable: true }));
      return;
    }
    if (!typing && !event.ctrlKey && !event.metaKey && (event.key === "n" || event.key === "N")) {
      event.preventDefault();
      $("title").focus();
    }
  });

  /* ---------- 任务详情抽屉 ---------- */
  var drawerTask = null;

  function setDrawerStatus(text, isError) {
    var node = $("drawerStatus");
    node.textContent = text || "";
    node.style.color = isError ? "var(--red)" : "";
  }

  function linkify(text) {
    var box = $("links");
    box.innerHTML = "";
    var re = /https?:\/\/[^\s]+/g;
    var seen = {};
    var match;
    while ((match = re.exec(text)) !== null) {
      if (seen[match[0]]) continue;
      seen[match[0]] = true;
      var a = document.createElement("a");
      a.href = match[0];
      a.textContent = match[0];
      a.target = "_blank";
      a.rel = "noreferrer";
      box.appendChild(a);
    }
  }

  function isImage(name) {
    return /\.(png|jpe?g|gif|webp|bmp)$/i.test(name);
  }

  function photoUrl(name) {
    return "/attach?name=" + encodeURIComponent(name);
  }

  function openLightbox(name) {
    if (!name) return;
    var box = $("lightbox");
    var img = document.createElement("img");
    img.id = "lightboxImg";
    img.alt = "照片";
    img.src = photoUrl(name);
    box.innerHTML = "";
    box.appendChild(img);
    box.classList.add("show");
    box.setAttribute("aria-hidden", "false");
  }

  function closeLightbox() {
    var box = $("lightbox");
    box.classList.remove("show");
    box.setAttribute("aria-hidden", "true");
    box.innerHTML = ""; // 关闭即移除 img，避免空 src 占位/裂图
  }

  $("lightbox").addEventListener("click", closeLightbox);

  // 生成宝丽来风格的照片贴纸
  function buildPhoto(name, sizeClass) {
    var box = el("div", "photo");
    var img = document.createElement("img");
    img.src = photoUrl(name);
    img.alt = name.replace(/^\d+_/, "");
    img.loading = "lazy";
    box.appendChild(img);
    box.appendChild(el("i"));
    box.title = "点击放大";
    box.addEventListener("click", function () { openLightbox(name); });
    return box;
  }

  function renderPhotos(container, task, sizeClass) {
    container.innerHTML = "";
    (task.files || []).filter(function (name) { return name && isImage(name); }).forEach(function (name) {
      container.appendChild(buildPhoto(name, sizeClass));
    });
    container.hidden = !container.children.length;
  }

  function renderFiles(task) {
    var list = $("files");
    list.innerHTML = "";
    (task.files || []).filter(function (name) { return !isImage(name); }).forEach(function (name) {
      var li = document.createElement("li");

      var a = document.createElement("a");
      a.href = photoUrl(name);
      a.textContent = name.replace(/^\d+_/, "");
      a.target = "_blank";
      a.rel = "noreferrer";
      li.appendChild(a);

      var del = document.createElement("button");
      del.type = "button";
      del.textContent = "×";
      del.title = "移除附件";
      del.addEventListener("click", function () {
        api("/api/detach?id=" + task.id + "&name=" + encodeURIComponent(name))
          .then(reloadDrawer)
          .catch(function (err) { setDrawerStatus(err.message, true); });
      });
      li.appendChild(del);
      list.appendChild(li);
    });

    renderPhotos($("photos"), task, "large");
  }

  function openDrawer(task) {
    if (drawerTask && drawerDirty && drawerTask.id !== task.id && !isOffline()) flushDrawerSave(true); // 切换任务前先保存上一条
    drawerTask = task;
    drawerDirty = false;
    drawerSaving = false;
    if (drawerSaveTimer) { clearTimeout(drawerSaveTimer); drawerSaveTimer = null; }
    $("drawerTitle").textContent = task.title;
    $("drawerTitleInput").value = task.title;
    renderDrawerAttrs(task);
    $("notes").value = task.notes || "";
    linkify(task.notes || "");
    renderFiles(task);
    renderStickers(task);
    renderDrawerSubs(task);
    $("spentText").textContent = task.spent > 0
      ? "已专注 " + Math.max(1, Math.round(task.spent / 60)) + " 分钟"
      : "";
    setDrawerStatus("");
    $("saveNotes").disabled = true;
    // 恢复上次未保存的本机草稿（切后台、网络波动或刷新后内容不丢）
    var draft = loadDrawerDraft(task.id);
    if (draft && ((typeof draft.title === "string" && draft.title !== task.title) || (typeof draft.notes === "string" && draft.notes !== (task.notes || "")))) {
      if (typeof draft.title === "string" && draft.title.trim()) $("drawerTitleInput").value = draft.title;
      if (typeof draft.notes === "string") { $("notes").value = draft.notes; linkify(draft.notes); }
      drawerDirty = true;
      $("saveNotes").disabled = false;
      setDrawerSaveState("已恢复上次未保存的草稿 · 正在保存…", "saving");
      scheduleDrawerSave(450);
    } else {
      if (draft) clearDrawerDraft(task.id);
      setDrawerSaveState(isOffline() ? "离线中 · 修改会先存本机草稿，联网后自动保存" : "修改会自动保存 · 不会丢", isOffline() ? "warn" : "");
    }
    $("drawer").classList.add("show");
    $("drawerBack").classList.add("show");
    $("drawer").setAttribute("aria-hidden", "false");
  }
  var drawerDirty = false;
  var drawerSaving = false;
  var drawerSaveTimer = null;
  function isOffline() { return typeof navigator !== "undefined" && navigator.onLine === false; }
  function drawerDraftKey(id) { return "tj_draft_" + id; }
  function loadDrawerDraft(id) {
    try {
      var raw = localStorage.getItem(drawerDraftKey(id));
      if (!raw) return null;
      var data = JSON.parse(raw);
      return data && typeof data === "object" ? data : null;
    } catch (err) { return null; }
  }
  function clearDrawerDraft(id) {
    try { localStorage.removeItem(drawerDraftKey(id)); } catch (err) {}
  }
  function writeDrawerDraft() {
    if (!drawerTask) return;
    var title = $("drawerTitleInput").value;
    var notes = $("notes").value;
    if (title === drawerTask.title && notes === (drawerTask.notes || "")) { clearDrawerDraft(drawerTask.id); return; }
    try { localStorage.setItem(drawerDraftKey(drawerTask.id), JSON.stringify({ title: title, notes: notes, at: Date.now() })); } catch (err) {}
  }
  function setDrawerSaveState(text, cls) {
    var node = $("drawerSaveState");
    if (!node) return;
    node.textContent = text || "";
    node.hidden = !text;
    node.className = "save-state" + (cls ? " " + cls : "");
    node.title = cls === "error" ? "保存失败，点一下重试" : "点一下立即保存";
  }
  function scheduleDrawerSave(ms) {
    if (drawerSaveTimer) clearTimeout(drawerSaveTimer);
    drawerSaveTimer = setTimeout(function () { drawerSaveTimer = null; flushDrawerSave(); }, ms === undefined ? 700 : ms);
  }
  function markDirty() {
    if (!drawerTask) return;
    drawerDirty = true;
    $("saveNotes").disabled = false;
    writeDrawerDraft(); // 每次输入先同步落本机草稿：切后台 / 断网 / 刷新都不丢
    if (isOffline()) { setDrawerSaveState("离线中 · 已存本机草稿，联网后自动保存", "warn"); return; }
    setDrawerSaveState("未保存的修改 · 稍后自动保存…", "dirty");
    scheduleDrawerSave(700);
  }
  function flushDrawerSave(force) {
    if (!drawerTask || drawerSaving) return Promise.resolve();
    var taskRef = drawerTask;
    var id = taskRef.id;
    var title = $("drawerTitleInput").value.trim();
    var notes = $("notes").value;
    var titleChanged = title !== taskRef.title;
    var notesChanged = notes !== (taskRef.notes || "");
    if (!force && !titleChanged && !notesChanged) {
      drawerDirty = false; clearDrawerDraft(id); $("saveNotes").disabled = true;
      return Promise.resolve();
    }
    if (!title) {
      writeDrawerDraft();
      setDrawerSaveState("标题不能为空 · 先补一个标题；备注已存本机草稿", "error");
      return Promise.resolve();
    }
    if (isOffline()) {
      writeDrawerDraft();
      setDrawerSaveState("离线中 · 已存本机草稿，联网后自动保存", "warn");
      return Promise.resolve();
    }
    drawerSaving = true;
    setDrawerSaveState("正在保存…", "saving");
    var chain = Promise.resolve();
    if (titleChanged) chain = chain.then(function () { return api("/api/update?id=" + id + "&title=" + encodeURIComponent(title)); });
    if (notesChanged) chain = chain.then(function () { return api("/api/notes?id=" + id + "&notes=" + encodeURIComponent(notes)); });
    return chain.then(function () {
      drawerSaving = false;
      drawerDirty = false;
      clearDrawerDraft(id);
      if (drawerTask && drawerTask.id === id) {
        drawerTask.title = title;
        drawerTask.notes = notes;
        $("drawerTitle").textContent = title;
        $("saveNotes").disabled = true;
        var t = new Date();
        setDrawerSaveState("✓ 已保存 " + String(t.getHours()).padStart(2, "0") + ":" + String(t.getMinutes()).padStart(2, "0"), "saved");
      }
      return refresh().catch(function () {});
    }).catch(function (err) {
      drawerSaving = false;
      if (drawerTask && drawerTask.id === id) {
        writeDrawerDraft();
        $("saveNotes").disabled = false;
        setDrawerSaveState("保存失败 · " + ((err && err.message) || "网络不稳") + "，点此重试", "error");
        setDrawerStatus("修改已存本机草稿，没有丢", false);
      }
    });
  }
  function drawerChips() {
    if (!drawerTask) return;
    var q = "?id=" + drawerTask.id;
    api("/api/update" + q + "&title=" + encodeURIComponent($("drawerTitleInput").value))
      .then(function () { return refresh(); })
      .catch(function (err) { setDrawerStatus(err.message); });
  }
  function renderDrawerAttrs(task) {
    $("drawerPriority").textContent = "🚩 " + (PRIORITY_TEXT[task.priority] || "正常");
    $("drawerDue").hidden = !!task.repeat;
    $("drawerDue").textContent = task.repeat ? "" : (task.due ? "📅 " + task.due : "📅 未设日期");
    var rep = task.repeat === "daily" ? "每天" : task.repeat === "weekly" ? "每周" :
              task.repeat === "monthly" ? "每月" : "不重复";
    $("drawerRepeat").textContent = "🔄 " + rep;
    $("drawerTags").textContent = "🏷 " + ((task.tags || []).join(" ") || "无标签");
  }
  function renderStickerRow() {
    var row = $("stickerRow");
    if (!row) return;
    row.innerHTML = "";
    ["❤️", "⭐", "🔥", "🌱", "☕", "🎯"].forEach(function (emoji) {
      var b = document.createElement("button");
      b.type = "button";
      b.textContent = emoji;
      b.title = "贴上 " + emoji;
      b.setAttribute("aria-label", "贴上贴纸 " + emoji);
      b.addEventListener("click", function () {
        if (!drawerTask) return;
        api("/api/sticker?id=" + drawerTask.id + "&sticker=" + encodeURIComponent(emoji))
          .then(function () { return reloadDrawer(); })
          .catch(function (err) { setDrawerStatus(err.message); });
      });
      row.appendChild(b);
    });
  }
  function closeDrawer() {
    if (drawerTask && drawerDirty) {
      if (!isOffline()) flushDrawerSave(true); // 关闭前再保存一次；失败也会留下本机草稿
      else writeDrawerDraft();
    }
    if (drawerSaveTimer) { clearTimeout(drawerSaveTimer); drawerSaveTimer = null; }
    drawerTask = null;
    $("drawer").classList.remove("show");
    $("drawerBack").classList.remove("show");
    $("drawer").setAttribute("aria-hidden", "true");
  }

  function reloadDrawer() {
    if (!drawerTask) return Promise.resolve();
    var id = drawerTask.id;
    return api("/api/tasks?today=" + localTodayISO()).then(function (data) {
      data.tasks.forEach(function (t) {
        if (t.id === id) {
          drawerTask = t;
          renderDrawerAttrs(t);
          renderFiles(t);
          renderStickers(t);
          renderDrawerSubs(t);
          $("spentText").textContent = t.spent > 0
            ? "已专注 " + Math.max(1, Math.round(t.spent / 60)) + " 分钟"
            : "";
        }
      });
      return refresh();
    });
  }

  function saveNotes() { return flushDrawerSave(true); }

  $("notes").addEventListener("input", function () { linkify(this.value); });
  $("notes").addEventListener("keydown", function (event) {
    if ((event.ctrlKey || event.metaKey) && event.key === "Enter") saveNotes();
  });
  $("saveNotes").addEventListener("click", saveNotes);
  if ($("drawerSaveState")) {
    $("drawerSaveState").addEventListener("click", function () {
      if (drawerTask && (drawerDirty || $("saveNotes").disabled === false)) flushDrawerSave(true);
    });
  }
  // 切后台/锁屏前把未保存内容同步落草稿，并在联网时立刻写回
  document.addEventListener("visibilitychange", function () {
    if (document.visibilityState === "hidden" && drawerTask && drawerDirty) {
      writeDrawerDraft();
      if (!isOffline()) flushDrawerSave(true);
    }
  });
  window.addEventListener("pagehide", function () {
    if (drawerTask && drawerDirty) writeDrawerDraft();
  });
  window.addEventListener("offline", function () {
    if (drawerTask) {
      if (drawerDirty) writeDrawerDraft();
      setDrawerSaveState("离线中 · 修改会先存本机草稿，联网后自动保存", "warn");
    }
    var banner = $("offlineBanner");
    if (banner && drawerTask) { banner.hidden = false; banner.textContent = "弱网/离线中：正在编辑的内容会先存为本机草稿，联网后自动保存；不会丢。"; }
  });
  window.addEventListener("online", function () {
    var banner = $("offlineBanner");
    if (banner) banner.hidden = true;
    if (drawerTask && drawerDirty) {
      setDrawerSaveState("网络恢复了 · 正在保存本机草稿…", "saving");
      flushDrawerSave(true);
    }
  });

  $("fileInput").addEventListener("change", function () {    if (!drawerTask) return;
    var id = drawerTask.id;
    var picked = Array.prototype.slice.call(this.files || []);
    if (!picked.length) return;

    setDrawerStatus("上传中…");
    var chain = Promise.resolve();
    picked.forEach(function (file) {
      chain = chain.then(function () {
        return fetch("/api/attach?id=" + id + "&name=" + encodeURIComponent(file.name),
                     { method: "POST", body: file, headers: { "X-CSRF": csrfToken() } })
          .then(redirectIfUnauthorized);
      });
    });
    chain.then(function () {
      $("fileInput").value = "";
      setDrawerStatus("上传完成");
      toast("附件已上传", "ok");
      return reloadDrawer();
    }).catch(function (err) {
      setDrawerStatus(err.message, true);
      toast(err.message || "上传失败", "err");
    });
  });

  // 直接粘贴截图：抽屉打开时把剪贴板里的图片存成任务照片
  function uploadBlob(id, blob, name) {
    setDrawerStatus("上传中…");
    return fetch("/api/attach?id=" + id + "&name=" + encodeURIComponent(name),
                 { method: "POST", body: blob, headers: { "X-CSRF": csrfToken() } })
      .then(redirectIfUnauthorized)
      .then(function () {
        setDrawerStatus("已插入照片");
        return reloadDrawer();
      })
      .catch(function (err) { setDrawerStatus(err.message, true); });
  }

  document.addEventListener("paste", function (event) {
    if (!drawerTask) return;
    var items = (event.clipboardData && event.clipboardData.items) || [];
    for (var i = 0; i < items.length; ++i) {
      if (items[i].type && items[i].type.indexOf("image/") === 0) {
        var blob = items[i].getAsFile();
        if (blob) {
          event.preventDefault();
          uploadBlob(drawerTask.id, blob, "paste-" + Date.now() + ".png");
        }
        return;
      }
    }
  });

  $("drawerClose").addEventListener("click", closeDrawer);
  $("drawerBack").addEventListener("click", closeDrawer);

  /* ---------- 贴纸 ---------- */
  var STICKERS = ["🧸", "⭐", "🌱", "☕", "🎯", "🔥", "📌", "🍀"];

  function renderStickers(task) {
    var box = $("stickers");
    box.innerHTML = "";
    STICKERS.forEach(function (emoji) {
      var button = document.createElement("button");
      button.type = "button";
      button.textContent = emoji;
      button.setAttribute("aria-pressed", String(task.sticker === emoji));
      button.addEventListener("click", function () {
        var next = task.sticker === emoji ? "" : emoji;
        api("/api/sticker?id=" + task.id + "&sticker=" + encodeURIComponent(next))
          .then(reloadDrawer)
          .catch(function (err) { setDrawerStatus(err.message, true); });
      });
      box.appendChild(button);
    });
  }

  /* ---------- 专注计时 ---------- */
  var pomo = { id: null, left: 25 * 60, timer: null, running: false };

  function pomoRender() {
    var m = Math.floor(pomo.left / 60);
    var s = pomo.left % 60;
    $("pomoTime").textContent = pad(m) + ":" + pad(s);
  }

  function pomoTick() {
    pomo.left -= 1;
    if (pomo.left <= 0) { pomo.left = 0; pomoStop(); }
    pomoRender();
  }

  function pomoStart() {
    if (pomo.running || pomo.left <= 0) return;
    pomo.running = true;
    $("pomoToggle").textContent = "暂停";
    pomo.timer = setInterval(pomoTick, 1000);
  }

  function pomoStop() {
    pomo.running = false;
    clearInterval(pomo.timer);
    pomo.timer = null;
    $("pomoToggle").textContent = "继续";
  }

  function closePomo() {
    pomoStop();
    $("pomo").classList.remove("show");
  }

  $("startFocus").addEventListener("click", function () {
    if (!drawerTask) return;
    pomo.id = drawerTask.id;
    pomo.left = 25 * 60;
    $("pomoTitle").textContent = drawerTask.title;
    pomoRender();
    $("pomo").classList.add("show");
    pomoStart();
  });

  $("pomoToggle").addEventListener("click", function () {
    if (pomo.running) pomoStop();
    else pomoStart();
  });

  $("pomoClose").addEventListener("click", closePomo);

  $("pomoRecord").addEventListener("click", function () {
    var elapsed = 25 * 60 - pomo.left;
    pomoStop();
    if (!pomo.id || elapsed <= 0) { closePomo(); return; }
    api("/api/spent?id=" + pomo.id + "&seconds=" + elapsed)
      .then(function () {
        setStatus("记录专注 " + Math.max(1, Math.round(elapsed / 60)) + " 分钟", "ok");
        return reloadDrawer();
      })
      .then(closePomo)
      .catch(function (err) { setStatus(err.message, "err"); });
  });

  /* ---------- 回收站 ---------- */
  function closeTrash() {
    $("trashDrawer").classList.remove("show");
    $("trashBack").classList.remove("show");
    $("trashDrawer").setAttribute("aria-hidden", "true");
  }

  function openTrash() {
    api("/api/trash").then(function (data) {
      var list = $("trashList");
      list.innerHTML = "";
      if (!data.items.length) {
        var empty = document.createElement("li");
        empty.className = "empty-line";
        empty.appendChild(emptyArt("list"));
        empty.appendChild(el("div", "", "回收站是空的，划掉的任务会先来这里，最多保留最近 30 条，还能找回"));
        list.appendChild(empty);
      }
      data.items.forEach(function (item, index) {
        var li = document.createElement("li");
        li.appendChild(el("span", "t-title", item.title));
        li.appendChild(el("span", "t-meta",
                           (PRIORITY_TEXT[item.priority] || "正常") + (item.due ? " · " + item.due : "")));

        var restore = el("button", "", "恢复");
        restore.type = "button";
        restore.addEventListener("click", function () {
          api("/api/restore?index=" + index)
            .then(function () { return refresh(); })
            .then(openTrash)
            .catch(function (err) { setStatus(err.message, "err"); });
        });
        li.appendChild(restore);
        list.appendChild(li);
      });
      if (data.items.length) {
        var foot = document.createElement("li");
        foot.className = "trash-foot";
        foot.appendChild(el("span", "muted", "删除的任务会留在这里，直到你恢复或清空"));
        var clearAll = el("button", "", "清空回收站");
        clearAll.type = "button";
        clearAll.addEventListener("click", function () {
          if (!window.confirm("清空回收站后无法恢复，确定？")) return;
          api("/api/trash/purge")
            .then(function () { toast("回收站已清空", "ok"); return openTrash(); })
            .catch(function (err) { setStatus(err.message, "err"); });
        });
        foot.appendChild(clearAll);
        list.appendChild(foot);
      }
      $("trashDrawer").classList.add("show");
      $("trashBack").classList.add("show");
      $("trashDrawer").setAttribute("aria-hidden", "false");
    }).catch(function (err) { setStatus(err.message, "err"); });
  }

  $("openTrash").addEventListener("click", openTrash);
  $("trashClose").addEventListener("click", closeTrash);
  $("trashBack").addEventListener("click", closeTrash);

  /* ---------- 标签 ---------- */
  function updateFilterLine() {
    var line = $("filterLine");
    if (tagFilterActive()) {
      line.hidden = false;
      $("tagFilter").textContent = state.tags.map(function (t) { return "#" + t; }).join(" ") + " ✕";
      $("tagFilter").title = "清除全部标签筛选";
    } else {
      line.hidden = true;
    }
    renderTagBar();
  }

  $("tagFilter").addEventListener("click", function () {
    state.tags = [];
    refresh().catch(function (err) { setStatus(err.message, "err"); });
  });

  function toggleTagFilter(tag) {
    if (!tag) return;
    var list = state.tags || [];
    var at = list.indexOf(tag);
    if (at >= 0) list.splice(at, 1); else list.push(tag);
    state.tags = list;
    refresh().catch(function (err) { setStatus(err.message, "err"); });
  }

  function allKnownTags() {
    var out = [];
    (customTags || []).forEach(function (t) { if (t && out.indexOf(t) < 0) out.push(t); });
    var source = (lastTasksCache || []).concat(lastList || []);
    source.forEach(function (task) { (task.tags || []).forEach(function (t) { if (t && out.indexOf(t) < 0) out.push(t); }); });
    return out;
  }

  function renderTagBar() {
    var bar = $("tagBar");
    if (!bar) return;
    var tags = allKnownTags();
    if (!tags.length || $("search") && $("search").value.trim()) { bar.hidden = true; bar.innerHTML = ""; return; }
    bar.hidden = false;
    bar.innerHTML = "";
    var all = el("button", "tag-pick tag-all" + (tagFilterActive() ? "" : " on"), "全部");
    all.type = "button";
    all.setAttribute("aria-pressed", String(!tagFilterActive()));
    all.addEventListener("click", function () {
      state.tags = [];
      refresh().catch(function (err) { setStatus(err.message, "err"); });
    });
    bar.appendChild(all);
    tags.forEach(function (tag) {
      var on = (state.tags || []).indexOf(tag) >= 0;
      var b = el("button", "tag-pick" + (on ? " on" : ""), "#" + tag);
      b.type = "button";
      b.setAttribute("aria-pressed", String(on));
      b.title = "按 #" + tag + " 筛选（可多选，任一命中）";
      b.addEventListener("click", function () { toggleTagFilter(tag); });
      bar.appendChild(b);
    });
    bar.appendChild(el("span", "tag-note", tagFilterActive() ? "可多选 · 再点一次取消" : "点标签筛选，可多选"));
  }

  function closeTags() {
    $("tagDrawer").classList.remove("show");
    $("tagBack").classList.remove("show");
    $("tagDrawer").setAttribute("aria-hidden", "true");
  }

  function makeTagAction(icon, label, handler) {
    var btn = document.createElement("button");
    btn.type = "button";
    btn.className = "tag-act";
    btn.textContent = icon;
    btn.title = label;
    btn.setAttribute("aria-label", label);
    btn.addEventListener("click", function (event) {
      event.stopPropagation();
      handler();
    });
    return btn;
  }

  function tagBulk(from, to, merge) {
    return api("/api/tasks?today=" + localTodayISO()).then(function (data) {
      var chain = Promise.resolve();
      data.tasks.forEach(function (task) {
        if ((task.tags || []).indexOf(from) < 0) return;
        chain = chain.then(function () {
          return api("/api/tagremove?id=" + task.id + "&tag=" + encodeURIComponent(from));
        });
        if (to) {
          chain = chain.then(function () {
            return api("/api/tagadd?id=" + task.id + "&tag=" + encodeURIComponent(to));
          });
        }
      });
      return chain;
    }).then(function () {
      // 同步自定义标签列表
      if (to) {
        customTags = customTags.filter(function (item) { return item !== from; });
        if (customTags.indexOf(to) < 0) customTags.push(to);
      } else {
        customTags = customTags.filter(function (item) { return item !== from; });
      }
      return saveCustomTags().catch(function () {});
    }).then(function () {
      toast(to ? (merge ? "已合并到 #" + to : "已重命名为 #" + to) : "标签已删除", "ok");
      return openTags();
    }).catch(function (err) { setStatus(err.message, "err"); });
  }
  function itemExists() { return true; }
  function openTags() {
    api("/api/tasks?today=" + localTodayISO()).then(function (data) {
      var counts = {};
      data.tasks.forEach(function (task) {
        (task.tags || []).forEach(function (tag) {
          counts[tag] = (counts[tag] || 0) + 1;
        });
      });

      var list = $("tagList");
      list.innerHTML = "";
      var nameSet = {};
      Object.keys(counts).forEach(function (tag) { nameSet[tag] = true; });
      customTags.forEach(function (tag) { nameSet[tag] = true; });
      var names = Object.keys(nameSet).sort();
      if (!names.length) {
        var empty = document.createElement("li");
        empty.className = "empty-line";
        empty.appendChild(emptyArt("tag"));
        empty.appendChild(el("div", "", "还没有标签：在录入区点「标签」写上 工作、生活；这里之后可以重命名、合并或删除"));
        list.appendChild(empty);
      }
      names.forEach(function (tag) {
        var li = document.createElement("li");
        li.appendChild(el("span", "tag-dot"));
        var btn = document.createElement("button");
        btn.type = "button";
        btn.textContent = "#" + tag;
        btn.addEventListener("click", function () {
          state.tags = [tag];
          closeTags();
    closeBuddies();
    closeLetters();
    closeShared();
          refresh().catch(function (err) { setStatus(err.message, "err"); });
        });
        li.appendChild(btn);
        li.appendChild(el("span", "tagcount", (counts[tag] || 0) + " 条"));
        li.appendChild(makeTagAction("✎", "重命名标签 #" + tag, function () {
          var next = window.prompt("把 #" + tag + " 重命名为：", tag);
          if (next === null) return;
          next = next.trim().replace(/^#/, "");
          if (!next || next === tag) return;
          tagBulk(tag, next, false);
        }));
        li.appendChild(makeTagAction("⤳", "合并标签 #" + tag, function () {
          var next = window.prompt("把 #" + tag + " 合并到哪个标签名？", "");
          if (next === null) return;
          next = next.trim().replace(/^#/, "");
          if (!next || next === tag) return;
          tagBulk(tag, next, true);
        }));
        li.appendChild(makeTagAction("✕", "删除标签 #" + tag, function () {
          if (!window.confirm("从所有任务上移除标签 #" + tag + "？任务本身不会删除。")) return;
          tagBulk(tag, "", false);
        }));
        list.appendChild(li);
      });

      $("tagDrawer").classList.add("show");
      $("tagBack").classList.add("show");
      $("tagDrawer").setAttribute("aria-hidden", "false");
    }).catch(function (err) { setStatus(err.message, "err"); });
  }

  $("tagAddForm").addEventListener("submit", function (event) {
    event.preventDefault();
    var raw = $("newTag").value.trim().replace(/^#+/, "");
    var err = $("tagErr");
    err.hidden = true;
    if (!raw) { err.hidden = false; err.textContent = "写一个标签名"; return; }
    if (raw.indexOf(" ") >= 0 || raw.length > 12) {
      err.hidden = false;
      err.textContent = "标签最多 12 个字，也不能带空格";
      return;
    }
    if (customTags.indexOf(raw) >= 0) {
      err.hidden = false;
      err.textContent = "已经有这个标签了";
      return;
    }
    customTags.push(raw);
    saveCustomTags().then(function () {
      $("newTag").value = "";
      toast("已新建标签 #" + raw, "ok");
      return openTags();
    }).catch(function (e) {
      err.hidden = false;
      err.textContent = e.message || "新建失败";
    });
  });
  $("openTags").addEventListener("click", openTags);
  $("tagClose").addEventListener("click", closeTags);
  $("tagBack").addEventListener("click", closeTags);
  /* ---------- 手账搭子 ---------- */
  var STAMP_TEXT = { great: "🌱 太棒了", fire: "☕ 辛苦了", hug: "🫶 加油" };

  function syncBottomNav(id) {
    var map = { openStats: "stats", openBuddies: "buddies", openLetters: "letters" };
    var key = map[id] || (id ? "more" : "home");
    Array.prototype.forEach.call(document.querySelectorAll("#bottomNav .bn-item"), function (btn) {
      var on = btn.dataset.btab === key;
      btn.classList.toggle("on", on);
      if (on) btn.setAttribute("aria-current", "page");
      else btn.removeAttribute("aria-current");
    });
  }
  function setTabActive(id) {
    ["openTags", "openStats", "openBuddies", "openLetters", "openShared"].forEach(function (key) {
      var node = $(key);
      if (node) node.classList.toggle("active", key === id);
    });
    syncBottomNav(id);
  }

  function openBuddies() {
    closeAllDrawers();
    setTabActive("openBuddies");
    document.body.classList.add("drawer-open");
    $("buddyBack").classList.add("show");
    $("buddyDrawer").classList.add("show");
    $("buddyDrawer").setAttribute("aria-hidden", "false");
    loadPrefs();
    loadBuddies();
    loadDiscover();
  }
  function closeBuddies() {
    setTabActive("");
    document.body.classList.remove("drawer-open");
    $("buddyBack").classList.remove("show");
    $("buddyDrawer").classList.remove("show");
    $("buddyDrawer").setAttribute("aria-hidden", "true");
  }
  $("openBuddies").addEventListener("click", openBuddies);
  $("buddyClose").addEventListener("click", closeBuddies);
  $("buddyBack").addEventListener("click", closeBuddies);

  function loadBuddies() {
    return api("/api/buddies").then(function (data) {
      var presence = $("buddyPresence");
      if (presence) {
        presence.textContent = data.presence > 0
          ? "今天有 " + data.presence + " 位搭子在写"
          : (data.items.length ? "今天还没有搭子动笔" : "还没有搭子，加一个一起写手账");
      }
      var list = $("buddyList");
      list.innerHTML = "";
      if (!data.items.length) {
        var empty = document.createElement("li");
        empty.className = "buddy-empty";
        empty.appendChild(emptyArt("stamp"));
        empty.appendChild(el("div", "", "还没有搭子。把你的账号发给朋友，互相添加后就能盖章、写信、共写清单"));
        list.appendChild(empty);
        return;
      }
      data.items.forEach(function (item) {
        var hidden = item.today < 0;
        var li = document.createElement("li");
        li.className = "buddy-card" + (hidden ? " dim" : "");

        var top = el("div", "bc-top");
        var avatar = el("button", "bc-avatar", (item.name || "?").slice(0, 1).toUpperCase());
        avatar.type = "button";
        avatar.title = hidden ? "对方拉上了窗帘" : "点开 " + item.name + " 的主页";
        avatar.setAttribute("aria-label", "打开 " + item.name + " 的搭子主页");
        avatar.addEventListener("click", function () { openBuddyProfile(item); });
        top.appendChild(avatar);

        var info = el("div", "bc-info");
        var nameRow = el("div", "bc-name-row");
        var nameNode = el("button", "bc-name", item.name);
        nameNode.type = "button";
        nameNode.addEventListener("click", function () { openBuddyProfile(item); });
        nameRow.appendChild(nameNode);
        if (hidden) nameRow.appendChild(el("span", "bc-badge off", "拉上了窗帘"));
        else if (item.today > 0) nameRow.appendChild(el("span", "bc-badge", "今日已打卡"));
        else nameRow.appendChild(el("span", "bc-badge off", "今天还没动笔"));
        info.appendChild(nameRow);
        info.appendChild(el("div", "bc-meta", hidden
          ? "对方拉上了窗帘，看不到今天的打卡"
          : ("今天完成 " + item.today + " 项" +
             (item.stamps ? " · 今日收到 " + item.stamps + " 枚印章" : ""))));
        if (!hidden && (item.goal || item.bio)) {
          var gb = el("div", "bc-goal");
          if (item.goal) gb.appendChild(el("span", "bc-goal-pill", "🎯 " + item.goal));
          if (item.bio) gb.appendChild(el("span", "bc-bio", item.bio));
          info.appendChild(gb);
        }
        top.appendChild(info);
        li.appendChild(top);

        var stats = el("div", "bc-stats");
        [["今日完成", hidden ? "—" : item.today],
         ["今日印章", hidden ? "—" : (item.stamps || 0)],
         ["累计印章", hidden ? "—" : (item.totalStamps || 0)]].forEach(function (pair) {
          var cell = el("div", "bc-stat");
          cell.appendChild(el("b", "", String(pair[1])));
          cell.appendChild(el("span", "", pair[0]));
          stats.appendChild(cell);
        });
        li.appendChild(stats);

        var actions = el("div", "bc-actions");
        ["great", "fire", "hug"].forEach(function (kind) {
          var button = el("button", "stamp-chip" + (item.mine === kind ? " on" : ""), STAMP_TEXT[kind]);
          button.type = "button";
          button.title = "给 TA 盖个章";
          button.disabled = hidden;
          button.addEventListener("click", function () {
            api("/api/buddy/stamp?name=" + encodeURIComponent(item.name) + "&kind=" + kind)
              .then(function () { $("buddyErr").hidden = true; return loadBuddies(); })
              .catch(function (err) {
                $("buddyErr").hidden = false;
                $("buddyErr").textContent = err.message || "盖章失败";
              });
          });
          actions.appendChild(button);
        });
        var links = el("span", "bc-links");
        var letter = el("button", "bc-link", "寄信");
        letter.type = "button";
        letter.addEventListener("click", function () {
          openLetters();
          setLetterMode("buddy");
          $("letterTo").value = item.name;
          $("letterText").focus();
        });
        links.appendChild(letter);
        var dispatchBtn = el("button", "bc-link", "派活");
        dispatchBtn.type = "button";
        dispatchBtn.addEventListener("click", function () {
          var title = window.prompt("派给 " + item.name + " 一项任务：");
          if (!title) return;
          api("/api/dispatch?to=" + encodeURIComponent(item.name) + "&title=" + encodeURIComponent(title))
            .then(function () { flyDove(); setStatus("飞鸽已出发 🕊", "ok"); })
            .catch(function (err) {
              $("buddyErr").hidden = false;
              $("buddyErr").textContent = err.message || "派发失败";
            });
        });
        links.appendChild(dispatchBtn);
        var remove = el("button", "bc-link danger", "移除");
        remove.type = "button";
        remove.addEventListener("click", function () {
          if (!window.confirm("把 " + item.name + " 从集邮册里移除？")) return;
          api("/api/buddy/remove?name=" + encodeURIComponent(item.name))
            .then(function () { $("buddyErr").hidden = true; return loadBuddies(); })
            .catch(function (err) {
              $("buddyErr").hidden = false;
              $("buddyErr").textContent = err.message || "移除失败";
            });
        });
        links.appendChild(remove);
        var blockBtn = el("button", "bc-link danger", "拉黑");
        blockBtn.type = "button";
        blockBtn.addEventListener("click", function () {
          if (!window.confirm("拉黑 " + item.name + "？对方不会再出现在你的集邮册与同目标列表里，你也不会收到对方的信。")) return;
          api("/api/buddy/block?name=" + encodeURIComponent(item.name))
            .then(function () { $("buddyErr").hidden = true; toast("已拉黑，不会再打扰你", "ok"); return loadBuddies(); })
            .catch(function (err) { $("buddyErr").hidden = false; $("buddyErr").textContent = err.message || "操作失败"; });
        });
        links.appendChild(blockBtn);
        actions.appendChild(links);
        li.appendChild(actions);
        list.appendChild(li);
      });
    }).catch(function (err) { setStatus(err.message, "err"); });
  }
  // 拉窗帘：一键把自己切成完全私密
  function syncCurtain(privacy) {
    var key = privacy === "private" ? "private" : "buddies";
    var btn = $("curtainBtn");
    if (btn) {
      var on = key === "private";
      btn.classList.toggle("on", on);
      btn.textContent = on ? "窗帘已拉上" : "拉窗帘";
    }
    Array.prototype.forEach.call(document.querySelectorAll("#privacyBtns button"), function (b) {
      var active = b.dataset.privacy === key;
      b.classList.toggle("on", active);
      b.setAttribute("aria-pressed", String(active));
    });
    var state = $("privacyState");
    if (state) {
      state.textContent = key === "private"
        ? "🔒 只有你能看到你的打卡，随时可以改。"
        : "👀 仅搭子可见：搭子能看到你今天完成几项、是否在写，看不到具体任务和连续天数。";
    }
  }
  if ($("curtainBtn")) {
    $("curtainBtn").addEventListener("click", function () {
      var next = this.classList.contains("on") ? "buddies" : "private";
      api("/api/prefs?privacy=" + next).then(function () {
        playCurtain(next === "private");
        syncCurtain(next);
        setStatus(next === "private" ? "已拉上窗帘，别人只能看到你来过" : "窗帘拉开了", "ok");
      }).catch(function (err) { setStatus(err.message, "err"); });
    });
  }

  if ($("privacyBtns")) {
    $("privacyBtns").addEventListener("click", function (event) {
      var btn = event.target.closest("button[data-privacy]");
      if (!btn) return;
      var next = btn.dataset.privacy;
      api("/api/prefs?privacy=" + next).then(function () {
        if (next === "private") playCurtain(true);
        syncCurtain(next);
        toast(next === "private" ? "已拉上窗帘，别人只能看到你来过" : "已设为仅搭子可见", "ok");
      }).catch(function (err) { setStatus(err.message, "err"); });
    });
  }

  if ($("buddySkip")) {
    $("buddySkip").addEventListener("click", function () {
      closeBuddies();
      setStatus("先用着，想加搭子时来「集邮册」随时加", "ok");
    });
  }
  var myAccountName = "";
  function copyText(text, okMessage) {
    if (!text) return;
    var done = function () { toast(okMessage || "已复制", "ok"); };
    var fallback = function () {
      var area = document.createElement("textarea");
      area.value = text;
      document.body.appendChild(area);
      area.select();
      try { document.execCommand("copy"); done(); } catch (err) { setStatus("复制失败，请手动选择复制", "err"); }
      area.remove();
    };
    if (navigator.clipboard && navigator.clipboard.writeText) {
      navigator.clipboard.writeText(text).then(done).catch(fallback);
    } else {
      fallback();
    }
  }
  if ($("copyAccount")) {
    $("copyAccount").addEventListener("click", function () {
      copyText(myAccountName, "账号已复制：" + myAccountName);
    });
  }

  // 信箱小红点：有今天的来信还没看过就亮一下
  function refreshMailDot() {
    return api("/api/letters").then(function (data) {
      var today = new Date().toLocaleDateString();
      var hasToday = data.items.some(function (item) {
        return item.date === new Date().toISOString().slice(0, 10);
      });
      var seen = localStorage.getItem("tj_mail_seen");
      $("mailDot").hidden = !(hasToday && seen !== today);
      if ($("bnMailDot")) $("bnMailDot").hidden = $("mailDot").hidden;
    }).catch(function () {});
  }
  function runAfterFirstPaint(fn) {
    if (window.requestIdleCallback) requestIdleCallback(fn, { timeout: 2000 });
    else setTimeout(fn, 400);
  }
  // 信箱红点、搭子摘要不参与首屏关键路径，等首帧后再取
  runAfterFirstPaint(function () {
    if (window.__dataSaver) return; // 省流量：搭子摘要/红点等非关键请求延后
    refreshMailDot();
    if (window.TJ_MULTI) loadBuddySummary();
  });
  if (window.TJ_MULTI) {
    setInterval(function () {
      if (document.visibilityState !== "hidden" && !window.__dataSaver) loadBuddySummary();
    }, 60000);
  } else if ($("railBuddies")) {
    $("railBuddies").textContent = "本机单用户模式";
  }
  /* ---------- 隐身窗帘 / 纸飞机音效 / 印章吧唧 ---------- */
  function playCurtain(on) {
    var layer = $("curtain");
    var label = $("curtainLabel");
    if (!layer) return;
    // 拉上 -> 已隐身；拉开 -> 已现身
    if (label) {
      label.textContent = on ? "已隐身" : "已现身";
      label.classList.toggle("open-state", !on);
      label.style.opacity = "1";
    }
    layer.classList.add("on");
    setTimeout(function () {
      layer.classList.remove("on");
      if (label) label.style.opacity = "0";
    }, on ? 1600 : 1200);
  }

  // 纸飞机划过空气的音效（合成，不依赖素材）
  function sfxWhoosh() {
    try {
      var ctx = ensureAudio();
      if (!ctx) return;
      var buffer = ctx.createBuffer(1, Math.floor(ctx.sampleRate * 0.4), ctx.sampleRate);
      var data = buffer.getChannelData(0);
      for (var i = 0; i < data.length; i++) {
        data[i] = (Math.random() * 2 - 1) * Math.pow(1 - i / data.length, 2);
      }
      var src = ctx.createBufferSource();
      src.buffer = buffer;
      var filter = ctx.createBiquadFilter();
      filter.type = "bandpass";
      filter.frequency.setValueAtTime(700, ctx.currentTime);
      filter.frequency.exponentialRampToValueAtTime(2600, ctx.currentTime + 0.35);
      var gain = ctx.createGain();
      gain.gain.value = 0.16 * volume();
      src.connect(filter);
      filter.connect(gain);
      gain.connect(masterGain);
      src.start();
    } catch (err) {}
  }

  function showTaskStamp(li) {
    if (!li || document.body.classList.contains("lite-mode")) return;
    var stamp = document.createElement("span");
    stamp.className = "task-stamp";
    stamp.textContent = "✓ 完成";
    stamp.setAttribute("aria-hidden", "true");
    li.appendChild(stamp);
    setTimeout(function () { stamp.remove(); }, 1150);
  }

  function showStampPop() {
    var pop = document.createElement("div");
    pop.className = "stamp-pop seal-art";
    pop.textContent = "印";
    document.body.appendChild(pop);
    setTimeout(function () { pop.remove(); }, 3100);
  }
  /* ---------- 今日手账桌 / 拍立得视图 / 折纸小鸟 ---------- */
  /* ---------- 搭子 2.0：名片 / 同目标 / 一起写 / 拉黑 ---------- */
  var buddyCard = { goal: "", bio: "", discover: false };
  var discoverGoal = "";
  function syncBuddyCardInputs(data) {
    buddyCard.goal = (data && data.buddygoal) || "";
    buddyCard.bio = (data && data.buddybio) || "";
    buddyCard.discover = !!(data && data.discover === "1");
    if ($("buddyGoalSel")) $("buddyGoalSel").value = buddyCard.goal;
    if ($("buddyBioInput")) $("buddyBioInput").value = buddyCard.bio;
    if ($("discoverRow")) {
      $("discoverRow").classList.toggle("on", buddyCard.discover);
      $("discoverRow").setAttribute("aria-checked", buddyCard.discover ? "true" : "false");
    }
  }
  function renderDiscoverGoals() {
    var wrap = $("discoverGoals");
    if (!wrap) return;
    wrap.innerHTML = "";
    [["", "全部"], ["四级", "四级"], ["六级", "六级"], ["初会", "初会"], ["考研", "考研"], ["期末周", "期末周"], ["长期目标", "长期目标"]].forEach(function (pair) {
      var b = document.createElement("button");
      b.type = "button";
      b.className = discoverGoal === pair[0] ? "on" : "";
      b.textContent = pair[1];
      b.addEventListener("click", function () {
        discoverGoal = pair[0];
        loadDiscover();
      });
      wrap.appendChild(b);
    });
  }
  function loadDiscover() {
    if (!$("discoverList")) return;
    renderDiscoverGoals();
    var box = $("discoverList");
    box.innerHTML = '<div class="discover-empty">正在看看有没有同目标的人…</div>';
    api("/api/buddies/discover?goal=" + encodeURIComponent(discoverGoal)).then(function (data) {
      var items = (data && data.items) || [];
      box.innerHTML = "";
      if (!items.length) {
        box.appendChild(el("div", "discover-empty", discoverGoal
          ? ("还没有公开「" + discoverGoal + "」目标的人。可以换个目标看看，或先把自己的名片打开。")
          : "还没有公开名片的人。可以先把上面的名片打开，或换个目标看看。"));
        return;
      }
      items.forEach(function (item) {
        var row = el("div", "discover-item");
        row.appendChild(el("span", "di-av", (item.name || "?").slice(0, 1).toUpperCase()));
        var main = el("div", "di-main");
        var nameRow = el("div", "di-name");
        nameRow.appendChild(el("span", "", item.name));
        nameRow.appendChild(el("span", "di-goal", "🎯 " + item.goal));
        if (item.desk) nameRow.appendChild(el("span", "di-desk", "在写"));
        main.appendChild(nameRow);
        if (item.bio) main.appendChild(el("div", "di-bio", item.bio));
        row.appendChild(main);
        var add = el("button", "di-add", "加为搭子");
        add.type = "button";
        add.addEventListener("click", function () {
          add.disabled = true;
          api("/api/buddy/add?name=" + encodeURIComponent(item.name)).then(function () {
            toast("已加 " + item.name + " 为搭子，对方不会被打扰", "ok");
            return loadBuddies();
          }).then(function () { loadDiscover(); })
            .catch(function (err) { add.disabled = false; $("buddyErr").hidden = false; $("buddyErr").textContent = err.message || "添加失败"; });
        });
        row.appendChild(add);
        box.appendChild(row);
      });
    }).catch(function () {
      box.innerHTML = "";
      box.appendChild(el("div", "discover-empty", "暂时没加载出来，稍后再试试"));
    });
  }
  function renderDeskTogether() {
    var box = $("deskTogether");
    if (!box || !deskData) return;
    var items = (deskData.buddies && deskData.buddies.items) || [];
    var at = items.filter(function (x) { return x.desk && x.today >= 0; }).map(function (x) { return x.name; });
    box.innerHTML = at.length
      ? ('此刻在写：<b>' + shEsc(at.slice(0, 4).join("、")) + '</b>（' + at.length + ' 人）· 一起坐一会儿，不用说话，也不比时长。')
      : "现在自习桌还很安静，安静写一会儿也很好。只显示「在写」，不比时长、不排名。";
  }
  function buddy2Bind() {
    if ($("discoverRow")) {
      var toggleDisc = function () {
        buddyCard.discover = !buddyCard.discover;
        $("discoverRow").classList.toggle("on", buddyCard.discover);
        $("discoverRow").setAttribute("aria-checked", buddyCard.discover ? "true" : "false");
      };
      $("discoverRow").addEventListener("click", toggleDisc);
      $("discoverRow").addEventListener("keydown", function (event) {
        if (event.key === " " || event.key === "Enter") { event.preventDefault(); toggleDisc(); }
      });
    }
    if ($("saveBuddyCard")) {
      $("saveBuddyCard").addEventListener("click", function () {
        var goal = $("buddyGoalSel") ? $("buddyGoalSel").value : "";
        var bio = $("buddyBioInput") ? $("buddyBioInput").value.trim() : "";
        if (buddyCard.discover && !goal) {
          toast("先选一个目标，再打开「同目标搭子」开关", "ok");
          if ($("buddyGoalSel")) $("buddyGoalSel").focus();
          return;
        }
        var btn = this;
        btn.disabled = true;
        api("/api/prefs?buddygoal=" + encodeURIComponent(goal) + "&buddybio=" + encodeURIComponent(bio) + "&discover=" + (buddyCard.discover ? "1" : "0"))
          .then(function (data) {
            buddyCard.goal = goal; buddyCard.bio = bio;
            if (data) syncBuddyCardInputs(data);
            toast(goal ? "名片已保存，同目标的人可以看到你了" : "名片已保存（没设目标时不会出现在同目标列表）", "ok");
            loadDiscover();
          })
          .catch(function (err) { toast((err && err.message) || "保存失败，请再试一次", "err"); })
          .then(function () { btn.disabled = false; });
      });
    }
    if ($("deskFocus")) {
      $("deskFocus").addEventListener("click", function () {
        var ts = Math.floor(Date.now() / 1000);
        api("/api/prefs?offdesk=&focusing=" + ts).catch(function () {});
        if ($("deskModal")) $("deskModal").classList.remove("show");
        enterFocus();
        toast("已坐下，一起写 25 分钟（非完全私密且有搭子时，对方会看到「在写」）", "ok");
      });
    }
    if ($("buddyProfileBlock")) {
      $("buddyProfileBlock").addEventListener("click", function () {
        if (!profileBuddy) return;
        if (!window.confirm("不再联系 " + profileBuddy.name + "？对方不会出现在你的集邮册与同目标列表里，你也不会收到对方的信。")) return;
        api("/api/buddy/block?name=" + encodeURIComponent(profileBuddy.name)).then(function () {
          $("buddyProfileModal").classList.remove("show");
          $("buddyErr").hidden = true;
          toast("已拉黑，不会再打扰你", "ok");
          return loadBuddies();
        }).catch(function (err) { $("buddyErr").hidden = false; $("buddyErr").textContent = err.message || "操作失败"; });
      });
    }
  }
  buddy2Bind();

  /* ---------- 月报与情绪报告 ---------- */
  var MOOD_ORDER = ["😄", "🙂", "😪", "😢", "😰", "😶", "😣", "✨"];
  var REPORT_STOP = {};
  ["今天", "明天", "昨天", "自己", "觉得", "感觉", "还是", "但是", "然后", "就是", "没有", "可以", "不是", "什么", "这个", "那个", "一下", "有点", "已经", "因为", "所以", "或者", "其实", "真的", "我们", "他们", "你们", "时候", "如果", "这样", "一些", "还有", "可能", "应该", "知道", "不会", "不要", "不能", "一直", "只是", "不过", "而且", "以及", "一个", "一点", "一次", "事情", "晚上", "早上", "下午", "最近", "现在", "开始", "完成", "任务", "复盘", "手账", "记录", "不太", "好多", "很多", "比较", "非常", "特别", "希望", "需要", "想要", "有点", "虽然", "的话", "起来", "下来", "出来", "今天", "有点", "有点"].forEach(function (w) { REPORT_STOP[w] = 1; });
  function shExtractWords(text) {
    var t = String(text || "").trim();
    if (!t) return [];
    var counts = {};
    try {
      if (typeof Intl !== "undefined" && Intl.Segmenter) {
        var seg = new Intl.Segmenter("zh", { granularity: "word" });
        var segs = Array.from(seg.segment(t));
        for (var si = 0; si < segs.length; si++) {
          var segVal = segs[si];
          if (!segVal.isWordLike) continue;
          var w = String(segVal.segment || "").trim();
          if (w.length < 2 || w.length > 6) continue;
          if (REPORT_STOP[w]) continue;
          if (/^[0-9a-zA-Z]+$/.test(w)) continue;
          if (/^[\s，。！？、,.!?；;：:""''（）()【】\-—…~～]+$/.test(w)) continue;
          counts[w] = (counts[w] || 0) + 1;
        }
      }
    } catch (err) {}
    return Object.keys(counts).filter(function (k) { return counts[k] >= 2; }).sort(function (a, b) { return counts[b] - counts[a]; }).slice(0, 8).map(function (k) { return { name: k, count: counts[k] }; });
  }
  function shBuildMonth(tasks, stats, reviews, mk) {
    var y = Number(mk.slice(0, 4)), m = Number(mk.slice(5, 7));
    var dim = new Date(y, m, 0).getDate();
    var daysMap = {};
    (stats.days || []).forEach(function (d) { if (d.date && d.date.slice(0, 7) === mk) daysMap[d.date] = d.count || 0; });
    var leaveSet = leaveSetOf(stats);
    var counts = [], activeDays = 0, totalDone = 0, best = 0, cur = 0;
    for (var d = 1; d <= dim; d++) {
      var iso = mk + "-" + String(d).padStart(2, "0");
      var c = daysMap[iso] || 0;
      counts.push({ date: iso, day: d, count: c });
      if (c > 0) { activeDays++; totalDone += c; cur++; if (cur > best) best = cur; }
      else if (!leaveSet[iso]) cur = 0;
    }
    var monthReviews = (reviews || []).filter(function (r) { return r.date && r.date.slice(0, 7) === mk; }).sort(function (a, b) { return a.date < b.date ? -1 : 1; });
    var moodCounts = {}, moodByDay = {};
    monthReviews.forEach(function (r) { if (r.mood) { moodCounts[r.mood] = (moodCounts[r.mood] || 0) + 1; moodByDay[r.date] = r.mood; } });
    var moodDays = monthReviews.filter(function (r) { return r.mood; }).length;
    var reviewDays = monthReviews.length;
    var doneTasks = (tasks || []).filter(function (t) { return t.doneAt && t.doneAt.slice(0, 7) === mk; });
    var tagCounts = {};
    doneTasks.forEach(function (t) { (t.tags || []).forEach(function (tag) { tagCounts[tag] = (tagCounts[tag] || 0) + 1; }); });
    var topTags = Object.keys(tagCounts).sort(function (a, b) { return tagCounts[b] - tagCounts[a]; }).slice(0, 6).map(function (k) { return { name: k, count: tagCounts[k] }; });
    var topWords = shExtractWords(monthReviews.map(function (r) { return r.text || ""; }).join("\n"));
    var quote = "", quoteDate = "";
    monthReviews.forEach(function (r) { var t = (r.text || "").trim(); if (t.length > quote.length) { quote = t; quoteDate = r.date; } });
    if (!quote) quote = SH_QUOTES[m % SH_QUOTES.length];
    var bars = [];
    var ranges = [[1, 7], [8, 14], [15, 21], [22, 28], [29, dim]];
    ranges.forEach(function (rg) {
      if (rg[0] > dim) return;
      var to = Math.min(dim, rg[1]);
      var wc = 0;
      counts.forEach(function (x) { if (x.day >= rg[0] && x.day <= to) wc += x.count; });
      bars.push({ d: rg[1] > 28 ? ("29–" + dim) : (rg[0] + "–" + to), l: shDayLevel(wc), c: wc });
    });
    return {
      mk: mk, y: y, m: m, daysInMonth: dim, counts: counts,
      activeDays: activeDays, totalDone: totalDone, bestStreak: best,
      reviewDays: reviewDays, moodDays: moodDays, moodCounts: moodCounts, moodByDay: moodByDay,
      monthReviews: monthReviews, doneTasks: doneTasks,
      doneTitles: doneTasks.map(function (t) { return "「" + t.title + "」"; }),
      topTags: topTags, topWords: topWords, quote: quote, quoteDate: quoteDate,
      bars: bars, dateLabel: y + "年" + m + "月"
    };
  }
  function shMonthMoodInsight(moodCounts) {
    var top = Object.keys(moodCounts).sort(function (a, b) { return moodCounts[b] - moodCounts[a]; })[0];
    if (!top) return "";
    var out = "这个月最常出现的是 " + top + " " + (MOOD_NAMES[top] || "") + "（" + moodCounts[top] + " 次）。";
    var low = (moodCounts["😰"] || 0) + (moodCounts["😣"] || 0) + (moodCounts["😢"] || 0);
    var calm = (moodCounts["😄"] || 0) + (moodCounts["🙂"] || 0) + (moodCounts["✨"] || 0);
    if (low >= 3) out += "这个月有些不容易的时刻。辛苦了，不用急着好起来，先照顾好自己。";
    else if ((moodCounts["😪"] || 0) >= 3) out += "疲惫出现了好几次，记得给自己留一点休息的时间。";
    else if (calm >= 3) out += "这个月有不少轻松一点的时刻，把它们留着，下次累的时候看看。";
    return out;
  }

  var reportMonth = "";
  var reportRaw = null;
  function reportShift(delta) {
    var p = reportMonth.split("-");
    var d = new Date(Number(p[0]), Number(p[1]) - 1 + delta, 1);
    reportMonth = shIso(d).slice(0, 7);
    var max = shIso(new Date()).slice(0, 7);
    if (reportMonth > max) reportMonth = max;
    renderReport();
  }
  function openReport(monthKey) {
    closeAllDrawers();
    if ($("moreMenu")) $("moreMenu").hidden = true;
    var max = shIso(new Date()).slice(0, 7);
    reportMonth = monthKey || max;
    if (reportMonth > max) reportMonth = max;
    Promise.all([
      api("/api/tasks?today=" + localTodayISO()),
      api("/api/stats?today=" + localTodayISO()),
      api("/api/reviews")
    ]).then(function (res) {
      reportRaw = { tasks: res[0].tasks || [], stats: res[1] || {}, reviews: res[2].items || [] };
      renderReport();
      $("reportModal").classList.add("show");
    }).catch(function (err) { setStatus((err && err.message) || "打不开月报，请稍后再试", "err"); });
  }
  function renderReport() {
    if (!reportRaw || !$("reportModal")) return;
    var max = shIso(new Date()).slice(0, 7);
    if (reportMonth > max) reportMonth = max;
    var r = shBuildMonth(reportRaw.tasks, reportRaw.stats, reportRaw.reviews, reportMonth);
    $("reportMonthLabel").textContent = r.y + "年" + r.m + "月";
    $("reportNext").disabled = reportMonth >= max;
    var empty = r.totalDone === 0 && r.reviewDays === 0;
    $("reportEmpty").hidden = !empty;
    $("reportContent").hidden = empty;
    $("reportLead").hidden = empty;
    $("reportStats").hidden = empty;
    if (empty) {
      $("reportSub").textContent = "这个月还没有记录，没关系";
      return;
    }
    $("reportSub").textContent = "这些只是你自己的记录，不评判，也不和谁比较";
    var topMood = Object.keys(r.moodCounts).sort(function (a, b) { return r.moodCounts[b] - r.moodCounts[a]; })[0] || "";
    var lead = r.m + " 月，你有 " + r.activeDays + " 天在认真生活，完成了 " + r.totalDone + " 件小事";
    if (r.reviewDays > 0) lead += "，写下了 " + r.reviewDays + " 天的小记";
    lead += "。";
    if (r.activeDays >= 20) lead += " 这个月你来得很多，辛苦了。";
    else if (r.activeDays >= 8) lead += " 有在持续，也有在休息，这样很好。";
    else if (r.activeDays > 0) lead += " 来得不多也没关系，回来就好。";
    else lead += " 这个月没有完成记录，但你还是来看了看自己，这就很好。";
    $("reportLead").textContent = lead;

    var statsHtml = '<div class="report-stat"><b>' + r.totalDone + '</b><span>完成的小事</span></div>' +
      '<div class="report-stat"><b>' + r.activeDays + '</b><span>有记录的天数</span></div>' +
      '<div class="report-stat"><b>' + r.reviewDays + '</b><span>写下的小记</span></div>';
    if (gentleStats) statsHtml += '<div class="report-stat"><b>' + r.moodDays + '</b><span>记下心情的天</span></div>';
    else statsHtml += '<div class="report-stat"><b>' + r.bestStreak + '</b><span>本月最长连着写</span></div>';
    $("reportStats").innerHTML = statsHtml;

    var moodBox = $("reportMood");
    var totalMood = 0;
    MOOD_ORDER.forEach(function (k) { totalMood += r.moodCounts[k] || 0; });
    if (!totalMood) {
      moodBox.innerHTML = '<p class="report-muted">这个月还没有记录心情。下次复盘时，点一个表情就好。</p>';
    } else {
      var sorted = MOOD_ORDER.filter(function (k) { return r.moodCounts[k]; }).sort(function (a, b) { return r.moodCounts[b] - r.moodCounts[a]; });
      var maxC = r.moodCounts[sorted[0]] || 1;
      var bars = sorted.map(function (k) {
        return '<div class="rm-row' + (k === sorted[0] ? " top" : "") + '"><span class="rm-e">' + k + '</span><span class="rm-n">' + (MOOD_NAMES[k] || "") + '</span><span class="rm-track"><i class="rm-fill" style="width:' + Math.max(8, Math.round(r.moodCounts[k] / maxC * 100)) + '%"></i></span><span class="rm-c">' + r.moodCounts[k] + '次</span></div>';
      }).join("");
      var strip = "";
      r.counts.forEach(function (x) {
        var mm = r.moodByDay[x.date];
        strip += '<span class="rm-day' + (mm ? " has" : "") + '" title="' + (x.day) + '日' + (mm ? " · " + (MOOD_NAMES[mm] || "") : "") + '">' + (mm || x.day) + '</span>';
      });
      var insight = shMonthMoodInsight(r.moodCounts);
      moodBox.innerHTML = '<div class="rm-bars">' + bars + '</div><div class="report-mood-strip">' + strip + '</div>' + (insight ? '<p class="report-insight">' + insight + '</p>' : '');
    }

    var wb = $("reportWords");
    var wh = "";
    if (r.topWords.length) {
      wh += '<div class="rw-chips">' + r.topWords.map(function (w) { return '<span class="rw-chip"><b>' + shEsc(w.name) + '</b> ×' + w.count + '</span>'; }).join("") + '</div>';
      wh += '<p class="report-muted">来自你这个月写的复盘文字，只统计出现 2 次以上的词。</p>';
    } else {
      wh += '<p class="report-muted">多写几句复盘，这里会慢慢出现你这个月常提到的词。</p>';
    }
    if (r.topTags.length) {
      wh += '<div class="rw-sub">常做的事（标签）</div><div class="rw-chips">' + r.topTags.map(function (t) { return '<span class="rw-chip">' + shEsc(t.name) + ' <b>×' + t.count + '</b></span>'; }).join("") + '</div>';
    }
    wb.innerHTML = wh;

    var qb = $("reportQuotes");
    var qItems = r.monthReviews.filter(function (x) { return (x.text || "").trim(); });
    if (!qItems.length) {
      qb.innerHTML = '<p class="report-muted">这个月还没有写下句子。下次复盘写一句就好，几个字也算。</p>';
    } else {
      qb.innerHTML = '<div class="rq-list">' + qItems.slice().reverse().map(function (x) {
        var dt = new Date(x.date + "T00:00:00");
        return '<div class="rq-item"><div class="rq-meta"><span>' + (dt.getMonth() + 1) + '月' + dt.getDate() + '日</span><span>' + (x.mood || "") + ' ' + (MOOD_NAMES[x.mood] || "") + '</span></div><div class="rq-text">' + shEsc(x.text) + '</div></div>';
      }).join("") + '</div>';
    }
  }
  // 用分享卡片绘制引擎生成「干净统计版」月报：数据版 + 公开匿名 + 固定寄语，不带任务标题/复盘原文
  function reportRenderMonthUrl(mk) {
    var oldState = shState, oldReal = shReal;
    try {
      shState = {
        step: 4, kind: "month", tag: "daily", tpl: "data", priv: "public", anon: true,
        edits: { title: "", highlight: "", quote: "这个月，按自己的节奏来。", nick: "" },
        copyBatch: 0, selectedCopy: 0, copyDraft: { title: "", body: "", tags: "" },
        mood: "", posted: false, buddy: "", wm: true, longImage: false, monthKey: mk
      };
      shReal = shBuildReal(reportRaw.tasks, reportRaw.stats, reportRaw.reviews);
      return shDrawExport();
    } finally {
      shState = oldState;
      shReal = oldReal;
    }
  }
  function reportTextReport() {
    if (!reportRaw) return "";
    var r = shBuildMonth(reportRaw.tasks, reportRaw.stats, reportRaw.reviews, reportMonth);
    var lines = [];
    lines.push("任务手账 · 月报文字版");
    lines.push(r.dateLabel);
    lines.push("本月完成 " + r.totalDone + " 件小事 · " + r.activeDays + " 天有记录 · 写下小记 " + r.reviewDays + " 天" + (gentleStats ? "" : (" · 本月最长连着写 " + r.bestStreak + " 天")));
    lines.push("");
    if (r.moodDays) {
      var moods = Object.keys(r.moodCounts).sort(function (a, b) { return r.moodCounts[b] - r.moodCounts[a]; });
      lines.push("心情：" + moods.map(function (k) { return (MOOD_NAMES[k] || k) + " " + r.moodCounts[k] + " 次"; }).join(" · "));
    } else {
      lines.push("心情：这个月还没有记录心情");
    }
    if (r.topWords.length) lines.push("最常提到的词：" + r.topWords.map(function (w) { return w.name + "×" + w.count; }).join("  "));
    if (r.topTags.length) lines.push("常做的事：" + r.topTags.map(function (t) { return "#" + t.name + "×" + t.count; }).join("  "));
    lines.push("");
    lines.push("这个月写下的句子：");
    var q = r.monthReviews.filter(function (x) { return (x.text || "").trim(); });
    if (q.length) q.forEach(function (x) { lines.push("  " + x.date.slice(5) + " " + (x.mood || "") + " " + (MOOD_NAMES[x.mood] || "") + "：" + x.text.trim()); });
    else lines.push("  （这个月还没有写下句子）");
    lines.push("");
    lines.push("—— 这些只是你自己的记录，不评判，也不和谁比较。");
    return lines.join("\n");
  }
  function reportExportPngConfirm() {
    if (!reportRaw) return;
    openExportConfirm({
      title: "导出本月月报图片前，再确认一次",
      lead: "这张「统计版」月报只包含数字与节奏，不包含任务标题、复盘原文或心情原文；图片会保存到本地。",
      items: [
        "月份：" + $("reportMonthLabel").textContent,
        "图片：1080×1440 PNG · 数据版 · 公开匿名（普通的一天）",
        "包含：本月完成数 / 有记录的天数 / 写下小记的天数、几段完成节奏、固定寄语",
        "不含：任务标题、复盘句子、情绪原文、账号名、定位"
      ],
      risks: ["统计数字本身也可能透露作息；要不要发出去，由你决定。", "图片保存后可被转发，发出去后无法撤回。"],
      agreeText: "我确认要导出这张只有统计的月报图片",
      goText: "确认导出月报 PNG"
    }, function () {
      triggerDownload("任务手账月报-" + reportMonth + ".png", reportRenderMonthUrl(reportMonth));
      toast("本月月报图片已导出", "ok");
    });
  }
  function reportBatchConfirm() {
    if (!reportRaw) return;
    var n = Number($("reportBatchN").value) || 3;
    var base = reportMonth;
    openExportConfirm({
      title: "批量导出 " + n + " 张月报前，再确认一次",
      lead: "以当前查看的月份为终点，往前 " + n + " 个月各生成一张统计版月报图片，打包 ZIP 下载（不上传服务器）。",
      items: [
        "范围：" + n + " 个月（含 " + base + "）",
        "图片：1080×1440 PNG · 数据版 · 公开匿名",
        "只含统计与节奏：不含任务标题、复盘原文、心情原文",
        "打包：ZIP 下载到本机"
      ],
      risks: ["统计数字也可能透露作息；请确认可以导出。", "ZIP 里的图片可被转发，发出去后无法撤回。"],
      agreeText: "我确认批量导出这 " + n + " 个月的统计版月报",
      goText: "确认导出 ZIP"
    }, function () {
      var files = [];
      var parts = base.split("-");
      for (var i = n - 1; i >= 0; i--) {
        var d = new Date(Number(parts[0]), Number(parts[1]) - 1 - i, 1);
        var mk = d.getFullYear() + "-" + String(d.getMonth() + 1).padStart(2, "0");
        files.push({ name: "taskjournal-month-" + mk + ".png", data: dataUrlToBytes(reportRenderMonthUrl(mk)) });
      }
      downloadZip("任务手账-月报-" + n + "个月.zip", files);
      toast("已导出 " + n + " 个月月报 PNG（ZIP）", "ok");
    });
  }
  function reportBind() {
    if (!$("reportModal")) return;
    $("reportCloseX").addEventListener("click", function () { $("reportModal").classList.remove("show"); });
    $("reportModal").addEventListener("click", function (event) { if (event.target === this) this.classList.remove("show"); });
    $("reportDone").addEventListener("click", function () { $("reportModal").classList.remove("show"); });
    $("reportPrev").addEventListener("click", function () { reportShift(-1); });
    $("reportNext").addEventListener("click", function () { reportShift(1); });
    $("reportShare").addEventListener("click", function () {
      if (!reportRaw) return;
      $("reportModal").classList.remove("show");
      openShareCard("month", reportMonth);
    });
    if ($("reportPng")) $("reportPng").addEventListener("click", reportExportPngConfirm);
    if ($("reportBatch")) $("reportBatch").addEventListener("click", reportBatchConfirm);
    if ($("reportCopyText")) $("reportCopyText").addEventListener("click", function () {
      if (!reportRaw) return;
      copyText(reportTextReport(), "月报文字版已复制，可直接贴到备忘录");
    });
    if ($("reportEmptyCta")) {
      $("reportEmptyCta").addEventListener("click", function () {
        $("reportModal").classList.remove("show");
        closeAllDrawers();
        if ($("title")) { $("title").focus(); window.scrollTo({ top: 0, behavior: "smooth" }); }
      });
    }
    if ($("openReport")) $("openReport").addEventListener("click", function () { if ($("moreMenu")) $("moreMenu").hidden = true; openReport(); });
    if ($("statsMonthly")) $("statsMonthly").addEventListener("click", function () {
      $("statsModal").classList.remove("show");
      openReport();
    });
  }
  reportBind();

  /* ---------- 备考计划模板 · 考试倒计时 · 情绪安全 · 情绪洞察 · 轻留存 ---------- */
  var PLAN_TPL = [
    { id: "cet4", name: "四级 30 天", emoji: "📘", accent: "#a83a2a", days: 30, tag: "四级", desc: "30 天 16 件小事：词汇 + 听力 + 阅读 + 写译，隔天一件，每周一次小模考。", tasks: [
      [1, "背 30 个四级高频词，看 1 篇阅读（只对答案）", 2],
      [2, "精听 1 套四级真题听力（听两遍，对原文）", 3],
      [4, "背 30 个四级高频词 + 抄 5 个阅读生词", 2],
      [6, "做 1 篇仔细阅读，标出定位句", 2],
      [8, "精听 1 套听力 + 跟读 5 句", 2],
      [10, "写 1 段四级翻译（先自己写再对照）", 2],
      [12, "背 1 篇作文开头 + 3 个句型", 3],
      [14, "限时做 1 套阅读（只求做完）", 2],
      [16, "精听 1 套听力 + 整理错题", 2],
      [18, "写 1 篇四级作文（不查词，先写完）", 3],
      [20, "做 1 段翻译 + 复习 20 个旧词", 2],
      [22, "按考试时间做半套真题（听力 + 阅读）", 3],
      [24, "只复习错题和生词本", 2],
      [26, "背作文万能句 + 仿写 2 句", 2],
      [28, "完整模考 1 次（按考试时间）", 3],
      [30, "看错题 + 早点睡，考试当天带好耳机和证件", 2]
    ]},
    { id: "cet6", name: "六级 30 天", emoji: "📗", accent: "#33465c", days: 30, tag: "六级", desc: "30 天 16 件小事：听力精听 + 阅读长难句 + 写作翻译，隔天一件，先拿稳 425。", tasks: [
      [1, "背 30 个六级高频词，精听 1 套听力 Section A", 2],
      [2, "做 1 篇长篇阅读（匹配题），标关键词", 2],
      [4, "精听 1 套听力 + 跟读 5 句", 2],
      [6, "做 1 篇仔细阅读，拆 3 个长难句", 2],
      [8, "写 1 段六级翻译（文化/社会类）", 2],
      [10, "背 1 篇作文结构 + 5 个连接词", 3],
      [12, "限时做 2 篇阅读（不查词）", 2],
      [14, "精听 2 套听力 + 整理错题", 3],
      [16, "写 1 篇六级作文（30 分钟）", 3],
      [18, "做 2 段翻译 + 对照", 2],
      [20, "背 20 个旧词 + 复习错题", 2],
      [22, "按考试时间做半套真题", 3],
      [24, "只复习听力错题 + 生词", 2],
      [26, "背作文模板 + 仿写", 2],
      [28, "完整模考 1 次", 3],
      [30, "看错题 + 早点睡，带好耳机和证件", 2]
    ]},
    { id: "kj", name: "初会 14 天", emoji: "📙", accent: "#6c7d52", days: 14, tag: "初会", desc: "经济法基础 + 会计实务交替：先过框架，再刷题，只看错题。", tasks: [
      [1, "看经济法基础：总论 + 会计法律制度（只划重点）", 2],
      [2, "刷 20 道经济法基础选择题，错题抄关键词", 2],
      [3, "看初级会计实务：资产（存货、固定资产）", 2],
      [4, "刷 20 道资产选择题 + 1 道不定项", 2],
      [5, "看经济法：支付结算 + 增值税/消费税", 2],
      [6, "刷 20 道税法选择题", 2],
      [7, "复盘前 6 天错题（只看错题本）", 2],
      [8, "看实务：负债 + 所有者权益", 2],
      [9, "看实务：收入、费用、利润 + 刷 20 题", 3],
      [10, "看经济法：企业所得税 + 个人所得税", 2],
      [11, "刷 20 道所得税题 + 1 道不定项", 2],
      [12, "看实务：财务报告 + 管理会计基础", 2],
      [13, "做 1 套完整模拟卷（先做完再对答案）", 3],
      [14, "只看错题 + 记 10 个必背公式/税率，早点睡", 2]
    ]},
    { id: "final", name: "期末周 7 天", emoji: "📚", accent: "#c08a2e", days: 7, tag: "期末", desc: "7 天 10 件小事：每天 1–2 件，留一点时间照顾自己。", tasks: [
      [1, "列出所有考试科目和日期；先复习最没底的那门第一章", 3],
      [1, "把最没底那门的重点拍下来/抄成 1 页", 2],
      [2, "整理老师划的重点；做 1 套往年题", 3],
      [3, "复习第二门第一章；背 5 个必考知识点", 2],
      [4, "做第二门 1 套题；错题抄 1 页", 3],
      [4, "留 30 分钟散步或早睡", 1],
      [5, "快速过第三门重点；只看标题和公式", 2],
      [6, "只看错题 + 公式/定义；不学新内容", 2],
      [6, "准备好证件、笔、水，早点睡", 2],
      [7, "考前 30 分钟看错题，带齐证件，深呼吸", 3]
    ]},
    { id: "kaoyan", name: "考研 21 天", emoji: "📕", accent: "#5b6b7d", days: 21, tag: "考研", desc: "真题、错题、背诵、作息交替；最后一周只做回顾。", tasks: [
      [1, "做 1 套真题（按考试时间，不求分高）", 3],
      [2, "只对答案 + 整理错题（不焦虑分数）", 2],
      [3, "背 1 篇作文/政治大题要点", 3],
      [4, "回顾错题本 + 1 篇阅读", 2],
      [5, "专业课 1 个章节框架（手写关键词）", 2],
      [6, "背 20 个单词 + 1 篇作文", 2],
      [7, "休息半天，散步 20 分钟，保证睡眠", 1],
      [8, "真题半套（数学/专业课）", 3],
      [9, "错题回看 + 政治选择题 20 道", 2],
      [10, "背政治大题 2 个专题", 3],
      [11, "英语作文 1 篇 + 翻译 1 段", 2],
      [12, "专业课框架默写 1 页", 2],
      [13, "真题错题回顾（只看错题）", 2],
      [14, "政治选择题 20 道 + 错题", 2],
      [15, "背作文模板 + 高频词", 2],
      [16, "按考试时间做 1 套完整真题", 3],
      [17, "只对答案 + 标出错题", 2],
      [18, "专业课重点回顾", 2],
      [19, "政治大题 + 英语作文各 1", 2],
      [20, "看错题 + 准备证件文具", 2],
      [21, "只看错题，早睡；考场上先拿稳能拿的分", 2]
    ]},
    { id: "semester", name: "学期计划 · 16 周", emoji: "📅", accent: "#8C6A4F", days: 112, tag: "学期", exam: false,
      desc: "16 周 12 件小事：开学定目标、双周回看、期中自查、期末收尾；不排满，留出喘息。",
      tasks: [
        [0, "写下这学期最想守住的 3 件小事", 2],
        [7, "第一周回看：哪件小事让你觉得值得", 2],
        [21, "三周小结：把太满的安排减掉一件", 1],
        [35, "这个月回看：精力主要花在哪里", 2],
        [49, "期中前：把要考的重点过一遍", 2],
        [56, "期中周：只保底最要紧的一科", 3],
        [63, "期中后：给自己留一天喘息", 1],
        [77, "下半学期：挑一件最想推进的事", 2],
        [91, "考前四周：把复习拆成每周一件", 2],
        [98, "考前两周：列一张最小复习清单", 2],
        [105, "考前一周：只回看错题和高频考点", 2],
        [112, "学期收尾：写一段给下学期的自己", 2]
      ]},
    { id: "final14", name: "期末复习 · 14 天", emoji: "📚", accent: "#a83a2a", days: 14, tag: "期末",
      desc: "14 天 10 件小事：先过重点、再刷真题、错题回看，也留出睡眠。",
      tasks: [
        [0, "整理各科重点清单（只列最可能考的）", 2],
        [1, "先攻克最没底的一科，看 1 章", 3],
        [2, "刷 1 套真题（限时做完，不查书）", 3],
        [4, "错题回看：只挑最常错的 3 个点", 2],
        [5, "换个科目换换脑子：过一遍重点", 2],
        [7, "做第 2 套真题，按考试时间", 3],
        [8, "把公式 / 模板抄成一张小抄", 2],
        [10, "重看错题本和易混点", 2],
        [12, "考前调整：早睡 + 准备证件文具", 1],
        [13, "轻松回看一遍，不再开新题", 1]
      ]},
    { id: "cert21", name: "考证打卡 · 21 天", emoji: "🎯", accent: "#33465c", days: 21, tag: "考证",
      desc: "21 天 4 件事：每天碰一下 + 每周小测 + 错题回看 + 考前整理（每天那条自动按周期出现）。",
      tasks: [
        [0, "今天碰一下：10 分钟讲义或 5 个考点", 2, "daily"],
        [6, "本周小测：做一套小练习，只对答案", 2],
        [13, "错题回看：只挑 3 个最常错的", 2],
        [20, "考前整理：证件、路线、用品", 2]
      ]},
    { id: "rest7", name: "休息充电 · 7 天", emoji: "🌿", accent: "#6C7D52", days: 7, tag: "休息", exam: false,
      desc: "7 天 7 件不算目标的小事：散步、看综艺、发呆、早睡…休息也是手账的一部分。",
      tasks: [
        [0, "散步 10 分钟，不数步数", 1],
        [1, "看一集想看的综艺，不带着愧疚", 1],
        [2, "发呆 / 晒太阳 10 分钟", 1],
        [3, "给自己泡杯热的，慢慢喝", 1],
        [4, "和信任的人说一句话", 1],
        [5, "早点睡，把手机放远一点", 1],
        [6, "写下这周让你舒服的一个瞬间", 1]
      ]},
    { id: "review4", name: "周复盘 · 4 周", emoji: "🗂", accent: "#8C6A4F", days: 28, tag: "复盘", exam: false,
      desc: "4 周复盘习惯：每周日看本周周报（完成率 / 耗时）、写一句舒服的事、给下周只留一件重要小事。",
      tasks: [
        [0, "每周日：看本周周报（完成率 + 耗时分布）", 2, "weekly"],
        [1, "写一句：这周让我舒服的一刻", 2],
        [8, "给下周只留一件最重要的小事", 2],
        [27, "第 4 周回看：这 4 周里哪件小事最值得继续", 2]
      ]}
  ];

  /* 考试倒计时（prefs.exam = "名称|YYYY-MM-DD"） */
  var examRaw = "";
  try { examRaw = localStorage.getItem("tj_exam") || ""; } catch (err) {}
  function examParse(str) {
    if (!str) return null;
    var p = String(str).split("|");
    if (p.length < 2 || !p[0] || !/^\d{4}-\d{2}-\d{2}$/.test(p[1])) return null;
    return { name: p[0], date: p[1] };
  }
  function examDaysLeft(dateStr) {
    var d = new Date(dateStr + "T00:00:00");
    var t = new Date(); t.setHours(0, 0, 0, 0);
    return Math.round((d.getTime() - t.getTime()) / 86400000);
  }
  function renderExam() {
    var ex = examParse(examRaw);
    var card = $("railExamCard"), bar = $("examBar");
    if (!ex) {
      if (card) card.hidden = true;
      if (bar) bar.hidden = true;
      return;
    }
    var left = examDaysLeft(ex.date);
    if (card) {
      card.hidden = false;
      $("railExamName").textContent = ex.name;
      $("railExamDays").textContent = left > 0 ? String(left) : (left === 0 ? "0" : "✓");
      $("railExamDate").textContent = left > 0 ? ("还有 " + left + " 天 · " + ex.date.slice(5)) : (left === 0 ? "就是今天，加油" : "考完啦，辛苦了");
    }
    if (bar) {
      bar.hidden = false;
      bar.classList.toggle("done", left <= 0);
      var ebTxt = left > 0 ? ('<b>' + shEsc(ex.name) + '</b> · 还有 <em>' + left + '</em> 天') :
        (left === 0 ? ('<b>' + shEsc(ex.name) + '</b> · 就是今天，加油') : ('<b>' + shEsc(ex.name) + '</b> · 考完啦，辛苦了'));
      bar.innerHTML = '<span class="eb-ic">🎯</span><span class="eb-text">' + ebTxt + '</span><span class="eb-edit">改</span>';
    }
  }
  function setExam(name, dateStr) {
    examRaw = dateStr ? (name + "|" + dateStr) : "";
    try { localStorage.setItem("tj_exam", examRaw); } catch (err) {}
    renderExam();
    if (window.TJ_MULTI) api("/api/prefs?exam=" + encodeURIComponent(examRaw)).catch(function () {});
  }

  var planTplId = "cet4";
  function planSelected() {
    var t = PLAN_TPL.filter(function (x) { return x.id === planTplId; })[0];
    return t || PLAN_TPL[0];
  }
  function planPreview() {
    var t = planSelected();
    var dateVal = $("planExamDate") ? $("planExamDate").value : "";
    var days = dateVal ? examDaysLeft(dateVal) : 0;
    var hint = $("planExamHint");
    if (hint) {
      if (t.exam === false) {
        hint.textContent = "这个模板不设考试倒计时；任务从今天起按节奏排进手账（" + t.tasks.length + " 件小事，跨度约 " + t.days + " 天），可随时改或删。";
      } else if (dateVal && days >= 0) {
        hint.textContent = "距目标日还有 " + days + " 天 · 会按日期排进 " + t.tasks.length + " 条任务，可随时改或删。";
      } else {
        hint.textContent = "设置目标日期后会在首页显示倒计时；也可以只生成任务。";
      }
    }
    if ($("planApply")) $("planApply").textContent = "套用到我的手账（" + t.tasks.length + " 条）";
  }
  function planRender() {
    var wrap = $("planTpls");
    if (!wrap) return;
    wrap.innerHTML = "";
    PLAN_TPL.forEach(function (t) {
      var b = document.createElement("button");
      b.type = "button";
      b.className = "plan-tpl" + (planTplId === t.id ? " on" : "");
      b.innerHTML = '<b><span class="pt-e">' + t.emoji + '</span>' + t.name + '</b><span>' + t.desc + '</span><i>' + t.tasks.length + ' 件小事 · ' + t.days + ' 天</i>';
      b.addEventListener("click", function () {
        planTplId = t.id;
        planRender();
        var inp = $("planExamDate");
        if (inp) { inp.value = addDays(t.days); planPreview(); }
      });
      wrap.appendChild(b);
    });
    planPreview();
  }
  function openPlanModal() {
    if (!$("planModal")) return;
    var t = planSelected();
    if ($("planExamDate") && !$("planExamDate").value) $("planExamDate").value = addDays(t.days);
    if ($("planErr")) $("planErr").hidden = true;
    if ($("planApply")) $("planApply").disabled = false;
    planRender();
    $("planModal").classList.add("show");
    if (examParse(examRaw) && $("planExamDate") && t.exam !== false) $("planExamDate").value = examParse(examRaw).date;
    planPreview();
  }
  function planApplyTasks() {
    var tpl = planSelected();
    var dateStr = $("planExamDate") ? $("planExamDate").value : "";
    // 只有考试类模板需要目标日期；学期/休息/复盘等模板不设倒计时，日期留空也能套用
    if (tpl.exam !== false && !/^\d{4}-\d{2}-\d{2}$/.test(dateStr)) {
      $("planErr").hidden = false;
      $("planErr").textContent = "先选一个目标日期，或点下面「只设考试倒计时」";
      return;
    }
    var btn = $("planApply");
    if (btn.disabled) return;
    btn.disabled = true;
    var old = btn.textContent;
    btn.textContent = "正在排进手账…";
    $("planErr").hidden = true;
    api("/api/tasks?today=" + localTodayISO()).then(function (data) {
      var existing = {};
      (data.tasks || []).forEach(function (x) { existing[x.title + "|" + (x.due || "")] = true; });
      var chain = Promise.resolve();
      var added = 0;
      tpl.tasks.forEach(function (item) {
        var repeat = item[3] || "";
        var due = repeat ? "" : addDays(item[0]);
        if (existing[item[1] + "|" + due]) return;
        chain = chain.then(function () {
          return api("/api/add?title=" + encodeURIComponent(item[1]) + "&due=" + due + "&priority=" + item[2] + "&tags=" + encodeURIComponent(tpl.tag || "备考") + "&repeat=" + encodeURIComponent(repeat)).then(function () { added += 1; });
        });
      });
      return chain.then(function () {
        if (tpl.exam !== false) setExam(tpl.name.replace(/\s*(?:·\s*)?\d+\s*(天|周)$/, ""), dateStr);
        if (tagFilterActive()) { state.tags = []; }
        return refresh();
      }).then(function () {
        btn.disabled = false;
        btn.textContent = old;
        $("planModal").classList.remove("show");
        toast(added ? ("已排进 " + added + " 件小事，慢慢来") : "这些任务已经在手账里了，直接看今天就好", "ok");
      });
    }).catch(function (err) {
      btn.disabled = false;
      btn.textContent = old;
      $("planErr").hidden = false;
      $("planErr").textContent = (err && err.message) || "套用失败，请稍后再试";
    });
  }

  /* 情绪安全：隐藏连续/完成率、关闭逾期提醒 */
  var gentleStats = false, gentleDue = false;
  function applyGentle(hideStats, hideDue, silent) {
    gentleStats = !!hideStats;
    gentleDue = !!hideDue;
    document.body.classList.toggle("gentle-hide-stats", gentleStats);
    document.body.classList.toggle("gentle-hide-due", gentleDue);
    if ($("hideStatsOn")) $("hideStatsOn").checked = gentleStats;
    if ($("hideDueOn")) $("hideDueOn").checked = gentleDue;
    try {
      localStorage.setItem("tj_hidestats", gentleStats ? "1" : "0");
      localStorage.setItem("tj_hidedue", gentleDue ? "1" : "0");
    } catch (err) {}
    if (!silent && window.TJ_MULTI) {
      api("/api/prefs?hidestats=" + (gentleStats ? "1" : "0") + "&hidedue=" + (gentleDue ? "1" : "0")).catch(function () {});
    }
    if (typeof updateDueBanner === "function") updateDueBanner(lastTasksCache);
    if (typeof loadRails === "function" && lastTasksCache && lastTasksCache.length !== undefined) loadRails(lastTasksCache, lastStats);
  }

  /* 足迹：最近 30 天心情趋势 */
  var MOOD_NAMES = { "😄": "开心", "🙂": "还不错", "😪": "疲惫", "😢": "难过", "😰": "焦虑", "😶": "迷茫", "😣": "愧疚", "✨": "小确幸" };
  function loadMoodTrend() {
    var box = $("moodTrend");
    if (!box) return;
    api("/api/reviews").then(function (data) {
      var items = data.items || [];
      var cutoff = new Date();
      cutoff.setHours(0, 0, 0, 0);
      cutoff.setDate(cutoff.getDate() - 29);
      var recent = items.filter(function (r) { return new Date(r.date + "T00:00:00") >= cutoff; });
      var moodItems = recent.filter(function (r) { return r.mood; });
      box.hidden = false;
      if (!moodItems.length) {
        box.innerHTML = '<div class="mt-head"><b>最近 30 天的心情</b><span>还没有记录心情；下次复盘时点一个表情就好</span></div>';
        return;
      }
      var count = {}, byDate = {};
      moodItems.forEach(function (r) { count[r.mood] = (count[r.mood] || 0) + 1; byDate[r.date] = r.mood; });
      var top = Object.keys(count).sort(function (a, b) { return count[b] - count[a]; }).slice(0, 3);
      var strip = "";
      var today = new Date();
      for (var i = 29; i >= 0; i--) {
        var d = new Date(today.getFullYear(), today.getMonth(), today.getDate() - i);
        var iso = shIso(d);
        var m = byDate[iso];
        strip += '<span class="mt-day' + (m ? " has" : "") + '" title="' + iso + (m ? " · " + (MOOD_NAMES[m] || "") : "") + '">' + (m || "·") + '</span>';
      }
      box.innerHTML = '<div class="mt-head"><b>最近 30 天的心情</b><span>记录了 ' + moodItems.length + ' 天 · 最常出现：' + top.map(function (m) { return m + " " + (MOOD_NAMES[m] || "") + " ×" + count[m]; }).join("、") + '</span></div>' +
        '<div class="mt-strip">' + strip + '</div>' +
        '<div class="mt-legend"><span>每个小格 = 一天</span><span>不评判好坏，只是看看</span></div>';
    }).catch(function () {});
  }

  /* 复盘：手账回信 */
  var REVIEW_REPLIES = {
    "😄": ["开心的时候，就把这一刻多记一句吧。", "今天的你，值得被好好记下来。"],
    "🙂": ["还不错，也是一种很好的状态。", "平平淡淡的一天，也在好好过。"],
    "😪": ["累了就先歇一会儿，手账不会跑。", "辛苦啦，今天早点睡。", "不用每件事都做好，你已经做了很多。"],
    "😢": ["难过的时候，不用急着振作。", "写下来就已经很勇敢了。"],
    "😰": ["焦虑的时候，先只做一件最小的事。", "不用把明天的事都背在今天。", "呼吸一下，一件件来。"],
    "😶": ["迷茫也没关系，先写下现在想到的。", "不知道往哪走的时候，就先走眼前这一步。"],
    "😣": ["别对自己太凶，你已经在努力了。", "今天没做好，不代表你不好。"],
    "✨": ["小确幸最值得记下来，哪怕很小。", "把这点甜留着，下次难过时拿出来看看。"]
  };
  function renderReviewReply() {
    var box = $("reviewReply");
    if (!box) return;
    var list = moodValue ? (REVIEW_REPLIES[moodValue] || []) : [];
    if (!list.length) { box.hidden = true; box.innerHTML = ""; return; }
    var line = list[new Date().getDate() % list.length];
    box.hidden = false;
    box.innerHTML = '<span class="rr-ic">' + moodValue + '</span><div><b>手账回了你一句</b><p>' + line + '</p></div>';
  }

  /* 轻留存提示：断更回归 / 次日 / 周日周报 */
  function tipBusy() { return $("tipCard") && !$("tipCard").hidden; }
  function maybeGentleNudges(stats) {
    if (!stats || tipBusy() || ($("guide") && !$("guide").hidden)) return;
    var today = localTodayISO();
    var days = stats.days || [];
    var last = "";
    for (var i = days.length - 2; i >= 0; i--) {
      if (days[i].date < today && days[i].count > 0) { last = days[i].date; break; }
    }
    var seenBack = "";
    try { seenBack = localStorage.getItem("tj_back_seen") || ""; } catch (err) {}
    if (last && !(stats.todayDone > 0) && seenBack !== today) {
      var gap = Math.round((new Date(today + "T00:00:00").getTime() - new Date(last + "T00:00:00").getTime()) / 86400000);
      if (gap >= 3) {
        try { localStorage.setItem("tj_back_seen", today); } catch (err) {}
        var leaveSet = leaveSetOf(stats);
        var gapLeaves = 0;
        for (var g = 1; g < gap; g++) {
          var ds = addDays(-g);
          if (ds > last && leaveSet[ds]) gapLeaves += 1;
        }
        var weekDone = recentDoneCount(stats, 7);
        var backTitle = gapLeaves > 0 ? "休息好啦，欢迎回来" : ("歇了 " + gap + " 天，又回来啦");
        var backText = (gapLeaves > 0 ? ("提前留的 " + gapLeaves + " 天休息日已经歇完啦。") : "") +
          (weekDone > 0 ? ("这周还是完成了 " + weekDone + " 件小事。") : "这周还没开始也没关系。") +
          "不用补卡，也不用解释，今天想从哪件最小的事开始？";
        showTip({ key: "back", title: backTitle, text: backText, actions: [["先写一件", function () { if ($("title")) { $("title").focus(); window.scrollTo({ top: 0, behavior: "smooth" }); } }], ["随便看看", null]] });
        return;
      }
    }
    var y = addDays(-1);
    var doneY = 0;
    days.forEach(function (d) { if (d.date === y) doneY = d.count || 0; });
    var seenNext = "";
    try { seenNext = localStorage.getItem("tj_nextday_seen") || ""; } catch (err) {}
    if (doneY > 0 && !(stats.todayDone > 0) && seenNext !== today) {
      try { localStorage.setItem("tj_nextday_seen", today); } catch (err) {}
      showTip({ key: "nextday", title: "昨天你记下了 " + doneY + " 件小事", text: "今天也来写一句吗？只写一件最小的就行，不写也没关系。", actions: [["写今天的一件", function () { if ($("title")) { $("title").focus(); window.scrollTo({ top: 0, behavior: "smooth" }); } }], ["今天先休息", null]] });
      return;
    }
    var now = new Date();
    if (now.getDay() === 0 && (stats.total || 0) > 0) {
      var wkKey = "tj_weekly_seen_" + today;
      var seenWk = "";
      try { seenWk = localStorage.getItem(wkKey) || ""; } catch (err) {}
      if (seenWk !== "1") {
        try { localStorage.setItem(wkKey, "1"); } catch (err) {}
        showTip({ key: "weekly", title: "这周快结束啦", text: "要不要把这周的小事做成一张周报卡片？不发也没关系，自己留着看看。", actions: [["做张周报卡片", function () { openShareCard("week"); }], ["先不用", null]] });
      }
    }
  }

  /* 邀请链接 & 共写清单模板 */
  var SHARED_TPL = {
    group: { name: "小组作业", tasks: ["确认选题和分工", "收集资料（每人 1 份）", "写初稿", "互改 + 排版", "提交 / 展示"] },
    trip: { name: "周末出游", tasks: ["定时间和目的地", "查交通路线", "订票 / 订房", "列要带的东西", "分配拍照 / 记账"] },
    party: { name: "朋友聚会", tasks: ["定时间和地点", "统计人数", "准备吃的 / 喝的", "想一个聊天话题", "收拾和收尾"] },
    final: { name: "期末周复习", tasks: ["列出考试科目和日期", "整理各科重点", "做往年题", "背必考公式/定义", "互相提问抽查"] },
    home: { name: "合租生活", tasks: ["倒垃圾", "拖地 / 扫地", "擦桌子", "买日用品", "分摊水电"] }
  };
  var sharedTpl = null;
  function bindSharedTpls() {
    var wrap = $("sharedTpls");
    if (!wrap) return;
    Array.prototype.forEach.call(wrap.querySelectorAll("button[data-stpl]"), function (btn) {
      btn.addEventListener("click", function () {
        var key = btn.dataset.stpl;
        var tpl = SHARED_TPL[key];
        if (!tpl) return;
        sharedTpl = (sharedTpl === key) ? null : key;
        Array.prototype.forEach.call(wrap.querySelectorAll("button[data-stpl]"), function (b) {
          b.classList.toggle("on", b.dataset.stpl === sharedTpl);
        });
        if (sharedTpl && $("sharedName") && !$("sharedName").value.trim()) $("sharedName").value = tpl.name;
        if ($("sharedName")) $("sharedName").focus();
      });
    });
  }

  var inviteFrom = "";
  try { inviteFrom = new URLSearchParams(location.search).get("invite") || ""; } catch (err) {}
  function maybeInviteTip() {
    if (!inviteFrom || !myAccountName || inviteFrom === myAccountName) return;
    var handled = "";
    try { handled = sessionStorage.getItem("tj_invite_handled") || ""; } catch (err) {}
    if (handled === inviteFrom) return;
    try { sessionStorage.setItem("tj_invite_handled", inviteFrom); } catch (err) {}
    showTip({
      key: "invite", title: "有人邀请你一起写手账", text: inviteFrom + " 邀请你成为搭子。要不要去集邮册贴一下？不想加也完全没关系。",
      actions: [["去集邮册", function () { openBuddies(); if ($("buddyName")) { $("buddyName").value = inviteFrom; $("buddyName").focus(); } }], ["先逛逛", null]]
    });
  }

  /* PWA 安装 */
  var deferredInstall = null;
  window.addEventListener("beforeinstallprompt", function (event) {
    event.preventDefault();
    deferredInstall = event;
    if ($("installApp")) $("installApp").hidden = false;
  });
  function maybeShowInstall() {
    if ($("installApp")) $("installApp").hidden = !deferredInstall;
  }

  function p2Bind() {
    if ($("openPlan")) $("openPlan").addEventListener("click", function () { if ($("moreMenu")) $("moreMenu").hidden = true; openPlanModal(); });
    if ($("menuPlan")) $("menuPlan").addEventListener("click", function () { if ($("moreMenu")) $("moreMenu").hidden = true; openPlanModal(); });
    if ($("examBar")) $("examBar").addEventListener("click", openPlanModal);
    if ($("planCloseX")) $("planCloseX").addEventListener("click", function () { $("planModal").classList.remove("show"); });
    if ($("planModal")) $("planModal").addEventListener("click", function (event) { if (event.target === this) this.classList.remove("show"); });
    if ($("planCancel")) $("planCancel").addEventListener("click", function () { $("planModal").classList.remove("show"); });
    if ($("planExamDate")) $("planExamDate").addEventListener("change", planPreview);
    if ($("planApply")) $("planApply").addEventListener("click", planApplyTasks);
    if ($("planSetOnly")) $("planSetOnly").addEventListener("click", function () {
      var dateVal = $("planExamDate") ? $("planExamDate").value : "";
      if (!/^\d{4}-\d{2}-\d{2}$/.test(dateVal)) { $("planErr").hidden = false; $("planErr").textContent = "先选一个考试日期"; return; }
      var tpl = planSelected();
      setExam(tpl.name.replace(/\s+\d+\s*天$/, ""), dateVal);
      $("planModal").classList.remove("show");
      toast("倒计时设好了，加油（不用每天都很努力）", "ok");
    });
    if ($("planClearExam")) $("planClearExam").addEventListener("click", function () {
      setExam("", "");
      $("planModal").classList.remove("show");
      toast("已清除考试倒计时", "ok");
    });
    if ($("hideStatsOn")) $("hideStatsOn").addEventListener("change", function () { applyGentle(this.checked, gentleDue); toast(this.checked ? "已隐藏连续与完成率" : "已恢复显示连续与完成率", "ok"); });
    if ($("hideDueOn")) $("hideDueOn").addEventListener("change", function () { applyGentle(gentleStats, this.checked); toast(this.checked ? "已关闭到期提醒，慢慢来" : "已恢复到期提醒", "ok"); });
    if ($("copyInvite")) $("copyInvite").addEventListener("click", function () {
      if (!myAccountName) { toast("账号信息还没加载好，稍等一下", "ok"); return; }
      copyText(location.origin + "/?invite=" + encodeURIComponent(myAccountName), "邀请链接已复制，发给朋友吧");
    });
    if ($("installApp")) $("installApp").addEventListener("click", function () {
      if (deferredInstall) {
        deferredInstall.prompt();
        deferredInstall.userChoice.then(function () { deferredInstall = null; $("installApp").hidden = true; }).catch(function () {});
      } else {
        toast("在浏览器菜单里选「添加到主屏幕 / 安装应用」也可以", "ok");
      }
    });
    bindSharedTpls();
  }
  p2Bind();

  /* ---------- 分享手账 · 小红书卡片生成器 ---------- */
  var SH_KEY = "tj_share_draft_v1";
  var shState = {
    step: 1, kind: "today", tag: "daily", tpl: "highlight", priv: "public",
    anon: true, edits: { title: "", highlight: "", quote: "", nick: "" },
    copyBatch: 0, selectedCopy: 0, copyDraft: { title: "", body: "", tags: "" },
    mood: "", posted: false, buddy: "", wm: true, longImage: false, monthKey: ""
  };
  var shReal = null;
  var shBuddyItems = [];
  var shSavedDraft = false;
  var SH_TAGS = {
    daily: { label: "日常 Plog", accent: "#a83a2a", tags: ["#日常手账", "#普通日子", "#记录生活", "#plog"] },
    study: { label: "学习打卡", accent: "#33465c", tags: ["#学习碎片", "#打卡记录", "#studywithme", "#慢慢来"] },
    mood: { label: "情绪树洞", accent: "#5b6b7d", tags: ["#情绪树洞", "#普通但开心", "#记录生活", "#慢慢来"] },
    goods: { label: "生活好物", accent: "#6c7d52", tags: ["#平价好物", "#生活记录", "#好物分享", "#日常"] },
    city: { label: "周末散步", accent: "#c08a2e", tags: ["#周末去哪儿", "#城市漫步", "#随手拍", "#日常"] },
    exam: { label: "备考冲刺", accent: "#a83a2a", tags: ["#备考日常", "#学习打卡", "#倒计时", "#慢慢来"] }
  };
  var SH_QUOTES = ["算了，能坐下来就不错了。", "今天没那么努力也没关系。", "慢慢来，比较快。", "先开始，就很好。", "普通日子也在好好过。", "断更不清零，回来接着写。"];
  var SH_SENS = [
    { re: /1[3-9]\d{9}/g, label: "手机号" },
    { re: /(?:QQ|qq|Q号)\s*[:：]?\s*\d{5,12}/g, label: "QQ号" },
    { re: /(?:微信|vx|v信|wechat)\s*[:：]?\s*[A-Za-z0-9_-]{6,}/gi, label: "微信号" },
    { re: /学号\s*[:：]?\s*\d{6,}/g, label: "学号" },
    { re: /\d{17}[\dXx]/g, label: "身份证号" },
    { re: /\d+\s*(?:栋|号楼|单元|室|宿舍)/g, label: "宿舍/门牌号" },
    { re: /[\u4e00-\u9fa5]{2,8}(?:大学|学院)(?!生|日常|生活|的)/g, label: "具体学校名" },
    { re: /(?:定位|位置|坐标)\s*[:：]?\s*[\u4e00-\u9fa5A-Za-z0-9°.,\s]{2,20}/g, label: "定位信息" }
  ];

  function shIso(d) { return d.getFullYear() + "-" + String(d.getMonth() + 1).padStart(2, "0") + "-" + String(d.getDate()).padStart(2, "0"); }
  function shEsc(s) { return String(s == null ? "" : s).replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;"); }
  function shDayLevel(c) { return c <= 0 ? 0 : c <= 2 ? 1 : c <= 5 ? 2 : c <= 9 ? 3 : 4; }
  function shSaveDraft() { try { localStorage.setItem(SH_KEY, JSON.stringify(shState)); } catch (err) {} }
  function shLoadDraft() {
    try {
      var raw = localStorage.getItem(SH_KEY);
      if (!raw) return false;
      var s = JSON.parse(raw);
      if (!s || typeof s !== "object") return false;
      Object.keys(shState).forEach(function (k) { if (s[k] !== undefined) shState[k] = s[k]; });
      if (!shState.edits) shState.edits = { title: "", highlight: "", quote: "", nick: "" };
      if (!shState.copyDraft) shState.copyDraft = { title: "", body: "", tags: "" };
      return true;
    } catch (err) { return false; }
  }

  function shBuildReal(tasks, stats, reviews) {
    var today = localTodayISO();
    var countMap = {};
    (stats.days || []).forEach(function (d) { countMap[d.date] = d.count; });
    var doneToday = tasks.filter(function (t) { return t.doneAt === today; });
    var openAll = tasks.filter(function (t) { return !t.done; });
    var reviewToday = reviews.filter(function (r) { return r.date === today; })[0];
    var now = new Date();
    now.setHours(0, 0, 0, 0);
    var todayStr = shIso(now);
    var monday = new Date(now.getTime() - ((now.getDay() + 6) % 7) * 86400000);
    var bars = [], weekDates = [], weekDone = 0;
    for (var i = 0; i < 7; i++) {
      var dt = new Date(monday.getTime() + i * 86400000);
      var iso = shIso(dt);
      weekDates.push(iso);
      var c = iso > todayStr ? 0 : (countMap[iso] || 0);
      if (iso <= todayStr) weekDone += c;
      bars.push({ d: ["一", "二", "三", "四", "五", "六", "日"][i], l: shDayLevel(c), c: c });
    }
    var reviewDays = reviews.filter(function (r) { return weekDates.indexOf(r.date) >= 0; }).length;
    var doneWeek = tasks.filter(function (t) { return t.doneAt && weekDates.indexOf(t.doneAt) >= 0; });
    var streak = streakInfoOfStats(stats).streak;
    var lastReview = "";
    for (var r = 0; r < reviews.length; r++) {
      if ((reviews[r].text || "").trim()) { lastReview = reviews[r].text.trim(); break; }
    }
    return {
      today: {
        doneTitles: doneToday.map(function (t) { return "「" + t.title + "」"; }),
        openTitles: openAll.slice(0, 4).map(function (t) { return t.title + (t.due && t.due < today ? "（已过原定日）" : ""); }),
        todayDone: stats.todayDone || 0, streak: streak, weekDone: weekDone,
        review: (reviewToday && reviewToday.text ? reviewToday.text.trim() : ""),
        lastReview: lastReview, bars: bars,
        dateStr: (now.getMonth() + 1) + "月" + now.getDate() + "日 周" + ["日", "一", "二", "三", "四", "五", "六"][now.getDay()]
      },
      week: {
        doneTitles: doneWeek.map(function (t) { return "「" + t.title + "」"; }),
        weekDone: weekDone, streak: streak, reviewDays: reviewDays,
        lastReview: lastReview, bars: bars, openTitles: [],
        dateRange: (monday.getMonth() + 1) + "/" + monday.getDate() + " – " +
          (new Date(monday.getTime() + 6 * 86400000).getMonth() + 1) + "/" + new Date(monday.getTime() + 6 * 86400000).getDate()
      },
      month: shBuildMonth(tasks, stats, reviews, shState.monthKey || shIso(new Date()).slice(0, 7))
    };
  }

  function shEmpty() {
    if (!shReal) return true;
    if (shState.kind === "week") return shReal.week.weekDone === 0;
    if (shState.kind === "month") return shReal.month.totalDone === 0 && shReal.month.reviewDays === 0;
    return shReal.today.todayDone === 0;
  }

  function shGetBase() {
    var t = shReal.today, w = shReal.week, mo = shReal.month || {};
    var tag = SH_TAGS[shState.tag] || SH_TAGS.daily;
    var kind = shState.kind;
    var quote = (kind === "month" ? mo.quote : kind === "week" ? (w.lastReview || t.review) : (t.review || t.lastReview)) || SH_QUOTES[new Date().getDate() % SH_QUOTES.length];
    var base;
    if (kind === "month") {
      base = {
        title: mo.m + " 月的小结", hand: "这个月完成了 " + mo.totalDone + " 件小事",
        hl: mo.doneTitles && mo.doneTitles.length ? ("这个月完成了" + mo.doneTitles.slice(0, 4).join("、") + "。") : "这个月还没有完成记录，回来接着写就好。",
        quote: quote,
        stats: [{ v: String(mo.totalDone || 0), k: "本月完成" }, { v: String(mo.activeDays || 0), k: "有记录的天" }, { v: String(mo.reviewDays || 0), k: "写下的小记" }],
        tagLabel: "本月小结", accent: "#33465c", date: mo.dateLabel || "",
        wm: shState.anon ? "普通的一天 · 任务手账" : (((shState.edits || {}).nick || "").trim() || "普通的一天") + " · 任务手账",
        hook: "这个月|慢慢来", bars: mo.bars || [], openTitles: t.openTitles, kind: "month"
      };
    } else if (kind === "week") {
      base = {
        title: "普通但开心的一周", hand: "这周完成了 " + w.weekDone + " 件小事",
        hl: w.doneTitles.length ? "这周完成了" + w.doneTitles.slice(0, 3).join("、") + "。" : "本周还没有完成记录，等你想记的时候，手账还在。",
        quote: quote,
        stats: gentleStats ? [{ v: String(w.weekDone), k: "本周完成" }, { v: String(w.reviewDays), k: "本周复盘" }, { v: String(t.todayDone), k: "今日完成" }] : [{ v: String(w.weekDone), k: "本周完成" }, { v: String(w.streak), k: "连着写" }, { v: String(w.reviewDays), k: "本周复盘" }],
        tagLabel: "本周周报", accent: "#a83a2a", date: "本周 · " + w.dateRange,
        wm: shState.anon ? "普通的一天 · 任务手账" : (((shState.edits || {}).nick || "").trim() || "普通的一天") + " · 任务手账",
        hook: "普通但开心|的一周", bars: w.bars, openTitles: t.openTitles, kind: "week"
      };
    } else {
      base = {
        title: t.doneTitles.length ? ("今天完成了" + t.doneTitles[0]).slice(0, 24) : "今天还没记",
        hand: t.doneTitles.length ? "今天完成了 " + t.todayDone + " 件小事" : "哪怕写一句话也行",
        hl: t.doneTitles.length ? ("今天完成了" + t.doneTitles.join("、") + "。") : "今天还没有完成记录，不用补卡，也不用自责；先写一件最小的事就好。",
        quote: quote,
        stats: gentleStats ? [{ v: String(t.todayDone), k: "今日完成" }, { v: String(t.weekDone), k: "本周完成" }, { v: String(w.reviewDays), k: "本周复盘" }] : [{ v: String(t.todayDone), k: "今日完成" }, { v: String(t.streak), k: "连着写" }, { v: String(t.weekDone), k: "本周完成" }],
        tagLabel: tag.label, accent: tag.accent, date: t.dateStr + " · 今日",
        wm: shState.anon ? "普通的一天 · 任务手账" : (((shState.edits || {}).nick || "").trim() || "普通的一天") + " · 任务手账",
        hook: t.doneTitles.length ? ("今天完成了|" + t.doneTitles[0]) : "今天还没记|先写一句也行",
        bars: t.bars, openTitles: t.openTitles, kind: "today"
      };
    }
    var ed = shState.edits || {};
    if ((ed.title || "").trim()) base.title = ed.title.trim();
    if ((ed.highlight || "").trim()) base.hl = ed.highlight.trim();
    if ((ed.quote || "").trim()) base.quote = ed.quote.trim();
    if ((ed.nick || "").trim() || shState.anon) {
      base.wm = shState.anon ? "普通的一天 · 任务手账" : ((ed.nick || "").trim() + " · 任务手账");
    }
    return base;
  }

  function shCardHTML() {
    var d = shGetBase();
    var tpl = shState.tpl;
    var body = "";
    if (tpl === "highlight") {
      body = '<div class="sc-highlight"><div class="h-lab">' + (d.kind === "week" ? "本周最想保留的一页" : d.kind === "month" ? "这个月最想留下的一页" : "今天完成的一件小事") + '</div><div class="h-txt">' + shEsc(d.hl) + '</div></div>' +
        '<div class="sc-quote">' + shEsc(d.quote) + '</div>';
    } else if (tpl === "cover") {
      var titleIn = (shState.edits && shState.edits.title || "").trim();
      var parts;
      if (titleIn) parts = titleIn.indexOf("|") >= 0 ? titleIn.split("|") : titleIn.split(/\s+/);
      else parts = d.hook.split("|");
      parts = parts.filter(function (x) { return x; }).slice(0, 2);
      body = '<div class="sc-cover" style="background:' + d.accent + '"><div class="cv-tag">' + shEsc(d.tagLabel) + ' · 任务手账</div>' +
        '<div class="cv-title">' + parts.map(function (p, i) { return '<div class="cv-line' + (i > 0 ? " hl" : "") + '">' + shEsc(p) + '</div>'; }).join("") + '</div>' +
        '<div class="cv-hand">' + shEsc(d.hand) + '</div></div>';
    } else if (tpl === "data") {
      var stats = d.stats.map(function (s) { return '<div class="sc-stat"><div class="v">' + shEsc(s.v) + '</div><div class="k">' + shEsc(s.k) + '</div></div>'; }).join("");
      var bars = d.bars.map(function (w) { return '<div class="w"><i class="l' + w.l + '" style="height:' + (w.l === 0 ? 5 : 8 + w.l * 9) + 'px"></i><span>' + w.d + '</span></div>'; }).join("");
      body = '<div class="sc-stats">' + stats + '</div><div class="sc-week">' + bars + '</div><div class="sc-quote">' + shEsc(d.quote) + '</div>';
    } else if (tpl === "plan") {
      var exP = examParse(examRaw);
      var exHtml = "";
      if (exP) {
        var leftP = examDaysLeft(exP.date);
        exHtml = '<div class="sc-exam"><div class="ex-lab">考试倒计时</div><div class="ex-main">' + shEsc(exP.name) + ' · ' + (leftP > 0 ? ('还有 <b>' + leftP + '</b> 天') : (leftP === 0 ? "就是今天，加油" : "已经考完啦")) + '</div></div>';
      }
      var todoLines = [];
      if (d.kind === "week") { shReal.week.doneTitles.slice(0, 4).forEach(function (t) { todoLines.push("✓ " + t.replace(/[「」]/g, "")); }); }
      else if (d.kind === "month") { shReal.month.doneTitles.slice(0, 4).forEach(function (t) { todoLines.push("✓ " + t.replace(/[「」]/g, "")); }); }
      else { shReal.today.openTitles.slice(0, 4).forEach(function (t) { todoLines.push("· " + t); }); }
      if (!todoLines.length) todoLines = ["今天还没有待办，写一件最小的事吧"];
      body = (exHtml || '<div class="sc-exam"><div class="ex-lab">备考手账</div><div class="ex-main">先每天碰一下，慢慢来</div></div>') +
        '<div class="sc-plan-list"><div class="pl-lab">' + (d.kind === "week" ? "这一周的小事" : d.kind === "month" ? "这个月的小事" : "接下来要做的小事") + '</div>' + todoLines.map(function (x) { return '<div class="pl-line">' + shEsc(x) + '</div>'; }).join("") + '</div>' +
        '<div class="sc-quote">' + shEsc(d.quote) + '</div>';
    } else {
      var privLines = d.kind === "month" ? (shReal.month.doneTitles.length ? shReal.month.doneTitles.map(function (x) { return x.replace(/[「」]/g, ""); }) : ["这个月还没有完成记录"]) : (shReal.today.openTitles.length ? shReal.today.openTitles : ["今天还没有待办，写一件最小的事吧"]);
      var lines = privLines.slice(0, 4);
      body = '<div class="sc-private-list">' + (d.kind === "month" ? "这个月完成的事（仅自己）" : "任务明细（仅自己）") + '<br>' + lines.map(function (x) { return "· " + shEsc(x); }).join("<br>") + '</div>' +
        '<div class="sc-quote">' + shEsc(d.quote) + '</div>';
    }
    var topTitle = tpl === "cover" ? "" : '<div class="sc-title">' + shEsc(d.title) + '</div><div class="sc-hand">' + shEsc(d.hand) + '</div>';
    return '<div class="sc-tape"></div>' +
      '<div class="sc-top"><div class="sc-date">' + shEsc(d.date) + '</div><span class="sc-tagchip" style="background:' + d.accent + '">' + shEsc(d.tagLabel) + '</span>' + topTitle +
      '<svg class="sc-deco" viewBox="0 0 48 48" fill="none"><path d="M24 40c-7-5-13-10-13-17a7 7 0 0 1 13-3 7 7 0 0 1 13 3c0 7-6 12-13 17z" fill="#f3d9c8" stroke="#e0815f" stroke-width="1.4"/></svg></div>' +
      '<div class="sc-body">' + body + '</div>' +
      '<div class="sc-foot"><span class="wm">' + shEsc(d.wm) + '</span><span class="sp"></span><span class="stamp">手账</span></div>' +
      '<div class="sc-mask-tag"><span>' + (shState.priv === "private" ? "私密版 · 仅自己可见" : "公开版已隐藏账号与明细") + '</span></div>';
  }

  function shRenderCards() {
    var html = shCardHTML();
    ["shCardMain", "shCardSm", "shCardXs"].forEach(function (id) {
      var el = $(id);
      if (!el) return;
      el.innerHTML = html;
      el.className = "share-card " + (shState.priv === "private" ? "private" : "public") + (shState.tpl === "cover" ? " cover" : "");
      var mask = el.querySelector(".sc-mask-tag");
      if (mask) mask.classList.toggle("show", shState.priv === "public");
    });
    shRenderScan();
  }

  /* 隐私扫描 */
  function shScanText() {
    var c = shState.copyDraft || {}, e = shState.edits || {};
    return [e.title, e.highlight, e.quote, e.nick, c.title, c.body, c.tags].join("\n");
  }
  function shFindHits(text) {
    var hits = [];
    SH_SENS.forEach(function (s) {
      var m = String(text || "").match(s.re);
      if (m) m.forEach(function (x) { hits.push({ label: s.label, value: x }); });
    });
    return hits;
  }
  function shMaskString(s) {
    SH_SENS.forEach(function (rule) { s = String(s || "").replace(rule.re, "██"); });
    return s;
  }
  function shRenderScan() {
    var list = $("shScanList"), cnt = $("shScanCount"), btn = $("shMaskBtn");
    if (!list || !cnt || !btn) return;
    if (shState.priv === "private") {
      cnt.textContent = "";
      btn.disabled = true;
      btn.textContent = "完全私密：无需公开扫描";
      list.innerHTML = '<li class="ok">完全私密：不自动公开、不自动发送，请自行保存</li><li class="ok">完整任务与复盘只出现在你导出的私密版卡片里（请自行保管）</li>';
      return;
    }
    if (shState.priv === "buddy") {
      cnt.textContent = "";
      btn.disabled = true;
      btn.textContent = "仅搭子：不扫描文本";
      list.innerHTML = '<li class="ok">仅搭子可见：只是提示标签，不限制图片转发</li><li class="ok">卡片不展示任务明细；请自行确认内容</li>';
      return;
    }
    var hits = shFindHits(shScanText());
    btn.disabled = hits.length === 0;
    btn.textContent = hits.length ? "一键打码命中内容（" + hits.length + "）" : "未发现强敏感信息";
    if (hits.length) {
      var uniq = {};
      hits.forEach(function (h) { uniq[h.label] = h.value; });
      cnt.textContent = "发现 " + hits.length + " 处";
      list.innerHTML = Object.keys(uniq).map(function (k) { return '<li class="hit">⚠ 疑似' + shEsc(k) + "：" + shEsc(uniq[k]) + "</li>"; }).join("") +
        '<li class="warn">发布前再人工检查：背景校牌、快递单、宿舍门牌、教室号</li>';
    } else {
      cnt.textContent = "";
      list.innerHTML = '<li class="ok">已默认匿名署名；已扫描文字里的手机号 / QQ / 微信 / 学号 / 身份证 / 门牌 / 校名 / 定位词</li>' +
        '<li class="ok">分享图不含地理位置信息</li>' +
        '<li class="warn">请发布前再人工检查：照片或背景里的校牌、快递单、宿舍门牌、教室号</li>';
    }
  }
  function shMaskSensitive() {
    var keyMap = { title: "shTitleInput", highlight: "shHlInput", quote: "shQuoteInput", nick: "shNickInput" };
    var changed = 0;
    Object.keys(keyMap).forEach(function (k) {
      var v = (shState.edits || {})[k] || "";
      if (!v) return;
      var nv = shMaskString(v);
      if (nv !== v) {
        shState.edits[k] = nv;
        changed += 1;
        if ($(keyMap[k])) $(keyMap[k]).value = nv;
      }
    });
    ["title", "body", "tags"].forEach(function (k) {
      var v = (shState.copyDraft || {})[k] || "";
      if (!v) return;
      var nv = shMaskString(v);
      if (nv !== v) { shState.copyDraft[k] = nv; changed += 1; }
    });
    shRenderCards();
    shRenderCopy();
    shSaveDraft();
    toast(changed ? "已把命中内容替换为 ██，可以继续手动修改" : "没有需要打码的内容", "ok");
  }

  /* 文案生成 */
  function shMakeCopies() {
    var d = shGetBase();
    var kind = d.kind;
    var tag = SH_TAGS[shState.tag] || SH_TAGS.daily;
    var doneTitles = (kind === "week" ? shReal.week.doneTitles : kind === "month" ? shReal.month.doneTitles : shReal.today.doneTitles).map(function (x) { return x.replace(/[「」]/g, ""); });
    var doneCount = kind === "week" ? shReal.week.weekDone : kind === "month" ? shReal.month.totalDone : shReal.today.todayDone;
    var quote = d.quote;
    var tags = (kind === "week" ? ["#手账周报", "#普通但开心", "#记录生活", "#慢慢来"] : kind === "month" ? ["#月度总结", "#手账月报", "#情绪记录", "#慢慢来"] : tag.tags).join(" ");
    var baseLine;
    if (kind === "month") {
      baseLine = doneCount > 0 ? ("这个月完成了 " + doneCount + " 件小事，记录了 " + shReal.month.activeDays + " 天" + (doneTitles.length ? "，最想记下的是「" + doneTitles[0] + "」" : "") + "。") : "这个月没完成什么，但手账还在，回来接着写就行。";
    } else if (kind === "week") {
      baseLine = doneCount > 0 ? "这周完成了 " + doneCount + " 件小事" + (doneTitles.length ? "，最想记下的是「" + doneTitles[0] + "」" : "") + "。" : "这周没完成什么，但手账还在，回来接着写就行。";
    } else {
      baseLine = doneCount > 0 ? "今天完成了 " + doneCount + " 件小事" + (doneTitles.length ? "，最想记下的是「" + doneTitles[0] + "」" : "") + "。" : "今天还没完成什么，但先坐下来写了几句。";
    }
    var A = [
      { t: kind === "month" ? "这个月，慢慢来" : kind === "week" ? "普通但开心的一周" : "普通的一天，也值得记一下", b: baseLine + "\n" + quote + "\n不跟别人比，先和昨天的自己比一点点。", tags: tags },
      { t: kind === "month" ? "不卷的一个月：先照顾好自己" : "拖延症晚期，但我今天还是做了一点", b: "不想开始的时候，就先做最小的一步。\n" + baseLine + "\n" + quote + "\n能坐下来就不错了。", tags: tags },
      { t: kind === "month" ? "这个月的小事，随手记一笔" : kind === "week" ? "这周的小事，随手记一笔" : "今天的小事，随手记一笔", b: baseLine + "\n" + quote + "\n日子很普通，但我在认真过。", tags: tags }
    ];
    var B = [
      { t: doneCount > 0 ? "只完成了一点点，也算数" : "断更了几天，回来接着写", b: "没做什么大事，也没有很努力。\n" + baseLine + "\n" + quote + "\n慢慢来，比较快。", tags: tags },
      { t: "不卷的一页：先照顾好自己", b: "今天没有很厉害，但也没有放弃。\n" + baseLine + "\n" + quote + "\n先这样，明天再说。", tags: tags },
      { t: "记录一下今天的心情", b: quote + "\n" + baseLine + "\n不用发得多精致，真实就好。", tags: tags }
    ];
    return shState.copyBatch % 2 === 0 ? A : B;
  }
  function shCopyTextOf(c) {
    var use = (shState.copyDraft && (shState.copyDraft.title || shState.copyDraft.body)) ? shState.copyDraft : c;
    return (use.title || c.t) + "\n\n" + (use.body || c.b) + "\n" + (use.tags || c.tags);
  }
  function shRenderCopy() {
    var arr = shMakeCopies();
    var wrap = $("shCopyList");
    if (!wrap) return;
    if (shState.selectedCopy >= arr.length) shState.selectedCopy = 0;
    wrap.innerHTML = "";
    arr.forEach(function (c, i) {
      var picked = i === shState.selectedCopy;
      var div = document.createElement("div");
      div.className = "sh-copy-card" + (picked ? " picked" : "");
      div.innerHTML = '<div class="c-head"><span class="c-no">' + (i + 1) + '</span><span class="c-title">' + shEsc(c.t) + '</span>' +
        '<button type="button" class="c-pick" data-pick="' + i + '">' + (picked ? "已选用" : "选用") + '</button>' +
        '<button type="button" class="c-copy" data-ci="' + i + '">复制</button></div>' +
        '<div class="c-body">' + shEsc((picked && shState.copyDraft.body) ? shState.copyDraft.body : c.b).replace(/\n/g, "<br>") + '</div>' +
        '<div class="c-tags">' + shEsc((picked && shState.copyDraft.tags) ? shState.copyDraft.tags : c.tags) + '</div>' +
        '<div class="sh-copy-edit"><textarea data-ce="title" rows="1" aria-label="文案标题">' + shEsc(picked && shState.copyDraft.title ? shState.copyDraft.title : c.t) + '</textarea>' +
        '<textarea data-ce="body" rows="3" aria-label="文案正文">' + shEsc(picked && shState.copyDraft.body ? shState.copyDraft.body : c.b) + '</textarea>' +
        '<textarea data-ce="tags" rows="1" aria-label="话题标签">' + shEsc(picked && shState.copyDraft.tags ? shState.copyDraft.tags : c.tags) + '</textarea></div>';
      wrap.appendChild(div);
    });
    Array.prototype.forEach.call(wrap.querySelectorAll("[data-pick]"), function (btn) {
      btn.addEventListener("click", function () {
        var i = Number(btn.dataset.pick);
        var arr2 = shMakeCopies();
        shState.selectedCopy = i;
        shState.copyDraft = { title: arr2[i].t, body: arr2[i].b, tags: arr2[i].tags };
        shRenderCopy();
        shRenderScan();
        shSaveDraft();
        toast("已选用第 " + (i + 1) + " 条，可在下面直接改", "ok");
      });
    });
    Array.prototype.forEach.call(wrap.querySelectorAll(".c-copy"), function (btn) {
      btn.addEventListener("click", function () {
        var arr2 = shMakeCopies();
        var c = arr2[Number(btn.dataset.ci)] || arr2[shState.selectedCopy] || arr2[0];
        copyText(shCopyTextOf(c), "已复制标题+正文+话题");
      });
    });
    Array.prototype.forEach.call(wrap.querySelectorAll(".sh-copy-edit textarea"), function (ta) {
      ta.addEventListener("input", function () {
        shState.copyDraft[ta.dataset.ce] = ta.value;
        shSaveDraft();
        shRenderScan();
        shRenderRealCheck();
      });
    });
    if (shState.selectedCopy < arr.length && !shState.copyDraft.body && !shState.copyDraft.title && !shState.copyDraft.tags) {
      var c0 = arr[shState.selectedCopy];
      shState.copyDraft = { title: c0.t, body: c0.b, tags: c0.tags };
    }
    shRenderRealCheck();
  }
  function shRenderRealCheck() {
    var box = $("shRcGrid");
    if (!box) return;
    var arr = shMakeCopies();
    var c = (shState.copyDraft && (shState.copyDraft.title || shState.copyDraft.body)) ? shState.copyDraft : (arr[shState.selectedCopy] || arr[0]);
    var title = c.title || "", tags = c.tags || "";
    var tlen = Array.from(title).length;
    var emoji = (title.match(/\p{Emoji}/gu) || []).length;
    var tagN = (tags.match(/#/g) || []).length;
    var bad = /必买|最全|第一|国家级|全网最低|保姆级|闭眼入/i.test(title + tags);
    var hlen = Array.from(shGetBase().hook || "").length;
    var items = [
      { ok: tlen > 0 && tlen <= 20, t: "标题 " + tlen + " 字" + (tlen > 20 ? "，建议压到 20 字内" : "，前 10 字放场景或数字") },
      { ok: emoji <= 2, t: "标题 emoji " + emoji + " 个，1–2 个就够" },
      { ok: tagN >= 3 && tagN <= 6, t: "话题 " + tagN + " 个，3–6 个更像随手发" },
      { ok: !bad, t: bad ? "含硬广/极限词，不像日常记录" : "没有硬广或极限词" },
      { ok: hlen <= 14, t: "封面大字 " + hlen + " 字，8–12 字缩略图更清楚" }
    ];
    box.innerHTML = items.map(function (it) {
      return '<div class="rc-item ' + (it.ok ? "ok" : "warn") + '"><span class="ic">' + (it.ok ? "✓" : "!") + '</span><span>' + shEsc(it.t) + '</span></div>';
    }).join("");
  }

  /* 表单同步 / 渲染全部 */
  function syncShareExportLabels() {
    var longOn = shState.longImage === true;
    if ($("shDownloadLink")) $("shDownloadLink").textContent = longOn ? "下载 PNG（1080×2160）" : "下载 PNG（1080×1440）";
    if ($("shSaveHint")) $("shSaveHint").textContent = longOn ? "保存为 1080×2160 长图（含第二页清单）；也可以把文案寄给搭子。不强制公开，也没有排行榜。" : "保存为 1080×1440 高清图（或勾选长图 1080×2160）；也可以把文案寄给搭子。不强制公开，也没有排行榜。";
  }
  function shSyncInputs() {
    if (!$("shareModal")) return;
    var ed = shState.edits || {};
    $("shTitleInput").value = ed.title || "";
    $("shHlInput").value = ed.highlight || "";
    $("shQuoteInput").value = ed.quote || "";
    $("shNickInput").value = ed.nick || "";
    $("shAnonRow").classList.toggle("on", !!shState.anon);
    $("shAnonRow").setAttribute("aria-checked", shState.anon ? "true" : "false");
    $("shNickField").hidden = !!shState.anon;
    $("shHlLabel").textContent = shState.kind === "week" ? "本周最想保留的一页" : "今天完成的一件小事";
    $("shMoodInput").value = shState.mood || "";
    if ($("shLongOn")) $("shLongOn").checked = shState.longImage === true;
    if ($("shWmOn")) $("shWmOn").checked = shState.wm !== false;
    syncShareExportLabels();
    if (shState.posted) {
      $("shPostedState").hidden = false;
      $("shPostedState").textContent = "✓ 已标记发布（不抓取点赞数，只记录你发过）";
    } else {
      $("shPostedState").hidden = true;
    }
    Array.prototype.forEach.call(document.querySelectorAll(".sh-type"), function (btn) {
      btn.classList.toggle("on", btn.dataset.kind === shState.kind);
    });
    $("shTagWrap").hidden = shState.kind !== "today";
    Array.prototype.forEach.call(document.querySelectorAll("#shTplSeg button"), function (btn) {
      btn.classList.toggle("on", btn.dataset.tpl === shState.tpl);
    });
    Array.prototype.forEach.call(document.querySelectorAll("#shPrivList .sh-priv-opt"), function (btn) {
      btn.classList.toggle("on", btn.dataset.priv === shState.priv);
    });
    shRenderTagChips();
    shRenderBuddyList();
  }
  function shRenderTagChips() {
    var wrap = $("shTagChips");
    if (!wrap) return;
    wrap.innerHTML = "";
    Object.keys(SH_TAGS).forEach(function (k) {
      var b = document.createElement("button");
      b.type = "button";
      b.className = "sh-chip" + (shState.tag === k ? " on" : "");
      b.textContent = SH_TAGS[k].label;
      b.addEventListener("click", function () {
        shState.tag = k;
        shState.copyBatch = 0;
        shState.selectedCopy = 0;
        shState.copyDraft = { title: "", body: "", tags: "" };
        shRenderTagChips();
        shRenderCopy();
        shRenderCards();
        shSaveDraft();
      });
      wrap.appendChild(b);
    });
  }
  function shRenderBuddyList() {
    var box = $("shBuddyList");
    if (!box) return;
    box.innerHTML = "";
    if (!shBuddyItems.length) {
      box.appendChild(el("span", "sh-buddy-empty", "还没有搭子。可以先保存图片，想发的时候再加搭子。"));
      if ($("shSendBuddy")) $("shSendBuddy").hidden = true;
      return;
    }
    if ($("shSendBuddy")) $("shSendBuddy").hidden = false;
    shBuddyItems.forEach(function (b) {
      var btn = document.createElement("button");
      btn.type = "button";
      btn.className = "sh-buddy" + (shState.buddy === b.name ? " on" : "");
      btn.innerHTML = '<span class="av">' + shEsc((b.name || "?").slice(0, 1).toUpperCase()) + '</span><span>' + shEsc(b.name) + '</span>';
      btn.addEventListener("click", function () {
        shState.buddy = b.name;
        shRenderBuddyList();
        shSaveDraft();
      });
      box.appendChild(btn);
    });
  }
  function shRenderAll() {
    if (!$("shareModal")) return;
    shSyncInputs();
    shRenderCards();
    shRenderCopy();
    shGoStep(shState.step || 1);
    shRenderBuddyList();
    if ($("shExportWrap")) $("shExportWrap").hidden = true;
    if ($("shEmptyNote")) $("shEmptyNote").hidden = !(shEmpty() && shState.step === 4);
  }
  function shGoStep(n) {
    n = Math.max(1, Math.min(4, Number(n) || 1));
    shState.step = n;
    shSaveDraft();
    Array.prototype.forEach.call(document.querySelectorAll(".sh-step"), function (s) {
      var v = Number(s.dataset.sstep);
      s.classList.toggle("on", v === n);
      s.classList.toggle("done", v < n);
    });
    Array.prototype.forEach.call(document.querySelectorAll(".sh-panel"), function (p) {
      p.classList.toggle("on", Number(p.dataset.spanel) === n);
    });
    if ($("shPrev")) $("shPrev").style.visibility = n === 1 ? "hidden" : "visible";
    if ($("shNext")) $("shNext").textContent = n === 4 ? "保存图片" : (n === 3 ? "下一步：去分享" : "下一步");
    if ($("shEmptyNote")) $("shEmptyNote").hidden = !(shEmpty() && n === 4);
    var modal = document.querySelector(".sh-modal");
    if (modal) modal.scrollTop = 0;
  }

  /* ---------- 导出前确认 / 下载 / ZIP 工具 ---------- */
  var ecCallback = null;
  function openExportConfirm(opts, onConfirm) {
    if (!$("exportConfirm")) { if (typeof onConfirm === "function") onConfirm(); return; }
    ecCallback = onConfirm;
    $("ecTitle").textContent = opts.title || "导出前，再确认一次";
    $("ecLead").textContent = opts.lead || "";
    var list = $("ecList");
    list.innerHTML = "";
    (opts.items || []).forEach(function (text) {
      var li = document.createElement("li");
      li.textContent = text;
      list.appendChild(li);
    });
    var riskBox = $("ecRisk");
    riskBox.innerHTML = "";
    var risks = opts.risks || [];
    riskBox.hidden = !risks.length;
    if (risks.length) {
      var h = document.createElement("b");
      h.textContent = opts.riskTitle || "先看看这些提醒";
      riskBox.appendChild(h);
      var ul = document.createElement("ul");
      risks.forEach(function (text) {
        var li = document.createElement("li");
        li.textContent = text;
        ul.appendChild(li);
      });
      riskBox.appendChild(ul);
    }
    $("ecAgree").checked = false;
    $("ecGo").disabled = true;
    $("ecAgreeText").textContent = opts.agreeText || "我已看过要导出的内容，确认里面没有不想让别人看到的信息";
    $("ecGo").textContent = opts.goText || "确认导出";
    $("ecErr").hidden = true;
    $("exportConfirm").classList.add("show");
  }
  function closeExportConfirm() {
    if ($("exportConfirm")) $("exportConfirm").classList.remove("show");
    ecCallback = null;
  }
  if ($("ecAgree")) $("ecAgree").addEventListener("change", function () { if ($("ecGo")) $("ecGo").disabled = !this.checked; });
  if ($("ecGo")) {
    $("ecGo").addEventListener("click", function () {
      if (!$("ecAgree").checked) return;
      var cb = ecCallback;
      closeExportConfirm();
      if (typeof cb === "function") cb();
    });
  }
  if ($("ecClose")) $("ecClose").addEventListener("click", closeExportConfirm);
  if ($("ecCancel")) $("ecCancel").addEventListener("click", closeExportConfirm);
  if ($("exportConfirm")) $("exportConfirm").addEventListener("click", function (event) { if (event.target === this) closeExportConfirm(); });
  document.addEventListener("keydown", function (event) {
    if (event.key === "Escape" && $("exportConfirm") && $("exportConfirm").classList.contains("show")) closeExportConfirm();
  });

  function triggerDownload(name, href) {
    var a = document.createElement("a");
    a.download = name;
    a.href = href;
    a.style.display = "none";
    document.body.appendChild(a);
    a.click();
    a.remove();
  }
  function saveBlobFile(name, blob) {
    var U = window.URL || window.webkitURL;
    if (window.navigator && window.navigator.msSaveBlob) { window.navigator.msSaveBlob(blob, name); return; }
    if (!U || !U.createObjectURL) { toast("这个浏览器不支持直接下载，请换一个浏览器", "err"); return; }
    var url = U.createObjectURL(blob);
    triggerDownload(name, url);
    setTimeout(function () { try { U.revokeObjectURL(url); } catch (err) {} }, 5000);
  }
  function dataUrlToBytes(url) {
    var text = String(url || "");
    var at = text.indexOf(",");
    var bin = atob(at >= 0 ? text.slice(at + 1) : text);
    var out = new Uint8Array(bin.length);
    for (var i = 0; i < bin.length; i++) out[i] = bin.charCodeAt(i);
    return out;
  }
  var ZIP_CRC_TABLE = (function () {
    var table = [];
    for (var n = 0; n < 256; n++) {
      var c = n;
      for (var k = 0; k < 8; k++) c = (c & 1) ? (0xEDB88320 ^ (c >>> 1)) : (c >>> 1);
      table[n] = c >>> 0;
    }
    return table;
  })();
  function zipCrc32(bytes) {
    var c = 0xFFFFFFFF;
    for (var i = 0; i < bytes.length; i++) c = ZIP_CRC_TABLE[(c ^ bytes[i]) & 0xFF] ^ (c >>> 8);
    return (c ^ 0xFFFFFFFF) >>> 0;
  }
  function zipPush16(arr, n) { arr.push(n & 255, (n >>> 8) & 255); }
  function zipPush32(arr, n) { arr.push(n & 255, (n >>> 8) & 255, (n >>> 16) & 255, (n >>> 24) & 255); }
  function makeZipBlob(files) {
    var enc = new TextEncoder();
    var now = new Date();
    var dosTime = ((now.getHours() & 31) << 11) | ((now.getMinutes() & 63) << 5) | ((Math.floor(now.getSeconds() / 2)) & 31);
    var dosDate = (((now.getFullYear() - 1980) & 127) << 9) | (((now.getMonth() + 1) & 15) << 5) | (now.getDate() & 31);
    var parts = [], central = [], offset = 0;
    files.forEach(function (f) {
      var nameBytes = enc.encode(f.name);
      var data = f.data;
      var crc = zipCrc32(data);
      var lh = [];
      zipPush32(lh, 0x04034b50); zipPush16(lh, 20); zipPush16(lh, 0x0800); zipPush16(lh, 0); zipPush16(lh, dosTime); zipPush16(lh, dosDate);
      zipPush32(lh, crc); zipPush32(lh, data.length); zipPush32(lh, data.length); zipPush16(lh, nameBytes.length); zipPush16(lh, 0);
      parts.push(new Uint8Array(lh), nameBytes, data);
      var ch = [];
      zipPush32(ch, 0x02014b50); zipPush16(ch, 20); zipPush16(ch, 20); zipPush16(ch, 0x0800); zipPush16(ch, 0); zipPush16(ch, dosTime); zipPush16(ch, dosDate);
      zipPush32(ch, crc); zipPush32(ch, data.length); zipPush32(ch, data.length); zipPush16(ch, nameBytes.length);
      zipPush16(ch, 0); zipPush16(ch, 0); zipPush16(ch, 0); zipPush16(ch, 0); zipPush32(ch, 0); zipPush32(ch, offset);
      central.push(new Uint8Array(ch), nameBytes);
      offset += 30 + nameBytes.length + data.length;
    });
    var cdSize = 0;
    central.forEach(function (p) { cdSize += p.length; });
    var end = [];
    zipPush32(end, 0x06054b50); zipPush16(end, 0); zipPush16(end, 0); zipPush16(end, files.length); zipPush16(end, files.length);
    zipPush32(end, cdSize); zipPush32(end, offset); zipPush16(end, 0);
    return new Blob(parts.concat(central, [new Uint8Array(end)]), { type: "application/zip" });
  }
  function downloadZip(name, files) { saveBlobFile(name, makeZipBlob(files)); }
  function downloadTextFile(name, text) { saveBlobFile(name, new Blob(["\ufeff" + text], { type: "text/plain;charset=utf-8" })); }
  /* 导出 1080×1440 PNG */
  function shWrapText(ctx, text, x, y, maxW, lh, maxLines) {
    var chars = String(text || "").split(""), line = "", lines = [];
    for (var i = 0; i < chars.length; i++) {
      var test = line + chars[i];
      if (ctx.measureText(test).width > maxW && line) { lines.push(line); line = chars[i]; }
      else { line = test; }
    }
    if (line) lines.push(line);
    if (maxLines && lines.length > maxLines) {
      lines = lines.slice(0, maxLines);
      lines[maxLines - 1] = lines[maxLines - 1].slice(0, -1) + "…";
    }
    lines.forEach(function (l, idx) { ctx.fillText(l, x, y + idx * lh); });
    return y + lines.length * lh;
  }
  function shDrawExport() {
    var d = shGetBase();
    var tpl = shState.tpl, priv = shState.priv;
    if (priv === "public") {
      var hits = shFindHits(shScanText());
      if (hits.length) {
        d.title = shMaskString(d.title);
        d.hl = shMaskString(d.hl);
        d.quote = shMaskString(d.quote);
        d.wm = shMaskString(d.wm);
      }
    }
    var tall = shState.longImage === true;
    var W = 1080, H = tall ? 2160 : 1440;
    var baseH = 1440;
    var c = document.createElement("canvas");
    c.width = W; c.height = H;
    var x = c.getContext("2d");
    var SERIF = '"Noto Serif SC","Songti SC","STSong","SimSun",serif';
    var HAND = '"KaiTi","STKaiti","楷体",cursive';
    var SANS = '"Noto Sans SC","PingFang SC","Microsoft YaHei",sans-serif';
    x.fillStyle = "#faf3e3"; x.fillRect(0, 0, W, H);
    x.strokeStyle = "rgba(168,58,42,.05)"; x.lineWidth = 2;
    for (var yy = 70; yy < H; yy += 48) { x.beginPath(); x.moveTo(56, yy); x.lineTo(W - 56, yy); x.stroke(); }
    x.strokeStyle = "rgba(168,58,42,.28)"; x.lineWidth = 3;
    x.beginPath(); x.roundRect(44, 44, W - 88, baseH - 88, 28); x.stroke();
    x.save(); x.translate(W / 2, 58); x.rotate(-0.035); x.fillStyle = "rgba(211,154,60,.45)"; x.fillRect(-104, -20, 208, 40); x.restore();
    x.fillStyle = "#857660"; x.font = "700 26px " + SANS; x.textBaseline = "alphabetic"; x.fillText(d.date, 80, 128);
    x.font = "900 24px " + SANS;
    var tagW = x.measureText(d.tagLabel).width + 44;
    x.fillStyle = d.accent; x.beginPath(); x.roundRect(W - 80 - tagW, 100, tagW, 44, 22); x.fill();
    x.fillStyle = "#fff"; x.fillText(d.tagLabel, W - 80 - tagW + 22, 130);
    var cy = 196;
    if (tpl === "cover") {
      x.fillStyle = d.accent; x.beginPath(); x.roundRect(80, 210, W - 160, 760, 30); x.fill();
      x.fillStyle = "rgba(255,255,255,.85)"; x.font = "900 26px " + SANS; x.fillText(d.tagLabel + " · 任务手账", 128, 280);
      var hp = (d.hook || d.title).split("|");
      if ((shState.edits && shState.edits.title || "").trim()) {
        var edT = shState.edits.title.trim();
        hp = edT.indexOf("|") >= 0 ? edT.split("|") : edT.split(/\s+/);
      }
      hp = hp.filter(function (p) { return p; }).slice(0, 2);
      var hy = 392;
      hp.forEach(function (p, i) { x.fillStyle = i > 0 ? "#ffe3a3" : "#fff"; x.font = "900 80px " + SERIF; x.fillText(p, 128, hy); hy += 102; });
      x.fillStyle = "rgba(255,255,255,.92)"; x.font = "38px " + HAND; x.fillText(d.hand, 128, hy + 26);
      x.fillStyle = "rgba(255,255,255,.7)"; x.font = "700 24px " + SANS; x.fillText("记录普通日子", 128, 910);
    } else {
      x.fillStyle = "#8c2f22"; x.font = "900 58px " + SERIF; cy = shWrapText(x, d.title, 80, 210, W - 160, 74, 3);
      x.fillStyle = "#d39a3c"; x.font = "38px " + HAND; x.fillText(d.hand, 82, cy + 34); cy += 70;
      if (tpl === "highlight") {
        var boxY = cy + 10, boxH = 250;
        x.fillStyle = "#fdf6e6"; x.strokeStyle = "#ecdcb8"; x.lineWidth = 2;
        x.beginPath(); x.roundRect(80, boxY, W - 160, boxH, 24); x.fill(); x.stroke();
        x.fillStyle = "#a83a2a"; x.font = "900 24px " + SANS; x.fillText(d.kind === "week" ? "本周最想保留的一页" : d.kind === "month" ? "这个月最想留下的一页" : "今天完成的一件小事", 112, boxY + 48);
        x.fillStyle = "#2f2720"; x.font = "800 36px " + SERIF; shWrapText(x, d.hl, 112, boxY + 104, W - 224, 54, 3);
        x.fillStyle = "#d39a3c"; x.fillRect(80, boxY + boxH + 34, 6, 64);
        x.fillStyle = "#6f6250"; x.font = "30px " + SANS; shWrapText(x, d.quote, 104, boxY + boxH + 58, W - 220, 44, 2);
      } else if (tpl === "data") {
        var sw = (W - 160 - 2 * 20) / 3;
        d.stats.forEach(function (s, i) {
          var sx = 80 + i * (sw + 20);
          x.fillStyle = "#f6eeda"; x.beginPath(); x.roundRect(sx, cy + 10, sw, 150, 20); x.fill();
          x.fillStyle = "#8c2f22"; x.font = "900 58px " + SERIF; x.textAlign = "center"; x.fillText(s.v, sx + sw / 2, cy + 82);
          x.fillStyle = "#857660"; x.font = "700 24px " + SANS; x.fillText(s.k, sx + sw / 2, cy + 124);
          x.textAlign = "left";
        });
        var bw = W - 160, bx = 80, by = cy + 210, maxH = 150;
        d.bars.forEach(function (w, i) {
          var col = bw / Math.max(1, d.bars.length), bh = w.l === 0 ? 10 : 24 + w.l * 30;
          x.fillStyle = w.l === 0 ? "#efe7d4" : ["#f6d9c8", "#efb39a", "#e0815f", "#a83a2a"][w.l - 1];
          x.beginPath(); x.roundRect(bx + i * col + col / 2 - 22, by + maxH - bh, 44, bh, 8); x.fill();
          x.fillStyle = "#857660"; x.font = "700 22px " + SANS; x.textAlign = "center"; x.fillText(w.d, bx + i * col + col / 2, by + maxH + 30);
          x.textAlign = "left";
        });
        x.fillStyle = "#d39a3c"; x.fillRect(80, by + maxH + 64, 6, 60);
        x.fillStyle = "#6f6250"; x.font = "30px " + SANS; shWrapText(x, d.quote, 104, by + maxH + 88, W - 220, 44, 2);
      } else if (tpl === "plan") {
        var exC = examParse(examRaw);
        var planY = cy + 6;
        x.fillStyle = "#fdf6e6"; x.strokeStyle = "#ecdcb8"; x.lineWidth = 2;
        x.beginPath(); x.roundRect(80, planY, W - 160, 140, 20); x.fill(); x.stroke();
        if (exC) {
          var pleft = examDaysLeft(exC.date);
          x.fillStyle = "#a83a2a"; x.font = "900 26px " + SANS; x.fillText("考试倒计时", 112, planY + 48);
          x.fillStyle = "#8c2f22"; x.font = "900 46px " + SERIF;
          x.fillText(exC.name + " · " + (pleft > 0 ? ("还有 " + pleft + " 天") : (pleft === 0 ? "就是今天" : "已经考完啦")), 112, planY + 106);
        } else {
          x.fillStyle = "#a83a2a"; x.font = "900 32px " + SERIF; x.fillText("先每天碰一下，慢慢来", 112, planY + 84);
        }
        planY += 178;
        x.fillStyle = "#a83a2a"; x.font = "900 26px " + SANS; x.fillText(d.kind === "week" ? "这一周的小事" : "接下来要做的小事", 80, planY + 18);
        var todos = [];
        if (d.kind === "week") { shReal.week.doneTitles.slice(0, 5).forEach(function (t) { todos.push("✓ " + t.replace(/[「」]/g, "")); }); }
        else { shReal.today.openTitles.slice(0, 5).forEach(function (t) { todos.push("· " + t); }); }
        if (!todos.length) todos = ["今天还没有待办，写一件最小的事吧"];
        x.fillStyle = "#463a2c"; x.font = "32px " + SANS;
        todos.forEach(function (t, i) { shWrapText(x, t, 84, planY + 76 + i * 58, W - 180, 46, 1); });
        x.fillStyle = "#6f6250"; x.font = "30px " + SANS;
        shWrapText(x, d.quote, 80, planY + 100 + todos.length * 58, W - 160, 44, 2);
      } else {
        x.fillStyle = "#f6eeda"; x.beginPath(); x.roundRect(80, cy + 10, W - 160, 300, 24); x.fill();
        x.fillStyle = "#463a2c"; x.font = "30px " + SANS;
        var privDraw = d.kind === "month" ? (shReal.month.doneTitles.length ? shReal.month.doneTitles.map(function (x) { return x.replace(/[「」]/g, ""); }) : ["这个月还没有完成记录"]) : (shReal.today.openTitles.length ? shReal.today.openTitles : ["今天还没有待办，写一件最小的事吧"]);
        var lines = privDraw.slice(0, 4);
        x.fillText(d.kind === "month" ? "这个月完成的事（仅自己）" : "任务明细（仅自己）", 112, cy + 62);
        lines.forEach(function (t, i) { x.fillText("· " + t, 112, cy + 120 + i * 58); });
        x.fillStyle = "#6f6250"; x.font = "30px " + SANS; shWrapText(x, d.quote, 80, cy + 350, W - 160, 44, 2);
      }
    }
    x.strokeStyle = "#e2d5ba"; x.setLineDash([8, 8]); x.beginPath(); x.moveTo(80, baseH - 150); x.lineTo(W - 80, baseH - 150); x.stroke(); x.setLineDash([]);
    var wmText = shState.wm === false ? (shState.anon ? "普通的一天" : (((shState.edits || {}).nick || "").trim() || "普通的一天")) : d.wm;
    x.fillStyle = "#857660"; x.font = "700 26px " + SANS; x.fillText(wmText, 80, baseH - 96);
    x.save(); x.translate(W - 130, baseH - 104); x.rotate(-0.14); x.strokeStyle = "#a83a2a"; x.lineWidth = 4;
    x.beginPath(); x.roundRect(-44, -44, 88, 88, 14); x.stroke();
    x.fillStyle = "#a83a2a"; x.font = "900 34px " + SERIF; x.textAlign = "center"; x.fillText("手账", 0, 12); x.restore(); x.textAlign = "left";
    if (tall) {
      x.fillStyle = "#faf3e3"; x.fillRect(0, baseH, W, H - baseH);
      for (var yy2 = baseH + 40; yy2 < H; yy2 += 48) { x.strokeStyle = "rgba(168,58,42,.05)"; x.lineWidth = 2; x.beginPath(); x.moveTo(56, yy2); x.lineTo(W - 56, yy2); x.stroke(); }
      x.strokeStyle = "rgba(168,58,42,.28)"; x.lineWidth = 3; x.beginPath(); x.roundRect(44, baseH + 26, W - 88, H - baseH - 70, 28); x.stroke();
      x.fillStyle = "#8c2f22"; x.font = "900 48px " + SERIF; x.fillText(d.kind === "week" ? "这一周的清单" : d.kind === "month" ? "这个月的清单" : "这一页的清单", 84, baseH + 116);
      var ex2 = examParse(examRaw);
      x.fillStyle = "#857660"; x.font = "700 26px " + SANS;
      x.fillText((ex2 ? (ex2.name + " · 还有 " + Math.max(0, examDaysLeft(ex2.date)) + " 天") + " · " : "") + "不用和谁比，按自己的节奏来", 84, baseH + 162);
      var listLines = [];
      if (d.kind === "week") {
        shReal.week.doneTitles.slice(0, 8).forEach(function (t) { listLines.push("✓ " + t.replace(/[「」]/g, "")); });
      } else if (d.kind === "month") {
        shReal.month.doneTitles.slice(0, 8).forEach(function (t) { listLines.push("✓ " + t.replace(/[「」]/g, "")); });
      } else {
        shReal.today.doneTitles.slice(0, 6).forEach(function (t) { listLines.push("✓ " + t.replace(/[「」]/g, "")); });
        shReal.today.openTitles.slice(0, 4).forEach(function (t) { listLines.push("· " + t); });
      }
      if (!listLines.length) listLines = ["今天还没记，也没关系；先写一件最小的事就好。"];
      x.fillStyle = "#463a2c"; x.font = "32px " + SANS;
      listLines.slice(0, 9).forEach(function (t, i) { shWrapText(x, t, 92, baseH + 238 + i * 58, W - 190, 46, 1); });
      x.fillStyle = "#a83a2a"; x.font = "36px " + HAND; x.fillText("断更不清零 · 今天只完成一件也很好", 92, H - 168);
      x.fillStyle = "#857660"; x.font = "700 24px " + SANS; x.fillText("任务手账 · 反焦虑的轻手账", 92, H - 112);
    }
    return c.toDataURL("image/png");
  }
  // 导出前的隐私/内容体检：不只扫已打码文字，也扫会自动带入的任务标题与复盘句子
  function shAuditContent() {
    var d = shGetBase();
    var tpl = shState.tpl, priv = shState.priv;
    var parts = [d.title, d.hl, d.quote, shScanText()];
    if (!shState.anon) parts.push(((shState.edits || {}).nick || ""));
    if (shReal && (tpl === "plan" || tpl === "private")) {
      if (shState.kind === "week") parts = parts.concat(shReal.week.doneTitles || [], shReal.week.openTitles || []);
      else if (shState.kind === "month") parts = parts.concat(shReal.month.doneTitles || []);
      else parts = parts.concat(shReal.today.openTitles || [], shReal.today.doneTitles || []);
    }
    var hits = shFindHits(parts.join("\n"));
    var seen = {}, uniq = [];
    hits.forEach(function (h) { var k = h.label + "|" + h.value; if (!seen[k]) { seen[k] = true; uniq.push(h); } });
    return {
      hits: uniq,
      hasTasks: tpl === "private" || tpl === "plan",
      hasReview: !!(String(d.quote || "").trim()) || !!(String(d.hl || "").trim()),
      anon: !!shState.anon
    };
  }
  function shExportImage() {
    if (!shReal) return;
    var audit = shAuditContent();
    var kindLabel = shState.kind === "week" ? "本周周报" : (shState.kind === "month" ? "本月小结" : "今日 Plog");
    var tplLabel = { highlight: "亮点版", cover: "封面大字版", data: "数据版", plan: "备考版", private: "私密版" }[shState.tpl] || shState.tpl;
    var privLabel = shState.priv === "private" ? "私密版（仅自己看）" : (shState.priv === "buddy" ? "仅搭子提示标签（不限制转发）" : "公开版 · 匿名");
    var items = [
      "卡片：" + kindLabel + " · " + tplLabel + " · " + (shState.longImage ? "长图 1080×2160（含第二页清单）" : "1080×1440"),
      "可见性：" + privLabel,
      "署名：" + (shState.anon ? "匿名（普通的一天）" : "公开昵称：" + ((((shState.edits || {}).nick || "").trim()) || "未填，将用「普通的一天」")),
      "文字：" + (audit.hasTasks ? "含任务标题 / 清单" : "不含任务明细") + " · " + (audit.hasReview ? "含复盘句子 / 金句" : "不含复盘句子"),
      "边界：图片只保存在你的设备或你主动创建的临时链接里；不会自动公开，不显示账号 ID、不显示定位。"
    ];
    var risks = [];
    if (audit.priv === "public") risks.push("公开版图片保存后可被任何人转发、保存；请再看一眼文字和照片背景（系统不会自动识别照片内容）。");
    if (audit.priv === "buddy") risks.push("「仅搭子可见」只是卡片上的提示标签，不会限制图片转发，也不会自动发给搭子。");
    if (audit.priv === "private") risks.push("私密版会把完整任务 / 复盘写进图片；要发出去时建议换成公开版或亮点版。");
    if (audit.tpl === "plan") risks.push("备考版会带出任务清单标题（今日待办 / 本周完成 / 本月完成）。");
    if (audit.tpl === "private") risks.push("私密版模板包含任务明细，请确认没有不想露出的标题。");
    if (!audit.anon) risks.push("当前不是匿名署名，会带上你填的公开昵称。");
    if (audit.hits.length) {
      var labs = [];
      audit.hits.forEach(function (h) { if (labs.indexOf(h.label) < 0) labs.push(h.label); });
      risks.push("发现 " + audit.hits.length + " 处疑似敏感文字（" + labs.join("、") + "）：" + (audit.priv === "public" ? "公开版生成时会自动打码成 ██，仍建议先返回检查。" : "当前可见性不会自动打码，建议先返回第 2 步处理。"));
    }
    openExportConfirm({
      title: "导出分享图前，再确认一次",
      lead: "导出后的图片可以被保存、转发给任何人；图片本身不能撤回或过期，也不会自动公开到任何地方。先一起检查要带出去的内容：",
      items: items, risks: risks,
      agreeText: audit.hits.length ? "我已检查并确认这些内容可以导出（疑似敏感文字已处理或我接受风险）" : "我已看过上面的内容，确认不含不想公开的信息",
      goText: "确认并生成图片"
    }, doShExportImage);
  }
  function doShExportImage() {
    var btn = $("shSaveImg");
    if (!btn || !shReal) return;
    btn.disabled = true;
    var old = btn.textContent;
    btn.textContent = "正在绘制高清图…";
    var done = function () {
      try {
        var url = shDrawExport();
        $("shExportImg").src = url;
        $("shDownloadLink").href = url;
        $("shExportWrap").hidden = false;
        shResetLinkBox(); // 重新生成图片后，之前展示的链接不再对应当前图（旧链接仍可在下方列表撤回）
        loadShLinks();
        toast("已生成 " + (shState.longImage ? "1080×2160 长图" : "1080×1440 图片") + "，可长按保存", "ok");
      } catch (err) {
        toast("生成失败，请重试", "err");
      }
      btn.disabled = false;
      btn.textContent = old;
    };
    if (document.fonts && document.fonts.ready) {
      Promise.all([
        document.fonts.load('900 58px "Noto Serif SC"'),
        document.fonts.load('800 36px "Noto Serif SC"'),
        document.fonts.load('700 26px "Noto Sans SC"')
      ]).then(done).catch(done);
    } else {
      setTimeout(done, 60);
    }
  }

  /* ---------- 临时分享链接（有效期 1h/24h/7d，随时撤回） ---------- */
  var shLinkToken = "";
  function shHumanLeft(sec) {
    sec = Number(sec || 0);
    if (sec > 86400) return Math.max(1, Math.round(sec / 86400)) + " 天";
    if (sec >= 3600) return Math.max(1, Math.round(sec / 3600)) + " 小时";
    return Math.max(1, Math.round(sec / 60)) + " 分钟";
  }
  function shResetLinkBox() {
    shLinkToken = "";
    if ($("shLinkBox")) $("shLinkBox").hidden = true;
    if ($("shLinkUrl")) $("shLinkUrl").value = "";
    if ($("shLinkMeta")) $("shLinkMeta").textContent = "";
  }
  function shShowLink(link) {
    shLinkToken = link.token;
    var origin = (location.origin && location.origin !== "null") ? location.origin : "";
    if ($("shLinkUrl")) $("shLinkUrl").value = origin + link.url;
    if ($("shLinkMeta")) $("shLinkMeta").textContent = "到期时间：" + link.expiresLabel + "（约 " + shHumanLeft(link.expiresIn) + " 后自动失效）· 到期或撤回后不可再访问 · 已查看 " + (link.views || 0) + " 次";
    if ($("shLinkBox")) $("shLinkBox").hidden = false;
  }
  function renderShLinks(items) {
    var box = $("shLinkList");
    if (!box) return;
    box.innerHTML = "";
    if (!items || !items.length) return;
    var head = document.createElement("div");
    head.className = "hint";
    head.textContent = "我的临时链接（到期自动失效；不想继续可随时撤回）";
    box.appendChild(head);
    items.forEach(function (item) {
      var row = document.createElement("div");
      row.className = "sh-link-item";
      var meta = document.createElement("span");
      meta.className = "sl-meta";
      meta.textContent = "到期 " + item.expiresLabel + "（约 " + shHumanLeft(item.expiresIn) + " 后）· 已看 " + (item.views || 0) + " 次";
      row.appendChild(meta);
      var cp = document.createElement("button");
      cp.type = "button"; cp.textContent = "复制";
      cp.addEventListener("click", function () {
        var origin = (location.origin && location.origin !== "null") ? location.origin : "";
        copyText(origin + item.url, "临时链接已复制（到期自动失效）");
      });
      var rv = document.createElement("button");
      rv.type = "button"; rv.textContent = "撤回";
      rv.addEventListener("click", function () { shRevokeLink(item.token); });
      row.appendChild(cp); row.appendChild(rv);
      box.appendChild(row);
    });
  }
  function loadShLinks() {
    if (!window.TJ_MULTI) return;
    api("/api/share-image/list").then(function (data) { renderShLinks(data.items || []); }).catch(function () {});
  }
  function shRevokeLink(token) {
    api("/api/share-image/revoke?token=" + encodeURIComponent(token)).then(function () {
      if (shLinkToken === token) shResetLinkBox();
      loadShLinks();
      toast("链接已撤回，立即失效", "ok");
    }).catch(function (err) { toast("撤回失败：" + ((err && err.message) || "请重试"), "err"); });
  }
  function doShMakeLink(ttl) {
    var img = $("shExportImg");
    if (!img || !img.src || img.src.indexOf("data:image") !== 0) { toast("请先生成图片，再创建临时链接", "ok"); return; }
    var btn = $("shMakeLink");
    if (btn && btn.disabled) return;
    if (btn) { btn.disabled = true; btn.textContent = "正在上传…"; }
    var old = "生成临时链接";
    var blob;
    try { blob = new Blob([dataUrlToBytes(img.src)], { type: "image/png" }); } catch (err) { if (btn) { btn.disabled = false; btn.textContent = old; } toast("图片读取失败，请重新生成图片", "err"); return; }
    fetch("/api/share-image?ttl=" + encodeURIComponent(ttl), {
      method: "POST",
      headers: { "X-CSRF": csrfToken(), "Content-Type": "image/png" },
      body: blob
    }).then(redirectIfUnauthorized).then(function (res) { return res.json(); }).then(function (data) {
      if (!data || !data.link) throw new Error((data && data.error) || "生成失败");
      shShowLink(data.link);
      loadShLinks();
      toast("临时链接已生成 · " + data.link.expiresLabel + " 自动失效", "ok");
    }).catch(function (err) {
      toast("没生成链接：" + ((err && err.message) || "网络不稳"), "err");
    }).then(function () {
      if (btn) { btn.disabled = false; btn.textContent = old; }
    });
  }
  function shMakeLink() {
    var img = $("shExportImg");
    if (!img || !img.src || img.src.indexOf("data:image") !== 0) { toast("先点「生成并保存高清图」，再创建临时链接", "ok"); return; }
    var ttl = ($("shTtl") && $("shTtl").value) || "86400";
    var ttlLabel = ttl === "3600" ? "1 小时" : (ttl === "604800" ? "7 天" : "24 小时");
    openExportConfirm({
      title: "生成临时分享链接前，再确认一次",
      lead: "这一步会把上面这张已确认的图片上传到服务器，生成一个任何人都能在有效期内打开的链接；到期自动失效，也能随时撤回。",
      items: [
        "有效期：" + ttlLabel + "后自动失效（到期后打开只看到“已过期”）",
        "能看到的人：任何拿到链接的人，在有效期内都可以查看、保存、转发这张图",
        "服务器保存：仅临时保存这张分享图片，到期清理/撤回即删除；不附带任务数据",
        "不是公开主页：不会出现在任何列表、搜索或发现页里"
      ],
      risks: [
        "链接在有效期内可能被转发给不在你预期里的人；请在到期前检查，不想继续可随时点「撤回这个链接」。",
        "如果图片里还有不想外传的内容，请先返回修改。"
      ],
      agreeText: "我确认上传这张图片，并接受它在有效期内可被持链接者查看",
      goText: "确认生成临时链接"
    }, function () { doShMakeLink(ttl); });
  }
  /* 事件绑定 */
  function shBind() {
    if (!$("shareModal")) return;
    $("shareCloseX").addEventListener("click", function () { $("shareModal").classList.remove("show"); });
    $("shareModal").addEventListener("click", function (event) { if (event.target === this) this.classList.remove("show"); });
    if ($("shareHelp")) $("shareHelp").addEventListener("click", function () { toast("流程：选卡片 → 改内容/模板/隐私 → 写文案 → 导出或发给搭子", "ok"); });
    Array.prototype.forEach.call(document.querySelectorAll(".sh-step"), function (s) {
      s.addEventListener("click", function () { shGoStep(Number(s.dataset.sstep)); });
    });
    $("shPrev").addEventListener("click", function () { if (shState.step > 1) shGoStep(shState.step - 1); });
    $("shNext").addEventListener("click", function () {
      if (shState.step < 4) shGoStep(shState.step + 1);
      else shExportImage();
    });
    Array.prototype.forEach.call(document.querySelectorAll(".sh-type"), function (btn) {
      btn.addEventListener("click", function () {
        shState.kind = btn.dataset.kind;
        shState.tpl = shState.tpl === "private" ? "highlight" : shState.tpl;
        if (shState.priv === "private" && shState.kind !== "today") shState.priv = "public";
        shState.copyBatch = 0;
        shState.selectedCopy = 0;
        shState.copyDraft = { title: "", body: "", tags: "" };
        shSyncInputs();
        shRenderCards();
        shRenderCopy();
        shSaveDraft();
      });
    });
    Array.prototype.forEach.call(document.querySelectorAll("#shTplSeg button"), function (btn) {
      btn.addEventListener("click", function () {
        shState.tpl = btn.dataset.tpl;
        if (shState.tpl === "private") shState.priv = "private";
        else if (shState.priv === "private") shState.priv = "public";
        shSyncInputs();
        shRenderCards();
        shSaveDraft();
      });
    });
    Array.prototype.forEach.call(document.querySelectorAll("#shPrivList .sh-priv-opt"), function (btn) {
      btn.addEventListener("click", function () {
        shState.priv = btn.dataset.priv;
        if (shState.priv === "private") shState.tpl = "private";
        else if (shState.tpl === "private") shState.tpl = "highlight";
        shSyncInputs();
        shRenderCards();
        shSaveDraft();
      });
    });
    $("shAnonRow").addEventListener("click", function () {
      shState.anon = !shState.anon;
      $("shAnonRow").classList.toggle("on", shState.anon);
      $("shAnonRow").setAttribute("aria-checked", shState.anon ? "true" : "false");
      $("shNickField").hidden = shState.anon;
      shRenderCards();
      shSaveDraft();
    });
    $("shAnonRow").addEventListener("keydown", function (event) {
      if (event.key === " " || event.key === "Enter") { event.preventDefault(); this.click(); }
    });
    [["shTitleInput", "title"], ["shHlInput", "highlight"], ["shQuoteInput", "quote"], ["shNickInput", "nick"]].forEach(function (pair) {
      $(pair[0]).addEventListener("input", function () {
        shState.edits[pair[1]] = this.value;
        shRenderCards();
        shSaveDraft();
      });
    });
    $("shQuickPick").addEventListener("click", function () {
      shState.kind = "today"; shState.tag = "daily"; shState.tpl = "highlight"; shState.priv = "public"; shState.anon = true;
      shState.copyBatch = 0; shState.selectedCopy = 0; shState.copyDraft = { title: "", body: "", tags: "" };
      shSyncInputs();
      shRenderCards();
      shRenderCopy();
      shSaveDraft();
      toast("已按推荐配好：亮点版 + 匿名公开", "ok");
    });
    $("shRegen").addEventListener("click", function () {
      shState.copyBatch = (shState.copyBatch + 1) % 2;
      shState.selectedCopy = 0;
      shState.copyDraft = { title: "", body: "", tags: "" };
      shRenderCopy();
      shSaveDraft();
      toast("已换一批说法，可继续改", "ok");
    });
    $("shCopyAll").addEventListener("click", function () {
      var arr = shMakeCopies();
      var c = arr[shState.selectedCopy] || arr[0];
      copyText(shCopyTextOf(c), "已复制标题+正文+话题");
    });
    $("shMaskBtn").addEventListener("click", shMaskSensitive);
    $("shSaveImg").addEventListener("click", shExportImage);
    if ($("shMakeLink")) $("shMakeLink").addEventListener("click", shMakeLink);
    if ($("shCopyLink")) $("shCopyLink").addEventListener("click", function () { if ($("shLinkUrl") && $("shLinkUrl").value) copyText($("shLinkUrl").value, "临时链接已复制（到期自动失效）"); });
    if ($("shRevokeLink")) $("shRevokeLink").addEventListener("click", function () { if (shLinkToken) shRevokeLink(shLinkToken); });
    if ($("shLongOn")) $("shLongOn").addEventListener("change", function () { shState.longImage = this.checked; shSaveDraft(); syncShareExportLabels(); if ($("shExportWrap")) $("shExportWrap").hidden = true; });
    if ($("shWmOn")) $("shWmOn").addEventListener("change", function () { shState.wm = this.checked; shSaveDraft(); if ($("shExportWrap")) $("shExportWrap").hidden = true; });
    if ($("shCopyPost")) $("shCopyPost").addEventListener("click", function () {
      var arr = shMakeCopies();
      var c = arr[shState.selectedCopy] || arr[0];
      copyText(shCopyTextOf(c), "文案已复制：保存图片后去小红书粘贴吧");
    });
    if ($("shShareLink")) {
      if (navigator.canShare && $("shExportImg")) {
        $("shShareLink").hidden = false;
        $("shShareLink").addEventListener("click", function () {
          var src = $("shExportImg").src;
          if (!src) return;
          try {
            var arr = src.split(","), mime = (arr[0].match(/:(.*?);/) || [])[1] || "image/png";
            var bin = atob(arr[1]), len = bin.length, buf = new Uint8Array(len);
            for (var i = 0; i < len; i++) buf[i] = bin.charCodeAt(i);
            var file = new File([buf], "分享手账.png", { type: mime });
            if (navigator.canShare({ files: [file] })) {
              navigator.share({ files: [file], title: "我的分享手账", text: "把普通日子做成了一张卡片" }).catch(function () {});
            } else {
              toast("这个浏览器不支持直接分享，点「下载 PNG」也可以", "ok");
            }
          } catch (err) { toast("分享失败，请下载图片后手动发送", "err"); }
        });
      }
    }
    $("shSendBuddy").addEventListener("click", function () {
      if (!shState.buddy) { toast("先选一位搭子，或先保存图片", "ok"); return; }
      var arr = shMakeCopies();
      var c = arr[shState.selectedCopy] || arr[0];
      var text = shCopyTextOf(c).slice(0, 380);
      text += "\n（分享手账卡片）";
      var buddy = shState.buddy;
      var hits = shFindHits(text);
      openExportConfirm({
        title: "寄给搭子前，再确认一次",
        lead: "这会把文案寄到「" + buddy + "」的信箱；图片不会随信寄出。寄出后对方可以看到，且不能撤回。",
        items: [
          "收件人：" + buddy,
          "内容：标题 + 正文 + 话题（约 " + text.length + " 字；图片不随信寄出）",
          "边界：只进入对方的信箱，不会公开；同一搭子每天一封",
          "如果也想发图片，需要你自己保存后另外发送"
        ],
        risks: hits.length ? ["文案里发现 " + hits.length + " 处疑似敏感内容（" + hits.map(function (x) { return x.label; }).join("、") + "），请确认或先返回第 2 步打码。"] : [],
        agreeText: "我确认这段文案可以寄给这位搭子",
        goText: "确认寄出文案"
      }, function () {
        api("/api/letter/send?to=" + encodeURIComponent(buddy) + "&style=&text=" + encodeURIComponent(text))
          .then(function () { toast("已把文案寄给 " + buddy + "，对方会在信箱看到（图片请另存后发送）", "ok"); })
          .catch(function (err) {
            var msg = err && err.message ? err.message : "发送失败";
            if (msg.indexOf("私密") >= 0) msg = "对方拉上了窗帘，暂时收不到信";
            toast(msg, "ok");
          });
      });
    });
    $("shMarkPosted").addEventListener("click", function () {
      shState.posted = true;
      shSaveDraft();
      $("shPostedState").hidden = false;
      $("shPostedState").textContent = "✓ 已标记发布（不抓取点赞数，只记录你发过）";
      toast("已记录，不抓取数据", "ok");
    });
    $("shSaveMood").addEventListener("click", function () {
      shState.mood = $("shMoodInput").value;
      shSaveDraft();
      $("shPostedState").hidden = false;
      $("shPostedState").textContent = shState.mood ? "✓ 已记下此刻心情：" + shState.mood : "✓ 已记下此刻心情";
      toast("心情已存到草稿", "ok");
    });
    $("shClearDraft").addEventListener("click", function () {
      if (!window.confirm("清空草稿（标题、文案、心情）？此操作不可撤销。")) return;
      try { localStorage.removeItem(SH_KEY); } catch (err) {}
      shState = {
        step: 1, kind: "today", tag: "daily", tpl: "highlight", priv: "public",
        anon: true, edits: { title: "", highlight: "", quote: "", nick: "" },
        copyBatch: 0, selectedCopy: 0, copyDraft: { title: "", body: "", tags: "" },
        mood: "", posted: false, buddy: "", wm: true, longImage: false, monthKey: ""
      };
      shSyncInputs();
      shRenderAll();
      toast("草稿已清空", "ok");
    });
    if ($("shEmptyCta")) {
      $("shEmptyCta").addEventListener("click", function () {
        $("shareModal").classList.remove("show");
        closeAllDrawers();
        if ($("title")) { $("title").focus(); window.scrollTo({ top: 0, behavior: "smooth" }); }
      });
    }
  }

  function openShareCard(kind, monthKey) {
    closeAllDrawers();
    if ($("moreMenu")) $("moreMenu").hidden = true;
    if (!$("shareModal")) return;
    var loaded = shLoadDraft();
    if (kind) {
      shState.kind = kind; shState.step = 1; shState.tag = "daily"; shState.tpl = "highlight"; shState.priv = "public"; shState.anon = true;
      shState.monthKey = kind === "month" ? (monthKey || shIso(new Date()).slice(0, 7)) : "";
      shState.edits = { title: "", highlight: "", quote: "", nick: "" };
      shState.copyBatch = 0; shState.selectedCopy = 0; shState.copyDraft = { title: "", body: "", tags: "" };
      shState.posted = false; shState.mood = "";
    } else if (!loaded) {
      shState.step = 1;
    }
    Promise.all([
      api("/api/tasks?today=" + localTodayISO()),
      api("/api/stats?today=" + localTodayISO()),
      api("/api/reviews"),
      api("/api/buddies").catch(function () { return { items: [] }; })
    ]).then(function (res) {
      shReal = shBuildReal(res[0].tasks || [], res[1], res[2].items || []);
      shBuddyItems = (res[3].items || []).filter(function (b) { return b.today >= 0; });
      shSyncInputs();
      shRenderAll();
      shResetLinkBox();
      loadShLinks();
      $("shareModal").classList.add("show");
    }).catch(function (err) { setStatus((err && err.message) || "打不开分享手账", "err"); });
  }
  shBind();
  if ($("openShareCard")) $("openShareCard").addEventListener("click", function () { openShareCard(); });
  if ($("railShare")) $("railShare").addEventListener("click", function () { openShareCard(); });


  /* ---------- 随手记 / 碎碎念（轻量情绪笔记，不会混进任务） ---------- */
  var memoItems = [];
  var memoMood = "";
  var memoDraftTimer = null;
  function setMemoState(text, cls) {
    var node = $("memoState");
    if (!node) return;
    node.textContent = text || "";
    node.className = "muted" + (cls ? " " + cls : "");
  }
  function renderMemoMoods() {
    if (!$("memoMoods")) return;
    Array.prototype.forEach.call($("memoMoods").querySelectorAll("button[data-mood]"), function (b) {
      var on = b.dataset.mood === memoMood;
      b.classList.toggle("on", on);
      b.setAttribute("aria-pressed", String(on));
    });
  }
  function renderMemos() {
    var box = $("memoList");
    if (!box) return;
    box.innerHTML = "";
    if ($("memoCount")) $("memoCount").textContent = memoItems.length ? ("共 " + memoItems.length + " 条 · 只保存在你自己的账号里") : "";
    if (!memoItems.length) {
      box.innerHTML = '<div class="memo-empty">还没有写下的小情绪或碎碎念。<br>不一定要有事才写，写一句“今天有点累”也可以。</div>';
      return;
    }
    memoItems.forEach(function (item) {
      var card = el("div", "memo-item");
      var meta = el("div", "memo-meta");
      if (item.mood) meta.appendChild(el("span", "memo-mood", item.mood));
      meta.appendChild(el("span", "", item.at || ""));
      card.appendChild(meta);
      card.appendChild(el("div", "memo-body", item.text || ""));
      var del = el("button", "memo-del", "×");
      del.type = "button";
      del.title = "删除这条随手记";
      del.setAttribute("aria-label", "删除这条随手记");
      del.addEventListener("click", function () { deleteMemo(item.id); });
      card.appendChild(del);
      box.appendChild(card);
    });
  }
  function loadMemos() {
    return api("/api/memos").then(function (data) {
      memoItems = data.items || [];
      renderMemos();
    }).catch(function (err) {
      setMemoState("暂时读不到以前的随手记：" + ((err && err.message) || "网络不稳"), "err");
    });
  }
  function deleteMemo(id) {
    if (!window.confirm("删除这条随手记？")) return;
    api("/api/memos/delete?id=" + encodeURIComponent(id)).then(function () {
      memoItems = memoItems.filter(function (x) { return x.id !== id; });
      renderMemos();
      setMemoState("已删除", "");
    }).catch(function (err) { setMemoState("没删掉：" + ((err && err.message) || "网络不稳"), "err"); });
  }
  function saveMemo() {
    var text = $("memoText").value.trim();
    if (!text) {
      setMemoState("先写一句此刻想说的话，哪怕只有几个字", "err");
      if ($("memoText")) $("memoText").focus();
      return;
    }
    if (isOffline()) {
      try { localStorage.setItem("tj_memo_draft", JSON.stringify({ text: $("memoText").value, mood: memoMood })); } catch (err) {}
      setMemoState("离线中 · 已存本机草稿，联网后再点「记下来」", "err");
      return;
    }
    var btn = $("memoSave");
    if (btn && btn.disabled) return;
    if (btn) btn.disabled = true;
    setMemoState("正在记下…", "");
    api("/api/memos?text=" + encodeURIComponent(text) + "&mood=" + encodeURIComponent(memoMood)).then(function (data) {
      if (btn) btn.disabled = false;
      if (data && data.item) memoItems.unshift(data.item);
      renderMemos();
      $("memoText").value = "";
      memoMood = "";
      renderMemoMoods();
      try { localStorage.removeItem("tj_memo_draft"); } catch (err) {}
      setMemoState("已记下 ✓ 只保存在你自己的账号里", "ok");
      return refresh();
    }).catch(function (err) {
      if (btn) btn.disabled = false;
      try { localStorage.setItem("tj_memo_draft", JSON.stringify({ text: $("memoText").value, mood: memoMood })); } catch (e) {}
      setMemoState("没记上：" + ((err && err.message) || "网络不稳") + " · 文字还在，可以再点一次", "err");
    });
  }
  function openMemoModal() {
    closeAllDrawers();
    if (typeof closeMoreMenu === "function") closeMoreMenu();
    if ($("moreMenu")) $("moreMenu").hidden = true;
    if (!$("memoModal")) return;
    memoMood = "";
    $("memoText").value = "";
    setMemoState("", "");
    try {
      var raw = localStorage.getItem("tj_memo_draft");
      if (raw) {
        var d = JSON.parse(raw);
        if (d && (d.text || d.mood)) {
          $("memoText").value = d.text || "";
          memoMood = d.mood || "";
          setMemoState("已恢复上次没记完的本机草稿", "ok");
        }
      }
    } catch (err) {}
    renderMemoMoods();
    renderMemos();
    $("memoModal").classList.add("show");
    loadMemos();
  }
  function closeMemoModal() { if ($("memoModal")) $("memoModal").classList.remove("show"); }
  ["menuMemo", "openMemo", "footMemo"].forEach(function (id) {
    if ($(id)) $(id).addEventListener("click", openMemoModal);
  });
  if ($("memoCloseX")) $("memoCloseX").addEventListener("click", closeMemoModal);
  if ($("memoModal")) $("memoModal").addEventListener("click", function (event) { if (event.target === this) closeMemoModal(); });
  if ($("memoSave")) $("memoSave").addEventListener("click", saveMemo);
  if ($("memoMoods")) {
    $("memoMoods").addEventListener("click", function (event) {
      var b = event.target.closest("button[data-mood]");
      if (!b) return;
      memoMood = memoMood === b.dataset.mood ? "" : b.dataset.mood;
      renderMemoMoods();
    });
  }
  if ($("memoText")) {
    $("memoText").addEventListener("input", function () {
      var v = this.value;
      clearTimeout(memoDraftTimer);
      memoDraftTimer = setTimeout(function () {
        try {
          if (v.trim() || memoMood) localStorage.setItem("tj_memo_draft", JSON.stringify({ text: v, mood: memoMood }));
          else localStorage.removeItem("tj_memo_draft");
        } catch (err) {}
      }, 250);
    });
  }
  document.addEventListener("keydown", function (event) {
    if (event.key === "Escape" && $("memoModal") && $("memoModal").classList.contains("show")) closeMemoModal();
  });
  /* ---------- 今日手账桌（在场 / 收工） ---------- */
  var deskData = null;
  var deskSelected = "";

  /* ---------- 桌角纸花 · 今日一页（不浇水、不枯萎、无货币） ---------- */
  var nookData = null;
  function plantInfo(ink) {
    var n = Math.max(0, Math.floor(Number(ink) || 0));
    var leaves, flowers, stage, note, next;
    flowers = Math.min(5, Math.floor(n / 25));
    if (n === 0) { leaves = 0; stage = "小种子"; note = "种子在土里，等你写下第一件小事。"; }
    else if (n < 3) { leaves = 1; stage = "嫩芽"; note = "冒出了一点小芽，不用急。"; }
    else if (n < 9) { leaves = 1 + Math.floor(n / 3); stage = "小苗"; note = "小苗站稳了，叶子会慢慢多起来。"; }
    else if (n < 25) { leaves = 1 + Math.floor(n / 3); stage = "长叶"; note = "叶子慢慢舒展开了。"; }
    else if (n < 50) { leaves = 6; stage = "初开"; note = "第一朵纸花开了。"; }
    else if (n < 100) { leaves = 6; stage = "开花"; note = "纸花又多了一朵。"; }
    else { leaves = 6; stage = "一小束"; note = "桌角慢慢开成一小束。"; }
    leaves = Math.max(0, Math.min(6, leaves));
    if (n < 3) next = { kind: "leaf", left: 3 - n, label: "第一片叶子" };
    else if (leaves < 6) next = { kind: "leaf", left: 3 * leaves - n, label: "下一片叶子" };
    else if (flowers < 5) next = { kind: "flower", left: 25 * (flowers + 1) - n, label: "下一朵纸花" };
    else next = { kind: "done", left: 0, label: "已经开成一小束" };
    return { ink: n, leaves: leaves, flowers: flowers, stage: stage, note: note, next: next };
  }
  function pfIcon(name, cls) {
    return '<svg class="pf-icon ' + (cls || "") + '" viewBox="0 0 100 100" aria-hidden="true"><use href="#' + name + '"></use></svg>';
  }
  function nookPlantSvg(info) {
    var n = info.ink;
    var parts = [];
    parts.push('<svg viewBox="0 0 240 212" xmlns="http://www.w3.org/2000/svg" aria-hidden="true">');
    parts.push('<ellipse cx="120" cy="187" rx="92" ry="12" fill="#E9D7CC" opacity=".55"/>');
    parts.push('<path d="M40 178 Q120 194 200 178" stroke="#DCC7BA" stroke-width="2" fill="none" stroke-linecap="round"/>');
    parts.push('<g class="plant-sway">');
    if (n === 0) {
      parts.push('<g opacity=".55"><use href="#pf-leaf-01" x="86" y="90" width="68" height="68"/></g>');
      parts.push('<ellipse cx="120" cy="166" rx="6" ry="4.5" fill="#B59A78"/>');
      parts.push('<circle cx="120" cy="166" r="9" fill="none" stroke="#D8BFA6" stroke-width="1.6" stroke-dasharray="3 4"/>');
    } else {
      var bigLeaves = info.leaves >= 4;
      var flowerStems = [];
      if (n >= 3) {
        var fsx = bigLeaves ? 105 : 111;
        var fsy = bigLeaves ? 157 : 152;
        flowerStems.push('<path d="M' + fsx + ' ' + fsy + ' C ' + (fsx - 11) + ' ' + (fsy - 8) + ' 88 128 82 104" stroke-width="2.2"/>');
        flowerStems.push('<path d="M82 104 C 76 92 72 80 70 72" stroke-width="1.9"/>');
        flowerStems.push('<path d="M82 104 C 73 100 63 96 55 92" stroke-width="1.9"/>');
        flowerStems.push('<path d="M82 104 C 81 100 80 95 79 91" stroke-width="1.9"/>');
      }
      if (info.flowers >= 4) flowerStems.push('<path d="M107 168 C 88 161 62 147 38 130" stroke-width="2.2"/>');
      if (info.flowers >= 5) flowerStems.push('<path d="M117 90 C 112 76 103 59 91 46" stroke-width="2.2"/>');
      if (info.flowers >= 3) flowerStems.push('<path d="M187 100 C 188 78 186 56 188 38" stroke-width="1.9"/>');
      if (flowerStems.length) parts.push('<g fill="none" stroke="#7E9064" stroke-linecap="round">' + flowerStems.join("") + '</g>');
      parts.push('<use href="#pf-leaf-01" x="' + (bigLeaves ? 48 : 64) + '" y="' + (bigLeaves ? 66 : 78) + '" width="' + (bigLeaves ? 112 : 92) + '" height="' + (bigLeaves ? 112 : 92) + '" opacity=".95"/>');
      if (info.leaves >= 2) parts.push('<use href="#pf-leaf-01" x="126" y="88" width="' + (info.leaves >= 5 ? 78 : 66) + '" height="' + (info.leaves >= 5 ? 78 : 66) + '" opacity=".9" transform="rotate(10 160 126)"/>');
      if (n >= 3) parts.push('<use href="#pf-flower-03" x="34" y="54" width="64" height="64"/>');
      if (n >= 9) parts.push('<use href="#pf-flower-02" x="148" y="38" width="76" height="76"/>');
      if (info.flowers >= 1) parts.push('<use href="#pf-flower-01" x="76" y="52" width="94" height="94"/>');
      if (info.flowers >= 2) parts.push('<use href="#pf-flower-04" x="130" y="86" width="76" height="76"/>');
      if (info.flowers >= 3) parts.push('<use href="#pf-flower-03" x="158" y="22" width="54" height="54" opacity=".9"/>');
      if (info.flowers >= 4) parts.push('<use href="#pf-flower-01" x="10" y="100" width="54" height="54" opacity=".95"/>');
      if (info.flowers >= 5) parts.push('<use href="#pf-flower-04" x="63" y="18" width="54" height="54" opacity=".88"/>');
    }
    parts.push('</g>');
    parts.push('<rect x="80" y="180" width="80" height="12" rx="4" fill="rgba(238,219,148,.82)" transform="rotate(-2 120 186)"/>');
    parts.push('<text x="120" y="190" text-anchor="middle" font-size="8.5" fill="#8a7d63" font-family="KaiTi,serif">慢慢长</text>');
    parts.push('</svg>');
    return parts.join("");
  }  function daypagesLoad() {
    try {
      var a = JSON.parse(localStorage.getItem("tj_daypages") || "[]");
      return Array.isArray(a) ? a.filter(function (d) { return typeof d === "string"; }) : [];
    } catch (err) { return []; }
  }
  function daypagesHas(d) { return daypagesLoad().indexOf(d) >= 0; }
  function daypagesAdd(d) {
    var a = daypagesLoad();
    if (a.indexOf(d) < 0) a.push(d);
    try { localStorage.setItem("tj_daypages", JSON.stringify(a.slice(-400))); } catch (err) {}
  }
  function nookPickTask(tasks, today) {
    var list = (tasks || []).filter(function (t) { return t && typeof t.title === "string"; });
    var openTasks = list.filter(function (t) { return !t.done && !t.repeat; });
    openTasks.sort(function (a, b) {
      var ad = a.due || "9999-99-99", bd = b.due || "9999-99-99";
      if (ad !== bd) return ad < bd ? -1 : 1;
      return (b.priority || 0) - (a.priority || 0);
    });
    if (openTasks.length) return openTasks[0];
    var doneToday = list.filter(function (t) { return t.done && t.doneAt === today; });
    if (doneToday.length) return doneToday[0];
    if (list.length) return list[0];
    return null;
  }
  function daypageHtml(today, stats, review, tasks) {
    var dt = dateFromISO(today);
    var dow = ["日", "一", "二", "三", "四", "五", "六"][dt.getDay()];
    var done = Number(stats.todayDone || 0);
    var text = ((review && review.text) || "").trim();
    var mood = (review && review.mood) || "";
    var task = nookPickTask(tasks, today);
    var title = task && task.title ? task.title : "今天写到这儿，也算一页";
    var tag = task && task.tags && task.tags.length ? task.tags[0] : "";
    var doneLine = done > 0 ? ("今天完成了 " + done + " 件小事") : "今天先留白，也是一页";
    var note = text ? ("“" + shEsc(text.slice(0, 80)) + (text.length > 80 ? "…" : "") + "”")
      : "今天还没写小记；不写也没关系，这一页也收得下。";
    var collected = daypagesHas(today);
    var chips = [];
    if (task && task.subTotal) {
      chips.push("子任务 " + task.subTotal);
      chips.push("完成 " + (task.subDone || 0));
    } else {
      chips.push("今日完成 " + done + " 件");
      chips.push("小记 " + ((review && (review.text || review.mood)) ? "已写" : "未写"));
    }
    var chipsHtml = chips.map(function (c) { return '<span class="tc-chip">' + shEsc(c) + '</span>'; }).join("");
    var checkHtml = task ? ('<span class="tc-check' + (task.done ? " on" : "") + '">' + (task.done ? "✓" : "") + '</span>') : "";
    var dateLabel = (dt.getMonth() + 1) + "月" + dt.getDate() + "日 周" + dow;
    return '<div class="task-card" aria-label="任务手账卡 · 今日一页">' +
      '<div class="tc-head">' +
        '<div class="tc-date" aria-label="' + dateLabel + '"><b>' + (dt.getMonth() + 1) + "." + String(dt.getDate()).padStart(2, "0") + '</b><span>周' + dow + '</span></div>' +
        '<div class="tc-main">' +
          '<div class="tc-title">' + shEsc(title) + '</div>' +
          '<div class="tc-meta">' +
            (mood ? '<span class="tc-mood" aria-label="今天的心情 ' + shEsc(mood) + '" title="今天的心情">' + shEsc(mood) + '</span>' : '') +
            (tag ? '<span class="tc-tag">' + shEsc(tag) + '</span>' : '') +
          '</div>' +
        '</div>' +
        pfIcon("pf-leaf-01", "tc-leaf") +
      '</div>' +
      '<div class="tc-line">' + doneLine + '</div>' +
      '<div class="tc-chips">' + chipsHtml + checkHtml + '</div>' +
      '<div class="tc-note">' + note + '</div>' +
      '<div class="tc-foot"><span>任务手账 · 慢慢来，比较快</span><span class="dp-seal' + (collected ? " on" : "") + '">' + (collected ? "已收下" : "今日一页") + '</span></div>' +
    '</div>';
  }  function renderNook() {
    if (!nookData) return;
    var today = localTodayISO();
    var stats = nookData.stats || {};
    var ink = Number(stats.plantInk != null ? stats.plantInk : (stats.done || 0)) || 0;
    var info = plantInfo(ink);
    if ($("plantArt")) {
      $("plantArt").innerHTML = nookPlantSvg(info);
      $("plantArt").setAttribute("aria-label", "桌角纸花：" + info.stage + "，" + info.leaves + " 片叶子，" + info.flowers + " 朵纸花");
    }
    if ($("plantStage")) $("plantStage").textContent = info.stage;
    if ($("plantNote")) $("plantNote").textContent = info.note;
    if ($("plantInkNum")) $("plantInkNum").textContent = String(info.ink);
    if ($("plantLeafNum")) $("plantLeafNum").textContent = String(info.leaves);
    if ($("plantFlowerNum")) $("plantFlowerNum").textContent = String(info.flowers);
    if ($("plantNext")) {
      var nextText;
      if (info.next.kind === "done") nextText = info.next.label + "，慢慢陪你写。";
      else if (info.next.kind === "flower") nextText = "再完成 " + info.next.left + " 件小事，开一朵纸花。";
      else nextText = "再完成 " + info.next.left + " 件小事，" + (info.next.label === "第一片叶子" ? "长出第一片叶子。" : "再长一片叶子。");
      $("plantNext").textContent = nextText;
    }
    var review = (nookData.reviews || []).filter(function (r) { return r.date === today; })[0] || null;
    if ($("dayCard")) $("dayCard").innerHTML = daypageHtml(today, stats, review, nookData.tasks || []);
    var has = daypagesHas(today);
    if ($("dayCollect")) {
      $("dayCollect").textContent = has ? "已收进日卡册 ✓" : "收下今日一页";
      $("dayCollect").disabled = has;
    }
    var pages = daypagesLoad().slice().sort().reverse();
    if ($("nookPageCount")) $("nookPageCount").textContent = "本机已收下 " + pages.length + " 页";
    if ($("nookPages")) {
      if (!pages.length) $("nookPages").innerHTML = '<span class="dp-empty">还没有收下的日卡；今天这一页就在上面，想留就收下。</span>';
      else $("nookPages").innerHTML = pages.slice(0, 8).map(function (d) {
        var dt = dateFromISO(d);
        return '<span class="dp-chip">' + (dt.getMonth() + 1) + "/" + dt.getDate() + (d === today ? " · 今天" : "") + '</span>';
      }).join("");
    }
  }
  function openNook() {
    closeAllDrawers();
    if ($("moreMenu")) $("moreMenu").hidden = true;
    Promise.all([
      api("/api/stats?today=" + localTodayISO()),
      api("/api/reviews"),
      api("/api/tasks?today=" + localTodayISO()).catch(function () { return { tasks: [] }; })
    ]).then(function (res) {
      nookData = { stats: res[0] || {}, reviews: (res[1] && res[1].items) || [], tasks: (res[2] && res[2].tasks) || [] };
      renderNook();
      $("nookModal").classList.add("show");
    }).catch(function (err) { setStatus((err && err.message) || "打不开桌角纸花，请稍后再试", "err"); });
  }
  function closeNook() { $("nookModal").classList.remove("show"); }
  function collectDayPage() {
    if (!nookData) return;
    var today = localTodayISO();
    if (daypagesHas(today)) { toast("今天的这一页已经收下啦", "ok"); return; }
    daypagesAdd(today);
    renderNook();
    toast("收下今日一页 · 这一天被好好记住了 🌿", "ok");
  }
  function nookShareDay() {
    $("nookModal").classList.remove("show");
    openShareCard("today");
  }
  if ($("menuNook")) $("menuNook").addEventListener("click", function () { if ($("moreMenu")) $("moreMenu").hidden = true; openNook(); });
  if ($("openNook")) $("openNook").addEventListener("click", openNook);
  if ($("railNook")) $("railNook").addEventListener("click", openNook);
  if ($("nookClose")) $("nookClose").addEventListener("click", closeNook);
  if ($("nookModal")) $("nookModal").addEventListener("click", function (event) { if (event.target === this) closeNook(); });
  if ($("dayCollect")) $("dayCollect").addEventListener("click", collectDayPage);
  if ($("dayShare")) $("dayShare").addEventListener("click", nookShareDay);

  /* ---------- 周计划卡：本周起三周，读真实任务；休息日提前标出 ---------- */
  var weekPlanData = null;
  function planShift(iso, days) {
    var d = dateFromISO(iso);
    d.setDate(d.getDate() + days);
    return isoDate(d);
  }
  function buildWeekPlan(tasks, stats, today) {
    var td = dateFromISO(today);
    var offset = (td.getDay() + 6) % 7;
    var monday = isoDate(new Date(td.getFullYear(), td.getMonth(), td.getDate() - offset));
    var leaveSet = leaveSetOf(stats);
    var weeks = [];
    var heads = ["周一", "周二", "周三", "周四", "周五", "周六", "周日"];
    for (var w = 0; w < 3; w++) {
      var days = [];
      for (var i = 0; i < 7; i++) {
        var iso = planShift(monday, w * 7 + i);
        var list = [];
        (tasks || []).forEach(function (t) {
          if (!t) return;
          if (t.repeat) { if (t.doneAt === iso) list.push(t); return; } // 周期任务不占固定日；只有当天完成的才落格
          if (t.due) { if (t.due === iso) list.push(t); return; }
          if (t.doneAt === iso) list.push(t);
        });
        list.sort(function (a, b) {
          if (!!a.done !== !!b.done) return a.done ? 1 : -1;
          return (b.priority || 0) - (a.priority || 0);
        });
        var chips = [];
        if (leaveSet[iso]) chips.push({ text: "休息日", done: false, rest: true });
        list.forEach(function (t) { chips.push({ text: t.title || "小事", done: !!t.done, rest: false, id: t.id }); });
        var more = Math.max(0, chips.length - 3);
        days.push({ iso: iso, dateLabel: iso.slice(5, 7).replace(/^0/, "") + "/" + iso.slice(8, 10), today: iso === today, rest: !!leaveSet[iso], chips: chips.slice(0, 3), more: more, empty: chips.length === 0 });
      }
      weeks.push({ start: days[0].iso, end: days[6].iso, days: days, label: w === 0 ? "本周" : (w === 1 ? "下周" : "再下周") });
    }
    var end = weeks[weeks.length - 1].end;
    return {
      weeks: weeks, heads: heads, monday: monday, end: end,
      rangeLabel: (monday.slice(5, 7).replace(/^0/, "") + "/" + monday.slice(8, 10)) + " – " +
        (end.slice(5, 7).replace(/^0/, "") + "/" + end.slice(8, 10)) + " · 本周起三周"
    };
  }
  function renderWeekPlan() {
    if (!weekPlanData) return;
    var d = weekPlanData, today = localTodayISO();
    if ($("weekPlanRange")) $("weekPlanRange").textContent = d.rangeLabel;
    var html = "";
    d.weeks.forEach(function (wk) {
      html += '<div class="wp-week">';
      html += '<div class="wp-row wp-headrow">' + d.heads.map(function (h) { return '<span>' + h + '</span>'; }).join("") + '</div>';
      html += '<div class="wp-row">';
      wk.days.forEach(function (day) {
        html += '<div class="wp-cell' + (day.today ? " today" : "") + (day.rest ? " rest" : "") + (day.iso < today ? " past" : "") + '">';
        html += '<span class="wp-date">' + day.dateLabel + (day.today ? " · 今天" : "") + '</span>';
        day.chips.forEach(function (c) {
          html += '<span class="wp-chip' + (c.done ? " done" : "") + (c.rest ? " rest" : "") + '" title="' + shEsc(c.text) + '">' + shEsc(c.text) + '</span>';
        });
        if (day.more > 0) html += '<span class="wp-more">+' + day.more + ' 件</span>';
        html += '</div>';
      });
      html += '</div></div>';
    });
    if ($("weekPlanTable")) $("weekPlanTable").innerHTML = html;
  }
  function openWeekPlan() {
    closeAllDrawers();
    if ($("moreMenu")) $("moreMenu").hidden = true;
    Promise.all([
      api("/api/tasks?today=" + localTodayISO()),
      api("/api/stats?today=" + localTodayISO())
    ]).then(function (res) {
      weekPlanData = buildWeekPlan((res[0] && res[0].tasks) || [], res[1] || {}, localTodayISO());
      renderWeekPlan();
      $("weekPlanModal").classList.add("show");
    }).catch(function (err) { setStatus((err && err.message) || "打不开周计划卡，请稍后再试", "err"); });
  }
  function closeWeekPlan() { $("weekPlanModal").classList.remove("show"); }
  if ($("openWeekPlan")) $("openWeekPlan").addEventListener("click", openWeekPlan);
  if ($("menuWeekPlan")) $("menuWeekPlan").addEventListener("click", function () { if ($("moreMenu")) $("moreMenu").hidden = true; openWeekPlan(); });
  if ($("weekPlanClose")) $("weekPlanClose").addEventListener("click", closeWeekPlan);
  if ($("weekPlanModal")) $("weekPlanModal").addEventListener("click", function (event) { if (event.target === this) closeWeekPlan(); });
  if ($("weeklyPlanBtn")) $("weeklyPlanBtn").addEventListener("click", function () { $("weeklyModal").classList.remove("show"); openWeekPlan(); });

  function openDesk() {
    closeAllDrawers();
    Promise.all([
      api("/api/buddies"),
      api("/api/prefs"),
      api("/api/stats?today=" + localTodayISO()).catch(function () { return null; })
    ]).then(function (results) {
      var prefs = results[1] || {};
      if (prefs.me) myAccountName = prefs.me;
      deskData = { buddies: results[0], prefs: prefs, stats: results[2] };
      renderDesk();
      renderDeskTogether();
      $("deskModal").classList.add("show");
    }).catch(function (err) { setStatus(err.message, "err"); });
  }

  function deskBuddyCard(item, dim) {
    var hidden = item.today < 0;
    var card = el("div", "desk-card" + (hidden ? " curtain" : (item.desk ? " active" : " idle")) + (dim ? " dim" : ""));
    card.dataset.name = item.name;
    var head = el("div", "dc-head");
    head.appendChild(el("span", "dc-avatar", (item.name || "?").slice(0, 1).toUpperCase()));
    head.appendChild(el("strong", "dc-name", item.name));
    card.appendChild(head);
    if (hidden) {
      card.appendChild(el("div", "dc-meta", "拉上了窗帘，今天只露出「来过」"));
      return card;
    }
    card.appendChild(el("div", "dc-meta", item.desk
      ? "正在这张桌子上写手账"
      : (item.today > 0 ? "今天已经收工了" : "今天还没动笔")));
    var chips = el("div", "dc-chips");
    if (item.desk) chips.appendChild(el("span", "dc-chip on", "在桌前"));
    chips.appendChild(el("span", "dc-chip", "今日 " + item.today + " 项"));
    chips.appendChild(el("span", "dc-chip", "今日印章 " + (item.stamps || 0)));
    card.appendChild(chips);
    if (!item.desk) return card;
    var actions = el("div", "dc-actions");
    var detail = el("button", "dc-btn", "搭档详情");
    detail.type = "button";
    detail.addEventListener("click", function (event) {
      event.stopPropagation();
      $("deskModal").classList.remove("show");
      openBuddyProfile(item);
    });
    actions.appendChild(detail);
    var stampBtn = el("button", "dc-btn", "盖个章");
    stampBtn.type = "button";
    stampBtn.addEventListener("click", function (event) {
      event.stopPropagation();
      deskSelected = item.name;
      renderDesk();
      var row = $("deskStampRow");
      row.classList.remove("flash");
      void row.offsetWidth;
      row.classList.add("flash");
    });
    actions.appendChild(stampBtn);
    card.appendChild(actions);
    card.addEventListener("click", function () {
      if (!item.desk) return;
      deskSelected = item.name;
      renderDesk();
    });
    return card;
  }

  function renderDesk() {
    if (!deskData) return;
    var buddies = deskData.buddies;
    var prefs = deskData.prefs || {};
    var stats = deskData.stats;
    var today = localTodayISO();
    var offToday = prefs.offdesk === today;
    var meName = prefs.me || myAccountName || "我";
    var todayDone = 0;
    if (stats && stats.days && stats.days.length) {
      var hit = stats.days.filter(function (d) { return d.date === today; })[0];
      todayDone = hit ? hit.count : 0;
    }
    var dt = new Date();
    var week = ["日", "一", "二", "三", "四", "五", "六"][dt.getDay()];
    $("deskDate").textContent = dt.getFullYear() + "年" + (dt.getMonth() + 1) + "月" + dt.getDate() + "日 周" + week +
      " · 手账桌仅展示今日在场状态";

    var atDesk = buddies.items.filter(function (item) { return item.desk; });
    var others = buddies.items.filter(function (item) { return !item.desk; });

    var dot = $("deskDot");
    dot.classList.toggle("on", !offToday);
    dot.classList.toggle("off", offToday);
    if (offToday) {
      $("deskPresenceText").textContent = "你今天已经收工了，点「回到桌前」可以继续写手账。";
    } else if (atDesk.length) {
      $("deskPresenceText").textContent = "你正在桌前写手账，" + atDesk.map(function (x) { return x.name; }).join("、") + " 也在桌上。";
    } else if (buddies.items.length) {
      $("deskPresenceText").textContent = "你正在桌前写手账，桌上还没有搭子。";
    } else {
      $("deskPresenceText").textContent = "你正在桌前写手账；加个搭子一起写更有劲。";
    }

    var surface = $("deskSurface");
    surface.innerHTML = "";
    var mine = el("div", "desk-card mine");
    var mhead = el("div", "dc-head");
    mhead.appendChild(el("span", "dc-avatar me", "我"));
    mhead.appendChild(el("strong", "dc-name", meName));
    mine.appendChild(mhead);
    mine.appendChild(el("div", "dc-meta", offToday ? "今天已收工，手账已保存" : "正在这张桌子上写手账"));
    var mchips = el("div", "dc-chips");
    mchips.appendChild(el("span", "dc-chip" + (offToday ? " off" : " on"), offToday ? "已收工" : "写作中"));
    mchips.appendChild(el("span", "dc-chip", "今日 " + todayDone + " 项"));
    mine.appendChild(mchips);
    surface.appendChild(mine);

    atDesk.forEach(function (item) { surface.appendChild(deskBuddyCard(item, false)); });
    others.forEach(function (item) { surface.appendChild(deskBuddyCard(item, true)); });
    if (!buddies.items.length) {
      surface.appendChild(el("div", "desk-empty", "桌上还没有搭子，点「邀请搭子」把你的账号发给朋友吧"));
    }

    if (atDesk.length) {
      var stillThere = atDesk.some(function (x) { return x.name === deskSelected; });
      if (!deskSelected || !stillThere) deskSelected = atDesk[0].name;
    } else {
      deskSelected = "";
    }
    Array.prototype.forEach.call(surface.querySelectorAll(".desk-card[data-name]"), function (node) {
      node.classList.toggle("selected", node.dataset.name === deskSelected);
    });

    var row = $("deskStampRow");
    row.innerHTML = "";
    row.appendChild(el("span", "desk-stamp-label", atDesk.length ? "给桌上的搭子盖章：" : "给桌上的搭子盖章："));
    if (!atDesk.length) {
      row.appendChild(el("span", "desk-stamp-hint", "等搭子也来桌前就能盖章"));
    } else {
      if (atDesk.length > 1) {
        row.appendChild(el("span", "desk-stamp-hint", "已选 " + deskSelected));
      }
      ["great", "fire", "hug"].forEach(function (kind) {
        var chip = el("button", "desk-stamp-chip", STAMP_TEXT[kind]);
        chip.type = "button";
        chip.title = "盖给 " + deskSelected;
        chip.addEventListener("click", function () { deskStamp(kind); });
        row.appendChild(chip);
      });
    }

    var leave = $("deskLeave");
    leave.textContent = offToday ? "回到桌前 · 继续写手账" : "收工 · 结束今日在场";
    leave.classList.toggle("ghost", offToday);
    leave.classList.toggle("primary", !offToday);
    $("deskFootnote").textContent = offToday
      ? "你已收工；「回到桌前」会重新出现在搭子的手账桌上。"
      : "「收工」会结束你今天在桌上的在场状态并自动保存手账；仅关闭弹窗不会结束在场。";
  }

  function deskStamp(kind) {
    if (!deskSelected) {
      setStatus("先选一位桌上的搭子", "err");
      return;
    }
    var target = deskSelected;
    api("/api/buddy/stamp?name=" + encodeURIComponent(target) + "&kind=" + kind)
      .then(function () {
        toast("给 " + target + " 盖了一枚「" + STAMP_TEXT[kind] + "」", "ok");
        return Promise.all([api("/api/buddies"), api("/api/prefs")]);
      })
      .then(function (res) {
        if (deskData) { deskData.buddies = res[0]; deskData.prefs = res[1] || {}; }
        renderDesk();
        loadBuddies();
      })
      .catch(function (err) {
        setStatus(err.message || "盖章失败", "err");
      });
  }

  function refreshDeskBuddies() {
    Promise.all([api("/api/buddies"), api("/api/prefs")]).then(function (res) {
      if (deskData) { deskData.buddies = res[0]; deskData.prefs = res[1] || {}; }
      renderDesk();
    }).catch(function () {});
  }

  if ($("deskBtn")) {
    $("deskBtn").addEventListener("click", function () {
      if ($("buddyDrawer").classList.contains("show")) openDesk();
      else openDesk();
    });
  }
  if ($("deskClose")) {
    $("deskClose").addEventListener("click", function () { $("deskModal").classList.remove("show"); });
  }
  if ($("deskModal")) {
    $("deskModal").addEventListener("click", function (event) {
      if (event.target === this) this.classList.remove("show");
    });
  }
  if ($("deskLeave")) {
    $("deskLeave").addEventListener("click", function () {
      if (!deskData) return;
      var today = localTodayISO();
      var off = deskData.prefs.offdesk === today;
      api("/api/prefs?offdesk=" + (off ? "" : encodeURIComponent(today)))
        .then(function () { return api("/api/prefs"); })
        .then(function (prefs) {
          if (deskData) deskData.prefs = prefs || {};
          renderDesk();
          toast(off ? "已回到桌前，继续写手账吧" : "已收工，今天的手账保存好了", "ok");
          return loadBuddies();
        })
        .catch(function (err) { setStatus(err.message, "err"); });
    });
  }
  if ($("deskInvite")) {
    $("deskInvite").addEventListener("click", function () {
      var name = (deskData && deskData.prefs && deskData.prefs.me) || myAccountName || "";
      if (!name) { setStatus("还没拿到账号，稍后再试", "err"); return; }
      copyText(name, "账号已复制：" + name + "，发给朋友即可加你");
    });
  }
  if ($("deskToStamps")) {
    $("deskToStamps").addEventListener("click", function () {
      $("deskModal").classList.remove("show");
      openBuddies();
    });
  }
  // 邮票 / 拍立得视图切换
  function applyBuddyView(mode) {
    var polaroid = mode === "polaroid";
    $("buddyList").classList.toggle("polaroid", polaroid);
    $("buddyViewBtn").textContent = polaroid ? "邮票" : "拍立得";
    localStorage.setItem("tj_buddyview", polaroid ? "polaroid" : "stamp");
  }
  applyBuddyView(localStorage.getItem("tj_buddyview") || "stamp");
  $("buddyViewBtn").addEventListener("click", function () {
    applyBuddyView($("buddyList").classList.contains("polaroid") ? "stamp" : "polaroid");
  });

  // 折纸小鸟：寄信 / 派活时飞出去
  function flyDove() {
    var bird = document.createElement("div");
    bird.className = "dove";
    bird.textContent = "🕊";
    document.body.appendChild(bird);
    setTimeout(function () { bird.remove(); }, 1800);
  }
  /* ---------- 共享清单 ---------- */
  var currentShared = null;
  var sharedFilter = "all";

  function openShared() {
    closeAllDrawers();
    setTabActive("openShared");
    $("sharedListView").hidden = false;
    $("sharedDetail").hidden = true;
    currentShared = null;
    $("sharedBack").classList.add("show");
    $("sharedDrawer").classList.add("show");
    $("sharedDrawer").setAttribute("aria-hidden", "false");
    $("sharedDetail").hidden = true;
    $("sharedListView").hidden = false;
    loadSharedLists();
  }
  function closeShared() {
    setTabActive("");
    document.body.classList.remove("drawer-open");
    $("sharedBack").classList.remove("show");
    $("sharedDrawer").classList.remove("show");
    $("sharedDrawer").setAttribute("aria-hidden", "true");
  }
  $("openShared").addEventListener("click", openShared);
  $("sharedClose").addEventListener("click", closeShared);
  $("sharedBack").addEventListener("click", closeShared);
  $("sharedBackBtn").addEventListener("click", function () {
    $("sharedDetail").hidden = true;
    $("sharedListView").hidden = false;
    currentShared = null;
    loadSharedLists();
  });

  function loadSharedLists() {
    return api("/api/shared/list").then(function (data) {
      var list = $("sharedList");
      list.innerHTML = "";
      if (!data.items.length) {
        var empty = document.createElement("li");
        empty.className = "buddy-meta";
        empty.appendChild(emptyArt("list"));
        empty.appendChild(el("div", "", "还没有联名清单，建一个后点进清单就能邀请搭子一起写"));
        list.appendChild(empty);
        return;
      }
      data.items.forEach(function (item) {
        var li = document.createElement("li");
        li.className = "shared-item";
        li.appendChild(el("span", "fold-icon", "▤"));
        li.appendChild(el("span", "name", item.name));
        var meta = el("span", "meta", "");
        meta.appendChild(el("i", "", item.done + "/" + item.total));
        meta.appendChild(el("i", "", item.members + "人"));
        if (item.mine) meta.appendChild(el("i", "mine-tag", "我建的"));
        li.appendChild(meta);
        li.addEventListener("click", function () { openSharedDetail(item); });
        list.appendChild(li);
      });
    }).catch(function (err) { setStatus(err.message, "err"); });
  }

  function sharedDetailError(message) {
    var box = $("sharedInviteMsg");
    if (!box) return;
    box.hidden = false;
    box.style.color = "#b5534a";
    box.textContent = message || "操作失败，请再试一次";
  }
  function openSharedDetail(item) {
    currentShared = item;
    sharedFilter = "all";
    $("sharedTitle").textContent = item.name;
    $("sharedListView").hidden = true;
    $("sharedDetail").hidden = false;
    $("sharedInviteMsg").hidden = true;
    loadSharedTasks();
  }

  function loadSharedTasks() {
    if (!currentShared) return Promise.resolve();
    var q = "?owner=" + encodeURIComponent(currentShared.owner) + "&id=" + encodeURIComponent(currentShared.id);
    return api("/api/shared/tasks" + q).then(function (data) {
      var list = $("sharedTasks");
      list.innerHTML = "";
      var all = data.tasks || [];
      var me = data.me || "";
      var doneCount = all.filter(function (task) { return task.done; }).length;
      $("sharedSummary").textContent = all.length
        ? "共 " + all.length + " 项 · 已完成 " + doneCount + " 项 · 还剩 " + (all.length - doneCount) + " 项"
        : "还没有任务，在下面加一条吧";
      var filterBox = $("sharedFilter");
      filterBox.innerHTML = "";
      [["all", "全部"], ["open", "未完成"], ["done", "已完成"], ["mine", "我完成的"]].forEach(function (pair) {
        var chip = el("button", "filter-chip" + (sharedFilter === pair[0] ? " on" : ""), pair[1]);
        chip.type = "button";
        chip.setAttribute("aria-pressed", String(sharedFilter === pair[0]));
        chip.addEventListener("click", function () {
          sharedFilter = pair[0];
          loadSharedTasks();
        });
        filterBox.appendChild(chip);
      });
      var visible = all.filter(function (task) {
        if (sharedFilter === "open") return !task.done;
        if (sharedFilter === "done") return task.done;
        if (sharedFilter === "mine") {
          var by = (task.tags || []).filter(function (tag) { return tag.indexOf("by:") === 0; })[0];
          return task.done && by && by.slice(3) === me;
        }
        return true;
      });
      if (!visible.length && all.length) {
        var emptyLine = document.createElement("li");
        emptyLine.className = "shared-empty";
        emptyLine.textContent = "这个筛选下暂时没有任务";
        list.appendChild(emptyLine);
      }
      visible.forEach(function (task) {
        var li = document.createElement("li");
        li.className = "shared-task" + (task.done ? " done" : "");
        var check = document.createElement("button");
        check.type = "button";
        check.textContent = task.done ? "✓" : "○";
        check.addEventListener("click", function () {
          api("/api/shared/done" + q + "&task=" + task.id).then(loadSharedTasks)
            .catch(function (err) { sharedDetailError(err.message); });
        });
        var title = el("span", "t", task.title);
        var noteBtn = document.createElement("button");
        noteBtn.type = "button";
        noteBtn.textContent = "贴便签";
        noteBtn.addEventListener("click", function () {
          var text = window.prompt("给「" + task.title + "」贴一张便利贴：");
          if (!text) return;
          api("/api/shared/note" + q + "&task=" + task.id + "&text=" + encodeURIComponent(text))
            .then(loadSharedTasks).catch(function (err) { sharedDetailError(err.message); });
        });
        li.appendChild(check);
        li.appendChild(title);
        var byTag = (task.tags || []).filter(function (tag) { return tag.indexOf("by:") === 0; })[0];
        if (task.done && byTag) {
          li.appendChild(el("span", "by-text", (byTag.slice(3) || "") + " 完成"));
        }
        li.appendChild(noteBtn);
        list.appendChild(li);
      });

      var notes = $("sharedNotes");
      notes.innerHTML = "";
      data.notes.forEach(function (note) {
        notes.appendChild(el("li", "shared-note",
          "#" + note.task + " " + note.from + "：" + note.text));
      });
    }).catch(function (err) { setStatus(err.message, "err"); });
  }

  if ($("sharedRemind")) {
    $("sharedRemind").addEventListener("click", function () {
      if (!currentShared) return;
      if (!window.confirm("给清单里还没完成的搭子各寄一封提醒信？")) return;
      var q = "?owner=" + encodeURIComponent(currentShared.owner) + "&id=" + encodeURIComponent(currentShared.id);
      $("sharedInviteMsg").hidden = true;
      api("/api/shared/remind" + q).then(function (data) {
        var box = $("sharedInviteMsg");
        box.hidden = false;
        box.style.color = "#3f6140";
        box.textContent = data.sent > 0
          ? "已给 " + data.sent + " 位搭子寄去提醒信"
          : "搭子今天都拉上了窗帘或没有其他成员可提醒";
        toast("提醒已寄出", "ok");
      }).catch(function (err) { sharedDetailError(err.message); });
    });
  }
  $("sharedCreate").addEventListener("submit", function (event) {
    event.preventDefault();
    var name = $("sharedName").value.trim();
    if (!name) return;
    $("sharedErr").hidden = true;
    api("/api/shared/create?name=" + encodeURIComponent(name)).then(function (data) {
      $("sharedName").value = "";
      toast("清单已建好，可以邀请搭子了", "ok");
      return loadSharedLists().then(function () {
        if (data && data.id) {
          openSharedDetail({ owner: data.owner || "", id: data.id, name: name, mine: true });
          setTimeout(function () { if ($("sharedInviteName")) $("sharedInviteName").focus(); }, 120);
          var tplKey = sharedTpl;
          sharedTpl = null;
          if ($("sharedTpls")) Array.prototype.forEach.call($("sharedTpls").querySelectorAll("button[data-stpl]"), function (b) { b.classList.remove("on"); });
          if (tplKey && SHARED_TPL[tplKey]) {
            var tplTasks = SHARED_TPL[tplKey].tasks;
            var tplQ = "?owner=" + encodeURIComponent(data.owner || "") + "&id=" + encodeURIComponent(data.id);
            var tplChain = Promise.resolve();
            tplTasks.forEach(function (title) {
              tplChain = tplChain.then(function () { return api("/api/shared/add" + tplQ + "&title=" + encodeURIComponent(title)); });
            });
            tplChain.then(function () { return loadSharedTasks(); }).then(function () {
              toast("清单已按模板建好，还差 " + tplTasks.length + " 件小事", "ok");
            }).catch(function () {});
          }
        }
      });
    }).catch(function (err) {
      $("sharedErr").hidden = false;
      $("sharedErr").textContent = err.message || "创建失败";
    });
  });

  $("sharedAddForm").addEventListener("submit", function (event) {
    event.preventDefault();
    var title = $("sharedTaskTitle").value.trim();
    if (!title || !currentShared) return;
    var q = "?owner=" + encodeURIComponent(currentShared.owner) + "&id=" + encodeURIComponent(currentShared.id);
    $("sharedInviteMsg").hidden = true;
    api("/api/shared/add" + q + "&title=" + encodeURIComponent(title)).then(function () {
      $("sharedTaskTitle").value = "";
      return loadSharedTasks();
    }).catch(function (err) { sharedDetailError(err.message); });
  });

  $("sharedInviteForm").addEventListener("submit", function (event) {
    event.preventDefault();
    var who = $("sharedInviteName").value.trim();
    if (!who || !currentShared) return;
    var q = "?owner=" + encodeURIComponent(currentShared.owner) + "&id=" + encodeURIComponent(currentShared.id);
    api("/api/shared/invite" + q + "&user=" + encodeURIComponent(who)).then(function () {
      var msg = $("sharedInviteMsg");
      msg.hidden = false;
      msg.textContent = "✅ 邀请已发送给 " + who + "，等搭子打开清单确认";
      flyDove();
      return loadSharedLists().then(function () { loadSharedTasks(); });
    }).catch(function (err) {
      var msg = $("sharedInviteMsg");
      msg.hidden = false;
      msg.style.color = "#b5534a";
      msg.textContent = err.message;
    });
  });
  /* ---------- 信箱 ---------- */
  function syncLetterPals() {
    var to = ($("letterTo") && $("letterTo").value || "").trim();
    Array.prototype.forEach.call(document.querySelectorAll("#lpList .lp-chip"), function (btn) {
      var on = btn.dataset.name === to;
      btn.classList.toggle("on", on);
      btn.setAttribute("aria-pressed", String(on));
    });
  }
  function renderLetterPals() {
    var box = $("lpList");
    if (!box) return;
    box.innerHTML = "";
    api("/api/buddies").then(function (data) {
      var items = data.items || [];
      if (!items.length) {
        box.appendChild(el("span", "lp-empty", "还没有搭子，直接输入账号也能寄"));
        return;
      }
      items.forEach(function (item) {
        var hidden = item.today < 0;
        var btn = el("button", "lp-chip" + (hidden ? " off" : ""), item.name);
        btn.type = "button";
        btn.dataset.name = item.name;
        btn.title = hidden ? "对方拉上了窗帘，暂时收不到信" : "寄给 " + item.name;
        btn.addEventListener("click", function () {
          if (hidden) {
            toast("对方拉上了窗帘，暂时收不到信", "ok");
            return;
          }
          $("letterTo").value = item.name;
          syncLetterPals();
          $("letterText").focus();
        });
        box.appendChild(btn);
      });
      syncLetterPals();
    }).catch(function () {});
  }
  if ($("letterTo")) {
    $("letterTo").addEventListener("input", syncLetterPals);
  }
  var letterMode = "self";
  function setLetterMode(mode) {
    letterMode = mode === "buddy" ? "buddy" : "self";
    var self = letterMode === "self";
    if ($("letterPals")) $("letterPals").hidden = self;
    if ($("letterSelfHint")) $("letterSelfHint").hidden = !self;
    if ($("letterTo")) {
      $("letterTo").hidden = self;
      if (self) $("letterTo").value = "";
    }
    Array.prototype.forEach.call(document.querySelectorAll("#letterMode button"), function (btn) {
      var on = btn.dataset.mode === letterMode;
      btn.classList.toggle("on", on);
      btn.setAttribute("aria-pressed", String(on));
    });
    if ($("letterText")) {
      $("letterText").placeholder = self
        ? "写一句话给自己…（写给自己不限次数）"
        : "写一句话给搭子…（同一位搭子每天一封）";
    }
  }
  if ($("letterMode")) {
    $("letterMode").addEventListener("click", function (event) {
      var btn = event.target.closest("button[data-mode]");
      if (!btn) return;
      setLetterMode(btn.dataset.mode);
      if (btn.dataset.mode === "buddy") renderLetterPals();
    });
  }
  function openLetters() {
    closeAllDrawers();
    setTabActive("openLetters");
    document.body.classList.add("drawer-open");
    $("letterBack").classList.add("show");
    $("letterDrawer").classList.add("show");
    $("letterDrawer").setAttribute("aria-hidden", "false");
    loadLetters();
    loadPrefs();
    renderLetterPals();
    localStorage.setItem("tj_mail_seen", new Date().toLocaleDateString());
    if ($("mailDot") && !$("mailDot").hidden) showStampPop();
    $("mailDot").hidden = true;
  }
  function closeLetters() {
    setTabActive("");
    document.body.classList.remove("drawer-open");
    $("letterBack").classList.remove("show");
    $("letterDrawer").classList.remove("show");
    $("letterDrawer").setAttribute("aria-hidden", "true");
  }
  $("openLetters").addEventListener("click", openLetters);
  $("letterClose").addEventListener("click", closeLetters);
  $("letterBack").addEventListener("click", closeLetters);

  var customTags = [];
  function loadPrefs() {
    return api("/api/prefs").then(function (data) {
      if ($("privacySel")) $("privacySel").value = data.privacy || "buddies";
      syncCurtain(data.privacy || "buddies");
      var raw = (data.tags || "").trim();
      customTags = raw ? raw.split(/\s+/) : [];
      renderTagSuggest();
      if (data.paper) applyPaper(data.paper, true);
      if (data.font) applyFont(data.font, true);
      if (data.accent) applyAccent(data.accent, true);
      if (data.fs === "m" || data.fs === "l" || data.fs === "xl") applyFontSize(data.fs, true);
      if (data.roomy === "0" || data.roomy === "1") applyRoomy(data.roomy === "1", true);
      if (data.texture === "0" || data.texture === "1") applyTexture(data.texture === "1", true);
      if (data.datasaver === "0" || data.datasaver === "1") applyDataSaver(data.datasaver === "1", true);
      if (data.lite !== undefined && data.lite !== "") applyLite(data.lite === "1", true);
      if (data.exam) {
        examRaw = data.exam;
        try { localStorage.setItem("tj_exam", examRaw); } catch (err) {}
        renderExam();
      }
      if (data.hidestats === "0" || data.hidestats === "1" || data.hidedue === "0" || data.hidedue === "1") {
        applyGentle(data.hidestats === "1", data.hidedue === "1", true);
      }
      if (data.fx === "calm" || data.fx === "full" || data.fx === "off") applyFx(data.fx, true);
      // 足迹/日历视图偏好（账号级）：1 周 / 6 月 / 1 年
      if (data.foot === "1" || data.foot === "26" || data.foot === "52") {
        statsRange = Number(data.foot);
        try { localStorage.setItem(FOOT_RANGE_KEY, data.foot); } catch (err) {}
        if ($("statsModal") && $("statsModal").classList.contains("show") && heatStatsCache) renderStatsHeat(heatStatsCache, statsRange);
      }
      if (data.mark && MARK_NAME[data.mark]) {
        savedMark = data.mark;
        setMarkVisual(data.mark);
        updateMarksUI(data.mark);
        localStorage.setItem("tj_marks", data.mark);
      }
      if (data.me) {
        myAccountName = data.me;
        if ($("myAccountName")) $("myAccountName").textContent = data.me;
        setTimeout(maybeInviteTip, 300);
      }
      syncBuddyCardInputs(data);
      if ($("tagDrawer") && $("tagDrawer").classList.contains("show")) openTags();
    }).catch(function () {});
  }

  function saveCustomTags() {
    return api("/api/prefs?tags=" + encodeURIComponent(customTags.join(" ")));
  }

  function renderTagSuggest() {
    var box = $("tagSuggest");
    if (!box) return;
    box.innerHTML = "";
    customTags.forEach(function (tag) {
      var b = document.createElement("button");
      b.type = "button";
      b.textContent = "#" + tag;
      b.addEventListener("click", function () {
        var input = $("tags");
        var current = input.value.trim().split(/\s+/).filter(Boolean);
        if (current.indexOf(tag) < 0) current.push(tag);
        input.value = current.join(" ");
        input.focus();
      });
      box.appendChild(b);
    });
  }
  if ($("privacySel")) {
    $("privacySel").addEventListener("change", function () {
      api("/api/prefs?privacy=" + encodeURIComponent(this.value))
        .then(function () { syncCurtain(this.value); setStatus("隐私设置已保存", "ok"); }.bind(this))
        .catch(function (err) { setStatus(err.message, "err"); });
    });
  }

  function loadLetters() {
    return api("/api/letters").then(function (data) {
      var list = $("letterList");
      list.innerHTML = "";
      if (!data.items.length) {
        var empty = document.createElement("li");
        empty.className = "buddy-meta";
        empty.appendChild(emptyArt("mail"));
        empty.appendChild(el("div", "", "信箱是空的。先写一句给自己，或给搭子寄一张。"));
        var writeBtn = el("button", "empty-action", "写第一封信");
        writeBtn.type = "button";
        writeBtn.addEventListener("click", function () { setLetterMode("self"); $("letterText").focus(); });
        empty.appendChild(writeBtn);
        list.appendChild(empty);
        return;
      }
      data.items.slice().reverse().forEach(function (item) {
        var li = document.createElement("li");
        li.className = "letter-card";
        li.setAttribute("data-style", item.style || "postcard");
        li.classList.toggle("mine", !!item.mine);
        li.appendChild(el("div", "letter-from", item.mine ? "写给自己的信 · " + item.date : item.from + " · " + item.date));
        li.appendChild(el("div", "letter-text", item.text));
        list.appendChild(li);
      });
    }).catch(function (err) { setStatus(err.message, "err"); });
  }

  $("letterForm").addEventListener("submit", function (event) {
    event.preventDefault();
    var self = letterMode === "self";
    var to = self ? "@me" : $("letterTo").value.trim();
    var text = $("letterText").value.trim();
    $("letterErr").hidden = true;
    if (!self && !to) {
      $("letterErr").hidden = false;
      $("letterErr").textContent = "先选一位搭子，或输入对方账号";
      return;
    }
    if (!text) return;
    var path = "/api/letter/send?to=" + encodeURIComponent(to) +
               "&style=" + encodeURIComponent($("letterStyle").value) +
               "&text=" + encodeURIComponent(text);
    $("letterErr").hidden = true;
    api(path).then(function () {
      $("letterText").value = "";
      sfxWhoosh();
      flyDove();
      setStatus(self ? "写给自己的信收好了 ✉" : "信已寄出 ✉", "ok");
      var form = event.target.closest("form");
      if (form) {
        var seal = form.querySelector(".btn-seal");
        if (seal) { seal.style.transform = "rotate(-8deg) scale(.86)"; }
      }
      setTimeout(function () { closeLetters(); }, 460);
      return loadLetters();
    }).catch(function (err) {
      $("letterErr").hidden = false;
      $("letterErr").textContent = err.message || "寄信失败";
    });
  });
  if ($("buddySkip")) {
    $("buddySkip").addEventListener("click", function () {
      closeBuddies();
      setStatus("先用着，想加搭子时来「集邮册」随时加", "ok");
    });
  }
  $("buddyForm").addEventListener("submit", function (event) {
    event.preventDefault();
    var name = $("buddyName").value.trim();
    if (!name) return;
    $("buddyErr").hidden = true;
    api("/api/buddy/add?name=" + encodeURIComponent(name)).then(function () {
      $("buddyName").value = "";
      return loadBuddies();
    }).catch(function (err) {
      $("buddyErr").hidden = false;
      $("buddyErr").textContent = err.message || "添加失败";
    });
  });


  /* ---------- 底部工具栏与更多菜单 ---------- */
  $("toggleDone").addEventListener("click", toggleDone);
  syncDoneToggle();

  var moreBtn = $("moreBtn"), moreMenu = $("moreMenu");
  function closeMoreMenu() { moreMenu.hidden = true; }
  moreBtn.addEventListener("click", function (event) {
    event.stopPropagation();
    moreMenu.hidden = !moreMenu.hidden;
    syncBottomNav(moreMenu.hidden ? "home" : "more");
  });
  moreMenu.addEventListener("click", function () { closeMoreMenu(); });
  document.addEventListener("click", function (event) {
    if (!moreMenu.hidden && !event.target.closest(".corner-tools")) closeMoreMenu();
  });
  document.addEventListener("keydown", function (event) {
    if (event.key === "Escape") {
      closeMoreMenu();
      closePops();
    }
  });

  /* ---------- 导入 ---------- */
  function closeImport() { $("importModal").classList.remove("show"); }

  $("openImport").addEventListener("click", function () {
    $("importText").value = "";
    $("importModal").classList.add("show");
    $("importText").focus();
  });
  $("importCancel").addEventListener("click", closeImport);
  $("importModal").addEventListener("click", function (event) {
    if (event.target === this) closeImport();
  });
  $("importFile").addEventListener("change", function () {
    var file = this.files && this.files[0];
    if (!file) return;
    var reader = new FileReader();
    reader.onload = function () { $("importText").value = String(reader.result || ""); };
    reader.readAsText(file, "utf-8");
    this.value = "";
  });
  $("importDo").addEventListener("click", function () {
    var text = $("importText").value;
    if (!text.trim()) {
      setStatus("没有可导入的内容", "err");
      return;
    }
    fetch("/api/import", { method: "POST", headers: { "X-CSRF": csrfToken() }, body: new Blob([text], { type: "text/plain;charset=utf-8" }) })
      .then(redirectIfUnauthorized)
      .then(function (res) { return res.json(); })
      .then(function (data) {
        closeImport();
        setStatus("导入 " + data.added + " 条，跳过 " + data.skipped + " 条", "ok");
        return refresh();
      })
      .catch(function (err) { setStatus(err.message, "err"); });
  });

  /* ---------- 复盘 / 打卡 ---------- */
  var lastStats = null;
  var lastAllDone = null;
  var moodValue = "";
  var reviewExisting = false;

  function setMood(value) {
    moodValue = value || "";
    Array.prototype.forEach.call($("moods").querySelectorAll("button"), function (btn) {
      btn.setAttribute("aria-pressed", String(btn.dataset.mood === moodValue));
    });
    if ($("reviewHint")) $("reviewHint").hidden = true;
    if (typeof renderReviewReply === "function") renderReviewReply();
  }

  $("moods").addEventListener("click", function (event) {
    var button = event.target.closest("button[data-mood]");
    if (!button) return;
    setMood(moodValue === button.dataset.mood ? "" : button.dataset.mood);
  });

  if ($("reviewPrompts")) {
    $("reviewPrompts").addEventListener("click", function (event) {
      var btn = event.target.closest("button[data-prompt]");
      if (!btn) return;
      var area = $("reviewText");
      var prompt = btn.dataset.prompt;
      var current = area.value.replace(/\s+$/, "");
      area.value = current ? current + "\n" + prompt : prompt;
      area.focus();
      try { area.setSelectionRange(area.value.length, area.value.length); } catch (err) {}
      if ($("reviewHint")) $("reviewHint").hidden = true;
    });
  }

  function openReview() {
    api("/api/stats?today=" + localTodayISO()).then(function (stats) {
      lastStats = stats;
      var doneToday = stats.todayDone || 0;
      reviewExisting = false;
      $("reviewStat").textContent = "今天勾掉了 " + doneToday + " 件小事 · 本周已复盘 0 天";
      $("reviewText").value = "";
      setMood("");
      if ($("reviewHint")) $("reviewHint").hidden = true;
      $("reviewModal").classList.add("show");
      return api("/api/reviews").then(function (data) {
        var weekDays = 0;
        var cutoff = new Date();
        cutoff.setHours(0, 0, 0, 0);
        cutoff.setDate(cutoff.getDate() - 6);
        data.items.forEach(function (item) {
          var day = new Date(item.date + "T00:00:00");
          if (day >= cutoff) weekDays += 1;
          if (item.date === stats.today) {
            $("reviewText").value = item.text || "";
            setMood(item.mood || "");
            reviewExisting = !!(item.text || item.mood);
          }
        });
        $("reviewStat").textContent = "今天勾掉了 " + doneToday + " 件小事 · 本周已复盘 " + weekDays + " 天";
        if (pendingReviewTpl) {
          var tplKey = pendingReviewTpl;
          pendingReviewTpl = "";
          if (REVIEW_TPLS[tplKey]) {
            var area = $("reviewText");
            if (area && !String(area.value || "").trim()) {
              area.value = REVIEW_TPLS[tplKey];
              if ($("reviewHint")) $("reviewHint").hidden = true;
              try { area.focus(); area.setSelectionRange(area.value.length, area.value.length); } catch (err) {}
            } else {
              toast("今天已有小记；想补周复盘，点下方「周复盘」模板", "ok");
            }
          }
        }
      });
    }).catch(function (err) { setStatus(err.message, "err"); });
  }

  function closeReview() {
    $("reviewModal").classList.remove("show");
  }
  $("openReview").addEventListener("click", openReview);
  $("reviewCancel").addEventListener("click", closeReview);
  if ($("reviewCloseX")) $("reviewCloseX").addEventListener("click", closeReview);
  $("reviewModal").addEventListener("click", function (event) {
    if (event.target === this) closeReview();
  });
  $("reviewSave").addEventListener("click", function () {
    var date = lastStats ? lastStats.today : today();
    var text = $("reviewText").value.trim();
    // 空内容不保存；但已有旧复盘时允许清空
    if (!text && !moodValue && !reviewExisting) {
      if ($("reviewHint")) $("reviewHint").hidden = false;
      $("reviewText").focus();
      return;
    }
    api("/api/review?date=" + encodeURIComponent(date) +
        "&mood=" + encodeURIComponent(moodValue) +
        "&text=" + encodeURIComponent(text))
      .then(function () {
        closeReview();
        var baseMsg = text || moodValue ? "今天的小记收好了，辛苦了" : "今天的回顾已清空";
        return api("/api/reviews").then(function (data) {
          var weekDays = 0;
          var cutoff = new Date();
          cutoff.setHours(0, 0, 0, 0);
          cutoff.setDate(cutoff.getDate() - 6);
          data.items.forEach(function (item) {
            if (new Date(item.date + "T00:00:00") >= cutoff) weekDays += 1;
          });
          toast(baseMsg + " · 本周已复盘 " + weekDays + " 天", "ok");
        }).catch(function () { toast(baseMsg, "ok"); });
      })
      .catch(function (err) { setStatus(err.message, "err"); });
  });
  // 数字从 0 滚到目标值
  function animateNumber(el, target, suffix, duration) {
    if (!el) return;
    var startTime = null;
    function tick(now) {
      if (startTime === null) startTime = now;
      var p = Math.min(1, (now - startTime) / duration);
      var eased = 1 - Math.pow(1 - p, 3);
      el.textContent = Math.round(target * eased) + (suffix || "");
      if (p < 1) requestAnimationFrame(tick);
    }
    requestAnimationFrame(tick);
  }

  // 热力图悬停气泡：显示某天完成了多少
  var heatTip = null;
  function showHeatTip(event, day) {
    if (!heatTip) {
      heatTip = document.createElement("div");
      heatTip.className = "heat-tip";
      document.body.appendChild(heatTip);
    }
    var d = new Date(day.date + "T00:00:00");
    heatTip.textContent = (d.getMonth() + 1) + "月" + d.getDate() + "日：" +
      (day.count ? "完成 " + day.count + " 项任务" : "没有完成记录");
    heatTip.classList.add("show");
    moveHeatTip(event);
  }
  function moveHeatTip(event) {
    if (!heatTip) return;
    heatTip.style.left = (event.clientX + 14) + "px";
    heatTip.style.top = (event.clientY - 32) + "px";
  }
  function hideHeatTip() {
    if (heatTip) heatTip.classList.remove("show");
  }

  var FOOT_RANGE_KEY = "tj_foot_range";
  function footRangeValid(n) { return n === 1 || n === 26 || n === 52; }
  function loadFootRange() {
    try {
      var saved = Number(localStorage.getItem(FOOT_RANGE_KEY));
      if (footRangeValid(saved)) return saved;
    } catch (err) {}
    return 1;
  }
  function saveFootRange(n) {
    if (!footRangeValid(n)) return;
    try { localStorage.setItem(FOOT_RANGE_KEY, String(n)); } catch (err) {}
    // 账号偏好同步：换设备/清缓存也能记住上次看的日历视图
    if (window.TJ_MULTI) api("/api/prefs?foot=" + n).catch(function () {});
  }
  var statsRange = loadFootRange();
  var heatStatsCache = null;

  function dateFromISO(iso) { return new Date(iso + "T00:00:00"); }
  function isoDate(d) {
    return d.getFullYear() + "-" + String(d.getMonth() + 1).padStart(2, "0") + "-" + String(d.getDate()).padStart(2, "0");
  }
  function dayLevel(count) { return count <= 0 ? 0 : count <= 2 ? 1 : count <= 5 ? 2 : count <= 9 ? 3 : 4; }
  function weekLevel(sum) { return sum <= 0 ? 0 : sum <= 4 ? 1 : sum <= 9 ? 2 : sum <= 16 ? 3 : 4; }
  function shortDate(d) { return (d.getMonth() + 1) + "月" + d.getDate() + "日"; }
  function dowCN(d) { return ["日", "一", "二", "三", "四", "五", "六"][d.getDay()]; }
  /* ---------- 软坚持：假条与连续计算（有完成才计数；假条日只衔接、不断开、不计数） ---------- */
  function leaveSetOf(stats) {
    var set = {};
    ((stats && stats.leaves) || []).forEach(function (d) { set[d] = true; });
    return set;
  }
  function streakInfoOfStats(stats) {
    var days = (stats && stats.days) || [];
    var leaveSet = leaveSetOf(stats);
    var streak = 0, leavesUsed = 0;
    for (var i = days.length - 1; i >= 0; i--) {
      var d = days[i];
      if (d.count > 0) {
        streak += 1;
      } else if (leaveSet[d.date]) {
        leavesUsed += 1;
      } else if (i === days.length - 1) {
        continue; // 今天还没写，不算断
      } else {
        break;
      }
    }
    return { streak: streak, leavesUsed: leavesUsed };
  }
  function recentActiveDays(stats, n) {
    var days = (stats && stats.days) || [];
    var active = 0;
    for (var i = Math.max(0, days.length - n); i < days.length; i++) {
      if ((days[i].count || 0) > 0) active += 1;
    }
    return active;
  }
  function recentDoneCount(stats, n) {
    var days = (stats && stats.days) || [];
    var total = 0;
    for (var i = Math.max(0, days.length - n); i < days.length; i++) total += (days[i].count || 0);
    return total;
  }

  function statsCountMap(stats) {
    var map = {};
    (stats.days || []).forEach(function (day) { map[day.date] = day.count; });
    return map;
  }

  function tasksDueBetween(startIso, endIso) {
    var list = (lastTasksCache || []).filter(function (t) {
      return t && !t.done && !t.repeat && t.due && t.due >= startIso && t.due <= endIso;
    });
    return list;
  }
  function dueCountBetween(startIso, endIso) { return tasksDueBetween(startIso, endIso).length; }

  function showDayDetail(dateStr, count, future, planCount, isLeave) {
    var box = $("dayDetail"), text = $("ddText");
    if (!box || !text) return;
    var d = dateFromISO(dateStr);
    var plan = Number(planCount || 0);
    if (future) {
      text.innerHTML = "<b>" + shortDate(d) + " 周" + dowCN(d) + "</b> · 还没到" +
        (isLeave ? " · 已预约休息日" : "") +
        (plan > 0 ? " · 已安排 " + plan + " 项截止" : " · 可以提前安排");
    } else {
      text.innerHTML = "<b>" + shortDate(d) + " 周" + dowCN(d) + "</b> · " +
        (count > 0 ? "完成 " + count + " 项" : (isLeave ? "提前预约的休息日，不算断签" : "这天留白了，也没关系")) +
        (count > 0 && isLeave ? " · 也贴了 1 张假条" : "") +
        (plan > 0 ? " · 已安排 " + plan + " 项截止" : "");
    }
    box.classList.add("show");
    if ($("ddReport")) $("ddReport").hidden = true;
    if ($("ddGo")) $("ddGo").textContent = future ? "去安排" : (count > 0 ? "再记一件" : "写一件小事");
  }

  // 按周复盘：完成几项、活跃几天，以及这周已安排了多少件截止任务（未来周也能提前看）
  function showWeekDetail(weekIndex, start, end, sum, active, planCount, isFuture, leaveCount) {
    var box = $("dayDetail"), text = $("ddText");
    if (!box || !text) return;
    var plan = Number(planCount || 0);
    var leaveN = Number(leaveCount || 0);
    if (isFuture) {
      text.innerHTML = "<b>第 " + weekIndex + " 周 · " + shortDate(start) + "–" + shortDate(end) + "</b> · 还没到" +
        (leaveN > 0 ? " · 含 " + leaveN + " 天休息日" : "") +
        (plan > 0 ? " · 已安排 " + plan + " 项截止" : " · 可以提前安排");
    } else {
      text.innerHTML = "<b>第 " + weekIndex + " 周 · " + shortDate(start) + "–" + shortDate(end) + "</b> · 完成 " +
        sum + " 项 · 活跃 " + active + " 天" +
        (leaveN > 0 ? " · 含 " + leaveN + " 天休息日" : "") +
        (plan > 0 ? " · 已安排 " + plan + " 项截止" : "");
    }
    box.classList.add("show");
    if ($("ddReport")) $("ddReport").hidden = isFuture;
    if ($("ddGo")) $("ddGo").textContent = isFuture ? "去安排" : (sum > 0 ? "再记一件" : "写一件小事");
  }

  // 1 周：一日一格（含未来几天，可提前看安排）
  function renderWeekDays(stats) {
    var wrap = $("weekDays");
    if (!wrap) return;
    wrap.innerHTML = "";
    var counts = statsCountMap(stats);
    var leaveSet = leaveSetOf(stats);
    var today = new Date();
    today.setHours(0, 0, 0, 0);
    var monday = new Date(today.getTime() - ((today.getDay() + 6) % 7) * 86400000);
    var todayStr = isoDate(today);
    for (var d = 0; d < 7; d++) {
      var dt = new Date(monday.getTime() + d * 86400000);
      var iso = isoDate(dt);
      var future = iso > todayStr;
      var count = future ? 0 : (counts[iso] || 0);
      var planCount = dueCountBetween(iso, iso);
      var isLeave = !!leaveSet[iso];
      var restDay = isLeave && count === 0;
      var cell = document.createElement("button");
      cell.type = "button";
      cell.className = "wd-cell l" + (future ? 0 : dayLevel(count)) + (future ? " future" : "") +
        (iso === todayStr ? " today" : "") + (restDay ? " rest" : "") + (isLeave ? " leave" : "");
      cell.dataset.iso = iso;
      cell.dataset.count = String(count);
      cell.dataset.plan = String(planCount);
      cell.dataset.leave = isLeave ? "1" : "0";
      var countTxt = future ? (restDay ? "休息日" : (planCount > 0 ? "安排 " + planCount + " 项" : "未到"))
        : (count > 0 ? "完成 " + count + " 项" : (restDay ? "休息日" : "留白"));
      cell.innerHTML = '<span class="wd-dow">周' + dowCN(dt) + '</span>' +
        '<span class="wd-date">' + dt.getDate() + '</span>' +
        '<span class="wd-count' + (future && planCount > 0 ? " plan" : "") + '">' + countTxt + '</span>';
      cell.setAttribute("aria-label", "周" + dowCN(dt) + " " + shortDate(dt) +
        (future ? (planCount > 0 ? " 已安排 " + planCount + " 项截止" : " 未到") : " 完成 " + count + " 项") +
        (isLeave ? "，已预约休息日" : "") +
        (!future && planCount > 0 ? "，已安排 " + planCount + " 项截止" : ""));
      cell.addEventListener("click", function () {
        Array.prototype.forEach.call(wrap.querySelectorAll(".wd-cell"), function (c) { c.classList.remove("sel"); });
        this.classList.add("sel");
        showDayDetail(this.dataset.iso, Number(this.dataset.count), this.classList.contains("future"), Number(this.dataset.plan), this.dataset.leave === "1");
      });
      if (iso === todayStr) {
        cell.classList.add("sel");
        showDayDetail(todayStr, count, false, planCount, isLeave);
      }
      wrap.appendChild(cell);
    }
  }

  // 6 月 / 1 年：一格一周。
  // 6 月 = 最近 26 周；1 年 = 今年 1–12 月（含未来周，可提前安排；未来周用虚线格 + 金点表示已安排截止任务）
  function renderWeekGrid(stats, weeksTotal) {
    var wrap = $("yearWeeks");
    if (!wrap) return;
    wrap.innerHTML = "";
    var counts = statsCountMap(stats);
    var leaveSet = leaveSetOf(stats);
    var today = new Date();
    today.setHours(0, 0, 0, 0);
    var todayStr = isoDate(today);
    var thisMonday = new Date(today.getTime() - ((today.getDay() + 6) % 7) * 86400000);
    var weeks = [];
    function weekInfo(start, end) {
      var sum = 0, active = 0, leaveDays = 0;
      for (var d = 0; d < 7; d++) {
        var dt = new Date(start.getTime() + d * 86400000);
        var iso = isoDate(dt);
        if (weeksTotal === 52 && dt.getFullYear() !== today.getFullYear()) continue; // 年视图只统计今年
        if (leaveSet[iso]) leaveDays += 1;
        if (iso > todayStr) continue;
        var c = counts[iso] || 0;
        sum += c;
        if (c > 0) active += 1;
      }
      return { sum: sum, active: active, leave: leaveDays };
    }
    if (weeksTotal === 52) {
      // 今年的所有周：从包含 1 月 1 日的那周一到包含 12 月 31 日的那周一
      var jan1 = new Date(today.getFullYear(), 0, 1);
      var dec31 = new Date(today.getFullYear(), 11, 31);
      var firstMon = new Date(jan1.getTime() - ((jan1.getDay() + 6) % 7) * 86400000);
      var lastMon = new Date(dec31.getTime() - ((dec31.getDay() + 6) % 7) * 86400000);
      var idx = 0;
      for (var ms = firstMon.getTime(); ms <= lastMon.getTime(); ms += 7 * 86400000) {
        var s = new Date(ms), e = new Date(ms + 6 * 86400000);
        idx += 1;
        var info = weekInfo(s, e);
        var fromIso = isoDate(s) < isoDate(jan1) ? isoDate(jan1) : isoDate(s);
        var toIso = isoDate(e) > isoDate(dec31) ? isoDate(dec31) : isoDate(e);
        var plan = dueCountBetween(fromIso, toIso);
        weeks.push({
          start: s, end: e, sum: info.sum, active: info.active, leave: info.leave, plan: plan, index: idx,
          isFuture: isoDate(s) > todayStr,
          isCurrent: s.getTime() <= today.getTime() && e.getTime() >= today.getTime()
        });
      }
    } else {
      for (var w = 0; w < weeksTotal; w++) {
        var start = new Date(thisMonday.getTime() - (weeksTotal - 1 - w) * 7 * 86400000);
        var end = new Date(start.getTime() + 6 * 86400000);
        var info = weekInfo(start, end);
        weeks.push({
          start: start, end: end, sum: info.sum, active: info.active, leave: info.leave,
          plan: dueCountBetween(isoDate(start), isoDate(end)), index: w + 1,
          isFuture: false,
          isCurrent: w === weeksTotal - 1
        });
      }
    }
    // 按「这一周的周四所在月份」分行：年视图正好 12 行（1 月–12 月），不会把不同年份的同月并到一行
    var groups = {};
    weeks.forEach(function (wk) {
      var thu = new Date(wk.start.getTime() + 3 * 86400000);
      var key = thu.getFullYear() * 100 + (thu.getMonth() + 1);
      if (!groups[key]) groups[key] = [];
      groups[key].push(wk);
    });
    Object.keys(groups).map(Number).sort(function (a, b) { return a - b; }).forEach(function (key) {
      var y = Math.floor(key / 100), m = key % 100 - 1;
      var row = document.createElement("div");
      row.className = "yw-row";
      var lab = y === today.getFullYear() ? (m + 1) + "月" : (y === today.getFullYear() - 1 ? "去年" + (m + 1) + "月" : String(y).slice(2) + "年" + (m + 1) + "月");
      row.appendChild(el("span", "yw-lab", lab));
      var cells = document.createElement("div");
      cells.className = "yw-cells";
      groups[key].forEach(function (wk) {
        var b = document.createElement("button");
        b.type = "button";
        b.className = "yw-cell l" + (wk.isFuture ? 0 : weekLevel(wk.sum)) +
          (wk.isFuture ? " future" : "") + (wk.plan > 0 ? " has-plan" : "") +
          (wk.leave > 0 ? " has-leave" : "") +
          (wk.isCurrent ? " today" : "");
        var label = "第" + wk.index + "周 " + shortDate(wk.start) + "–" + shortDate(wk.end) +
          (wk.leave > 0 ? " · 含 " + wk.leave + " 天休息日" : "") +
          (wk.isFuture
            ? " · 还没到" + (wk.plan > 0 ? " · 已安排 " + wk.plan + " 项截止" : "")
            : " · 完成 " + wk.sum + " 项 · 活跃 " + wk.active + " 天" + (wk.plan > 0 ? " · 已安排 " + wk.plan + " 项截止" : ""));
        b.title = label;
        b.setAttribute("aria-label", label);
        b.dataset.w = String(wk.index);
        b.addEventListener("click", function () {
          Array.prototype.forEach.call(wrap.querySelectorAll(".yw-cell"), function (c) { c.classList.remove("sel"); });
          b.classList.add("sel");
          showWeekDetail(wk.index, wk.start, wk.end, wk.sum, wk.active, wk.plan, wk.isFuture, wk.leave);
        });
        cells.appendChild(b);
        if (wk.isCurrent) {
          b.classList.add("sel");
          showWeekDetail(wk.index, wk.start, wk.end, wk.sum, wk.active, wk.plan, false, wk.leave);
        }
      });
      row.appendChild(cells);
      wrap.appendChild(row);
    });
  }

  function thisMondayForRange(d) {
    var x = new Date(d.getTime());
    x.setHours(0, 0, 0, 0);
    return new Date(x.getTime() - ((x.getDay() + 6) % 7) * 86400000);
  }

  function renderStatsHeat(stats, range) {
    heatStatsCache = stats;
    var weekView = $("weekView"), yearView = $("yearView"), emptyBox = $("heatEmpty");
    var legend = $("heatLegend"), yearLegend = $("yearLegend"), dayDetail = $("dayDetail");
    var title = $("heatTitle");
    var now = new Date();
    if (title) {
      title.textContent = range === 1
        ? "最近 1 周 · 一日一格"
        : (range === 26 ? "最近 6 个月 · 一格一周" : (now.getFullYear() + " 年 · 一格一周"));
    }
    // 同步范围分段按钮的选中态（否则标题与高亮会不同步）
    Array.prototype.forEach.call(document.querySelectorAll("#heatRange button[data-range]"), function (btn) {
      var on = Number(btn.dataset.range) === range;
      btn.classList.toggle("on", on);
      btn.setAttribute("aria-pressed", String(on));
    });
    if (!weekView || !yearView || !emptyBox) return;
    weekView.hidden = range !== 1;
    yearView.hidden = range === 1;
    legend.hidden = range !== 1;
    yearLegend.hidden = range === 1;
    if (range === 1) renderWeekDays(stats);
    else renderWeekGrid(stats, range);

    // 这段范围里有没有完成记录；没有也保留日历格，只在下方给温和引导（不再整卡清空）
    var rangeSum = 0, days = (stats && stats.days) || [];
    if (range === 1) {
      var td = new Date(); td.setHours(0, 0, 0, 0);
      var mon = thisMondayForRange(td);
      for (var i = 0; i < days.length; i++) {
        var dd = dateFromISO(days[i].date);
        if (dd.getTime() >= mon.getTime() && dd.getTime() <= td.getTime()) rangeSum += days[i].count || 0;
      }
    } else if (range === 26) {
      var start26 = new Date(thisMondayForRange(now).getTime() - 25 * 7 * 86400000);
      for (var j = 0; j < days.length; j++) {
        var d26 = dateFromISO(days[j].date);
        if (d26.getTime() >= start26.getTime() && d26.getTime() <= now.getTime()) rangeSum += days[j].count || 0;
      }
    } else {
      var ys = now.getFullYear() + "-01-01", ye = now.getFullYear() + "-12-31";
      for (var k = 0; k < days.length; k++) {
        if (days[k].date >= ys && days[k].date <= ye) rangeSum += days[k].count || 0;
      }
    }
    var quiet = rangeSum === 0;
    emptyBox.hidden = !quiet;
    if (quiet) {
      var noFoot = !stats || !stats.done;
      var tEl = $("heatEmptyTitle"), dEl = $("heatEmptyDesc");
      if (tEl) tEl.textContent = noFoot
        ? (range === 52 ? "今年的格子，慢慢填就好" : "这里还空着，没关系")
        : "这段时间还是空白";
      if (dEl) dEl.textContent = noFoot
        ? (range === 52
            ? "不用一下子排满一整年。完成一件小事，就会点亮一格；点未来周还能看已安排的截止任务。"
            : "完成一件小事，就会点亮一格。不用连续，也不用补卡，今天想开始就从一件最小的事写起。")
        : "空白不代表什么，也不用补。今天想开始的话，写下一件最小的事就好。";
    }
    // 考试倒计时：让长期规划在日历里也能看见（不打扰，只是提醒）
    var examNote = $("heatExamNote");
    if (examNote) {
      var ex = examParse(examRaw);
      if (ex) {
        var left = examDaysLeft(ex.date);
        examNote.hidden = false;
        examNote.textContent = left > 0
          ? "🎯 距离「" + ex.name + "」还有 " + left + " 天 · 按周慢慢准备就好"
          : (left === 0 ? "🎯 「" + ex.name + "」就是今天，按自己的节奏来" : "🎯 「" + ex.name + "」已经考完啦，辛苦了");
      } else {
        examNote.hidden = true;
        examNote.textContent = "";
      }
    }
  }
  /* ---------- 假条：提前预约休息日（每月 2 张；只能未来；可撤回未来） ---------- */
  function leaveDateText(iso, today) {
    var d = dateFromISO(iso);
    var base = (d.getMonth() + 1) + "月" + d.getDate() + "日 周" + dowCN(d);
    var diff = Math.round((new Date(iso + "T00:00:00").getTime() - new Date(today + "T00:00:00").getTime()) / 86400000);
    if (diff === 0) return base + " · 今天";
    if (diff === 1) return base + " · 明天";
    return base + " · 还有 " + diff + " 天";
  }
  function updateLeaveDateHint() {
    var hint = $("leaveDateHint");
    if (!hint) return;
    var input = $("leaveDate");
    var val = input && input.value ? input.value : "";
    var today = localTodayISO();
    if (!val) { hint.textContent = "先选一个未来的日期；今天和过去的日期都不行。"; return; }
    if (val <= today) { hint.textContent = "只能预约未来的休息日；当天和过去不能补。"; return; }
    var leaves = (lastStats && lastStats.leaves) || [];
    var used = leaves.filter(function (d) { return d.slice(0, 7) === val.slice(0, 7); }).length;
    hint.textContent = "所选 " + (Number(val.slice(5, 7))) + " 月已安排 " + used + " 天，还能贴 " + Math.max(0, 2 - used) + " 张。";
  }
  function renderLeaves(stats) {
    if (!$("leaveCard")) return;
    var today = localTodayISO();
    var leaves = (stats && stats.leaves) || [];
    var used = leaves.filter(function (d) { return d.slice(0, 7) === today.slice(0, 7); }).length;
    var left = Math.max(0, 2 - used);
    if ($("leaveQuota")) $("leaveQuota").textContent = left > 0 ? ("本月还有 " + left + " 张") : "本月 2 张已用完";
    var input = $("leaveDate");
    if (input) {
      input.min = addDays(1);
      input.max = addDays(365);
      if (input.value && (input.value <= today || leaves.indexOf(input.value) >= 0)) input.value = "";
    }
    var msg = $("leaveMsg");
    if (msg) { msg.hidden = true; msg.textContent = ""; }
    var list = $("leaveList");
    if (list) {
      list.innerHTML = "";
      var upcoming = leaves.filter(function (d) { return d >= today; });
      if (!upcoming.length) {
        list.appendChild(el("span", "leave-empty", "还没有预定的休息日；想歇的那天，提前给它贴一张。"));
      } else {
        upcoming.forEach(function (iso) {
          var row = el("span", "leave-item" + (iso === today ? " today" : ""));
          row.appendChild(el("span", "", "🌿 " + leaveDateText(iso, today)));
          if (iso === today) {
            row.appendChild(el("em", "", "今天安心歇"));
          } else {
            var cancel = el("button", "", "取消");
            cancel.type = "button";
            cancel.dataset.leaveCancel = iso;
            cancel.title = "撤回 " + iso + " 的假条";
            row.appendChild(cancel);
          }
          list.appendChild(row);
        });
      }
    }
    updateLeaveDateHint();
  }
  function submitLeave() {
    var input = $("leaveDate");
    var day = input ? input.value : "";
    var today = localTodayISO();
    var msg = $("leaveMsg");
    function fail(text) { if (msg) { msg.hidden = false; msg.textContent = text; } }
    if (!/^\d{4}-\d{2}-\d{2}$/.test(day)) { fail("先选一个想休息的日期。"); return; }
    if (day <= today) { fail("假条只能提前贴给未来的休息日；当天和过去不能补。"); return; }
    var used = ((lastStats && lastStats.leaves) || []).filter(function (d) { return d.slice(0, 7) === day.slice(0, 7); }).length;
    if (used >= 2) { fail("这个月的 2 张假条已经用完了。"); return; }
    var btn = $("leaveAdd");
    if (btn && btn.disabled) return;
    if (btn) { btn.disabled = true; btn.textContent = "正在贴…"; }
    api("/api/leave/add?date=" + encodeURIComponent(day) + "&today=" + encodeURIComponent(today)).then(function () {
      toast("假条贴好了 · 那一天可以安心休息 🌿", "ok");
      return openStats();
    }).catch(function (err) {
      fail((err && err.message) || "假条没贴上，请稍后再试");
    }).then(function () {
      if (btn) { btn.disabled = false; btn.textContent = "贴一张假条"; }
    });
  }

  function openStats() {
    var statsBtn = $("openStats");
    if (statsBtn && statsBtn.getAttribute("aria-disabled") === "true") {
      toast("先记下一条任务，完成任务后解锁进度足迹", "ok");
      return;
    }
    api("/api/stats?today=" + localTodayISO()).then(function (stats) {
      lastStats = stats;
      pendingMark = savedMark;
      setMarkVisual(savedMark);
      updateMarksUI(savedMark);
      statsRange = loadFootRange();

      var dt = new Date();
      $("statsDate").textContent = dt.getFullYear() + "年" + (dt.getMonth() + 1) + "月" + dt.getDate() + "日 周" +
        dowCN(dt) + " · 足迹按完成日统计";

      var days = stats.days || [];
      var todayCount = stats.todayDone || 0;
      var todayTotal = stats.todayTotal || 0;
      var ratio = todayTotal ? Math.round((todayCount / todayTotal) * 100) : 0;
      var si = streakInfoOfStats(stats);
      var streak = si.streak;
      var active12 = recentActiveDays(stats, 84);
      $("markConfirmMask").classList.remove("show");

      if (todayTotal === 0) {
        // 周期任务不设截止日、不计入「今日应完成」：只有周期任务时不再显示 0/0
        $("statsHint").innerHTML = "今天已完成 <b id=\"sumToday\">" + todayCount + "</b> 件小事 · 今天没有到期的任务<span class=\"rate-wrap\">（随手记和周期任务不设截止日，不计入应完成）</span>";
      } else {
        $("statsHint").innerHTML = "今天已完成 <b id=\"sumToday\">" + todayCount + "</b>/<b id=\"sumTotal\">" + todayTotal + "</b> 项<span class=\"rate-wrap\"> · 完成率 <span class=\"rate\" id=\"sumRate\">" + ratio + "%</span>" +
          "<span class=\"progress\" aria-hidden=\"true\"><i id=\"sumBar\" style=\"width:" + ratio + "%\"></i></span></span>";
      }

      animateNumber($("statToday"), todayCount, "", 520);
      animateNumber($("statStreak"), streak, "", 620);
      animateNumber($("statTotal"), stats.done12w || 0, "", 660);
      animateNumber($("statActive"), active12, "", 600);
      animateNumber($("statBest"), stats.bestStreak || 0, "", 720);
      $("statTodaySub").textContent = "共 " + todayTotal + " 项";
      if ($("statStreakSub")) $("statStreakSub").textContent = si.leavesUsed > 0 ? ("含 " + si.leavesUsed + " 张假条衔接") : "断了也没关系";
      renderLeaves(stats);
      renderStatsHeat(stats, statsRange);
      loadMoodTrend();

      // 连着写 7 / 30 天，盖一枚金色纪念印并撒纸屑
      var badge = $("milestone");
      if (badge) {
        var milestoneDays = streak >= 30 ? 30 : streak >= 7 ? 7 : 0;
        if (milestoneDays) {
          badge.innerHTML = "<div><b>连着写 " + streak + " 天</b>好习惯纪念印</div>";
          badge.classList.add("show");
          var celebrateKey = "tj_celebrated_" + milestoneDays;
          var stampDay = new Date().toDateString();
          if (localStorage.getItem(celebrateKey) !== stampDay) {
            localStorage.setItem(celebrateKey, stampDay);
            spawnConfetti();
          }
        } else {
          badge.classList.remove("show");
        }
      }
      $("statsModal").classList.add("show");
    }).catch(function (err) { setStatus(err.message, "err"); });
  }
  function hideUndoBar() {
    if ($("undoBar")) $("undoBar").hidden = true;
    if (undoMarkTimer) { clearTimeout(undoMarkTimer); undoMarkTimer = null; }
  }
  function closeStats() {
    $("statsModal").classList.remove("show");
    $("markConfirmMask").classList.remove("show");
    // 未保存的印记预览回退为已保存的样式
    pendingMark = savedMark;
    setMarkVisual(savedMark);
    updateMarksUI(savedMark);
  }

  $("openStats").addEventListener("click", openStats);
  if ($("statsCloseX")) $("statsCloseX").addEventListener("click", closeStats);
  $("statsModal").addEventListener("click", function (event) {
    if (event.target === this) closeStats();
  });
  if ($("heatRange")) {
    $("heatRange").addEventListener("click", function (event) {
      var btn = event.target.closest("button[data-range]");
      if (!btn) return;
      statsRange = Number(btn.dataset.range) || 1;
      if (!footRangeValid(statsRange)) statsRange = 1;
      saveFootRange(statsRange); // 记住偏好：下次打开/换设备仍停在这个视图
      renderStatsHeat(heatStatsCache, statsRange);
    });
  }
  if ($("leaveAdd")) $("leaveAdd").addEventListener("click", submitLeave);
  if ($("leaveDate")) $("leaveDate").addEventListener("change", updateLeaveDateHint);
  if ($("leaveList")) {
    $("leaveList").addEventListener("click", function (event) {
      var btn = event.target.closest("button[data-leave-cancel]");
      if (!btn) return;
      var day = btn.dataset.leaveCancel;
      if (!window.confirm("撤回 " + day.slice(5) + " 这一天的假条？撤回后如果那天没有完成，就不再帮忙衔接连续。")) return;
      api("/api/leave/cancel?date=" + encodeURIComponent(day) + "&today=" + encodeURIComponent(localTodayISO())).then(function () {
        toast("已撤回假条", "ok");
        return openStats();
      }).catch(function (err) { setStatus((err && err.message) || "撤回失败，请稍后再试", "err"); });
    });
  }
  if ($("statsSave")) {
    $("statsSave").addEventListener("click", function () {
      if (pendingMark !== savedMark) {
        if (lastStats && !lastStats.done) {
          toast("先完成今天的第一项任务吧", "ok");
          return;
        }
        $("confirmMark").textContent = MARK_NAME[pendingMark] || MARK_NAME.dot;
        $("markConfirmMask").classList.add("show");
        return;
      }
      closeStats();
    });
  }
  if ($("markCancel")) {
    $("markCancel").addEventListener("click", function () { $("markConfirmMask").classList.remove("show"); });
  }
  if ($("markConfirm")) {
    $("markConfirm").addEventListener("click", function () {
      var previous = savedMark;
      var next = pendingMark;
      applyMarks(next);
      $("markConfirmMask").classList.remove("show");
      $("statsModal").classList.remove("show");
      if ($("undoBar")) {
        $("undoBar").hidden = false;
        $("undoText").textContent = "已保存并关闭，5 秒内可撤销";
        if (undoMarkTimer) clearTimeout(undoMarkTimer);
        undoMarkTimer = setTimeout(function () { hideUndoBar(); }, 5000);
      }
      if ($("undoBtn")) {
        $("undoBtn").onclick = function () {
          applyMarks(previous);
          hideUndoBar();
          toast("已撤销，恢复为「" + (MARK_NAME[previous] || "圆点") + "」", "ok");
        };
      }
    });
  }
  if ($("statsWeekly")) {
    $("statsWeekly").addEventListener("click", function () {
      $("statsModal").classList.remove("show");
      openWeekly();
    });
  }
  if ($("ddGo")) {
    $("ddGo").addEventListener("click", function () {
      $("statsModal").classList.remove("show");
      $("title").focus();
    });
  }
  if ($("ddReport")) {
    $("ddReport").addEventListener("click", function () {
      $("statsModal").classList.remove("show");
      if (typeof openWeekly === "function") openWeekly(); // 按周复盘：直接打开周报（可切换上一周）
    });
  }
  if ($("heatEmptyCta")) {
    $("heatEmptyCta").addEventListener("click", function () {
      $("statsModal").classList.remove("show");
      $("title").focus();
    });
  }
  if ($("heatEmptyPlan")) {
    $("heatEmptyPlan").addEventListener("click", function () {
      $("statsModal").classList.remove("show");
      if (typeof openPlanModal === "function") openPlanModal();
    });
  }  $("pomo").addEventListener("click", function (event) {
    if (event.target === this) closePomo();
  });

  /* ---------- 提醒（轻提示条 + 非打断式清单） ---------- */
  var lastTasksCache = [];
  var dueDismissed = "";
  try { dueDismissed = localStorage.getItem("tj_due_dismiss") || ""; } catch (err) {}

  function dueParts(tasks) {
    var todayStr = today();
    var overdue = [], dueToday = [];
    (tasks || []).forEach(function (task) {
      if (task.done || !task.due || task.repeat) return;
      if (task.due < todayStr) overdue.push(task);
      else if (task.due === todayStr) dueToday.push(task);
    });
    return { overdue: overdue, dueToday: dueToday };
  }

  // 首页顶部轻提示：只列真正过期的任务；今天到期的单独温和提示，不再弹窗打断
  function updateDueBanner(tasks) {
    lastTasksCache = tasks || [];
    if (typeof renderTagBar === "function") { try { renderTagBar(); } catch (err) {} }
    var banner = $("dueBanner");
    if (!banner) return;
    if (document.body.classList.contains("gentle-hide-due") || gentleDue) {
      banner.hidden = true;
      banner.innerHTML = "";
      return;
    }
    var parts = dueParts(lastTasksCache);
    var hasAny = parts.overdue.length || parts.dueToday.length;
    if (!hasAny || dueDismissed === today()) {
      banner.hidden = true;
      banner.innerHTML = "";
      return;
    }
    banner.innerHTML = "";
    banner.hidden = false;
    banner.classList.toggle("overdue", parts.overdue.length > 0);
    var main = document.createElement("button");
    main.type = "button";
    main.className = "due-main";
    var text;
    if (parts.overdue.length) {
      text = "有 " + parts.overdue.length + " 项已过原定日期，不急，一件件来" +
        (parts.dueToday.length ? "；今天还有 " + parts.dueToday.length + " 项" : "");
    } else {
      text = "今天有 " + parts.dueToday.length + " 项在等你，先挑一件最小的";
    }
    main.innerHTML = '<span class="due-ic">' + (parts.overdue.length ? "🌤" : "📌") + '</span><span class="due-text">' + text + '</span><span class="due-go">看看 ›</span>';
    main.addEventListener("click", openReminder);
    banner.appendChild(main);
    var close = document.createElement("button");
    close.type = "button";
    close.className = "due-x";
    close.setAttribute("aria-label", "今天先不提醒");
    close.title = "今天先不提醒";
    close.textContent = "×";
    close.addEventListener("click", function () {
      dueDismissed = today();
      try { localStorage.setItem("tj_due_dismiss", dueDismissed); } catch (err) {}
      banner.hidden = true;
    });
    banner.appendChild(close);
  }

  // 点「看看」或首页提示才展开：只列真正过期的任务；没有逾期才列今天到期的
  function openReminder() {
    var parts = dueParts(lastTasksCache);
    var onlyOverdue = parts.overdue.length > 0;
    var list = onlyOverdue ? parts.overdue : parts.dueToday;
    if (!list.length) { closeReminder(); return; }
    $("remindIcon").textContent = onlyOverdue ? "🌤" : "📌";
    $("remindTitleText").textContent = onlyOverdue
      ? "有 " + parts.overdue.length + " 项已过原定日期，不急"
      : "今天有 " + parts.dueToday.length + " 项在等你";
    $("remindTitle").classList.remove("urgent");
    $("remindHint").textContent = onlyOverdue
      ? (parts.dueToday.length
          ? "这里只列已过原定日期的任务；今天到期的 " + parts.dueToday.length + " 项留在今日清单里。先挑一件最想处理的就好。"
          : "只列已过原定日期的任务。先挑一件最想处理的，其他的明天再说也行。")
      : "做完一件划掉一件，慢慢来。";
    var listEl = $("remindList");
    listEl.innerHTML = "";
    list.sort(function (a, b) { return a.due < b.due ? -1 : a.due > b.due ? 1 : 0; });
    list.forEach(function (task) {
      var li = document.createElement("li");
      li.className = "remind-item";
      li.dataset.id = String(task.id);
      var check = el("button", "remind-check", "✓");
      check.type = "button";
      check.title = "标为完成";
      check.addEventListener("click", function (event) {
        event.stopPropagation();
        if (check.classList.contains("done")) return;
        check.classList.add("done");
        li.classList.add("completed");
        api("/api/done?id=" + task.id).then(function () {
          return refresh();
        }).then(function () {
          li.classList.add("leaving");
          setTimeout(function () {
            li.remove();
            updateRemindMore();
            if (!$("remindList").children.length) closeReminder();
          }, 420);
        }).catch(function (err) {
          check.classList.remove("done");
          li.classList.remove("completed");
          setStatus(err.message, "err");
        });
      });
      var body = el("div", "remind-body");
      body.appendChild(el("div", "remind-title", task.title));
      var when = el("div", "remind-when");
      if (onlyOverdue) when.classList.add("overdue");
      when.textContent = onlyOverdue
        ? "已过 · " + task.due.slice(5)
        : "今天到期";
      body.appendChild(when);
      li.appendChild(check);
      li.appendChild(body);
      li.addEventListener("click", function (event) {
        if (event.target.closest(".remind-check")) return;
        closeReminder();
        jumpToTask(task.id);
      });
      listEl.appendChild(li);
    });
    updateRemindMore();
    $("reminder").classList.add("show");
  }
  function updateRemindMore() {
    var count = $("remindList").children.length;
    var more = $("remindMore");
    if (!more) return;
    more.hidden = count <= 3;
    more.textContent = count > 3 ? "共 " + count + " 项，可在框内滚动查看" : "";
  }

  // 关掉弹窗，滚到列表里的那条并闪一下
  function jumpToTask(id) {
    var row = document.querySelector('#tasks li[data-id="' + id + '"]');
    if (!row) {
      refresh().then(function () {
        var again = document.querySelector('#tasks li[data-id="' + id + '"]');
        if (again) highlightRow(again);
      }).catch(function () {});
      return;
    }
    highlightRow(row);
  }

  function highlightRow(row) {
    row.scrollIntoView({ behavior: "smooth", block: "center" });
    row.classList.remove("flash");
    void row.offsetWidth;
    row.classList.add("flash");
    setTimeout(function () { row.classList.remove("flash"); }, 2400);
  }

  function closeReminder() { $("reminder").classList.remove("show"); }
  $("remindClose").addEventListener("click", function () {
    var first = $("remindList").querySelector(".remind-item");
    var id = first ? Number(first.dataset.id) : 0;
    closeReminder();
    if (id) jumpToTask(id);
  });
  if ($("remindLater")) $("remindLater").addEventListener("click", closeReminder);
  $("reminder").addEventListener("click", function (event) {
    if (event.target === this) closeReminder();
  });
  document.addEventListener("keydown", function (event) {
    if (event.key !== "Escape") return;
    closeReminder();
    closeDrawer();
    closeTrash();
    closeTags();
    closeBuddies();
    closeLetters();
    closeShared();
    closePomo();
    closeLightbox();
    closeImport();
    $("reviewModal").classList.remove("show");
    if ($("shareModal") && $("shareModal").classList.contains("show")) { $("shareModal").classList.remove("show"); return; }
    if ($("markConfirmMask") && $("markConfirmMask").classList.contains("show")) {
      $("markConfirmMask").classList.remove("show");
      return;
    }
    if ($("statsModal") && $("statsModal").classList.contains("show")) {
      closeStats();
      return;
    }
    $("deskModal").classList.remove("show");
  });

  /* ---------- 日期样式 ---------- */
  function syncDateStyle(input) {
    input.classList.toggle("filled", !!input.value);
  }
  ["due", "target"].forEach(function (id) {
    var input = $(id);
    input.addEventListener("input", function () { syncDateStyle(input); });
    input.addEventListener("change", function () { syncDateStyle(input); });
  });

  /* ---------- 手账表面装饰 ---------- */
  var decorItems = [];

  function persistDecor(item) {
    var query = "?name=" + encodeURIComponent(item.name) +
                "&x=" + item.x.toFixed(2) + "&y=" + item.y.toFixed(2) +
                "&scale=" + item.scale.toFixed(2) + "&rot=" + item.rot.toFixed(2);
    return api("/api/decor/update" + query).then(function (data) {
      decorItems = data.items;
    }).catch(function (err) { setStatus(err.message, "err"); });
  }

  function selectDecor(box) {
    Array.prototype.forEach.call($("decorLayer").querySelectorAll(".decor"), function (node) {
      node.classList.remove("selected");
    });
    if (box) box.classList.add("selected");
  }

  $("decorLayer").addEventListener("pointerdown", function (event) {
    if (!event.target.closest(".decor")) selectDecor(null);
  });

  function renderDecor() {
    var layer = $("decorLayer");
    layer.innerHTML = "";

    decorItems.forEach(function (item) {
      var box = el("div", "decor");
      box.style.left = item.x + "%";
      box.style.top = item.y + "%";
      box.style.width = Math.round(150 * item.scale) + "px";
      box.style.transform = "translate(-50%, -50%) rotate(" + item.rot + "deg)";

      var img = document.createElement("img");
      img.src = "/decor?name=" + encodeURIComponent(item.name);
      img.alt = "";
      img.draggable = false;
      box.appendChild(img);

      var tools = el("div", "decor-tools");
      var bigger = el("button", "", "＋");
      bigger.type = "button";
      bigger.title = "放大";
      bigger.addEventListener("click", function () {
        item.scale = Math.min(3, item.scale + 0.15);
        box.style.width = Math.round(150 * item.scale) + "px";
        persistDecor(item);
      });
      var smaller = el("button", "", "－");
      smaller.type = "button";
      smaller.title = "缩小";
      smaller.addEventListener("click", function () {
        item.scale = Math.max(0.3, item.scale - 0.15);
        box.style.width = Math.round(150 * item.scale) + "px";
        persistDecor(item);
      });
      var remove = el("button", "", "✕");
      remove.type = "button";
      remove.title = "移除装饰";
      remove.addEventListener("click", function () {
        api("/api/decor/remove?name=" + encodeURIComponent(item.name))
          .then(function (data) { decorItems = data.items; renderDecor(); })
          .catch(function (err) { setStatus(err.message, "err"); });
      });
      tools.appendChild(bigger);
      tools.appendChild(smaller);
      tools.appendChild(remove);
      box.appendChild(tools);

      // 右下角手柄：拖动改大小
      var handle = el("span", "decor-resize");
      handle.title = "拖动调整大小";      box.appendChild(handle);

      // 左上角手柄：拖动旋转
      var rotateHandle = el("span", "decor-rotate", "↻");
      rotateHandle.title = "拖动旋转";
      box.appendChild(rotateHandle);
      rotateHandle.addEventListener("pointerdown", function (event) {
        event.stopPropagation();
        event.preventDefault();
        selectDecor(box);
        var rect = box.getBoundingClientRect();
        var centerX = rect.left + rect.width / 2;
        var centerY = rect.top + rect.height / 2;
        try { rotateHandle.setPointerCapture(event.pointerId); } catch (err) {}

        function move(moveEvent) {
          var angle = Math.atan2(moveEvent.clientY - centerY, moveEvent.clientX - centerX) * 180 / Math.PI;
          item.rot = Math.round((angle + 90) * 10) / 10;
          box.style.transform = "translate(-50%, -50%) rotate(" + item.rot + "deg)";
        }
        function up() {
          rotateHandle.removeEventListener("pointermove", move);
          rotateHandle.removeEventListener("pointerup", up);
          persistDecor(item);
        }
        rotateHandle.addEventListener("pointermove", move);
        rotateHandle.addEventListener("pointerup", up);
      });
      handle.addEventListener("pointerdown", function (event) {
        event.stopPropagation();
        event.preventDefault();
        selectDecor(box);
        var startX = event.clientX;
        var startWidth = 150 * item.scale;
        try { handle.setPointerCapture(event.pointerId); } catch (err) {}

        function move(moveEvent) {
          var width = startWidth + (moveEvent.clientX - startX);
          width = Math.max(40, Math.min(600, width));
          item.scale = width / 150;
          box.style.width = Math.round(width) + "px";
        }
        function up() {
          handle.removeEventListener("pointermove", move);
          handle.removeEventListener("pointerup", up);
          persistDecor(item);
        }
        handle.addEventListener("pointermove", move);
        handle.addEventListener("pointerup", up);
      });

      box.addEventListener("pointerdown", function (event) {
        if (event.target.closest(".decor-tools")) return;
        selectDecor(box);
        var rect = layer.getBoundingClientRect();
        var startX = event.clientX;
        var startY = event.clientY;
        var originX = item.x;
        var originY = item.y;
        try { box.setPointerCapture(event.pointerId); } catch (err) {}

        function move(moveEvent) {
          var nextX = originX + (moveEvent.clientX - startX) / rect.width * 100;
          var nextY = originY + (moveEvent.clientY - startY) / rect.height * 100;
          item.x = Math.max(-30, Math.min(130, nextX));
          item.y = Math.max(-30, Math.min(130, nextY));
          box.style.left = item.x + "%";
          box.style.top = item.y + "%";
        }
        function up() {
          box.removeEventListener("pointermove", move);
          box.removeEventListener("pointerup", up);
          persistDecor(item);
        }
        box.addEventListener("pointermove", move);
        box.addEventListener("pointerup", up);
        event.preventDefault();
      });

      layer.appendChild(box);
    });
  }

  function loadDecor() {
    return api("/api/decor").then(function (data) {
      decorItems = data.items;
      renderDecor();
      // 还没有装饰时，让右下角按钮跳一下，提示可以贴图
      var fab = $("decorFab");
      if (!decorItems.length && !fab.dataset.seen) {
        fab.dataset.seen = "1";
        fab.classList.add("pulse");
      }
    }).catch(function (err) { setStatus(err.message, "err"); });
  }

  /* ---------- 纸面风格 ---------- */
  var PAPER_NAME = { plain: "默认", lined: "横线本", grid: "方格本", kraft: "牛皮纸", white: "纯白手绘" };
  function applyPaper(kind, silent) {
    var key = PAPER_NAME[kind] ? kind : "plain";
    document.body.classList.remove("theme-lined", "theme-grid", "theme-kraft", "theme-white");
    if (key !== "plain") document.body.classList.add("theme-" + key);
    localStorage.setItem("tj_paper", key);
    Array.prototype.forEach.call(document.querySelectorAll("#paperMenu button[data-paper]"), function (btn) {
      btn.setAttribute("aria-pressed", String((btn.dataset.paper || "plain") === key));
    });
    if (!silent) api("/api/prefs?paper=" + encodeURIComponent(key)).catch(function () {});
  }
  applyPaper(localStorage.getItem("tj_paper") || "plain");

  /* ---------- 打卡印记形状 ---------- */
  var MARK_NAME = { dot: "圆点", heart: "爱心", clover: "花朵", paw: "爪印", star: "星星" };
  var MARK_SYMBOL = { dot: "●", heart: "♥", clover: "✿", paw: "爪", star: "★" };
  var savedMark = localStorage.getItem("tj_marks") || "dot";
  var pendingMark = savedMark;
  var undoMarkTimer = null;

  function setMarkVisual(kind) {
    var key = MARK_NAME[kind] ? kind : "dot";
    document.body.classList.remove("marks-heart", "marks-clover", "marks-paw", "marks-star");
    if (key !== "dot") document.body.classList.add("marks-" + key);
  }
  function updateMarksUI(kind) {
    var key = MARK_NAME[kind] ? kind : "dot";
    var row = $("marksRow");
    if (row) {
      Array.prototype.forEach.call(row.querySelectorAll("button[data-mark]"), function (btn) {
        btn.setAttribute("aria-pressed", String(btn.dataset.mark === key));
      });
    }
    if ($("markPreview")) $("markPreview").textContent = MARK_SYMBOL[key];
    if ($("markName")) $("markName").textContent = MARK_NAME[key];
    if ($("confirmMark")) $("confirmMark").textContent = MARK_NAME[key];
  }
  function applyMarks(kind, options) {
    var key = MARK_NAME[kind] ? kind : "dot";
    setMarkVisual(key);
    updateMarksUI(key);
    var persist = !options || options.persist !== false;
    if (!persist) return;
    savedMark = key;
    localStorage.setItem("tj_marks", key);
    if (window.TJ_MULTI) api("/api/prefs?mark=" + key).catch(function () {});
  }
  applyMarks(savedMark);
  if ($("marksRow")) {
    $("marksRow").addEventListener("click", function (event) {
      var btn = event.target.closest("button[data-mark]");
      if (!btn) return;
      pendingMark = btn.dataset.mark;
      setMarkVisual(pendingMark);
      updateMarksUI(pendingMark);
    });
  }
  // 里程碑撒纸屑
  function spawnConfetti() {
    if (window.__liteMode || fxMode !== "full") return; // 只有主动选「盖章 + 小纸屑」时才撒
    var colors = ["#d1735a", "#e8a88e", "#f2d3c2", "#d9a441", "#b5534a", "#f6e6a8"];
    for (var i = 0; i < 36; i++) {
      var piece = document.createElement("span");
      piece.className = "confetti";
      piece.style.left = (Math.random() * 100).toFixed(1) + "vw";
      piece.style.background = colors[i % colors.length];
      piece.style.setProperty("--dx", (Math.random() * 160 - 80).toFixed(0) + "px");
      piece.style.setProperty("--rot", (Math.random() * 720 + 180).toFixed(0) + "deg");
      piece.style.animationDuration = (1.6 + Math.random() * 1.2).toFixed(2) + "s";
      piece.style.animationDelay = (Math.random() * 0.35).toFixed(2) + "s";
      document.body.appendChild(piece);
      (function (node) {
        setTimeout(function () { node.remove(); }, 3400);
      })(piece);
    }
  }

  $("decorFab").addEventListener("click", function (event) {
    this.classList.remove("pulse");
    event.stopPropagation();
    $("paperMenu").hidden = !$("paperMenu").hidden;
  });
  $("paperMenu").addEventListener("click", function (event) {
    var btn = event.target.closest("button[data-paper]");
    if (btn) applyPaper(btn.dataset.paper);
  });
  $("decorPick").addEventListener("click", function () {
    $("paperMenu").hidden = true;
    $("decorInput").click();
  });
  document.addEventListener("click", function (event) {
    if (!event.target.closest(".paper-menu") && !event.target.closest("#decorFab")) {
      $("paperMenu").hidden = true;
    }
  });

  $("decorInput").addEventListener("change", function () {
    var files = Array.prototype.slice.call(this.files || []);
    if (!files.length) return;

    var chain = Promise.resolve();
    files.forEach(function (file) {
      chain = chain.then(function () {
        return fetch("/api/decor?name=" + encodeURIComponent(file.name),
                     { method: "POST", body: file, headers: { "X-CSRF": csrfToken() } })
          .then(redirectIfUnauthorized);
      });
    });
    chain.then(function () {
      $("decorInput").value = "";
      return loadDecor();
    }).then(function () {
      var last = decorItems[decorItems.length - 1];
      if (last && !last.rot) {
        last.rot = Math.round((Math.random() * 6 - 3) * 10) / 10;
        return persistDecor(last);
      }
    }).catch(function (err) { setStatus(err.message, "err"); });
  });

  /* ---------- 弹窗拖动 ---------- */
  function makeDraggable(card) {
    if (!card) return;
    var drag = { on: false, sx: 0, sy: 0, tx: 0, ty: 0 };

    card.addEventListener("pointerdown", function (event) {
      if (event.button !== 0) return;
      if (event.target.closest("input, textarea, select, button, a, label")) return;
      drag.on = true;
      drag.sx = event.clientX;
      drag.sy = event.clientY;
      drag.tx = parseFloat(card.style.getPropertyValue("--tx")) || 0;
      drag.ty = parseFloat(card.style.getPropertyValue("--ty")) || 0;
      card.classList.add("dragging");
      try { card.setPointerCapture(event.pointerId); } catch (err) {}
      event.preventDefault();
    });

    card.addEventListener("pointermove", function (event) {
      if (!drag.on) return;
      card.style.setProperty("--tx", (drag.tx + event.clientX - drag.sx) + "px");
      card.style.setProperty("--ty", (drag.ty + event.clientY - drag.sy) + "px");
    });

    function stop(event) {
      if (!drag.on) return;
      drag.on = false;
      card.classList.remove("dragging");
      try { card.releasePointerCapture(event.pointerId); } catch (err) {}
    }
    card.addEventListener("pointerup", stop);
    card.addEventListener("pointercancel", stop);
  }

  ["reminder", "reviewModal", "statsModal", "pomo"].forEach(function (id) {
    var box = $(id);
    if (!box) return;
    makeDraggable(box.querySelector(".modal") || box.querySelector(".pomo-card"));
  });

  /* ---------- 列表状态：骨架屏 / 失败重试 / Toast ---------- */
  function showSkeleton() {
    tasksEl.innerHTML = "";
    for (var i = 0; i < 4; i++) {
      var sk = el("li", "skeleton-row");
      sk.setAttribute("aria-hidden", "true");
      sk.appendChild(el("div", "skeleton-line " + (i % 2 ? "w60" : "w60")));
      sk.appendChild(el("div", "skeleton-line w30"));
      tasksEl.appendChild(sk);
    }
  }

  function setLoadState(text, cls, showRetry) {
    var bar = $("loadState"), label = $("loadStateText"), retry = $("loadRetry");
    if (!bar) return;
    bar.hidden = !text;
    bar.className = "load-state" + (cls ? " " + cls : "");
    if (label) label.textContent = text || "";
    if (retry) retry.hidden = !showRetry;
  }
  function hideLoadState() {
    var bar = $("loadState");
    if (bar) { bar.hidden = true; bar.className = "load-state"; }
    if ($("loadRetry")) $("loadRetry").hidden = true;
  }
  if ($("loadRetry")) {
    $("loadRetry").addEventListener("click", function () {
      bootstrapLoad().catch(function () {});
    });
  }

  function showLoadError(message) {
    tasksEl.innerHTML = "";
    var box = el("div", "load-error");
    box.appendChild(el("div", "art", "手账暂时没翻开"));
    box.appendChild(el("div", "hint", message || "网络开了小差。"));
    var isNet = /连不上|超时|网络/.test(message || "");
    var isServer = /服务器|HTTP 5/.test(message || "");
    box.appendChild(el("div", "hint", isNet
      ? "请检查 Wi-Fi / 流量；恢复后点「再试一次」。如果你之前同步过，断网时会先显示离线快照。"
      : (isServer ? "这不是你的操作问题：服务器暂时忙不过来。稍后再试；如果持续出现，把这条提示（含 HTTP 状态码）告诉管理员。" : "可以先点「再试一次」；如果一直这样，检查网络或稍后再来。")));
    var actions = el("div", "actions-row");
    var retry = el("button", "", "再试一次");
    retry.type = "button";
    retry.addEventListener("click", function () { bootstrapLoad().catch(function () {}); });
    actions.appendChild(retry);
    var backup = el("button", "", "打开备份与恢复");
    backup.type = "button";
    backup.addEventListener("click", function () { openBackupModal(); });
    actions.appendChild(backup);
    box.appendChild(actions);
    tasksEl.appendChild(box);
  }
  var toastTimer = null;
  function toast(text, kind) {
    var node = $("toast");
    if (!node) return;
    node.textContent = text;
    node.className = "toast show" + (kind ? " " + kind : "");
    clearTimeout(toastTimer);
    toastTimer = setTimeout(function () { node.className = "toast"; }, 2400);
  }
  // 移动端「更多」里的页面入口
  [["menuReview", "openReview"], ["menuTags", "openTags"], ["menuStats", "openStats"], ["menuBuddies", "openBuddies"], ["menuLetters", "openLetters"], ["menuShared", "openShared"]].forEach(function (pair) {
    var trigger = $(pair[0]);
    if (!trigger) return;
    trigger.addEventListener("click", function () {
      var menu = $("moreMenu");
      if (menu) menu.hidden = true;
      $(pair[1]).click();
    });
  });
  // 移动端：底部 Tab 与首页快捷卡
  if ($("bottomNav")) {
    $("bottomNav").addEventListener("click", function (event) {
      var btn = event.target.closest(".bn-item");
      if (!btn) return;
      var key = btn.dataset.btab;
      if (key === "home") {
        closeAllDrawers();
        setTabActive("");
        window.scrollTo({ top: 0, behavior: "smooth" });
        return;
      }
      if (key === "stats") { openStats(); return; }
      if (key === "buddies") { openBuddies(); return; }
      if (key === "letters") { openLetters(); return; }
      if (key === "more") {
        closeAllDrawers();
        setTabActive("");
        $("moreMenu").hidden = false;
        syncBottomNav("more");
      }
    });
  }
  if ($("mqReview")) $("mqReview").addEventListener("click", openReview);
  if ($("mqStats")) $("mqStats").addEventListener("click", openStats);
  if ($("mqBuddies")) $("mqBuddies").addEventListener("click", openBuddies);
  if ($("menuDecor")) {
    $("menuDecor").addEventListener("click", function () {
      $("moreMenu").hidden = true;
      // 等这次点击冒泡结束再打开纸面菜单，避免被 document 的「点外面关闭」立刻收起
      setTimeout(function () { if ($("paperMenu")) $("paperMenu").hidden = false; }, 0);
    });
  }
  /* ---------- 自定义排序：拖拽 ---------- */
  var dragTaskId = 0;

  function applyCustomMode() {
    var custom = state.sort === "custom";
    document.body.classList.toggle("custom-sort", custom);
    Array.prototype.forEach.call(tasksEl.querySelectorAll("li[data-id]"), function (li) {
      li.draggable = custom;
      if (custom) li.tabIndex = 0; else li.removeAttribute("tabindex");
    });
    updateCustomHint();
  }
  tasksEl.addEventListener("dragstart", function (event) {
    var li = event.target.closest("li[data-id]");
    if (!li || state.sort !== "custom") return;
    dragTaskId = Number(li.dataset.id);
    li.classList.add("dragging");
    event.dataTransfer.effectAllowed = "move";
    try { event.dataTransfer.setData("text/plain", String(dragTaskId)); } catch (err) {}
  });

  tasksEl.addEventListener("dragend", function (event) {
    var li = event.target.closest("li[data-id]");
    if (li) li.classList.remove("dragging");
    Array.prototype.forEach.call(tasksEl.children, function (node) {
      node.classList.remove("drop-above", "drop-below");
    });
    dragTaskId = 0;
  });

  tasksEl.addEventListener("dragover", function (event) {
    if (state.sort !== "custom" || !dragTaskId) return;
    var li = event.target.closest("li[data-id]");
    if (!li) return;
    event.preventDefault();
    var rect = li.getBoundingClientRect();
    var above = event.clientY < rect.top + rect.height / 2;
    Array.prototype.forEach.call(tasksEl.children, function (node) {
      node.classList.remove("drop-above", "drop-below");
    });
    li.classList.add(above ? "drop-above" : "drop-below");
  });

  tasksEl.addEventListener("drop", function (event) {
    if (state.sort !== "custom" || !dragTaskId) return;
    var li = event.target.closest("li[data-id]");
    if (!li) return;
    event.preventDefault();
    var targetId = Number(li.dataset.id);
    if (targetId === dragTaskId) return;
    var rect = li.getBoundingClientRect();
    var above = event.clientY < rect.top + rect.height / 2;
    var order = Array.prototype.map.call(tasksEl.querySelectorAll("li[data-id]"), function (node) {
      return Number(node.dataset.id);
    });
    order = order.filter(function (id) { return id !== dragTaskId; });
    var at = order.indexOf(targetId);
    order.splice(above ? at : at + 1, 0, dragTaskId);
    api("/api/reorder?order=" + order.join(",") + "&today=" + localTodayISO()).then(function () {
      toast("顺序已保存", "ok");
      return refresh();
    }).then(function () {
      setTimeout(function () {
        var moved = tasksEl.querySelector('li[data-id="' + dragTaskId + '"]');
        if (moved) moved.classList.add("drop-anim");
      }, 30);
    }).catch(function (err) { setStatus(err.message, "err"); });
  });

  /* ---------- 右键菜单 ---------- */
  var contextTask = null;

  function hideContextMenu() { $("contextMenu").hidden = true; }

  tasksEl.addEventListener("contextmenu", function (event) {
    var li = event.target.closest("li[data-id]");
    if (!li) return;
    event.preventDefault();
    var id = Number(li.dataset.id);
    var task = null;
    for (var i = 0; i < lastList.length; i++) {
      if (lastList[i].id === id) { task = lastList[i]; break; }
    }
    if (!task && typeof taskOfId === "function") task = taskOfId(id);
    if (!task) return;
    contextTask = task;
    var menu = $("contextMenu");
    menu.hidden = false;
    var w = menu.offsetWidth || 170;
    var h = menu.offsetHeight || 150;
    menu.style.left = Math.min(event.clientX, window.innerWidth - w - 8) + "px";
    menu.style.top = Math.min(event.clientY, window.innerHeight - h - 8) + "px";
  });

  document.addEventListener("click", function (event) {
    if (!event.target.closest("#contextMenu")) hideContextMenu();
  });
  document.addEventListener("keydown", function (event) {
    if (event.key === "Escape") hideContextMenu();
  });

  $("contextMenu").addEventListener("click", function (event) {
    var button = event.target.closest("button[data-act]");
    if (!button || !contextTask) return;
    var task = contextTask;
    var act = button.dataset.act;
    hideContextMenu();
    if (act === "copy") {
      var text = task.title;
      if (navigator.clipboard && navigator.clipboard.writeText) {
        navigator.clipboard.writeText(text).then(function () { toast("标题已复制", "ok"); });
      } else {
        var area = document.createElement("textarea");
        area.value = text;
        document.body.appendChild(area);
        area.select();
        try { document.execCommand("copy"); toast("标题已复制", "ok"); } catch (err) {}
        area.remove();
      }
    } else if (act === "delete") {
      api("/api/remove?id=" + task.id).then(function () {
        toast("已删除「" + task.title + "」", "ok");
        return refresh();
      }).catch(function (err) { setStatus(err.message, "err"); });
    } else if (act === "due") {
      var due = window.prompt("截止日期（YYYY-MM-DD，留空清除）", task.due || "");
      if (due === null) return;
      api("/api/update?id=" + task.id + "&due=" + encodeURIComponent(due.trim() || "-"))
        .then(function () { return refresh(); })
        .catch(function (err) { setStatus(err.message, "err"); });
    } else if (act === "priority") {
      var next = task.priority === 3 ? 1 : task.priority + 1;
      api("/api/update?id=" + task.id + "&priority=" + next)
        .then(function () { return refresh(); })
        .catch(function (err) { setStatus(err.message, "err"); });
    }
  });
  /* ---------- 小确幸 / 字体 / 专注模式 ---------- */
  var QUOTES = [
    "今天也要好好吃饭呀",
    "慢慢来，比较快",
    "先完成，再完美",
    "把大事拆小，就轻盈了",
    "今天的一小步，也算数",
    "累了就歇一会儿，本子会等你",
    "写下来，就放下了",
    "一杯茶的时间，也能做成一件事"
  ];

  function refreshQuote() {
    var node = $("footQuote");
    if (!node) return;
    var day = new Date();
    var seed = day.getFullYear() * 372 + (day.getMonth() + 1) * 31 + day.getDate();
    node.textContent = QUOTES[seed % QUOTES.length];
  }
  refreshQuote();

  function todayKey() {
    var d = new Date();
    return d.getFullYear() + "-" + String(d.getMonth() + 1).padStart(2, "0") + "-" + String(d.getDate()).padStart(2, "0");
  }

  function celebrateClear() {
    var key = "tj_clear_" + todayKey();
    if (localStorage.getItem(key)) return;
    localStorage.setItem(key, "1");
    spawnConfetti();
    var seal = $("todayClear");
    if (seal) seal.hidden = false;
  }

  function restoreClearSeal() {
    var seal = $("todayClear");
    if (seal) seal.hidden = !localStorage.getItem("tj_clear_" + todayKey());
  }
  restoreClearSeal();

  // 字体
  var FONT_STACKS = {
    hand: '"KaiTi","STKaiti","楷体","Kaiti SC",Georgia,serif',
    print: '"Noto Sans SC","PingFang SC","Hiragino Sans GB","Microsoft YaHei","Segoe UI",system-ui,sans-serif',
    round: '"ZCOOL KuaiLe","STHupo","YouYuan","幼圆","KaiTi",sans-serif'
  };
  function applyFont(name, silent) {
    var stack = FONT_STACKS[name] || FONT_STACKS.print;
    document.documentElement.style.setProperty("--font-main", stack);
    if ($("fontSel")) $("fontSel").value = name;
    localStorage.setItem("tj_font", name);
    if (!silent) api("/api/prefs?font=" + encodeURIComponent(name)).catch(function () {});
  }
  // 墨印手账默认：正文黑体（印刷体）；老用户的「手写体」默认迁移一次，可在「外观与声音」里改回
  if (!localStorage.getItem("tj_font_v2")) {
    localStorage.setItem("tj_font_v2", "1");
    if (!localStorage.getItem("tj_font") || localStorage.getItem("tj_font") === "hand") localStorage.setItem("tj_font", "print");
  }
  applyFont(localStorage.getItem("tj_font") || "print", true);

  var ACCENT_NAME = { red: "砖红", blue: "黛蓝", green: "墨绿", warm: "暖棕 · 低饱和", mist: "雾蓝 · 低饱和" };
  function applyAccent(name, silent) {
    var key = ACCENT_NAME[name] ? name : "red";
    if (key === "red") document.body.removeAttribute("data-accent");
    else document.body.setAttribute("data-accent", key);
    if ($("accentSel")) $("accentSel").value = key;
    localStorage.setItem("tj_accent", key);
    if (!silent) api("/api/prefs?accent=" + encodeURIComponent(key)).catch(function () {});
  }
  applyAccent(localStorage.getItem("tj_accent") || "red", true);
  if ($("fontSel")) {
    $("fontSel").addEventListener("change", function () { applyFont(this.value); });
  }
  if ($("accentSel")) {
    $("accentSel").addEventListener("change", function () { applyAccent(this.value); });
  }
  /* ---------- 字号 / 排版留白 / 手账纸感纹理（可低负担自定义） ---------- */
  var FS_NAME = { m: "标准", l: "大一点", xl: "特大" };
  function applyFontSize(name, silent) {
    var key = FS_NAME[name] ? name : "m";
    if (key === "m") document.body.removeAttribute("data-fs");
    else document.body.setAttribute("data-fs", key);
    if ($("fsSel")) $("fsSel").value = key;
    try { localStorage.setItem("tj_fs", key); } catch (err) {}
    if (!silent && window.TJ_MULTI) api("/api/prefs?fs=" + key).catch(function () {});
  }
  function applyRoomy(on, silent) {
    var flag = !!on;
    document.body.classList.toggle("roomy", flag);
    if ($("roomSel")) $("roomSel").value = flag ? "1" : "0";
    try { localStorage.setItem("tj_roomy", flag ? "1" : "0"); } catch (err) {}
    if (!silent && window.TJ_MULTI) api("/api/prefs?roomy=" + (flag ? "1" : "0")).catch(function () {});
  }
  function applyTexture(on, silent) {
    var flag = on !== false;
    document.body.classList.toggle("no-texture", !flag);
    if ($("textureOn")) $("textureOn").checked = flag;
    try { localStorage.setItem("tj_texture", flag ? "1" : "0"); } catch (err) {}
    if (!silent && window.TJ_MULTI) api("/api/prefs?texture=" + (flag ? "1" : "0")).catch(function () {});
  }
  if ($("fsSel")) $("fsSel").addEventListener("change", function () { applyFontSize(this.value); toast("字号已调为「" + (FS_NAME[this.value] || "标准") + "」", "ok"); });
  if ($("roomSel")) $("roomSel").addEventListener("change", function () { applyRoomy(this.value === "1"); toast(this.value === "1" ? "已切换为宽松留白，页面更疏朗" : "已恢复标准留白", "ok"); });
  if ($("textureOn")) $("textureOn").addEventListener("change", function () { applyTexture(this.checked); toast(this.checked ? "已打开手账纸感纹理" : "已关闭纸感纹理，页面更安静", "ok"); });
  applyFontSize(localStorage.getItem("tj_fs") || "m", true);
  applyRoomy(localStorage.getItem("tj_roomy") === "1", true);
  applyTexture(localStorage.getItem("tj_texture") !== "0", true);

  // 专注模式
  var focusTimer = null;
  var focusLeft = 25 * 60;
  function renderFocusClock() {
    var m = Math.floor(focusLeft / 60);
    var s = focusLeft % 60;
    if ($("focusClock")) $("focusClock").textContent = m + ":" + String(s).padStart(2, "0");
  }
  function enterFocus() {
    document.body.classList.add("focus-mode");
    closeAllDrawers();
    if (window.TJ_MULTI) api("/api/prefs?focusing=" + Math.floor(Date.now() / 1000)).catch(function () {});
    focusLeft = 25 * 60;
    renderFocusClock();
    clearInterval(focusTimer);
    focusTimer = setInterval(function () {
      focusLeft -= 1;
      if (focusLeft <= 0) {
        clearInterval(focusTimer);
        focusLeft = 0;
        renderFocusClock();
        toast("25 分钟到了，起身活动一下", "ok");
        return;
      }
      renderFocusClock();
    }, 1000);
  }
  function exitFocus() {
    document.body.classList.remove("focus-mode");
    clearInterval(focusTimer);
    focusTimer = null;
    if (window.TJ_MULTI) api("/api/prefs?focusing=").catch(function () {});
  }
  function closeAllDrawers() {
    ["drawer", "tagDrawer", "trashDrawer", "buddyDrawer", "letterDrawer", "sharedDrawer"].forEach(function (id) {
      var node = $(id);
      if (node) {
        node.classList.remove("show");
        node.setAttribute("aria-hidden", "true");
      }
    });
    ["drawerBack", "tagBack", "trashBack", "buddyBack", "letterBack", "sharedBack"].forEach(function (id) {
      var node = $(id);
      if (node) node.classList.remove("show");
    });
    if (typeof setTabActive === "function") setTabActive("");
  }

  // 抽屉单例：点任意遮罩关闭所有抽屉
  ["drawerBack", "tagBack", "trashBack", "buddyBack", "letterBack", "sharedBack"].forEach(function (id) {
    var node = $(id);
    if (node) node.addEventListener("click", closeAllDrawers);
  });

  function openSingleton(fn, focusId) {
    closeAllDrawers();
    if (typeof hideContextMenu === "function") hideContextMenu();
    fn();
    var focusNode = focusId ? $(focusId) : null;
    if (focusNode) setTimeout(function () { try { focusNode.focus(); } catch (err) {} }, 60);
  }
  if ($("focusBtn")) $("focusBtn").addEventListener("click", function () {
    $("moreMenu").hidden = true;
    enterFocus();
  });
  if ($("focusExit")) $("focusExit").addEventListener("click", exitFocus);
  document.addEventListener("keydown", function (event) {
    if (event.key !== "Escape") return;
    if (document.body.classList.contains("focus-mode")) { exitFocus(); return; }
    var openDrawer = document.querySelector(".drawer.show");
    if (openDrawer) { closeAllDrawers(); return; }
    var openModal = document.querySelector(".modal-backdrop.show");
    if (openModal) { openModal.classList.remove("show"); return; }
    if ($("contextMenu") && !$("contextMenu").hidden) { $("contextMenu").hidden = true; }
  });
  /* ---------- 手动排序：提示 / 升降 / 键盘 ---------- */
  function moveTaskBy(id, delta) {
    var order = lastList.map(function (task) { return task.id; });
    var at = order.indexOf(id);
    var to = at + delta;
    if (at < 0 || to < 0 || to >= order.length) return;
    order.splice(at, 1);
    order.splice(to, 0, id);
    api("/api/reorder?order=" + order.join(",") + "&today=" + localTodayISO()).then(function () {
      toast("已移动到第 " + (to + 1) + " 位", "ok");
      return refresh();
    }).catch(function (err) { setStatus(err.message, "err"); });
  }

  function updateCustomHint() {
    var hint = $("sortHint");
    if (!hint) return;
    var show = state.sort === "custom" && !localStorage.getItem("tj_custom_hint_seen");
    hint.hidden = !show;
  }
  if ($("sortHintClose")) {
    $("sortHintClose").addEventListener("click", function () {
      localStorage.setItem("tj_custom_hint_seen", "1");
      $("sortHint").hidden = true;
    });
  }

  document.addEventListener("keydown", function (event) {
    if (state.sort !== "custom" || !event.altKey) return;
    if (event.key !== "ArrowUp" && event.key !== "ArrowDown") return;
    var li = document.activeElement && document.activeElement.closest
      ? document.activeElement.closest("li[data-id]") : null;
    if (!li) return;
    event.preventDefault();
    moveTaskBy(Number(li.dataset.id), event.key === "ArrowUp" ? -1 : 1);
  });
  /* ---------- 空状态手绘插画 ---------- */
  var EMPTY_ART = {
    mail: '<svg viewBox="0 0 96 68" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linecap="round" stroke-linejoin="round"><rect x="12" y="18" width="72" height="42" rx="3"/><path d="M12 20l36 24 36-24"/><path d="M28 8h24M34 13h14"/></svg>',
    list: '<svg viewBox="0 0 96 68" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linecap="round" stroke-linejoin="round"><rect x="20" y="8" width="56" height="52" rx="3"/><path d="M30 22h28M30 32h36M30 42h22"/><path d="M66 8v12h10"/></svg>',
    tag: '<svg viewBox="0 0 96 68" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linecap="round" stroke-linejoin="round"><path d="M22 10h30l22 22-26 26L22 32z"/><circle cx="38" cy="24" r="3.4"/><path d="M10 58h20"/></svg>',
    stamp: '<svg viewBox="0 0 96 68" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linecap="round" stroke-linejoin="round"><rect x="22" y="12" width="52" height="44" rx="2" stroke-dasharray="3 3"/><rect x="30" y="20" width="36" height="28" rx="1.5"/><path d="M36 28h24M36 35h18"/><path d="M14 58h68"/></svg>'
  };

  function emptyArt(kind) {
    var box = el("div", "empty-art-svg");
    box.innerHTML = EMPTY_ART[kind] || EMPTY_ART.list;
    return box;
  }
  if ($("soundPreview")) {
    $("soundPreview").addEventListener("click", function (event) {
      var button = event.target.closest("button[data-clip]");
      if (!button) return;
      var clip = button.dataset.clip;
      try {
        var spec = CLICK_SOUNDS[clip];
        if (!spec) return;
        var audio = new Audio(spec.url);
        audio.volume = Math.max(0.2, volume());
        audio.play().catch(function () {});
        setTimeout(function () { try { audio.pause(); } catch (err) {} }, spec.limit * 1000);
      } catch (err) {}
    });
  }
  /* ---------- 宽屏侧栏 ---------- */
  function localTodayISO() {
    var d = new Date();
    var m = String(d.getMonth() + 1).padStart(2, "0");
    var day = String(d.getDate()).padStart(2, "0");
    return d.getFullYear() + "-" + m + "-" + day;
  }

  function localTodayISO() {
    var d = new Date();
    var m = String(d.getMonth() + 1).padStart(2, "0");
    var day = String(d.getDate()).padStart(2, "0");
    return d.getFullYear() + "-" + m + "-" + day;
  }

  function loadRails(tasks, stats) {
    if (!$("railDone")) return;
    if (stats) {
      var today = stats.days && stats.days.length ? stats.days[stats.days.length - 1].count : 0;
      $("railDone").textContent = String(today);
      $("railStreak").textContent = "这周写了 " + recentActiveDays(stats, 7) + " 天";
      $("railTotal").textContent = "一共 " + stats.total + " 条 · 完成 " + stats.done;
    }
    if (tasks) {
      var tomorrow = addDays(1);
      var soon = tasks.filter(function (t) { return !t.done && !t.repeat && t.due && t.due <= tomorrow; });
      $("railRemind").textContent = gentleDue ? "到期提醒已关闭" : (soon.length ? "有 " + soon.length + " 项快到截止日" : "明天没有到期任务");
      var statsBtn = $("openStats");
      if (statsBtn) {
        var locked = tasks.length === 0;
        statsBtn.setAttribute("aria-disabled", locked ? "true" : "false");
        statsBtn.title = locked ? "完成任务后解锁进度足迹" : "进度足迹";
      }
    }
  }

  // 搭子摘要不随每次列表刷新去请求，单独按需/定时刷新
  function loadBuddySummary() {
    if (!$("railBuddies")) return;
    if (window.__dataSaver) { if (window.TJ_MULTI) $("railBuddies").textContent = "省流量模式 · 搭子摘要已暂停"; return; }
    if (!window.TJ_MULTI) {
      $("railBuddies").textContent = "本机单用户模式";
      return;
    }
    api("/api/buddies").then(function (data) {
      $("railBuddies").textContent = data.presence > 0
        ? data.presence + " 位搭子今天动笔"
        : (data.items.length ? "搭子今天还没动笔" : "还没有搭子");
    }).catch(function () {});
  }
  if ($("railOpenBuddies")) {
    $("railOpenBuddies").addEventListener("click", openBuddies);
    $("railReview").addEventListener("click", function () { $("openReview").click(); });
    $("railStats").addEventListener("click", function () { $("openStats").click(); });
    loadRails();
  }
  // 兼容旧浏览器：Canvas roundRect
  if (window.CanvasRenderingContext2D && !CanvasRenderingContext2D.prototype.roundRect) {
    CanvasRenderingContext2D.prototype.roundRect = function (x, y, w, h, r) {
      var radius = Math.min(r || 0, w / 2, h / 2);
      this.moveTo(x + radius, y);
      this.arcTo(x + w, y, x + w, y + h, radius);
      this.arcTo(x + w, y + h, x, y + h, radius);
      this.arcTo(x, y + h, x, y, radius);
      this.arcTo(x, y, x + w, y, radius);
      this.closePath();
      return this;
    };
  }
  /* ---------- 搭子主页 ---------- */
  var profileBuddy = null;

  function openBuddyProfile(item) {
    profileBuddy = item;
    var hidden = item.today < 0;
    $("buddyProfileFace").textContent = (item.name || "?").slice(0, 1).toUpperCase();
    $("buddyProfileName").textContent = item.name;
    $("buddyProfileMeta").textContent = hidden
      ? "对方拉上了窗帘，今天只露出「来过」"
      : ("今天完成 " + item.today + " 项" + (item.stamps ? " · 今日收到 " + item.stamps + " 枚印章" : "") +
        (item.goal ? " · 🎯 " + item.goal : "") + (item.bio ? " · " + item.bio : ""));
    var stats = $("buddyProfileStats");
    stats.innerHTML = "";
    [["今天完成", hidden ? "—" : item.today + " 项"],
     ["今日印章", hidden ? "—" : (item.stamps || 0) + " 枚"],
     ["累计印章", hidden ? "—" : (item.totalStamps || 0) + " 枚"]].forEach(function (pair) {
      var cell = el("div", "bp-stat");
      cell.appendChild(el("b", "", pair[1]));
      cell.appendChild(el("span", "", pair[0]));
      stats.appendChild(cell);
    });
    var stamps = $("buddyProfileStamps");
    stamps.innerHTML = "";
    if (hidden) {
      stamps.appendChild(el("p", "muted", "拉上了窗帘，暂时不能盖章或派活；寄信也可能被婉拒"));
    } else {
      ["great", "fire", "hug"].forEach(function (kind) {
        var button = el("button", "stamp-chip" + (item.mine === kind ? " on" : ""), STAMP_TEXT[kind] + (item.mine === kind ? " ✓" : ""));
        button.type = "button";
        button.title = "给 TA 盖个章";
        button.addEventListener("click", function () {
          api("/api/buddy/stamp?name=" + encodeURIComponent(item.name) + "&kind=" + kind)
            .then(function () {
              $("buddyErr").hidden = true;
              return api("/api/buddies");
            })
            .then(function (data) {
              loadBuddies();
              var next = (data.items || []).filter(function (x) { return x.name === item.name; })[0];
              if (next) openBuddyProfile(next);
              toast("印章已盖给 " + item.name, "ok");
            })
            .catch(function (err) {
              $("buddyErr").hidden = false;
              $("buddyErr").textContent = err.message || "盖章失败";
            });
        });
        stamps.appendChild(button);
      });
    }
    $("buddyProfileLetter").disabled = hidden;
    $("buddyProfileDispatch").disabled = hidden;
    $("buddyProfileModal").classList.add("show");
  }

  if ($("buddyProfileModal")) {
    $("buddyProfileClose").addEventListener("click", function () { $("buddyProfileModal").classList.remove("show"); });
    $("buddyProfileDone").addEventListener("click", function () { $("buddyProfileModal").classList.remove("show"); });
    $("buddyProfileModal").addEventListener("click", function (event) {
      if (event.target === this) this.classList.remove("show");
    });
    $("buddyProfileLetter").addEventListener("click", function () {
      if (!profileBuddy) return;
      $("buddyProfileModal").classList.remove("show");
      openLetters();
      setLetterMode("buddy");
      $("letterTo").value = profileBuddy.name;
      $("letterText").focus();
    });
    $("buddyProfileDispatch").addEventListener("click", function () {
      if (!profileBuddy) return;
      var title = window.prompt("派给 " + profileBuddy.name + " 一项任务：");
      if (!title) return;
      api("/api/dispatch?to=" + encodeURIComponent(profileBuddy.name) + "&title=" + encodeURIComponent(title))
        .then(function () {
          $("buddyProfileModal").classList.remove("show");
          flyDove();
          toast("飞鸽已出发", "ok");
          return loadBuddies();
        })
        .catch(function (err) {
          $("buddyErr").hidden = false;
          $("buddyErr").textContent = err.message || "派发失败";
        });
    });
  }
  /* ---------- 周报卡片 ---------- */
  var weeklyData = null;

  var weeklyWeek = 0;

  function weekDates(shiftDays) {
    var out = [];
    var now = new Date();
    now.setHours(0, 0, 0, 0);
    var shift = shiftDays || 0;
    for (var i = 6; i >= 0; i--) {
      var d = new Date(now.getTime() - (i + shift) * 86400000);
      out.push(d.getFullYear() + "-" + String(d.getMonth() + 1).padStart(2, "0") + "-" + String(d.getDate()).padStart(2, "0"));
    }
    return out;
  }

  function buildWeekly(data, shiftDays) {
    var dates = weekDates(shiftDays);
    var doneByDate = {};
    data.tasks.forEach(function (task) {
      if (task.doneAt) doneByDate[task.doneAt] = (doneByDate[task.doneAt] || 0) + 1;
    });
    var dayCounts = dates.map(function (d) { return doneByDate[d] || 0; });
    var weekDone = dayCounts.reduce(function (a, b) { return a + b; }, 0);
    var streak = streakInfoOfStats(data.stats).streak;
    var weekReviews = data.reviews.filter(function (item) { return dates.indexOf(item.date) >= 0; });
    var texts = weekReviews
      .filter(function (item) { return (item.text || "").trim(); })
      .map(function (item) { return item.text.trim(); })
      .slice(-3);
    var tagCounts = {};
    data.tasks.forEach(function (task) {
      (task.tags || []).forEach(function (tag) { tagCounts[tag] = (tagCounts[tag] || 0) + 1; });
    });
    var tags = Object.keys(tagCounts).sort(function (a, b) { return tagCounts[b] - tagCounts[a]; }).slice(0, 5);
    var maxDay = Math.max.apply(null, dayCounts);
    var bestDay = maxDay > 0 ? dates[dayCounts.indexOf(maxDay)] : "";
    var restCount = data.tasks.filter(function (task) {
      if (!task.doneAt || dates.indexOf(task.doneAt) < 0) return false;
      var tags = task.tags || [];
      return tags.indexOf("休息") >= 0 || tags.indexOf("放松") >= 0;
    }).length;
    return {
      dates: dates, dayCounts: dayCounts, weekDone: weekDone, streak: streak,
      weekReviews: weekReviews.length, texts: texts, tags: tags, bestDay: bestDay,
      total: data.tasks.length, done: data.tasks.filter(function (t) { return t.done; }).length,
      restCount: restCount
    };
  }

  function wrapCanvasText(ctx, text, x, y, maxWidth, lineHeight) {
    var line = "";
    for (var i = 0; i < text.length; i++) {
      var test = line + text[i];
      if (ctx.measureText(test).width > maxWidth && line) {
        ctx.fillText(line, x, y);
        y += lineHeight;
        line = text[i];
      } else {
        line = test;
      }
    }
    if (line) { ctx.fillText(line, x, y); y += lineHeight; }
    return y;
  }

  var weeklyMode = "summary";
  try {
    var savedWeeklyMode = localStorage.getItem("tj_weekly_mode");
    if (savedWeeklyMode === "data" || savedWeeklyMode === "story" || savedWeeklyMode === "summary") weeklyMode = savedWeeklyMode;
  } catch (err) {}
  function weeklyStyleName(mode) {
    return mode === "story" ? "手账体（叙事）" : (mode === "data" ? "数据版" : "导出分享卡");
  }
  function weeklyReasonKey(start) { return "tj_weekly_reason_" + start; }
  function weeklyReasonFor(start) {
    try { return localStorage.getItem(weeklyReasonKey(start)) || ""; } catch (err) { return ""; }
  }
  function weeklyStoryFor(w, data) {
    var dates = w.dates;
    var tasks = (data && data.tasks) || [];
    var doneTasks = tasks.filter(function (t) { return t.doneAt && dates.indexOf(t.doneAt) >= 0; });
    var doneCount = doneTasks.length;
    var activeDays = w.dayCounts.filter(function (c) { return c > 0; }).length;
    var lines = [];
    if (doneCount === 0) {
      lines.push("这周没有完成记录，也没关系。");
      lines.push("手账还在这里，想写的时候，从一件最小的开始。");
    } else {
      lines.push("这周你写下了 " + doneCount + " 件小事，分布在 " + activeDays + " 天里。");
      if (w.bestDay) {
        var bd = new Date(w.bestDay + "T00:00:00");
        lines.push("最投入的一天是" + (bd.getMonth() + 1) + "月" + bd.getDate() + "日，完成了 " + Math.max.apply(null, w.dayCounts) + " 件。");
      }
      var restN = w.restCount || 0;
      var leaves = (data && data.stats && data.stats.leaves) || [];
      var today = localTodayISO();
      var leavesInWeek = leaves.filter(function (d) { return dates.indexOf(d) >= 0 && d <= today; }).length;
      if (restN > 0 && leavesInWeek > 0) lines.push("有 " + restN + " 件是休息和充电，还提前贴了 " + leavesInWeek + " 张假条——休息也算数。");
      else if (restN > 0) lines.push("有 " + restN + " 件是休息和充电——休息也算数。");
      else if (leavesInWeek > 0) lines.push("这周提前贴了 " + leavesInWeek + " 张假条，给自己留了休息日。");
      var focusSec = 0;
      doneTasks.forEach(function (t) { focusSec += Number(t.spent) || 0; });
      if (focusSec > 0) lines.push("专注了 " + focusMinText(focusSec) + "，一点一点也算积累。");
      var mood = weeklyMoodSummary(data, dates);
      var reviewDays = ((data && data.reviews) || []).filter(function (r) { return r.date && dates.indexOf(r.date) >= 0; }).length;
      if (reviewDays > 0) lines.push("写了 " + reviewDays + " 天小记" + (mood.top ? ("，心情里出现最多的是 " + mood.top) : "") + "。");
      else if (mood.top) lines.push("心情里出现最多的是 " + mood.top + "。");
    }
    if (lines.length > 5) lines = lines.slice(0, 5);
    var weekReviews = ((data && data.reviews) || []).filter(function (r) { return r.date && dates.indexOf(r.date) >= 0 && (r.text || "").trim(); });
    weekReviews.sort(function (a, b) { return a.date < b.date ? 1 : (a.date > b.date ? -1 : 0); });
    return {
      lines: lines,
      quote: weekReviews.length ? weekReviews[0].text.trim() : "",
      foot: doneCount === 0
        ? "这周没有完成记录 · 手账还在这里"
        : ("本周完成 " + doneCount + " 件 · 有记录 " + activeDays + " 天 · 休息/充电 " + (w.restCount || 0) + " 件")
    };
  }
  function weeklySummaryItems(w, data) {
    var dates = w.dates;
    var tasks = (data && data.tasks) || [];
    var doneTasks = tasks.filter(function (t) { return t.doneAt && dates.indexOf(t.doneAt) >= 0; });
    var tagCounts = {};
    doneTasks.forEach(function (t) { (t.tags || []).forEach(function (tag) { tagCounts[tag] = (tagCounts[tag] || 0) + 1; }); });
    var tags = Object.keys(tagCounts).sort(function (a, b) { return tagCounts[b] - tagCounts[a]; });
    var items = tags.slice(0, 3).map(function (tag) { return { text: tag, kind: "tag" }; });
    if (items.length < 3) {
      var extras = [];
      if (doneTasks.length > 0) {
        extras.push("完成 " + doneTasks.length + " 件小事");
        if ((w.restCount || 0) > 0) extras.push("休息/充电 " + w.restCount + " 件");
        extras.push("有记录 " + w.dayCounts.filter(function (c) { return c > 0; }).length + " 天");
      } else {
        extras = ["这周先留白，也没关系", "手账还在这里", "想写的时候再开始"];
      }
      for (var i = 0; i < extras.length && items.length < 3; i++) items.push({ text: extras[i], kind: "stat" });
    }
    return items.slice(0, 3);
  }
  function drawPfLeaf(ctx, x, y, len, angle, fill, stroke) {
    ctx.save(); ctx.translate(x, y); ctx.rotate(angle);
    ctx.beginPath();
    ctx.moveTo(0, 0);
    ctx.bezierCurveTo(-len * 0.34, -len * 0.24, -len * 0.30, -len * 0.74, 0, -len);
    ctx.bezierCurveTo(len * 0.30, -len * 0.74, len * 0.34, -len * 0.24, 0, 0);
    ctx.closePath();
    ctx.fillStyle = fill; ctx.fill();
    ctx.strokeStyle = stroke; ctx.lineWidth = 2; ctx.stroke();
    ctx.beginPath(); ctx.moveTo(0, -3); ctx.lineTo(0, -len * 0.86);
    ctx.globalAlpha = 0.55; ctx.lineWidth = 1.2; ctx.stroke(); ctx.globalAlpha = 1;
    ctx.restore();
  }
  function drawPfFlower(ctx, cx, cy, r, petal, stroke, center) {
    ctx.save(); ctx.translate(cx, cy);
    for (var i = 0; i < 5; i++) {
      ctx.save(); ctx.rotate(i * Math.PI * 2 / 5);
      ctx.beginPath(); ctx.ellipse(0, -r * 0.55, r * 0.36, r * 0.55, 0, 0, Math.PI * 2);
      ctx.fillStyle = petal; ctx.fill(); ctx.strokeStyle = stroke; ctx.lineWidth = Math.max(1.5, r * 0.08); ctx.stroke();
      ctx.restore();
    }
    ctx.beginPath(); ctx.arc(0, 0, r * 0.24, 0, Math.PI * 2); ctx.fillStyle = center; ctx.fill();
    ctx.strokeStyle = stroke; ctx.lineWidth = Math.max(1.2, r * 0.06); ctx.stroke();
    ctx.restore();
  }
  function drawPfLayered(ctx, cx, cy, r) {
    ctx.save(); ctx.translate(cx, cy);
    function ring(n, dist, rx, ry, fill, stroke) {
      for (var i = 0; i < n; i++) {
        ctx.save(); ctx.rotate(i * Math.PI * 2 / n);
        ctx.beginPath(); ctx.ellipse(0, -dist, rx, ry, 0, 0, Math.PI * 2);
        ctx.fillStyle = fill; ctx.fill(); ctx.strokeStyle = stroke; ctx.lineWidth = Math.max(1.2, r * 0.05); ctx.stroke();
        ctx.restore();
      }
    }
    ring(8, r * 0.55, r * 0.32, r * 0.52, "#D9C5CD", "#B69EA9");
    ring(8, r * 0.45, r * 0.28, r * 0.44, "#EFE1C7", "#D8C5A7");
    ring(6, r * 0.34, r * 0.22, r * 0.35, "#F6E9C9", "#E3D1A9");
    ring(5, r * 0.25, r * 0.15, r * 0.24, "#FBF3E0", "#E9D6B4");
    ctx.beginPath(); ctx.arc(0, 0, r * 0.17, 0, Math.PI * 2);
    ctx.fillStyle = "#F8E9D0"; ctx.fill(); ctx.strokeStyle = "#D5B681"; ctx.lineWidth = 1.5; ctx.stroke();
    ctx.restore();
  }
  function drawPfSprig(ctx, x, y, len, flip) {
    ctx.save(); ctx.translate(x, y); if (flip) ctx.scale(-1, 1);
    ctx.strokeStyle = "#7E9064"; ctx.lineWidth = 2.4; ctx.lineCap = "round";
    ctx.beginPath(); ctx.moveTo(0, 0); ctx.quadraticCurveTo(-len * 0.15, -len * 0.55, len * 0.1, -len); ctx.stroke();
    drawPfLeaf(ctx, len * 0.05, -len * 0.5, len * 0.5, -0.75, "#9FAF80", "#7E9064");
    drawPfLeaf(ctx, -len * 0.02, -len * 0.64, len * 0.48, 0.62, "#A9B88D", "#7E9064");
    drawPfLeaf(ctx, len * 0.02, -len * 0.82, len * 0.44, 0.12, "#B5C39A", "#7E9064");
    ctx.restore();
  }
  function drawWeeklySummary() {
    var cv = $("weeklyCanvas");
    if (!cv || !weeklyData) return;
    var ctx = cv.getContext("2d");
    var W = cv.width, H = cv.height;
    var w = weeklyData;
    var maskWords = ($("weeklyMask") && $("weeklyMask").value || "").trim().split(/\s+/).filter(Boolean);
    function masked(text) {
      for (var i = 0; i < maskWords.length; i++) if (String(text).indexOf(maskWords[i]) >= 0) return true;
      return false;
    }
    var SERIF = '"Noto Serif SC","Songti SC","STSong","SimSun",serif';
    var SANS = '"Noto Sans SC","PingFang SC","Microsoft YaHei",sans-serif';
    ctx.fillStyle = "#F4E8E1"; ctx.fillRect(0, 0, W, H);
    ctx.fillStyle = "rgba(186,145,126,.10)";
    for (var gy = 18; gy < H; gy += 26) {
      for (var gx = 18; gx < W; gx += 26) {
        ctx.beginPath(); ctx.arc(gx, gy, 1, 0, Math.PI * 2); ctx.fill();
      }
    }
    ctx.fillStyle = "rgba(150,105,86,.13)";
    ctx.beginPath(); ctx.roundRect(44, 48, 640, 888, 36); ctx.fill();
    ctx.fillStyle = "#FCF8F0"; ctx.strokeStyle = "#E9D6CB"; ctx.lineWidth = 2.5;
    ctx.beginPath(); ctx.roundRect(40, 36, 640, 888, 36); ctx.fill(); ctx.stroke();
    drawPfSprig(ctx, 286, 172, 68, false);
    drawPfSprig(ctx, 448, 172, 68, true);
    drawPfFlower(ctx, 337, 112, 23, "#AFC8DD", "#84A4BC", "#F2D58E");
    drawPfFlower(ctx, 305, 143, 19, "#C0B0D6", "#9785B5", "#F2D58E");
    drawPfFlower(ctx, 362, 137, 22, "#F7E5C8", "#DDC39E", "#F2D58E");
    drawPfFlower(ctx, 390, 112, 17, "#F4B6A3", "#DE927F", "#F2D58E");
    ctx.textAlign = "center";
    ctx.fillStyle = "#5B3E34"; ctx.font = "700 44px " + SERIF;
    ctx.fillText("本周手账摘要", W / 2, 258);
    function dotDate(iso) { return iso.slice(5, 7) + "." + iso.slice(8, 10); }
    ctx.fillStyle = "#9A7E70"; ctx.font = "22px " + SERIF;
    ctx.fillText(dotDate(w.dates[0]) + " – " + dotDate(w.dates[6]), W / 2, 296);
    var items = weeklySummaryItems(w, weeklyRaw || {}).filter(function (it) { return !masked(it.text); });
    if (!items.length) items = [{ text: "这周先留白，也没关系", kind: "stat" }];
    var boxX = 90, boxW = W - 180, boxH = 88, gap = 18, boxY = 342;
    items.forEach(function (it, i) {
      var y = boxY + i * (boxH + gap);
      ctx.fillStyle = "#F4EADF"; ctx.strokeStyle = "#EBD9CC"; ctx.lineWidth = 2;
      ctx.beginPath(); ctx.roundRect(boxX, y, boxW, boxH, 22); ctx.fill(); ctx.stroke();
      var ix = boxX + 58, iy = y + boxH / 2;
      if (i === 0) drawPfFlower(ctx, ix, iy, 26, "#F4B6A3", "#DE927F", "#F2D58E");
      else if (i === 1) drawPfLayered(ctx, ix, iy, 27);
      else drawPfFlower(ctx, ix, iy, 26, "#C0B0D6", "#9785B5", "#F2D58E");
      ctx.textAlign = "left"; ctx.fillStyle = "#5B3E34"; ctx.font = "700 29px " + SERIF;
      var label = it.text;
      if (ctx.measureText(label).width > boxW - 150) {
        while (label.length > 2 && ctx.measureText(label + "…").width > boxW - 150) label = label.slice(0, -1);
        label += "…";
      }
      ctx.fillText(label, boxX + 104, y + boxH / 2 + 10);
    });
    var bottomY = boxY + Math.max(items.length, 1) * (boxH + gap);
    var reason = weeklyReasonFor(w.dates[0]).trim();
    if (reason && !weeklySkipReview && !masked(reason)) {
      var ry = Math.min(bottomY + 8, 704), rh = 136;
      ctx.fillStyle = "#FBF1E7"; ctx.strokeStyle = "#EAD6C8"; ctx.lineWidth = 2;
      ctx.beginPath(); ctx.roundRect(boxX, ry, boxW, rh, 20); ctx.fill(); ctx.stroke();
      ctx.fillStyle = "#A46E5B"; ctx.font = "700 20px " + SANS; ctx.textAlign = "left";
      ctx.fillText("这周我想留下的理由", boxX + 26, ry + 30);
      ctx.fillStyle = "#5B4237"; ctx.font = "24px " + SERIF;
      var lines = [], line = "";
      for (var ci = 0; ci < reason.length; ci++) {
        var probe = line + reason[ci];
        if (ctx.measureText(probe).width > boxW - 52 && line) {
          lines.push(line); line = reason[ci];
          if (lines.length >= 3) break;
        } else line = probe;
      }
      if (line && lines.length < 3) lines.push(line);
      lines = lines.slice(0, 3);
      lines.forEach(function (ln, idx) { ctx.fillText(ln, boxX + 26, ry + 64 + idx * 31); });
      bottomY = ry + rh;
    }
    var footY = Math.max(bottomY + 30, 776);
    if (footY > 806) footY = 806;
    ctx.strokeStyle = "rgba(214,180,160,.55)"; ctx.lineWidth = 1.5; ctx.setLineDash([5, 6]);
    ctx.beginPath(); ctx.moveTo(boxX, footY); ctx.lineTo(W - boxX, footY); ctx.stroke(); ctx.setLineDash([]);
    var pillW = 310, pillH = 50, pillX = (W - pillW) / 2, pillY = footY + 18;
    ctx.fillStyle = "#F5E8DE"; ctx.strokeStyle = "#E9D5C8"; ctx.lineWidth = 2;
    ctx.beginPath(); ctx.roundRect(pillX, pillY, pillW, pillH, 25); ctx.fill(); ctx.stroke();
    ctx.fillStyle = "#6B4B3F"; ctx.font = "25px " + SERIF; ctx.textAlign = "center";
    ctx.fillText("保持节奏，慢慢来", W / 2, pillY + 34);
    ctx.fillStyle = "#A58D80"; ctx.font = "18px " + SERIF;
    ctx.fillText("任务手账 · 慢慢来，比较快", W / 2, 928);
    ctx.textAlign = "left";
  }
  function syncWeeklyModeUI() {
    Array.prototype.forEach.call(document.querySelectorAll("#weeklyMode button[data-wmode]"), function (btn) {
      var on = btn.dataset.wmode === weeklyMode;
      btn.classList.toggle("on", on);
      btn.setAttribute("aria-pressed", String(on));
    });
  }
  function setWeeklyMode(mode) {
    weeklyMode = (mode === "data" || mode === "story") ? mode : "summary";
    try { localStorage.setItem("tj_weekly_mode", weeklyMode); } catch (err) {}
    syncWeeklyModeUI();
    drawWeekly();
  }
  function drawWeeklyStory() {
    var cv = $("weeklyCanvas");
    if (!cv || !weeklyData) return;
    var ctx = cv.getContext("2d");
    var W = cv.width, H = cv.height;
    var w = weeklyData;
    var maskWords = ($("weeklyMask") && $("weeklyMask").value || "").trim().split(/\s+/).filter(Boolean);
    function masked(text) {
      for (var i = 0; i < maskWords.length; i++) if (String(text).indexOf(maskWords[i]) >= 0) return true;
      return false;
    }
    var SERIF = '"KaiTi","STKaiti","楷体",serif';
    ctx.fillStyle = "#fffdf4"; ctx.fillRect(0, 0, W, H);
    ctx.strokeStyle = "#e3d8bd"; ctx.lineWidth = 4; ctx.strokeRect(10, 10, W - 20, H - 20);
    ctx.save(); ctx.translate(W / 2, 30); ctx.rotate(-0.03);
    ctx.fillStyle = "rgba(238,219,148,.85)"; ctx.fillRect(-92, -15, 184, 30); ctx.restore();
    ctx.textAlign = "left";
    ctx.fillStyle = "#2b2a26"; ctx.font = "700 44px " + SERIF;
    ctx.fillText("任务手账 · 这一周", 56, 118);
    ctx.font = "22px " + SERIF; ctx.fillStyle = "#6d6656";
    ctx.fillText(w.dates[0] + " ～ " + w.dates[6], 58, 158);
    ctx.textAlign = "right"; ctx.font = "19px " + SERIF; ctx.fillStyle = "#a2977c";
    ctx.fillText("手账体 · 只记普通日子", W - 58, 158);
    ctx.textAlign = "left";
    var story = weeklyStoryFor(w, weeklyRaw || {});
    var lines = story.lines.filter(function (line) { return !masked(line); });
    var x0 = 58, maxW = W - 116;
    function wrapLines(text, font, width) {
      ctx.font = font;
      var out = [], line = "";
      for (var i = 0; i < text.length; i++) {
        var probe = line + text[i];
        if (ctx.measureText(probe).width > width && line) { out.push(line); line = text[i]; }
        else line = probe;
      }
      if (line) out.push(line);
      return out;
    }
    var narrativeFont = "27px " + SERIF;
    var wrapped = [];
    lines.forEach(function (ln) {
      wrapLines(ln, narrativeFont, maxW).forEach(function (x) { wrapped.push(x); });
    });
    if (wrapped.length > 8) wrapped = wrapped.slice(0, 8);
    var y = 226;
    ctx.fillStyle = "#3f372d"; ctx.font = narrativeFont;
    wrapped.forEach(function (ln) { ctx.fillText(ln, x0, y); y += 43; });
    y += 8;
    var quote = story.quote;
    if (quote && !weeklySkipReview && !masked(quote)) {
      var qLines = wrapLines("“" + quote.slice(0, 80) + "”", "27px " + SERIF, maxW - 44).slice(0, 3);
      var boxH = qLines.length * 39 + 34;
      if (y + boxH <= 824) {
        ctx.fillStyle = "#FBF3E2"; ctx.strokeStyle = "#E9DCC0"; ctx.lineWidth = 2;
        ctx.beginPath(); ctx.roundRect(x0, y, maxW, boxH, 14); ctx.fill(); ctx.stroke();
        ctx.fillStyle = "#d39a3c"; ctx.fillRect(x0 + 16, y + 15, 4, boxH - 30);
        ctx.fillStyle = "#5a4c38"; ctx.font = "27px " + SERIF;
        var qy = y + 42;
        qLines.forEach(function (ln) { ctx.fillText(ln, x0 + 34, qy); qy += 39; });
        y += boxH + 16;
      }
    }
    var reason = weeklyReasonFor(w.dates[0]).trim();
    if (reason && !weeklySkipReview && !masked(reason) && y + 100 <= 846) {
      ctx.fillStyle = "#9e4232"; ctx.font = "700 21px " + SERIF;
      ctx.fillText("这周我想留下的理由", x0, y + 20);
      var rLines = wrapLines(reason.slice(0, 48), "25px " + SERIF, maxW).slice(0, 2);
      ctx.fillStyle = "#4a4438"; ctx.font = "25px " + SERIF;
      var ry = y + 52;
      rLines.forEach(function (ln) { ctx.fillText(ln, x0, ry); ry += 35; });
      y = ry + 2;
    }
    var footY = Math.max(y + 24, 872);
    if (footY > 892) footY = 892;
    ctx.fillStyle = "#a89c80"; ctx.font = "20px " + SERIF;
    ctx.fillText(story.foot, x0, footY);
    ctx.fillStyle = "#9d9179"; ctx.font = "20px " + SERIF; ctx.textAlign = "center";
    ctx.fillText("任务手账 · 慢慢来，比较快", W / 2, 930);
    ctx.textAlign = "left";
  }
  function drawWeekly() {
    if (!weeklyData) return;
    if (weeklyMode === "data") drawWeeklyData();
    else if (weeklyMode === "story") drawWeeklyStory();
    else drawWeeklySummary();
  }

  function drawWeeklyData() {
    var cv = $("weeklyCanvas");
    if (!cv || !weeklyData) return;
    var ctx = cv.getContext("2d");
    var W = cv.width, H = cv.height;
    var w = weeklyData;
    var maskWords = $("weeklyMask").value.trim().split(/\s+/).filter(Boolean);
    function masked(text) {
      for (var i = 0; i < maskWords.length; i++) {
        if (text.indexOf(maskWords[i]) >= 0) return true;
      }
      return false;
    }
    // 纸面
    ctx.fillStyle = "#fffdf4"; ctx.fillRect(0, 0, W, H);
    ctx.strokeStyle = "#e3d8bd"; ctx.lineWidth = 4; ctx.strokeRect(10, 10, W - 20, H - 20);
    // 胶带
    ctx.save(); ctx.translate(W / 2, 30); ctx.rotate(-0.03);
    ctx.fillStyle = "rgba(238,219,148,.85)"; ctx.fillRect(-92, -15, 184, 30); ctx.restore();
    // 标题
    ctx.textAlign = "left";
    ctx.fillStyle = "#2b2a26";
    ctx.font = '700 46px "KaiTi","STKaiti","楷体",serif';
    ctx.fillText("任务手账 · 本周周报", 56, 118);
    ctx.font = '22px "KaiTi","STKaiti","楷体",serif';
    ctx.fillStyle = "#6d6656";
    ctx.fillText(w.dates[0] + " ～ " + w.dates[6], 58, 156);
    // 三个数字
    var stats = [
      { label: "本周完成", value: String(w.weekDone), unit: "项" },
    gentleStats ? { label: "平均每天", value: (w.weekDone / 7).toFixed(1), unit: "项" } : { label: "连着写", value: String(w.streak), unit: "天" },
      { label: "本周复盘", value: String(w.weekReviews), unit: "天" }
    ];
    stats.forEach(function (item, i) {
      var x = 56 + i * 208, y = 200;
      ctx.fillStyle = "#fbf3df"; ctx.strokeStyle = "#e6dcc2"; ctx.lineWidth = 2;
      ctx.beginPath(); ctx.roundRect(x, y, 188, 128, 12); ctx.fill(); ctx.stroke();
      ctx.fillStyle = "#9e4232";
      ctx.font = '700 56px "KaiTi","STKaiti","楷体",serif';
      ctx.fillText(item.value, x + 24, y + 76);
      ctx.font = '22px "KaiTi","STKaiti","楷体",serif';
      ctx.fillStyle = "#6d6656";
      ctx.fillText(item.unit, x + 24 + ctx.measureText(item.value).width + 8, y + 76);
      ctx.font = '20px "KaiTi","STKaiti","楷体",serif';
      ctx.fillText(item.label, x + 24, y + 108);
    });
    // 七日柱状
    var baseY = 500, chartH = 110;
    var maxCount = Math.max.apply(null, w.dayCounts);
    var scale = maxCount > 0 ? chartH / maxCount : 0;
    ctx.fillStyle = "#6d6656";
    ctx.font = '22px "KaiTi","STKaiti","楷体",serif';
    ctx.fillText("这一周的节奏", 56, 392);
    var names = ["一", "二", "三", "四", "五", "六", "日"];
    for (var i = 0; i < 7; i++) {
      var bx = 76 + i * 86;
      var bh = Math.max(6, Math.round(w.dayCounts[i] * scale));
      ctx.fillStyle = w.dayCounts[i] > 0 ? "#b5534a" : "#ece0c4";
      ctx.beginPath(); ctx.roundRect(bx, baseY - bh, 40, bh, 6); ctx.fill();
      ctx.fillStyle = "#8a7d63";
      ctx.font = '20px "KaiTi","STKaiti","楷体",serif';
      var d = new Date(w.dates[i] + "T00:00:00");
      ctx.fillText(names[(d.getDay() + 6) % 7], bx + 12, baseY + 28);
      if (w.dayCounts[i] > 0) {
        ctx.fillStyle = "#9e4232";
        ctx.fillText(String(w.dayCounts[i]), bx + 12, baseY - bh - 10);
      }
    }
    if (w.bestDay) {
      ctx.fillStyle = "#6d6656";
      ctx.font = '21px "KaiTi","STKaiti","楷体",serif';
      ctx.fillText("最投入的一天：" + w.bestDay + "（完成 " + Math.max.apply(null, w.dayCounts) + " 项）", 56, 574);
    }
    // 关键词
    ctx.fillStyle = "#2b2a26";
    ctx.font = '24px "KaiTi","STKaiti","楷体",serif';
    ctx.fillText("本周关键词", 56, 626);
    ctx.fillStyle = "#7a5b46";
    ctx.font = '23px "KaiTi","STKaiti","楷体",serif';
    ctx.fillText(w.tags.length ? w.tags.map(function (t) { return "#" + t; }).join("　") : "还没有标签，下周试试给任务加上标签", 56, 662);
    // 复盘摘录（支持涂黑遮挡）
    ctx.fillStyle = "#2b2a26";
    ctx.font = '24px "KaiTi","STKaiti","楷体",serif';
    ctx.fillText("复盘摘录", 56, 722);
    var y = 762;
    if (!w.texts.length || weeklySkipReview) {
      ctx.fillStyle = "#8a7d63";
      ctx.font = '22px "KaiTi","STKaiti","楷体",serif';
      ctx.fillText(!w.texts.length ? "这周还没有写复盘，去记一句吧" : "已隐藏复盘原文（批量导出更稳妥）", 56, y);
    } else {
      var maskLines = 0;
      ctx.font = '23px "KaiTi","STKaiti","楷体",serif';
      for (var k = 0; k < w.texts.length && y < 880; k++) {
        var text = "“" + w.texts[k].slice(0, 60) + "”";
        var lines = 0;
        var probe = "";
        for (var c = 0; c < text.length; c++) {
          probe += text[c];
          if (ctx.measureText(probe).width > 598) { lines++; probe = "" + text[c]; }
        }
        if (probe) lines++;
        lines = Math.max(1, lines);
        if (masked(w.texts[k])) {
          ctx.fillStyle = "#2b2a26";
          ctx.beginPath(); ctx.roundRect(56, y - 26, 600, lines * 34 + 8, 6); ctx.fill();
          maskLines++;
        } else {
          ctx.fillStyle = "#4a4438";
          y = wrapCanvasText(ctx, text, 56, y, 600, 34);
        }
        if (masked(w.texts[k])) y += lines * 34;
      }
      if (maskLines) {
        ctx.fillStyle = "#8a7d63";
        ctx.font = '19px "KaiTi","STKaiti","楷体",serif';
        ctx.fillText("（已涂黑 " + maskLines + " 行敏感内容）", 56, 906);
      }
    }
    // 页脚
    ctx.fillStyle = "#9d9179";
    ctx.font = '20px "KaiTi","STKaiti","楷体",serif';
    ctx.textAlign = "center";
    ctx.fillText("任务手账 · 慢慢来，比较快", W / 2, 930);
    ctx.textAlign = "left";
  }

  var weeklyRaw = null;

  /* ---------- 周复盘速览：完成率 / 耗时分布 / 休息计数 ---------- */
  function focusMinText(sec) {
    var s = Number(sec) || 0;
    if (s <= 0) return "0 分钟";
    var m = Math.max(1, Math.round(s / 60));
    if (m < 60) return m + " 分钟";
    return Math.floor(m / 60) + " 小时" + (m % 60 ? " " + (m % 60) + " 分钟" : "");
  }
  function focusMinShort(sec) {
    return Math.max(1, Math.round((Number(sec) || 0) / 60)) + " 分";
  }
  function weeklyMoodSummary(data, dates) {
    var counts = {}, days = 0;
    ((data && data.reviews) || []).forEach(function (r) {
      if (r.date && dates.indexOf(r.date) >= 0 && r.mood) {
        counts[r.mood] = (counts[r.mood] || 0) + 1;
        days += 1;
      }
    });
    var list = Object.keys(counts).map(function (k) { return { mood: k, count: counts[k] }; })
      .sort(function (a, b) { return b.count - a.count; });
    return { counts: counts, list: list, days: days, top: list.length ? list[0].mood : "" };
  }
  function weeklyReviewData() {
    if (!weeklyRaw) return null;
    var data = weeklyRaw;
    var tasks = data.tasks || [];
    var w = buildWeekly(data, -weeklyWeek * 7);
    var dates = w.dates;
    var doneTasks = tasks.filter(function (t) { return t.doneAt && dates.indexOf(t.doneAt) >= 0; });
    var activeDays = w.dayCounts.filter(function (c) { return c > 0; }).length;
    // 完成率只统计「本周有截止日、且不是周期重复」的任务，避免把没截止日的小事算成欠债
    var dueTasks = tasks.filter(function (t) { return t.due && !t.repeat && dates.indexOf(t.due) >= 0; });
    var dueDone = dueTasks.filter(function (t) { return t.done; });
    var byTagMap = {}, byTaskArr = [], focusSec = 0;
    doneTasks.forEach(function (t) {
      var sec = Number(t.spent) || 0;
      if (sec <= 0) return;
      focusSec += sec;
      var tag = (t.tags && t.tags[0]) || "未分类";
      byTagMap[tag] = (byTagMap[tag] || 0) + sec;
      byTaskArr.push({ title: t.title || "未命名小事", sec: sec });
    });
    var byTag = Object.keys(byTagMap).map(function (k) { return { tag: k, sec: byTagMap[k] }; })
      .sort(function (a, b) { return b.sec - a.sec; });
    byTaskArr.sort(function (a, b) { return b.sec - a.sec; });
    var nextOpen = tasks.filter(function (t) { return !t.done && !t.repeat && t.due && dates.indexOf(t.due) >= 0; });
    nextOpen.sort(function (a, b) { return (b.priority || 0) - (a.priority || 0); });
    var nextFocus = nextOpen.length ? nextOpen[0].title : (byTag.length ? ("#" + byTag[0].tag) : "");
    var mood = weeklyMoodSummary(data, dates);
    var leaves = (data.stats && data.stats.leaves) || [];
    var leavesInWeek = leaves.filter(function (d) { return dates.indexOf(d) >= 0 && d <= localTodayISO(); }).length;
    return {
      dates: dates, w: w, doneCount: doneTasks.length, activeDays: activeDays,
      dueTotal: dueTasks.length, dueDone: dueDone.length,
      rate: dueTasks.length ? Math.round(dueDone.length / dueTasks.length * 100) : null,
      focusSec: focusSec, byTag: byTag, byTask: byTaskArr.slice(0, 5),
      restCount: w.restCount || 0,
      moodCounts: mood.counts, moodList: mood.list, moodDays: mood.days, moodTop: mood.top,
      leavesInWeek: leavesInWeek, nextFocus: nextFocus
    };
  }
  function renderWeeklyReview() {
    var box = $("weeklyReview");
    if (!box) return;
    var r = weeklyReviewData();
    if (!r) { box.innerHTML = ""; return; }
    var cardDone = "完成 " + r.doneCount + " 件小事" + (r.restCount > 0 ? "，休息 " + r.restCount + " 件" : "");
    var cardNext = r.nextFocus || "手头这一件，慢慢推进";
    var cardMood = (r.moodDays > 0 && r.moodTop) ? (r.moodTop + (r.moodList[0] ? " · " + r.moodList[0].count + " 天" : "")) : "还没记心情，想记就点一颗";
    var html = '<div class="wr-card" aria-label="复盘卡">';
    html += '<div class="rc-row"><div class="rc-txt"><span class="rc-lab">本周完成</span><span class="rc-main">' + cardDone + '</span></div>' + pfIcon("pf-flower-04", "rc-deco") + '</div>';
    html += '<div class="rc-row">' + pfIcon("pf-flower-01", "rc-ico") + '<div class="rc-txt"><span class="rc-lab">继续推进</span><span class="rc-main">' + shEsc(cardNext) + '</span></div><span class="rc-side">下计划</span></div>';
    html += '<div class="rc-row">' + pfIcon("pf-leaf-01", "rc-ico") + '<div class="rc-txt"><span class="rc-lab">一点心情</span><span class="rc-main">' + shEsc(cardMood) + '</span></div></div>';
    html += '</div>';
    html += '<div class="wr-title">本周复盘速览</div>';
    html += '<div class="wr-grid">';
    html += '<div class="wr-stat"><b>' + r.doneCount + '</b><span>本周完成 · 件</span></div>';
    html += '<div class="wr-stat"><b>' + r.activeDays + '/7</b><span>有记录的天</span></div>';
    html += '<div class="wr-stat"><b>' + (r.rate === null ? "—" : r.rate + "%") + '</b><span>到期完成率</span></div>';
    html += '<div class="wr-stat"><b>' + (r.focusSec > 0 ? focusMinShort(r.focusSec) : "—") + '</b><span>专注时长</span></div>';
    html += '</div>';
    if (r.rate === null) {
      html += '<div class="wr-note">本周没有设截止日的任务，完成率不适用；没截止日的小事不计入。耗时来自本周完成任务的专注记录。</div>';
    } else {
      html += '<div class="wr-note">本周到期 ' + r.dueTotal + ' 件，完成 ' + r.dueDone + ' 件；完成率只统计有截止日的任务，没截止日的小事不计入。耗时来自本周完成任务的专注记录。</div>';
    }
    if (r.restCount > 0) {
      html += '<div class="wr-rest">其中 <b>' + r.restCount + '</b> 件是休息 / 充电——休息也算数 🌿</div>';
    } else {
      html += '<div class="wr-rest">这周还没记休息的小事；散步、看综艺、早睡也算一件。</div>';
    }
    if (r.moodDays > 0) {
      html += '<div class="wr-moods">这周心情：' + r.moodList.map(function (m) {
        return '<span>' + shEsc(m.mood) + ' ×' + m.count + '</span>';
      }).join(" · ") + '</div>';
    } else {
      html += '<div class="wr-moods">这周还没记心情；想记的话，点一颗就好。</div>';
    }
    if (r.byTag.length) {
      var maxSec = r.byTag[0].sec;
      html += '<div class="wr-sub">耗时分布 · 按标签</div>';
      r.byTag.forEach(function (row) {
        var pct = Math.max(6, Math.round(row.sec / maxSec * 100));
        html += '<div class="wr-row"><span class="wr-lab">#' + shEsc(row.tag) + '</span><span class="wr-bar"><i style="width:' + pct + '%"></i></span><span class="wr-val">' + focusMinShort(row.sec) + '</span></div>';
      });
      html += '<div class="wr-note">专注最多：' + r.byTask.slice(0, 3).map(function (t) {
        return '《' + shEsc(t.title) + '》' + focusMinShort(t.sec);
      }).join(" · ") + '</div>';
    } else {
      html += '<div class="wr-note">还没有专注记录。点任务里的「开始专注」或「专注模式」，下周这里会出现耗时分布。</div>';
    }
    html += '<div class="wr-actions"><button type="button" class="bc-link" id="wrWrite">写一条复盘 · 套「周复盘」模板</button><span class="wr-action-tip">周报只做统计，不给你打分；不写也没关系。</span></div>';
    box.innerHTML = html;
    var writeBtn = $("wrWrite");
    if (writeBtn) writeBtn.addEventListener("click", function () {
      $("weeklyModal").classList.remove("show");
      pendingReviewTpl = "week";
      openReview();
    });
  }

  function refreshWeeklyView() {
    if (!weeklyRaw) return;
    weeklyData = buildWeekly(weeklyRaw, -weeklyWeek * 7);
    $("weeklyRange").textContent = weeklyData.dates[0] + " ～ " + weeklyData.dates[6];
    $("weeklyNext").disabled = weeklyWeek >= 0;
    $("weeklyPrev").disabled = weeklyWeek <= -11;
    if ($("weeklyReason")) $("weeklyReason").value = weeklyReasonFor(weeklyData.dates[0]);
    var label = weeklyWeek === 0 ? "本周" : (Math.abs(weeklyWeek) + " 周前");
    var rv = weeklyReviewData();
    $("weeklyHint").textContent = label + " · 完成 " + (rv ? rv.doneCount : weeklyData.done) + " 件 · 有记录 " +
      (rv ? rv.activeDays : weeklyData.dayCounts.filter(function (c) { return c > 0; }).length) + " 天 · 休息/充电 " +
      (rv ? rv.restCount : 0) + " 件 · 图片可切导出分享卡 / 手账体 / 数据版；下方复盘速览，可输入遮挡词后保存图片";
    syncWeeklyModeUI();
    drawWeekly();
    renderWeeklyReview();
  }
  function openWeekly() {
    $("moreMenu").hidden = true;
    api("/api/tasks?today=" + localTodayISO()).then(function (taskData) {
      return api("/api/stats?today=" + localTodayISO()).then(function (stats) {
        return api("/api/reviews").then(function (reviews) {
          return { tasks: taskData.tasks, stats: stats, reviews: reviews.items };
        });
      });
    }).then(function (data) {
      weeklyRaw = data;
      weeklyWeek = 0;
      $("weeklyMask").value = localStorage.getItem("tj_weekly_mask") || "";
      refreshWeeklyView();
      $("weeklyModal").classList.add("show");
    }).catch(function (err) { setStatus(err.message, "err"); });
  }

  if ($("openWeekly")) {
    $("openWeekly").addEventListener("click", openWeekly);
    $("weeklyPrev").addEventListener("click", function () {
      if (weeklyWeek > -11) { weeklyWeek -= 1; refreshWeeklyView(); }
    });
    $("weeklyNext").addEventListener("click", function () {
      if (weeklyWeek < 0) { weeklyWeek += 1; refreshWeeklyView(); }
    });
    $("weeklyClose").addEventListener("click", function () { $("weeklyModal").classList.remove("show"); });
    $("weeklyDone").addEventListener("click", function () { $("weeklyModal").classList.remove("show"); });
    $("weeklyModal").addEventListener("click", function (event) {
      if (event.target === this) this.classList.remove("show");
    });
    $("weeklyMask").addEventListener("input", function () {
      localStorage.setItem("tj_weekly_mask", this.value);
      drawWeekly();
    });
    if ($("weeklyReason")) $("weeklyReason").addEventListener("input", function () {
      if (!weeklyData) return;
      try { localStorage.setItem(weeklyReasonKey(weeklyData.dates[0]), this.value.trim()); } catch (err) {}
      drawWeekly();
    });
    if ($("weeklyMode")) $("weeklyMode").addEventListener("click", function (event) {
      var btn = event.target.closest("button[data-wmode]");
      if (!btn) return;
      setWeeklyMode(btn.dataset.wmode);
    });
    if (navigator.canShare && $("weeklyShare")) {
      $("weeklyShare").hidden = false;
      $("weeklyShare").addEventListener("click", function () {
        var cv = $("weeklyCanvas");
        if (!cv || !weeklyData) return;
        cv.toBlob(function (blob) {
          if (!blob) return;
          var file = new File([blob], "任务手账周报-" + weeklyData.dates[0] + ".png", { type: "image/png" });
          if (navigator.canShare({ files: [file] })) {
            navigator.share({ files: [file], title: "我的本周手账周报", text: "这周的小事，都贴进手账啦" }).catch(function () {});
          } else {
            toast("这个浏览器不支持直接分享，点「保存图片」也可以", "ok");
          }
        }, "image/png");
      });
    }
    $("weeklyDownload").addEventListener("click", weeklyDownloadConfirm);
    if ($("weeklyBatchBtn")) $("weeklyBatchBtn").addEventListener("click", weeklyBatchConfirm);
    if ($("weeklyCopyText")) $("weeklyCopyText").addEventListener("click", weeklyTextCopy);
    if ($("weeklyExportTxt")) $("weeklyExportTxt").addEventListener("click", weeklyTextDownload);

  }
  var weeklySkipReview = false;
  function weeklyTextReport() {
    if (!weeklyData) return "";
    var w = weeklyData;
    var maskWords = $("weeklyMask").value.trim().split(/\s+/).filter(Boolean);
    function maskLine(t) {
      for (var i = 0; i < maskWords.length; i++) if (String(t).indexOf(maskWords[i]) >= 0) return "（含遮挡词，已隐藏）";
      return String(t);
    }
    var names = ["周一", "周二", "周三", "周四", "周五", "周六", "周日"];
    var active = w.dayCounts.filter(function (c) { return c > 0; }).length;
    var lines = [];
    lines.push("任务手账 · 周报文字版");
    lines.push(w.dates[0] + " ～ " + w.dates[6]);
    lines.push("本周完成 " + w.weekDone + " 项 · 活跃 " + active + " 天 · 复盘 " + w.weekReviews + " 天");
    lines.push("");
    lines.push("每日：");
    w.dayCounts.forEach(function (c, i) { lines.push("  " + names[i] + "：" + (c > 0 ? "完成 " + c + " 项" : "留白")); });
    if (w.bestDay) lines.push("最投入的一天：" + w.bestDay);
    if (w.tags && w.tags.length) lines.push("关键词：" + w.tags.map(function (t) { return "#" + t; }).join(" "));
    var rv = weeklyReviewData();
    if (rv) {
      lines.push("");
      lines.push("复盘速览：");
      lines.push("  到期任务完成率：" + (rv.rate === null
        ? "本周没有设截止日的任务（不适用）"
        : rv.rate + "%（完成 " + rv.dueDone + " / 到期 " + rv.dueTotal + " 件）"));
      lines.push("  专注时长：" + focusMinText(rv.focusSec) + (rv.byTag.length
        ? "（" + rv.byTag.map(function (x) { return "#" + x.tag + " " + focusMinShort(x.sec); }).join("、") + "）"
        : "（还没有专注记录）"));
      lines.push("  休息 / 充电：" + rv.restCount + " 件" + (rv.restCount > 0
        ? "（休息也算数）"
        : "（散步、看综艺、早睡也算一件）"));
      if (rv.leavesInWeek > 0) lines.push("  假条：这周用了 " + rv.leavesInWeek + " 天休息日（只衔接，不算断签）");
      if (rv.moodDays > 0) lines.push("  心情：" + rv.moodList.map(function (m) { return m.mood + " " + m.count + " 天"; }).join("、"));
      var weeklyWhy = weeklyReasonFor(w.dates[0]).trim();
      if (weeklyWhy) lines.push("  这周想留下的理由：" + maskLine(weeklyWhy));
      if (rv.byTask.length) lines.push("  专注最多：" + rv.byTask.slice(0, 3).map(function (t) {
        return "《" + maskLine(t.title) + "》" + focusMinShort(t.sec);
      }).join("、"));
    }
    lines.push("");
    lines.push("复盘摘录：");
    if (w.texts && w.texts.length) w.texts.forEach(function (t) { lines.push("  - " + maskLine(t)); });
    else lines.push("  （这周还没有写复盘）");
    lines.push("");
    lines.push("—— 任务手账 · 慢慢来，比较快");
    return lines.join("\n");
  }
  function doWeeklyDownload() {
    var cv = $("weeklyCanvas");
    if (!cv || !weeklyData) return;
    try {
      triggerDownload("任务手账周报-" + weeklyData.dates[0] + ".png", cv.toDataURL("image/png"));
      toast("周报已导出为图片", "ok");
    } catch (err) {
      setStatus("导出失败，请换个浏览器再试", "err");
    }
  }
  function weeklyDownloadConfirm() {
    if (!weeklyData || !weeklyRaw) return;
    var mask = $("weeklyMask").value.trim();
    var styleName = weeklyStyleName(weeklyMode);
    var included = weeklyMode === "story"
      ? "完成数、节奏、休息/假条、复盘摘录（如有）、你写的理由（如有）"
      : (weeklyMode === "summary" ? "本周主题关键词、完成/休息件数、你写的理由（如有）" : "完成数、7 日节奏、关键词、复盘摘录（如有）");
    var riskText = weeklyMode === "summary"
      ? "摘要卡会展示主题关键词、完成/休息件数与（如填写）理由：请确认遮挡词已经覆盖不想露出的名字 / 公司 / 学校等；不含任务标题与复盘原文。"
      : "复盘摘录或你写的理由可能写进图片：请确认遮挡词已经覆盖不想露出的名字 / 公司 / 学校等；系统不会自动识别照片或背景。";
    openExportConfirm({
      title: "导出周报图片前，再确认一次",
      lead: "先把要带出去的内容看一遍；这张图片会保存到本地，不会上传服务器。",
      items: [
        "图片：" + weeklyData.dates[0] + " ～ " + weeklyData.dates[6] + " · 720×960 · " + styleName,
        "包含：" + included,
        "不含：任务标题明细、账号名、定位、照片附件",
        "遮挡词：" + (mask ? "已填「" + mask + "」" : "未填（如需遮挡请先填写）")
      ],
      risks: [
        riskText,
        "图片保存后可被转发，发出去后无法撤回。"
      ],
      agreeText: "我看过周报内容，确认遮挡已足够、没有不想公开的信息",
      goText: "确认导出周报 PNG"
    }, doWeeklyDownload);
  }
  function weeklyBatchUrls(n, safe) {
    var prevData = weeklyData;
    var prevSkip = weeklySkipReview;
    var files = [];
    for (var off = 0; off < n; off++) {
      weeklyData = buildWeekly(weeklyRaw, -off * 7);
      weeklySkipReview = !!safe;
      drawWeekly();
      files.push({ name: "taskjournal-week-" + weeklyData.dates[0] + ".png", data: dataUrlToBytes($("weeklyCanvas").toDataURL("image/png")) });
    }
    weeklySkipReview = prevSkip;
    weeklyData = prevData;
    refreshWeeklyView();
    return files;
  }
  function weeklyBatchConfirm() {
    if (!weeklyRaw) return;
    var n = Number($("weeklyBatchN").value) || 4;
    var safe = $("weeklyBatchSafe").checked;
    var mask = $("weeklyMask").value.trim();
    var styleName = weeklyStyleName(weeklyMode);
    var contentLine = weeklyMode === "summary"
      ? ("内容：本周主题关键词、完成/休息件数与节奏" + (safe ? "；已选择「批量不含复盘原文」（更安全），理由不会带上" : "；如填写理由会一并带上；当前遮挡词：" + (mask || "未填")))
      : ("复盘摘录：" + (safe ? "已选择「批量不含复盘原文」（更安全）" : "会包含复盘摘录；当前遮挡词：" + (mask || "未填")) + (weeklyMode === "story" && !safe ? "；手账体里的理由也会一并带上" : ""));
    var safeRisk = weeklyMode === "summary"
      ? ["批量导出为简化版，仅保留主题关键词、统计与节奏；仍建议核对关键词没有暴露不想公开的信息。"]
      : ["批量导出为简化版，仅保留手账体叙述/统计、节奏与关键词；仍建议核对关键词与叙述没有暴露不想公开的信息。"];
    var fullRisk = weeklyMode === "summary"
      ? ["主题关键词与（如填写）理由会写进每张图片；请确认遮挡词足够，或勾选「批量不含复盘原文」。", "ZIP 里的图片可被转发，发出去后无法撤回。"]
      : (weeklyMode === "story"
        ? ["复盘摘录（以及手账体里的理由）会写进每张图片；请确认遮挡词足够，或勾选「批量不含复盘原文」。", "ZIP 里的图片可被转发，发出去后无法撤回。"]
        : ["复盘摘录会写进每张图片；请确认遮挡词足够，或勾选「批量不含复盘原文」。", "ZIP 里的图片可被转发，发出去后无法撤回。"]);
    openExportConfirm({
      title: "批量导出 " + n + " 张周报前，再确认一次",
      lead: "会逐周生成 " + n + " 张干净的周报图片，打包成一个 ZIP 下载（不上传服务器）。",
      items: [
        "范围：最近 " + n + " 周（含本周，每周一张）",
        "尺寸与样式：720×960 PNG · " + styleName + " · 不含任务标题、账号名、定位、照片附件",
        contentLine,
        "打包：ZIP 下载到本机"
      ],
      risks: safe ? safeRisk : fullRisk,
      agreeText: "我确认这 " + n + " 张周报可以导出",
      goText: "确认导出 ZIP"
    }, function () {
      var files = weeklyBatchUrls(n, safe);
      downloadZip("任务手账-周报-最近" + n + "周.zip", files);
      toast("已导出最近 " + n + " 周 · " + files.length + " 张周报 PNG（ZIP）", "ok");
    });
  }
  function weeklyTextCopy() {
    if (!weeklyData) return;
    copyText(weeklyTextReport(), "周报文字版已复制，可直接贴到备忘录");
  }
  function weeklyTextDownload() {
    if (!weeklyData) return;
    downloadTextFile("任务手账周报-" + weeklyData.dates[0] + ".txt", weeklyTextReport());
    toast("周报文字稿已下载", "ok");
  }
  /* ---------- 备份与恢复 / 自动快照提醒 ---------- */
  var backupInfoCache = null;
  function backupAgoText(iso) {
    if (!iso) return "还没有导出过";
    var t = new Date(iso);
    if (isNaN(t.getTime())) return "还没有导出过";
    var diff = Date.now() - t.getTime();
    if (diff < 60000) return "刚刚";
    if (diff < 3600000) return Math.round(diff / 60000) + " 分钟前";
    if (diff < 86400000) return Math.round(diff / 3600000) + " 小时前";
    return Math.max(1, Math.round(diff / 86400000)) + " 天前";
  }
  function renderBackupLast() {
    var node = $("backupLastInfo");
    if (!node) return;
    var last = "";
    try { last = localStorage.getItem("tj_last_export") || ""; } catch (err) {}
    if (!last) { node.textContent = "还没有导出过（本机记录；换设备后不显示）"; return; }
    var t = new Date(last);
    if (isNaN(t.getTime())) { node.textContent = "还没有导出过"; return; }
    var full = t.getFullYear() + "-" + String(t.getMonth() + 1).padStart(2, "0") + "-" + String(t.getDate()).padStart(2, "0") +
      " " + String(t.getHours()).padStart(2, "0") + ":" + String(t.getMinutes()).padStart(2, "0");
    var days = Math.floor((Date.now() - t.getTime()) / 86400000);
    node.textContent = full + "（" + backupAgoText(last) + "）" + (days >= 14 ? " · 已经超过 14 天，该再备份一次了" : " · 谢谢，备份让记录更安心");
  }
  function renderBackupInfo(info) {
    var node = $("backupAutoInfo");
    if (!node) return;
    if (!info || !info.count) { node.textContent = "还没有自动快照：第一次保存后才会生成（每天最多一份，最多保留 14 份）"; return; }
    var kb = (Number(info.bytes) || 0) / 1024;
    node.textContent = "已有 " + info.count + " 份快照；最新：" + (info.latest || "—") + "；约 " + (kb < 1024 ? kb.toFixed(1) + " KB" : (kb / 1024).toFixed(1) + " MB");
  }
  function loadBackupInfo() {
    var node = $("backupAutoInfo");
    if (node) node.textContent = "正在读取自动快照…";
    return api("/api/backup-info").then(function (info) {
      backupInfoCache = info;
      renderBackupInfo(info);
      return info;
    }).catch(function (err) {
      if (node) node.textContent = "暂时读不到自动快照信息（" + ((err && err.message) || "网络不稳") + "）";
    });
  }
  function markBackupDone() {
    try { localStorage.setItem("tj_last_export", new Date().toISOString()); } catch (err) {}
    renderBackupLast();
    var box = $("backupReminder");
    if (box) box.hidden = true;
    if (backupInfoCache) renderBackupInfo(backupInfoCache);
  }
  function snoozeBackup(days) {
    try { localStorage.setItem("tj_backup_snooze", String(Date.now() + days * 86400000)); } catch (err) {}
    var box = $("backupReminder");
    if (box) box.hidden = true;
    toast("已关闭备份提醒 " + days + " 天；记得想起来时去备份", "ok");
  }
  function openBackupModal() {
    closeAllDrawers();
    if (typeof closeMoreMenu === "function") closeMoreMenu();
    if ($("moreMenu")) $("moreMenu").hidden = true;
    if (!$("backupModal")) return;
    renderBackupLast();
    $("backupModal").classList.add("show");
    loadBackupInfo();
  }
  function closeBackupModal() { if ($("backupModal")) $("backupModal").classList.remove("show"); }
  function maybeBackupReminder(tasks) {
    var box = $("backupReminder");
    if (!box) return;
    if (!tasks || !tasks.length) { box.hidden = true; return; }
    var snooze = 0, last = "";
    try {
      snooze = Number(localStorage.getItem("tj_backup_snooze") || 0);
      last = localStorage.getItem("tj_last_export") || "";
    } catch (err) {}
    if (Date.now() < snooze) { box.hidden = true; return; }
    if (last) {
      var lt = new Date(last).getTime();
      if (!isNaN(lt) && Date.now() - lt < 14 * 86400000) { box.hidden = true; return; }
    }
    function paint(info) {
      box.innerHTML = "";
      var text = el("span", "br-text");
      var lead = document.createElement("b");
      lead.textContent = last ? ("上次手动备份是 " + backupAgoText(last)) : "还没有手动备份过";
      text.appendChild(lead);
      text.appendChild(document.createTextNode(" 任务和复盘只在本站服务器上，自动快照也在同一台服务器；花几秒下载一份放到自己手里更安心。" + (info && info.count ? (" 自动快照：" + info.count + " 份，最新 " + info.latest + "。") : " 自动快照：暂时还没有。")));
      box.appendChild(text);
      var go = el("button", "primary", "去备份");
      go.type = "button";
      go.addEventListener("click", openBackupModal);
      box.appendChild(go);
      var later = el("button", "", "7 天后再提醒");
      later.type = "button";
      later.addEventListener("click", function () { snoozeBackup(7); });
      box.appendChild(later);
      box.hidden = false;
    }
    if (backupInfoCache) paint(backupInfoCache);
    else api("/api/backup-info").then(function (info) { backupInfoCache = info; paint(info); }).catch(function () { paint(null); });
  }
  if ($("openBackup")) $("openBackup").addEventListener("click", openBackupModal);
  if ($("backupCloseX")) $("backupCloseX").addEventListener("click", closeBackupModal);
  if ($("backupDone")) $("backupDone").addEventListener("click", closeBackupModal);
  if ($("backupModal")) $("backupModal").addEventListener("click", function (event) { if (event.target === this) closeBackupModal(); });
  if ($("backupRestoreBtn")) $("backupRestoreBtn").addEventListener("click", function () {
    closeBackupModal();
    if ($("openImport")) $("openImport").click();
  });
  ["bkJson", "bkTxt", "bkMd", "bkSnap"].forEach(function (id) {
    if ($(id)) $(id).addEventListener("click", function () {
      markBackupDone();
      toast("已开始下载备份；请把它放到你自己的电脑/网盘里", "ok");
    });
  });
  if (document.querySelectorAll) {
    Array.prototype.forEach.call(document.querySelectorAll('a[href^="/api/export"], a[href="/api/backup.txt"]'), function (a) {
      a.addEventListener("click", function () { markBackupDone(); });
    });
  }
  document.addEventListener("keydown", function (event) {
    if (event.key === "Escape" && $("backupModal") && $("backupModal").classList.contains("show")) closeBackupModal();
  });
  /* ---------- 账号设置 ---------- */
  function openAccount() {
    $("pwdMsg").textContent = "";
    $("emailState").textContent = "";
    api("/api/prefs").then(function (data) {
      if (data.email) $("emailInput").value = data.email;
    }).catch(function () {});
    $("accountModal").classList.add("show");
  }
  $("openAccount").addEventListener("click", openAccount);
  $("accountCancel").addEventListener("click", function () { $("accountModal").classList.remove("show"); });
  $("accountModal").addEventListener("click", function (event) {
    if (event.target === this) this.classList.remove("show");
  });
  $("pwdForm").addEventListener("submit", function (event) {
    event.preventDefault();
    if ($("newPass").value !== $("newPass2").value) {
      $("pwdMsg").textContent = "两次输入的新密码不一致";
      return;
    }
    var body = "old=" + encodeURIComponent($("oldPass").value) +
               "&new=" + encodeURIComponent($("newPass").value);
    fetch("/api/password", { method: "POST", headers: { "X-CSRF": csrfToken() }, body: body })
      .then(function (res) { return res.json(); })
      .then(function (data) {
        if (data.error) { $("pwdMsg").textContent = data.error; return; }
        $("pwdMsg").style.color = "#3f6140";
        $("pwdMsg").textContent = "密码已更新，其它设备已下线";
        $("oldPass").value = "";
        $("newPass").value = "";
      })
      .catch(function () { $("pwdMsg").textContent = "修改失败，请稍后再试"; });
  });
  $("saveEmail").addEventListener("click", function () {
    var body = "email=" + encodeURIComponent($("emailInput").value.trim());
    fetch("/api/email/set", { method: "POST", headers: { "X-CSRF": csrfToken() }, body: body })
      .then(function (res) { return res.json(); })
      .then(function (data) {
        $("emailState").textContent = data.error ? data.error : "已保存";
      })
      .catch(function () { $("emailState").textContent = "保存失败"; });
  });
  $("logoutAll").addEventListener("click", function () {
    if (!window.confirm("所有设备（包括这台）都会被退出登录，继续？")) return;
    api("/api/logout-all").then(function () { location.href = "/login"; })
      .catch(function () { location.href = "/login"; });
  });

  /* ---------- 首次引导 ---------- */
  var GUIDE_STEPS = [
    { title: "先写一件最小的小事", text: "不用想太多：背 10 个单词、把快递取回来、11 点前放下手机……写一句就好。", target: "#title" },
    { title: "点「记下」贴进手账", text: "写好后点「＋ 记下」，它就会出现在今天的清单里；日期、标签这些选项先不用管，以后想加再加。", target: "#addBtn" },
    { title: "做完点一下圆圈", text: "每完成一件，点任务前面的圆圈：纸面会落下一枚小印章和彩纸。集邮、信箱这些，等你完成两件再慢慢看。", target: "#tasks" }
  ];
  var guideIndex = 0;
  function showGuideStep() {
    var step = GUIDE_STEPS[guideIndex];
    $("guideTitle").textContent = step.title;
    $("guideText").textContent = step.text;
    $("guideStep").textContent = "STEP " + (guideIndex + 1) + " / " + GUIDE_STEPS.length;
    $("guideNext").textContent = guideIndex === GUIDE_STEPS.length - 1 ? "开始写" : "下一步";
    var dots = $("guideDots").children;
    for (var i = 0; i < dots.length; i++) dots[i].classList.toggle("on", i === guideIndex);
    var spot = $("guideSpot");
    var targetSel = step.target;
    if (window.innerWidth <= 860 && targetSel && targetSel.indexOf("#open") === 0) targetSel = "#moreBtn";
    var el = targetSel ? document.querySelector(targetSel) : null;
    if (el && el.getBoundingClientRect().width === 0) el = document.querySelector(".appbar");
    if (el) {
      var box = el.getBoundingClientRect();
      spot.hidden = false;
      spot.style.left = Math.max(4, box.left - 6) + "px";
      spot.style.top = Math.max(4, box.top - 6) + "px";
      spot.style.width = (box.width + 12) + "px";
      spot.style.height = (box.height + 12) + "px";
    } else {
      spot.hidden = true;
    }
  }
  function closeGuide() {
    localStorage.setItem("tj_guide_seen", "1");
    $("guide").hidden = true;
    $("guideSpot").hidden = true;
    if (window.TJ_MULTI) api("/api/prefs?guided=1").catch(function () {});
  }
  $("guideSkip").addEventListener("click", closeGuide);
  $("guideNext").addEventListener("click", function () {
    if (guideIndex >= GUIDE_STEPS.length - 1) { closeGuide(); if ($("title")) $("title").focus(); return; }
    guideIndex += 1;
    showGuideStep();
  });
  /* ---------- 手账小提示：完成 1 / 2 / 4 件后渐进出现 ---------- */
  var tipSeen = false;
  var TIP_DEFS = [
    { key: "foot", need: 1,
      title: "第一件小事完成啦",
      text: "可以做成一张卡片留念，也可以去「进度足迹」看看这周的脚印。发不发都可以，先记给自己。",
      actions: [["做张卡片", function () { openShareCard("today"); }], ["看看足迹", function () { openStats(); }], ["知道啦", null]] },
    { key: "buddies", need: 2,
      title: "想找个人一起打卡吗？",
      text: "集邮册里可以叫上搭子互相盖个章。默认完全私密，只有你能看到打卡；先自己用也完全没问题。",
      actions: [["去集邮册", function () { openBuddies(); }], ["先自己用", null]] },
    { key: "letters", need: 4,
      title: "心里有话，也可以写给自己",
      text: "信箱支持写一封只有自己能看到的私密信；写给搭子是可选项。",
      actions: [["写给自己", function () { openLetters(); setLetterMode("self"); }], ["先看看", null]] }
  ];
  function hideTip() {
    if ($("tipCard")) $("tipCard").hidden = true;
    tipSeen = true;
  }
  function showTip(def) {
    if (!$("tipCard")) return;
    tipSeen = true;
    $("tipCard").dataset.key = def.key;
    $("tipTitle").textContent = def.title;
    $("tipText").textContent = def.text;
    var box = $("tipActions");
    box.innerHTML = "";
    def.actions.forEach(function (pair) {
      var btn = el("button", pair[1] ? "tip-btn primary" : "tip-btn", pair[0]);
      btn.type = "button";
      btn.addEventListener("click", function () {
        try { localStorage.setItem("tj_tip_" + def.key, "1"); } catch (err) {}
        hideTip();
        if (pair[1]) pair[1]();
      });
      box.appendChild(btn);
    });
    $("tipCard").hidden = false;
  }
  if ($("tipClose")) {
    $("tipClose").addEventListener("click", function () {
      var key = $("tipCard").dataset.key || "";
      if (key) { try { localStorage.setItem("tj_tip_" + key, "1"); } catch (err) {} }
      hideTip();
    });
  }
  function maybeProgressiveTip(stats) {
    if (!stats || tipSeen || !$("tipCard")) return;
    if ($("guide") && !$("guide").hidden) return;
    var done = stats.done || 0;
    if (done < 1) return;
    for (var i = 0; i < TIP_DEFS.length; i++) {
      var def = TIP_DEFS[i];
      if (done < def.need) continue;
      var seen = false;
      try { seen = localStorage.getItem("tj_tip_" + def.key) === "1"; } catch (err) {}
      if (seen) continue;
      showTip(def);
      return;
    }
  }
  /* ---------- 手账小提示：完成 1 / 2 / 4 件后渐进出现 ---------- */
  var tipSeen = false;
  var TIP_DEFS = [
    { key: "foot", need: 1,
      title: "第一件小事完成啦",
      text: "可以做成一张卡片留念，也可以去「进度足迹」看看这周的脚印。发不发都可以，先记给自己。",
      actions: [["做张卡片", function () { openShareCard("today"); }], ["看看足迹", function () { openStats(); }], ["知道啦", null]] },
    { key: "buddies", need: 2,
      title: "想找个人一起打卡吗？",
      text: "集邮册里可以叫上搭子互相盖个章。默认完全私密，只有你能看到打卡；先自己用也完全没问题。",
      actions: [["去集邮册", function () { openBuddies(); }], ["先自己用", null]] },
    { key: "letters", need: 4,
      title: "心里有话，也可以写给自己",
      text: "信箱支持写一封只有自己能看到的私密信；写给搭子是可选项。",
      actions: [["写给自己", function () { openLetters(); setLetterMode("self"); }], ["先看看", null]] }
  ];
  function hideTip() {
    if ($("tipCard")) $("tipCard").hidden = true;
    tipSeen = true;
  }
  function showTip(def) {
    if (!$("tipCard")) return;
    tipSeen = true;
    $("tipCard").dataset.key = def.key;
    $("tipTitle").textContent = def.title;
    $("tipText").textContent = def.text;
    var box = $("tipActions");
    box.innerHTML = "";
    def.actions.forEach(function (pair) {
      var btn = el("button", pair[1] ? "tip-btn primary" : "tip-btn", pair[0]);
      btn.type = "button";
      btn.addEventListener("click", function () {
        try { localStorage.setItem("tj_tip_" + def.key, "1"); } catch (err) {}
        hideTip();
        if (pair[1]) pair[1]();
      });
      box.appendChild(btn);
    });
    $("tipCard").hidden = false;
  }
  if ($("tipClose")) {
    $("tipClose").addEventListener("click", function () {
      var key = $("tipCard").dataset.key || "";
      if (key) { try { localStorage.setItem("tj_tip_" + key, "1"); } catch (err) {} }
      hideTip();
    });
  }
  function maybeProgressiveTip(stats) {
    if (!stats || tipSeen || !$("tipCard")) return;
    if ($("guide") && !$("guide").hidden) return;
    var done = stats.done || 0;
    if (done < 1) return;
    for (var i = 0; i < TIP_DEFS.length; i++) {
      var def = TIP_DEFS[i];
      if (done < def.need) continue;
      var seen = false;
      try { seen = localStorage.getItem("tj_tip_" + def.key) === "1"; } catch (err) {}
      if (seen) continue;
      showTip(def);
      return;
    }
  }
  function maybeShowGuide() {
    if (!window.TJ_MULTI || localStorage.getItem("tj_guide_seen")) return;
    // 本地没记录时问一下服务端：看过就只写回本地，不再打扰
    api("/api/prefs").then(function (data) {
      if (data && data.guided === "1") {
        localStorage.setItem("tj_guide_seen", "1");
        return;
      }
      guideIndex = 0;
      showGuideStep();
      $("guide").hidden = false;
    }).catch(function () {
      guideIndex = 0;
      showGuideStep();
      $("guide").hidden = false;
    });
  }
  maybeShowGuide();
  // 抽屉：标题/备注脏状态、属性快捷修改、拖放上传
  if ($("drawerTitleInput")) {
    $("drawerTitleInput").addEventListener("input", markDirty);
    $("notes").addEventListener("input", markDirty);
    $("drawerTitleInput").addEventListener("blur", function () {
      if (!drawerTask || !drawerDirty) return;
      flushDrawerSave(); // 失焦时立即保存（输入过程已自动排期）
    });
    $("drawerPriority").addEventListener("click", function () {
      if (!drawerTask) return;
      var next = drawerTask.priority === 3 ? 1 : drawerTask.priority + 1;
      api("/api/update?id=" + drawerTask.id + "&priority=" + next)
        .then(function () { return reloadDrawer(); });
    });
    $("drawerDue").addEventListener("click", function () {
      if (!drawerTask) return;
      if (drawerTask.repeat) { setDrawerStatus("周期任务不设截止日期"); return; }
      var value = window.prompt("截止日期（YYYY-MM-DD，留空表示清除）", drawerTask.due || "");
      if (value === null) return;
      var v = value.trim() || "-";
      api("/api/update?id=" + drawerTask.id + "&due=" + encodeURIComponent(v))
        .then(function () { return reloadDrawer(); })
        .catch(function (err) { setDrawerStatus(err.message); });
    });
    $("drawerRepeat").addEventListener("click", function () {
      if (!drawerTask) return;
      var order = ["", "daily", "weekly", "monthly"];
      var idx = order.indexOf(drawerTask.repeat || "");
      var next = order[(idx + 1) % order.length];
      api("/api/update?id=" + drawerTask.id + "&repeat=" + encodeURIComponent(next))
        .then(function () { return reloadDrawer(); });
    });
    $("drawerTags").addEventListener("click", function () {
      if (!drawerTask) return;
      var value = window.prompt("用空格分隔多个标签（留空清除）：", (drawerTask.tags || []).join(" "));
      if (value === null) return;
      var wanted = value.split(/\s+/).filter(Boolean);
      var chain = Promise.resolve();
      (drawerTask.tags || []).forEach(function (tag) {
        if (wanted.indexOf(tag) >= 0) return;
        chain = chain.then(function () {
          return api("/api/tagremove?id=" + drawerTask.id + "&tag=" + encodeURIComponent(tag));
        });
      });
      wanted.forEach(function (tag) {
        if ((drawerTask.tags || []).indexOf(tag) >= 0) return;
        chain = chain.then(function () {
          return api("/api/tagadd?id=" + drawerTask.id + "&tag=" + encodeURIComponent(tag));
        });
      });
      chain.then(function () { return reloadDrawer(); })
        .catch(function (err) { setDrawerStatus(err.message); });
    });
    $("dropzone").addEventListener("click", function () { $("fileInput").click(); });
    ["dragover", "dragenter"].forEach(function (name) {
      $("dropzone").addEventListener(name, function (event) {
        event.preventDefault();
        this.style.borderColor = "var(--red)";
      });
    });
    ["dragleave", "drop"].forEach(function (name) {
      $("dropzone").addEventListener(name, function (event) {
        event.preventDefault();
        this.style.borderColor = "";
      });
    });
  }
  /* ---------- 省电极简 / 安静白纸 ---------- */
  var liteMode = false;
  function applyLite(on, silent) {
    liteMode = !!on;
    window.__liteMode = liteMode;
    document.body.classList.toggle("lite-mode", liteMode);
    try { localStorage.setItem("tj_lite", liteMode ? "1" : "0"); } catch (err) {}
    if ($("liteOn")) $("liteOn").checked = liteMode;
    if (!silent && window.TJ_MULTI) api("/api/prefs?lite=" + (liteMode ? "1" : "0")).catch(function () {});
  }
  if ($("liteOn")) {
    $("liteOn").addEventListener("change", function () {
      applyLite(this.checked);
      toast(this.checked ? "已切到省电极简，安静写一会儿" : "已恢复手绘装饰", "ok");
    });
  }
  applyLite((function () { try { return localStorage.getItem("tj_lite") === "1"; } catch (err) { return false; } })(), true);
  /* ---------- 完成反馈：calm 轻轻划线 / full 盖章+纸屑 / off 关闭动画 ---------- */
  var fxMode = "calm";
  function applyFx(mode, silent) {
    if (mode !== "calm" && mode !== "full" && mode !== "off") mode = "calm";
    fxMode = mode;
    try { localStorage.setItem("tj_fx", mode); } catch (err) {}
    if ($("fxSel")) $("fxSel").value = mode;
    if (!silent && window.TJ_MULTI) api("/api/prefs?fx=" + mode).catch(function () {});
  }
  if ($("fxSel")) {
    $("fxSel").addEventListener("change", function () {
      applyFx(this.value);
      toast(this.value === "off" ? "已关闭完成动画，只更新状态" : (this.value === "full" ? "已开启盖章 + 小纸屑" : "已恢复轻轻划掉"), "ok");
    });
  }
  applyFx((function () { try { return localStorage.getItem("tj_fx") || "calm"; } catch (err) { return "calm"; } })(), true);
  /* ---------- 省流量模式：不拉音频/装饰/搭子轮询，弱网轻量加载 ---------- */
  var dataSaver = false;
  function applyDataSaver(on, silent) {
    dataSaver = !!on;
    window.__dataSaver = dataSaver;
    document.body.classList.toggle("data-saver", dataSaver);
    if ($("datasaverOn")) $("datasaverOn").checked = dataSaver;
    try { localStorage.setItem("tj_datasaver", dataSaver ? "1" : "0"); } catch (err) {}
    if (dataSaver) {
      if (typeof bgmEl !== "undefined" && bgmEl) { try { bgmEl.pause(); } catch (err) {} }
      if ($("decorLayer")) $("decorLayer").innerHTML = "";
      if ($("railBuddies") && window.TJ_MULTI) $("railBuddies").textContent = "省流量模式 · 搭子摘要已暂停";
    } else {
      if (decorItems && decorItems.length) renderDecor();
      if (typeof loadSound === "function") loadSound();
      if (window.TJ_MULTI) { loadBuddySummary(); refreshMailDot(); }
    }
    if (!silent && window.TJ_MULTI) api("/api/prefs?datasaver=" + (dataSaver ? "1" : "0")).catch(function () {});
  }
  function initDataSaverDefault() {
    var saved = null;
    try { saved = localStorage.getItem("tj_datasaver"); } catch (err) {}
    if (saved === "1" || saved === "0") { applyDataSaver(saved === "1", true); return; }
    var auto = false;
    try {
      var c = navigator.connection || navigator.mozConnection || navigator.webkitConnection;
      if (c) {
        var et = String(c.effectiveType || "");
        auto = !!c.saveData || et === "slow-2g" || et === "2g";
      }
    } catch (err) {}
    applyDataSaver(auto, true);
  }
  if ($("datasaverOn")) {
    $("datasaverOn").addEventListener("change", function () {
      applyDataSaver(this.checked);
      toast(this.checked ? "已切到省流量模式：不加载音效与装饰，减少请求" : "已恢复完整加载", "ok");
    });
  }
  initDataSaverDefault();
  /* ---------- 声音 ---------- */
  var sound = {
    sfx: localStorage.getItem("tj_sfx") !== "0",
    bgm: localStorage.getItem("tj_bgm") === "1",
    vol: Number(localStorage.getItem("tj_vol") || 60),
    clickUrl: "",
    bgmUrl: ""
  };
  var audioCtx = null;
  var masterGain = null;
  var bgmEl = null;

  function persistSound() {
    localStorage.setItem("tj_sfx", sound.sfx ? "1" : "0");
    localStorage.setItem("tj_bgm", sound.bgm ? "1" : "0");
    localStorage.setItem("tj_vol", String(sound.vol));
  }

  function volume() { return Math.max(0, Math.min(1, sound.vol / 100)); }

  function ensureAudio() {
    if (!audioCtx) {
      var Ctor = window.AudioContext || window.webkitAudioContext;
      if (!Ctor) return null;
      audioCtx = new Ctor();
      masterGain = audioCtx.createGain();
      masterGain.gain.value = 1;
      masterGain.connect(audioCtx.destination);
    }
    if (audioCtx.state === "suspended") audioCtx.resume().catch(function () {});
    return audioCtx;
  }

  function noiseSource(ctx, seconds) {
    if (!noiseBuffer || noiseBuffer.duration < seconds) {
      var len = Math.max(1, Math.floor(ctx.sampleRate * Math.max(0.3, seconds)));
      noiseBuffer = ctx.createBuffer(1, len, ctx.sampleRate);
      var data = noiseBuffer.getChannelData(0);
      for (var i = 0; i < len; i++) data[i] = Math.random() * 2 - 1;
    }
    var src = ctx.createBufferSource();
    src.buffer = noiseBuffer;
    return src;
  }

  // 铅笔划掉：带通噪声 + 快衰减
  function sfxPencil() {
    var ctx = ensureAudio();
    if (!ctx) return;
    var src = noiseSource(ctx, 0.35);
    var filter = ctx.createBiquadFilter();
    filter.type = "bandpass";
    filter.frequency.value = 1700;
    filter.Q.value = 0.8;
    var gain = ctx.createGain();
    var now = ctx.currentTime;
    var level = 0.16 * volume();
    gain.gain.setValueAtTime(level, now);
    gain.gain.exponentialRampToValueAtTime(0.0005, now + 0.28);
    src.connect(filter);
    filter.connect(gain);
    gain.connect(masterGain);
    src.start(now);
    src.stop(now + 0.3);
  }

  // 擦除/删除：更闷的两段摩擦声
  function sfxErase() {
    var ctx = ensureAudio();
    if (!ctx) return;
    var now = ctx.currentTime;
    [0, 0.14].forEach(function (offset) {
      var src = noiseSource(ctx, 0.2);
      var filter = ctx.createBiquadFilter();
      filter.type = "lowpass";
      filter.frequency.value = 900;
      var gain = ctx.createGain();
      gain.gain.setValueAtTime(0.0001, now + offset);
      gain.gain.exponentialRampToValueAtTime(0.13 * volume(), now + offset + 0.02);
      gain.gain.exponentialRampToValueAtTime(0.0005, now + offset + 0.16);
      src.connect(filter);
      filter.connect(gain);
      gain.connect(masterGain);
      src.start(now + offset);
      src.stop(now + offset + 0.18);
    });
  }

  // 盖章：低频闷响
  function sfxStamp() {
    var ctx = ensureAudio();
    if (!ctx) return;
    var now = ctx.currentTime;
    var osc = ctx.createOscillator();
    var gain = ctx.createGain();
    osc.type = "sine";
    osc.frequency.setValueAtTime(220, now);
    osc.frequency.exponentialRampToValueAtTime(90, now + 0.12);
    gain.gain.setValueAtTime(0.22 * volume(), now);
    gain.gain.exponentialRampToValueAtTime(0.0005, now + 0.16);
    osc.connect(gain);
    gain.connect(masterGain);
    osc.start(now);
    osc.stop(now + 0.18);
  }

  // 工具条/开关：轻脆的小点
  function sfxTick() {
    var ctx = ensureAudio();
    if (!ctx) return;
    var now = ctx.currentTime;
    var osc = ctx.createOscillator();
    var gain = ctx.createGain();
    osc.type = "square";
    osc.frequency.value = 1250;
    gain.gain.setValueAtTime(0.05 * volume(), now);
    gain.gain.exponentialRampToValueAtTime(0.0005, now + 0.04);
    osc.connect(gain);
    gain.connect(masterGain);
    osc.start(now);
    osc.stop(now + 0.05);
  }

  // 默认点击：短三角波
  function sfxClick() {
    var ctx = ensureAudio();
    if (!ctx) return;
    var now = ctx.currentTime;
    var osc = ctx.createOscillator();
    var gain = ctx.createGain();
    osc.type = "triangle";
    osc.frequency.value = 680;
    gain.gain.setValueAtTime(0.07 * volume(), now);
    gain.gain.exponentialRampToValueAtTime(0.0005, now + 0.08);
    osc.connect(gain);
    gain.connect(masterGain);
    osc.start(now);
    osc.stop(now + 0.09);
  }

  function playClick() {
    if (!sound.sfx) return;
    if (sound.clickUrl) {
      try {
        var clip = new Audio(sound.clickUrl);
        clip.volume = volume();
        clip.play().catch(function () {});
      } catch (err) {}
      return;
    }
    return sfxClick();
  }

  // 项目自带的音效素材（Windows 版嵌在 exe 里，Linux 版放 sounds/ 目录）
  var CLICK_SOUNDS = {
    pencil: { url: "/sounds/pencil.mp3", limit: 0.9 },
    pen: { url: "/sounds/pen-click.mp3", limit: 0.6 },
    punch: { url: "/sounds/hole-punch.mp3", limit: 0.7 },
    wood: { url: "/sounds/wooden-click.mp3", limit: 0.4 },
    underline: { url: "/sounds/underline.mp3", limit: 1.0 },
    page: { url: "/sounds/page-flip.mp3", limit: 1.2 }
  };
  var clipCache = {};

  function playClip(name) {
    var spec = CLICK_SOUNDS[name];
    if (!spec) return false;
    try {
      var clip = clipCache[name];
      if (!clip) {
        clip = new Audio(spec.url);
        clip.preload = "auto";
        clipCache[name] = clip;
      }
      clip.volume = Math.max(0, Math.min(1, volume() * 0.9));
      clip.currentTime = 0;
      var result = clip.play();
      if (result && result.catch) result.catch(function () {});
      setTimeout(function () {
        try { clip.pause(); clip.currentTime = 0; } catch (err) {}
      }, spec.limit * 1000);
      return true;
    } catch (err) {
      return false;
    }
  }

  // 不同区域用不同音色
  function playFor(element) {
    if (!sound.sfx || !element) return;
    if (sound.clickUrl) {
      try {
        var custom = new Audio(sound.clickUrl);
        custom.volume = volume();
        custom.play().catch(function () {});
      } catch (err) {}
      return;
    }
    try {
      if (element.classList.contains("check")) return void playClip("underline");
      if (element.id === "addBtn") return void playClip("pencil");
      if (element.classList.contains("stamp-chip") || element.closest("#buddiesDrawer") ||
          element.closest("#sharedTasks")) {
        return void playClip("punch");
      }
      if (element.dataset.pop || element.closest(".sortseg") || element.closest("[data-sort]")) {
        return void playClip("wood");
      }
      if (element.classList.contains("danger") || (element.title || "").indexOf("移除") >= 0) {
        return void playClip("punch");
      }
      if (element.id === "saveNotes" || element.id === "saveReview" ||
          element.closest(".note-actions") || element.id === "saveImport") {
        return void playClip("underline");
      }
      if (element.id.indexOf("open") === 0 || element.id === "moreBtn" ||
          element.classList.contains("close") || element.closest(".drawer") || element.closest("#moreMenu")) {
        return void playClip("page");
      }
      return void playClip("pen");
    } catch (err) {}
  }

  var DEFAULT_BGM = "/sounds/bgm.mp3";

  function ensureBgm() {
    if (!sound.bgm) {
      if (bgmEl) bgmEl.pause();
      return;
    }
    if (!bgmEl) {
      bgmEl = new Audio(sound.bgmUrl || DEFAULT_BGM);
      bgmEl.loop = true;
    }
    bgmEl.volume = Math.max(0, Math.min(1, volume() * 0.5));
    if (bgmEl.paused) bgmEl.play().catch(function () {});
  }

  // 第一次点击后才有权限播放音频，所以挂在全局点击上
  document.addEventListener("click", function (event) {
    var target = event.target.closest("button, a");
    if (target) playFor(target);
    ensureBgm();
  }, true);

  function renderSound() {
    $("sfxOn").checked = sound.sfx;
    $("bgmOn").checked = sound.bgm;
    $("vol").value = String(sound.vol);
    $("sfxState").textContent = sound.clickUrl ? "已自定义" : "未自定义（默认提示音）";
    $("bgmState").textContent = sound.bgmUrl ? "已自定义" : "内置纯音乐";
  }

  $("openSound").addEventListener("click", function () {
    renderSound();
    $("soundModal").classList.add("show");
  });
  $("soundClose").addEventListener("click", function () {
    $("soundModal").classList.remove("show");
  });
  $("soundModal").addEventListener("click", function (event) {
    if (event.target === this) this.classList.remove("show");
  });

  $("sfxOn").addEventListener("change", function () {
    sound.sfx = this.checked;
    persistSound();
    if (sound.sfx) playClick();
  });
  $("bgmOn").addEventListener("change", function () {
    sound.bgm = this.checked;
    persistSound();
    if (sound.bgm) ensureBgm();
    else if (bgmEl) bgmEl.pause();
  });
  $("vol").addEventListener("input", function () {
    sound.vol = Number(this.value);
    persistSound();
    if (bgmEl) bgmEl.volume = Math.max(0, Math.min(1, (sound.vol / 100) * 0.5));
  });

  $("pickSfx").addEventListener("click", function () { $("sfxFile").click(); });
  $("pickBgm").addEventListener("click", function () { $("bgmFile").click(); });

  function uploadSound(kind, file) {
    return fetch("/api/audio?kind=" + kind + "&name=" + encodeURIComponent(file.name),
                 { method: "POST", body: file, headers: { "X-CSRF": csrfToken() } })
      .then(redirectIfUnauthorized)
      .then(function () { return loadSound(); });
  }

  $("sfxFile").addEventListener("change", function () {
    var file = this.files && this.files[0];
    this.value = "";
    if (!file) return;
    uploadSound("click", file).then(function () {
      sound.sfx = true;
      persistSound();
      renderSound();
    }).catch(function (err) { setStatus(err.message, "err"); });
  });

  $("bgmFile").addEventListener("change", function () {
    var file = this.files && this.files[0];
    this.value = "";
    if (!file) return;
    uploadSound("bgm", file).then(function () {
      sound.bgm = true;
      persistSound();
      renderSound();
      if (bgmEl) { bgmEl.pause(); bgmEl = null; }
      ensureBgm();
    }).catch(function (err) { setStatus(err.message, "err"); });
  });

  function loadSound() {
    if (window.__dataSaver) return Promise.resolve(); // 省流量：不拉取音频
    return api("/api/audio").then(function (data) {
      sound.clickUrl = data.click ? "/audio?kind=click&v=" + Date.now() : "";
      sound.bgmUrl = data.bgm ? "/audio?kind=bgm&v=" + Date.now() : "";
      if ($("soundModal").classList.contains("show")) renderSound();
    }).catch(function () {});
  }

  /* ---------- 退出登录 ---------- */
  if (window.TJ_MULTI) {
    var logoutBtn = $("logoutBtn");
    logoutBtn.hidden = false;
    logoutBtn.addEventListener("click", function () {
      api("/api/logout").then(function () { location.href = "/login"; })
        .catch(function () { location.href = "/login"; });
    });

    /* ---------- 删除账号 ---------- */
    var deleteBtn = $("deleteAccount");
    if (deleteBtn) {
      deleteBtn.hidden = false;
      deleteBtn.addEventListener("click", function () {
        var pass = window.prompt("删除账号会清空所有任务、附件和装饰，且无法恢复。\n请输入密码确认：");
        if (!pass) return;
        fetch("/api/account/delete", {
          method: "POST",
          headers: { "X-CSRF": csrfToken() },
          body: "pass=" + encodeURIComponent(pass)
        })
          .then(function (res) { return res.json(); })
          .then(function (data) {
            if (data.error) { setStatus(data.error, "err"); return; }
            location.href = "/login";
          })
          .catch(function () { setStatus("删除失败，请稍后再试", "err"); });
      });
    }

    /* ---------- 设置密保 ---------- */
    var openRecovery = $("openRecovery");
    openRecovery.hidden = false;
    openRecovery.addEventListener("click", function () {
      $("recMsg").textContent = "";
      $("recoveryModal").classList.add("show");
    });
    $("recoveryCancel").addEventListener("click", function () {
      $("recoveryModal").classList.remove("show");
    });
    $("recoveryModal").addEventListener("click", function (event) {
      if (event.target === this) this.classList.remove("show");
    });
    $("recoveryForm").addEventListener("submit", function (event) {
      event.preventDefault();
      var body = "question=" + encodeURIComponent($("recQuestion").value.trim()) +
                 "&answer=" + encodeURIComponent($("recAnswer").value.trim());
      fetch("/api/recovery", { method: "POST", headers: { "X-CSRF": csrfToken() }, body: body })
        .then(redirectIfUnauthorized)
        .then(function (res) { return res.json(); })
        .then(function (data) {
          if (data.error) { $("recMsg").textContent = data.error; return; }
          $("recMsg").style.color = "#3f6140";
          $("recMsg").textContent = "密保已保存";
          setTimeout(function () { $("recoveryModal").classList.remove("show"); }, 900);
        })
        .catch(function () { $("recMsg").textContent = "保存失败，请稍后再试"; });
    });
  }

  /* ---------- 休息小事入口 ---------- */
  if ($("restToggle")) {
    $("restToggle").addEventListener("click", function () {
      var panel = $("restPanel");
      if (!panel) return;
      panel.hidden = !panel.hidden;
      this.setAttribute("aria-expanded", String(!panel.hidden));
    });
  }
  if ($("restChips")) {
    $("restChips").addEventListener("click", function (event) {
      var btn = event.target.closest("button[data-rest]");
      if (!btn) return;
      var title = btn.dataset.rest;
      api("/api/add?title=" + encodeURIComponent(title) + "&priority=1&tags=" + encodeURIComponent("休息")).then(function () {
        toast("记下了 · 休息也算一件小事 🌿", "ok");
        if ($("restPanel")) $("restPanel").hidden = true;
        if ($("restToggle")) $("restToggle").setAttribute("aria-expanded", "false");
        return refresh();
      }).catch(function (err) { setStatus(err.message, "err"); });
    });
  }

  /* ---------- 复盘模板：轻量 / 周复盘 / 期末 / 考证备考 / 休息周 ---------- */
  var pendingReviewTpl = "";
  var REVIEW_TPLS = {
    daily: "今天完成的一件小事：\n让我舒服的一刻：\n明天只想做的一件小事：",
    week: "这周我完成了：\n这周卡住我的：\n这周让我舒服的一刻：\n下周只想留一件小事：",
    final: "这周复习到哪：\n最没底的一科 / 一部分：\n下周先补的一件小事：\n给自己的话：",
    exam: "今天碰了哪一部分：\n卡住的考点：\n明天先看 10 分钟什么：\n给自己的话：",
    rest: "这周我休息了什么：\n身体 / 心情怎么样：\n下周想保留的一段放空：\n想对努力的自己说一句："
  };
  if ($("reviewTplChips")) {
    $("reviewTplChips").addEventListener("click", function (event) {
      var btn = event.target.closest("button[data-rtpl]");
      if (!btn) return;
      var text = REVIEW_TPLS[btn.dataset.rtpl];
      if (!text) return;
      var area = $("reviewText");
      if (!area) return;
      if (area.value.trim() && !window.confirm("用这个复盘模板替换当前文字？")) return;
      area.value = text;
      if ($("reviewHint")) $("reviewHint").hidden = true;
      area.focus();
      try { area.setSelectionRange(area.value.length, area.value.length); } catch (err) {}
    });
  }
  /* ---------- 移动端：左右滑动切换 日历视图 / 周报 / 月报 ---------- */
  function bindSwipe(el, onLeft, onRight) {
    if (!el || !el.addEventListener) return;
    var sx = 0, sy = 0, tracking = false, swipedAt = 0;
    el.addEventListener("touchstart", function (event) {
      if (!event.touches || event.touches.length !== 1) { tracking = false; return; }
      var target = event.target;
      if (target && target.closest && target.closest("input, textarea, select, [contenteditable='true']")) { tracking = false; return; }
      tracking = true;
      sx = event.touches[0].clientX;
      sy = event.touches[0].clientY;
    }, { passive: true });
    el.addEventListener("touchend", function (event) {
      if (!tracking) return;
      tracking = false;
      var touch = event.changedTouches && event.changedTouches[0];
      if (!touch) return;
      var dx = touch.clientX - sx;
      var dy = touch.clientY - sy;
      if (Math.abs(dx) < 46 || Math.abs(dx) < Math.abs(dy) * 1.35) return; // 太短或偏纵向：不当滑动
      swipedAt = Date.now();
      if (dx < 0) { if (typeof onLeft === "function") onLeft(); }
      else { if (typeof onRight === "function") onRight(); }
    }, { passive: true });
    // 滑动结束后 380ms 内的点击不当成点格子/按钮，避免误触
    el.addEventListener("click", function (event) {
      if (Date.now() - swipedAt < 380) {
        event.stopPropagation();
        if (event.preventDefault) event.preventDefault();
      }
    }, true);
  }
  function cycleStatsRange(direction) {
    var order = [1, 26, 52];
    var idx = order.indexOf(statsRange);
    if (idx < 0) idx = 0;
    var next = order[(idx + direction + order.length) % order.length];
    statsRange = next;
    saveFootRange(statsRange);
    renderStatsHeat(heatStatsCache, statsRange);
    toast(next === 1 ? "1 周 · 一日一格" : (next === 26 ? "6 月 · 一格一周" : "1 年 · 一格一周（含未来周）"), "ok");
  }
  bindSwipe($("statsModal"), function () { cycleStatsRange(1); }, function () { cycleStatsRange(-1); });
  bindSwipe($("weeklyModal"), function () {
    if (weeklyWeek < 0) { weeklyWeek += 1; refreshWeeklyView(); }
  }, function () {
    if (weeklyWeek > -11) { weeklyWeek -= 1; refreshWeeklyView(); }
  });
  bindSwipe($("reportModal"), function () { reportShift(1); }, function () { reportShift(-1); });
  var now = new Date();
  $("noteDate").textContent = String(now.getMonth() + 1) + "/" + String(now.getDate());
  $("due").value = ""; // 不默认今天：随手记可以先没有期限
  syncDateStyle($("due"));
  syncDateStyle($("target"));
  syncChipTexts();
  syncRepeatFields();
  sortButtons();
  syncGroupButtons();
  bootstrapLoad().catch(function (err) { setStatus(err.message, "err"); });
  loadPrefs();
  renderExam();
  applyGentle((function () { try { return localStorage.getItem("tj_hidestats") === "1"; } catch (err) { return false; } })(), (function () { try { return localStorage.getItem("tj_hidedue") === "1"; } catch (err) { return false; } })(), true);
  maybeShowInstall();
  setTimeout(maybeInviteTip, 1500);
  runAfterFirstPaint(function () { loadSound(); });
  if ("serviceWorker" in navigator && location.protocol === "https:") {
    window.addEventListener("load", function () {
      navigator.serviceWorker.register("/sw.js").catch(function () {});
    });
  }
})();
</script>
</body>
</html>
)HTML";
