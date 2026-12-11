// 用一个极简 HTTP 服务把任务管理器暴露给网页。
// 默认只监听 127.0.0.1；设置环境变量 TJ_BIND_ALL=1 可监听所有网卡（部署到服务器时用）。
// 公网访问时的鉴权交给前置的 nginx（Basic Auth）。
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <shellapi.h>
#define TJ_SEP "\\"
#else
#include "compat_posix.h"
#define TJ_SEP "/"
#endif

#include "task.h"

#include <algorithm>
#include <cctype>
#include <condition_variable>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <deque>
#include <fcntl.h>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <vector>
#ifndef _WIN32
#include <sys/file.h>
#endif

namespace {

const char kIndexHtml[] = R"HTML(<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>任务手账</title>
<style>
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
    font: 16px/1.85 "KaiTi", "STKaiti", "楷体", "Kaiti SC", Georgia, serif;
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
    box-shadow: 0 0 0 1px rgba(158, 66, 50, .22) inset;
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
    border-bottom: 1.4px dashed rgba(158, 66, 50, .55);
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
    border-bottom: 1px dashed rgba(158, 66, 50, .6);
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
  .decor.selected { outline: 1px dashed rgba(158, 66, 50, .75); outline-offset: 3px; }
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
    border-bottom: 1px dashed rgba(158, 66, 50, .6);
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
    text-shadow: 0 0 1.5px rgba(158, 66, 50, .35), .6px .8px 0 rgba(158, 66, 50, .18);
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
  .remind-modal h2 { display: flex; align-items: center; gap: 8px; border-bottom-color: rgba(158, 66, 50, .18); }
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
  .modal .remind-check:hover { border-color: var(--red); color: rgba(158, 66, 50, .25); }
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
    background: rgba(158, 66, 50, .72);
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
    border: 1px solid rgba(158, 66, 50, .45);
    border-radius: 999px; padding: 1px 10px; cursor: pointer;
  }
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
    background: rgba(158, 66, 50, .5);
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
    border-bottom: 1px dashed rgba(158,66,50,.6);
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
    padding-bottom: 8px; border-bottom: 1px solid rgba(158, 66, 50, .18);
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

  footer {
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
</style>
</head>
<body>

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

<div class="wrap">
  <div class="corner-tools">
    <button type="button" id="openTags" class="icon-btn" title="标签" aria-label="标签">#</button>
    <button type="button" id="openStats" class="icon-btn" title="进度足迹" aria-label="进度足迹">迹</button>
    <button type="button" id="moreBtn" class="icon-btn" title="更多" aria-label="更多">…</button>
    <div class="more-menu" id="moreMenu" hidden>
      <button type="button" id="openTrash">回收站</button>
      <button type="button" id="openImport">导入任务</button>
      <a href="/api/export.md">导出 Markdown</a>
      <a href="/api/export.json">导出备份 JSON</a>
      <a href="/api/backup.txt">下载每日快照</a>
      <button type="button" id="openSound">声音</button>
      <button type="button" id="openRecovery" hidden>密保</button>
      <button type="button" id="logoutBtn" hidden>退出登录</button>
      <button type="button" id="deleteAccount" hidden>删除账号</button>
    </div>
  </div>
  <section class="sheet">
    <div class="decor-layer" id="decorLayer" aria-hidden="true"></div>
    <span class="tape" aria-hidden="true"></span>
    <svg class="clip" viewBox="0 0 34 64" fill="none" stroke="currentColor" stroke-width="2.4"
         stroke-linecap="round" aria-hidden="true">
      <path d="M22 15v31a7.5 7.5 0 0 1-15 0V18a5.5 5.5 0 0 1 11 0v26"/>
    </svg>

    <header>
      <span class="eyebrow">to-do diary</span>
      <h1>任务手账</h1>
      <div class="sub sync-badge" id="syncBadge" title="已同步到本机手账">
        <span class="cloud">☁</span>
      </div>
      <div class="note"><span>今日</span><strong id="noteDate">--/--</strong></div>
    </header>

    <form id="addForm" class="composer">
      <div class="quickrow">
        <label class="field">
          <input type="text" id="title" placeholder="写点什么…试试「明天开会 ！高」"
                 maxlength="200" autocomplete="off" aria-label="任务内容">
        </label>
        <button class="stamp-btn" type="submit" id="addBtn">记下</button>
      </div>
      <div class="hint-err" id="hint">请写下任务内容</div>
      <div class="parsed" id="parsed"></div>

      <div class="chips" id="chips">
        <button type="button" class="chip" data-pop="popDue" id="chipDue" aria-expanded="false">
          <span class="chip-ico">📅</span><span id="chipDueText">今天</span>
        </button>
        <button type="button" class="chip" data-pop="popPriority" id="chipPriority" aria-expanded="false">
          <span class="chip-ico">🚩</span><span id="chipPriorityText">中</span>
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

      <div class="pop" id="popDue" hidden>
        <span class="pop-label">截止日</span>
        <input type="date" id="due" aria-label="截止日期">
      </div>
      <div class="pop" id="popPriority" hidden>
        <span class="pop-label">轻重缓急</span>
        <div class="seg" id="priority" role="group" aria-label="优先级">
          <button type="button" data-v="3" aria-pressed="false">高</button>
          <button type="button" data-v="2" aria-pressed="true">中</button>
          <button type="button" data-v="1" aria-pressed="false">低</button>
        </div>
      </div>
      <div class="pop" id="popTags" hidden>
        <span class="pop-label">标签（空格分隔）</span>
        <input type="text" id="tags" placeholder="工作 生活" maxlength="60" aria-label="标签">
      </div>
      <div class="pop" id="popRepeat" hidden>
        <span class="pop-label">重复</span>
        <select id="repeat" aria-label="重复规则">
          <option value="">不重复</option>
          <option value="daily">每天</option>
          <option value="weekly">每周</option>
          <option value="monthly">每月</option>
        </select>
      </div>
      <div class="pop" id="popTarget" hidden>
        <span class="pop-label">目标完成日</span>
        <input type="date" id="target" aria-label="目标完成日">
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
        </div>
      </div>
    </div>

    <ul id="tasks"></ul>
    <div class="filterline" id="filterLine" hidden>
      当前任务：<button type="button" class="tagchip" id="tagFilter"></button>
    </div>
    <div class="listfoot">
      <div class="foot-actions">
        <button type="button" id="openReview">今日回顾</button>
        <button type="button" id="clearDone">清空已完成</button>
        <button type="button" id="toggleDone">隐藏已完成</button>
      </div>
      <span class="count" id="count"></span>
    </div>
    <div class="status" id="status"></div>
    <input type="file" id="decorInput" accept="image/*" multiple hidden>

    <footer>— 数据已保存至本地 —</footer>
  </section>
</div>

<button class="decor-fab" id="decorFab" type="button" title="换纸面或贴一张图片">🖼 贴张纸</button>
<div class="paper-menu" id="paperMenu" hidden>
  <button type="button" data-paper="plain">默认</button>
  <button type="button" data-paper="lined">横线本</button>
  <button type="button" data-paper="grid">方格本</button>
  <button type="button" data-paper="kraft">牛皮纸</button>
  <button type="button" data-paper="white">纯白手绘</button>
  <button type="button" id="decorPick" class="sep">贴一张图片…</button>
</div>

<div class="lightbox" id="lightbox" aria-hidden="true"><img id="lightboxImg" alt="照片"></div>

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
    <span class="field-label">备注</span>
    <textarea id="notes" placeholder="写点细节、贴个链接…"></textarea>
    <div class="links" id="links"></div>

    <span class="field-label" style="display:block;margin-top:14px">照片</span>
    <div class="photos large" id="photos"></div>

    <span class="field-label" style="display:block;margin-top:14px">贴纸</span>
    <div class="stickers" id="stickers"></div>

    <span class="field-label" style="display:block;margin-top:14px">附件</span>
    <ul class="files" id="files"></ul>
    <label class="upload">＋ 添加附件<input type="file" id="fileInput" multiple hidden></label>

    <div class="drawer-tools">
      <button class="stamp-btn small" id="startFocus" type="button">开始专注</button>
      <span class="muted" id="spentText"></span>
    </div>
  </div>
  <div class="drawer-foot">
    <span class="muted" id="drawerStatus"></span>
    <button class="stamp-btn small" id="saveNotes" type="button">保存备注</button>
  </div>
</aside>

<div class="drawer-backdrop" id="tagBack"></div>
<aside class="drawer" id="tagDrawer" aria-hidden="true" aria-label="标签">
  <div class="drawer-head">
    <h2>标签</h2>
    <button class="close" id="tagClose" type="button" aria-label="关闭">×</button>
  </div>
  <div class="drawer-body">
    <ul class="taglist" id="tagList"></ul>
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

<div class="modal-backdrop" id="soundModal" role="dialog" aria-modal="true" aria-labelledby="soundTitle">
  <div class="modal sound-modal">
    <h2 id="soundTitle">声音</h2>
    <p class="hint">按钮音效与背景音乐都可以换成自己的音频文件</p>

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
  <div class="modal">
    <h2 id="reviewTitle">今日复盘</h2>
    <p class="hint" id="reviewStat">今天完成了 0 项</p>
    <div class="moods" id="moods">
      <button type="button" data-mood="😄">😄 开心</button>
      <button type="button" data-mood="🙂">🙂 一般</button>
      <button type="button" data-mood="😪">😪 疲惫</button>
      <button type="button" data-mood="😢">😢 难过</button>
    </div>
    <textarea id="reviewText" placeholder="今天感觉如何？记一句…"></textarea>
    <div class="actions-row">
      <button type="button" class="cancel" id="reviewCancel">取消</button>
      <button type="button" id="reviewSave">保存</button>
    </div>
  </div>
</div>

<div class="modal-backdrop" id="statsModal" role="dialog" aria-modal="true" aria-labelledby="statsTitle">
  <div class="modal wide slide-up">
    <h2 id="statsTitle">进度足迹</h2>
    <p class="hint" id="statsHint"></p>

    <div class="stat-cards">
      <div class="stat-card"><span class="stat-num" id="statToday">0</span><span class="stat-label">今日完成</span></div>
      <div class="stat-card"><span class="stat-num" id="statStreak">0</span><span class="stat-label">连续天数</span></div>
      <div class="stat-card"><span class="stat-num" id="statRatio">0%</span><span class="stat-label">完成率</span></div>
    </div>

    <div class="heat-box">
      <div class="heat-title"><span>最近 12 周的足迹</span></div>
      <div class="heat" id="heat"></div>
      <div class="heat-legend"><span>少</span><i></i><i data-l="1"></i><i data-l="2"></i><i data-l="3"></i><i data-l="4"></i><span>多</span></div>
    </div>

    <div class="marks-row" id="marksRow">
      <span class="set-label">印记</span>
      <button type="button" class="mark-btn" data-mark="dot" title="圆点" aria-pressed="true">●</button>
      <button type="button" class="mark-btn" data-mark="heart" title="小爱心" aria-pressed="false">♥</button>
      <button type="button" class="mark-btn" data-mark="clover" title="四叶草" aria-pressed="false">✿</button>
      <button type="button" class="mark-btn" data-mark="paw" title="猫爪" aria-pressed="false">🐾</button>
      <button type="button" class="mark-btn" data-mark="star" title="小星星" aria-pressed="false">★</button>
    </div>

    <div class="milestone" id="milestone"><div><b>连续 7 天</b>好习惯纪念印</div></div>

    <div class="actions-row center" style="margin-top:18px">
      <button type="button" class="seal-btn" id="statsClose" title="知道了">阅</button>
    </div>
  </div>
</div>

<div class="modal-backdrop" id="reminder" role="dialog" aria-modal="true" aria-labelledby="remindTitle">
  <div class="modal remind-modal drop-in">
    <h2 id="remindTitle"><span class="remind-icon" id="remindIcon">⏰</span><span id="remindTitleText">明天到期</span></h2>
    <p class="hint" id="remindHint">下面这些任务明天就到截止日了，记得收尾。</p>
    <ul id="remindList"></ul>
    <div class="remind-more" id="remindMore" hidden></div>
    <div class="actions-row center" style="margin-top:16px">
      <button type="button" class="tape-btn" id="remindClose">收下了</button>
    </div>
  </div>
</div>

<script>
(function () {
  "use strict";
  var PRIORITY_TEXT = { 1: "低", 2: "中", 3: "高" };
  var SORT_TEXT = { id: "编号", priority: "轻重", date: "日期" };
  var state = {
    priority: 2, sort: "id", dir: "asc", tag: "",
    hideDone: localStorage.getItem("tj_hidedone") === "1"
  };
  var $ = function (id) { return document.getElementById(id); };
  var tasksEl = $("tasks"), statusEl = $("status"), countEl = $("count");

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
    if (res.status === 403) {
      // CSRF 失效（例如升级前的老会话），回登录页重新拿令牌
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
    // 所有写操作走 POST，并带上 CSRF 令牌（双提交 Cookie）
    return fetch(path, { method: "POST", headers: { "X-CSRF": csrfToken() } })
      .then(redirectIfUnauthorized)
      .then(function (res) {
        return res.json().then(function (data) {
          if (!res.ok) {
            syncState("bad", data.error || "同步失败");
            throw new Error(data.error || "请求失败");
          }
          syncState("ok");
          return data;
        });
      })
      .catch(function (err) {
        syncState("bad", "同步失败");
        throw err;
      });
  }

  // 右上角云朵：绿色已同步、灰色同步中、红色失败（悬停看文字）
  function syncState(mode, text) {
    var badge = $("syncBadge");
    if (!badge) return;
    badge.classList.toggle("bad", mode === "bad");
    badge.classList.toggle("busy", mode === "busy");
    badge.title = text || (mode === "bad" ? "同步失败" : mode === "busy" ? "同步中…" : "已同步到本机手账");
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

    var p = rest.match(/[!！]{1,2}\s*(高|中|低)?/);
    if (p) {
      var word = p[1];
      priority = word === "中" ? 2 : word === "低" ? 1 : 3;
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
          .then(function () { return refresh(); })
          .catch(function (err) { setStatus(err.message, "err"); });
      });
      label.appendChild(tick);
      label.appendChild(el("span", "", sub.title));
      row.appendChild(label);

      var kill = el("button", "subdel", "×");
      kill.type = "button";
      kill.title = "删除子任务";
      kill.addEventListener("click", function () {
        api("/api/subremove?id=" + task.id + "&index=" + index)
          .then(function () { return refresh(); })
          .catch(function (err) { setStatus(err.message, "err"); });
      });
      row.appendChild(kill);
      box.appendChild(row);
    });

    var form = document.createElement("form");
    form.className = "subadd";
    var input = document.createElement("input");
    input.type = "text";
    input.placeholder = "添加子任务…";
    input.maxLength = 120;
    form.appendChild(input);
    form.addEventListener("submit", function (event) {
      event.preventDefault();
      var value = input.value.trim();
      if (!value) return;
      expandedSubs[task.id] = true;
      api("/api/subadd?id=" + task.id + "&title=" + encodeURIComponent(value))
        .then(function () { return refresh(); })
        .catch(function (err) { setStatus(err.message, "err"); });
    });
    box.appendChild(form);
    return box;
  }

  function showParsed(parsed) {
    var bits = [];
    if (parsed.due) bits.push("时间 <b>" + relativeDay(parsed.due) + "</b>");
    if (parsed.priority) bits.push("优先级 <b>" + PRIORITY_TEXT[parsed.priority] + "</b>");
    var box = $("parsed");
    if (!bits.length) { box.className = "parsed"; box.innerHTML = ""; return; }
    box.innerHTML = "已识别：" + bits.join(" · ");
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
    if (parsed.due) { $("due").value = parsed.due; syncDateStyle($("due")); }
    if (parsed.priority) setPriority(parsed.priority);
    if (parsed.due) flashChip("chipDue");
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
    $("chipPriorityText").textContent = PRIORITY_TEXT[pri] || "中";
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

    var bar = el("span", "prio-bar p" + task.priority);
    bar.title = "优先级：" + (PRIORITY_TEXT[task.priority] || "中");
    li.appendChild(bar);

    var check = el("button", "check", "✓");
    check.type = "button";
    check.title = task.done ? "取消完成" : "标为完成";
    check.setAttribute("aria-label", check.title);
    check.addEventListener("click", function () {
      if (task.done) {
        mutate("/api/done?id=" + task.id);
        return;
      }
      li.classList.add("done"); // 先划线扫过，再写入
      if (state.hideDone) li.classList.add("completing");
      setTimeout(function () { mutate("/api/done?id=" + task.id); }, 460);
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

    if (task.due) {
      var late = !task.done && task.due < today();
      var due = el("span", "due" + (late ? " late" : ""), (late ? "⚠ " : "") + task.due);
      due.title = late ? "已逾期" : "截止日期";
      top.appendChild(due);
    }
    body.appendChild(top);

    var meta = el("div", "meta");
    if (task.repeat) {
      var repeatText = task.repeat === "daily" ? "每天" : task.repeat === "weekly" ? "每周" : "每月";
      meta.appendChild(el("span", "", "↻ " + repeatText));
    }
    if (task.spent > 0) {
      meta.appendChild(el("span", "", "⏱ " + Math.max(1, Math.round(task.spent / 60)) + " 分"));
    }
    (task.tags || []).forEach(function (tag) {
      meta.appendChild(el("span", "tag", "#" + tag));
    });
    if (task.target) meta.appendChild(el("span", "", "🎯 " + task.target));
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

  function render(tasks, freshId) {
    tasksEl.innerHTML = "";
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

    if (!visible.length) {
      var empty = el("div", "empty");
      empty.appendChild(emptyArt());
      var query = $("search").value.trim();
      if (query) {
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
      } else {
        empty.appendChild(el("div", "art", "这一页还空着"));
      }
      tasksEl.appendChild(empty);
      return;
    }

    visible.forEach(function (task) {
      var node = row(task);
      if (freshId && task.id === freshId) node.classList.add("fresh");
      tasksEl.appendChild(node);
    });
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
      btn.textContent = SORT_TEXT[btn.dataset.sort] + (active ? (state.dir === "asc" ? " ↑" : " ↓") : "");
    });
  }

  function refresh(freshId) {
    var q = $("search").value.trim();
    currentQuery = q;
    return api("/api/tasks?sort=" + encodeURIComponent(state.sort) + "&q=" + encodeURIComponent(q))
      .then(function (data) {
        var list = data.tasks;
        if (state.tag) {
          list = list.filter(function (task) {
            return (task.tags || []).indexOf(state.tag) >= 0;
          });
        }
        if (state.dir === "desc") list = list.slice().reverse();
        render(list, freshId);
        updateFilterLine();
        setStatus(q ? "找到 " + list.length + " 条" : "");
        if (!q) maybeRemind(data.tasks);

        // 全部勾完时，自动弹出今日复盘
        var allDone = list.length > 0 && list.every(function (task) { return task.done; });
        if (lastAllDone === false && allDone) {
          setTimeout(openReview, 450);
        }
        lastAllDone = allDone;
      });
  }

  function mutate(path) {
    return api(path).then(function () { return refresh(); })
      .catch(function (err) { setStatus(err.message, "err"); });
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
    var due = parsed.due || $("due").value || today();
    var target = $("target").value;
    if (target && target > due) {
      setStatus("目标完成日不能晚于截止日", "err");
      return;
    }

    var button = $("addBtn");
    button.classList.remove("busy");
    void button.offsetWidth;
    button.classList.add("busy");

    var path = "/api/add?title=" + encodeURIComponent(title) +
               "&priority=" + priority +
               "&due=" + encodeURIComponent(due) +
               "&target=" + encodeURIComponent(target) +
               "&repeat=" + encodeURIComponent($("repeat").value) +
               "&tags=" + encodeURIComponent($("tags").value);
    api(path).then(function (data) {
      $("title").value = "";
      $("tags").value = "";
      $("parsed").className = "parsed";
      $("parsed").innerHTML = "";
      closePops();
      syncChipTexts();
      return refresh(data.id);
    }).then(function () {
      setStatus("已记下 ✎", "ok");
    }).catch(function (err) { setStatus(err.message, "err"); });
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
    sortButtons();
    refresh().catch(function (err) { setStatus(err.message, "err"); });
  });

  $("search").addEventListener("input", function () {
    // 搜索时把排序弱化，视觉焦点留给“找不找得到”
    $("sort").classList.toggle("dim", this.value.trim().length > 0);
    refresh().catch(function (err) { setStatus(err.message, "err"); });
  });

  $("clearDone").addEventListener("click", function () {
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
    $("lightboxImg").src = photoUrl(name);
    $("lightbox").classList.add("show");
    $("lightbox").setAttribute("aria-hidden", "false");
  }

  function closeLightbox() {
    $("lightbox").classList.remove("show");
    $("lightbox").setAttribute("aria-hidden", "true");
    $("lightboxImg").src = "";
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
    (task.files || []).filter(isImage).forEach(function (name) {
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
    drawerTask = task;
    $("drawerTitle").textContent = task.title;
    $("notes").value = task.notes || "";
    linkify(task.notes || "");
    renderFiles(task);
    renderStickers(task);
    $("spentText").textContent = task.spent > 0
      ? "已专注 " + Math.max(1, Math.round(task.spent / 60)) + " 分钟"
      : "";
    setDrawerStatus("");
    $("drawer").classList.add("show");
    $("drawerBack").classList.add("show");
    $("drawer").setAttribute("aria-hidden", "false");
  }

  function closeDrawer() {
    drawerTask = null;
    $("drawer").classList.remove("show");
    $("drawerBack").classList.remove("show");
    $("drawer").setAttribute("aria-hidden", "true");
  }

  function reloadDrawer() {
    if (!drawerTask) return Promise.resolve();
    var id = drawerTask.id;
    return api("/api/tasks").then(function (data) {
      data.tasks.forEach(function (t) {
        if (t.id === id) {
          drawerTask = t;
          renderFiles(t);
          renderStickers(t);
          $("spentText").textContent = t.spent > 0
            ? "已专注 " + Math.max(1, Math.round(t.spent / 60)) + " 分钟"
            : "";
        }
      });
      return refresh();
    });
  }

  function saveNotes() {
    if (!drawerTask) return;
    api("/api/notes?id=" + drawerTask.id + "&notes=" + encodeURIComponent($("notes").value))
      .then(function () {
        setDrawerStatus("已保存");
        return refresh();
      })
      .catch(function (err) { setDrawerStatus(err.message, true); });
  }

  $("notes").addEventListener("input", function () { linkify(this.value); });
  $("notes").addEventListener("keydown", function (event) {
    if ((event.ctrlKey || event.metaKey) && event.key === "Enter") saveNotes();
  });
  $("saveNotes").addEventListener("click", saveNotes);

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
      return reloadDrawer();
    }).catch(function (err) { setDrawerStatus(err.message, true); });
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
        empty.textContent = "回收站是空的";
        list.appendChild(empty);
      }
      data.items.forEach(function (item, index) {
        var li = document.createElement("li");
        li.appendChild(el("span", "t-title", item.title));
        li.appendChild(el("span", "t-meta",
                           (PRIORITY_TEXT[item.priority] || "中") + (item.due ? " · " + item.due : "")));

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
    if (state.tag) {
      line.hidden = false;
      $("tagFilter").textContent = "#" + state.tag + " ✕";
      $("tagFilter").title = "清除标签筛选";
    } else {
      line.hidden = true;
    }
  }

  $("tagFilter").addEventListener("click", function () {
    state.tag = "";
    refresh().catch(function (err) { setStatus(err.message, "err"); });
  });

  function closeTags() {
    $("tagDrawer").classList.remove("show");
    $("tagBack").classList.remove("show");
    $("tagDrawer").setAttribute("aria-hidden", "true");
  }

  function openTags() {
    api("/api/tasks").then(function (data) {
      var counts = {};
      data.tasks.forEach(function (task) {
        (task.tags || []).forEach(function (tag) {
          counts[tag] = (counts[tag] || 0) + 1;
        });
      });

      var list = $("tagList");
      list.innerHTML = "";
      var names = Object.keys(counts).sort();
      if (!names.length) {
        var empty = document.createElement("li");
        empty.className = "empty-line";
        empty.textContent = "还没有标签，添加任务时在「标签」里写上 工作 生活";
        list.appendChild(empty);
      }
      names.forEach(function (tag) {
        var li = document.createElement("li");
        var btn = document.createElement("button");
        btn.type = "button";
        btn.textContent = "#" + tag;
        btn.addEventListener("click", function () {
          state.tag = tag;
          closeTags();
          refresh().catch(function (err) { setStatus(err.message, "err"); });
        });
        li.appendChild(btn);
        li.appendChild(el("span", "tagcount", counts[tag] + " 条"));
        list.appendChild(li);
      });

      $("tagDrawer").classList.add("show");
      $("tagBack").classList.add("show");
      $("tagDrawer").setAttribute("aria-hidden", "false");
    }).catch(function (err) { setStatus(err.message, "err"); });
  }

  $("openTags").addEventListener("click", openTags);
  $("tagClose").addEventListener("click", closeTags);
  $("tagBack").addEventListener("click", closeTags);

  /* ---------- 底部工具栏与更多菜单 ---------- */
  $("toggleDone").addEventListener("click", toggleDone);
  syncDoneToggle();

  var moreBtn = $("moreBtn"), moreMenu = $("moreMenu");
  function closeMoreMenu() { moreMenu.hidden = true; }
  moreBtn.addEventListener("click", function (event) {
    event.stopPropagation();
    moreMenu.hidden = !moreMenu.hidden;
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

  function setMood(value) {
    moodValue = value || "";
    Array.prototype.forEach.call($("moods").querySelectorAll("button"), function (btn) {
      btn.setAttribute("aria-pressed", String(btn.dataset.mood === moodValue));
    });
  }

  $("moods").addEventListener("click", function (event) {
    var button = event.target.closest("button[data-mood]");
    if (!button) return;
    setMood(moodValue === button.dataset.mood ? "" : button.dataset.mood);
  });

  function openReview() {
    api("/api/stats").then(function (stats) {
      lastStats = stats;
      var doneToday = stats.days.length ? stats.days[stats.days.length - 1].count : 0;
      $("reviewStat").textContent = "今天完成 " + doneToday + " 项 · 累计 " + stats.done + "/" + stats.total;
      $("reviewText").value = "";
      setMood("");
      $("reviewModal").classList.add("show");
      return api("/api/reviews").then(function (data) {
        data.items.forEach(function (item) {
          if (item.date === stats.today) {
            $("reviewText").value = item.text;
            setMood(item.mood);
          }
        });
      });
    }).catch(function (err) { setStatus(err.message, "err"); });
  }

  $("openReview").addEventListener("click", openReview);
  $("reviewCancel").addEventListener("click", function () {
    $("reviewModal").classList.remove("show");
  });
  $("reviewModal").addEventListener("click", function (event) {
    if (event.target === this) this.classList.remove("show");
  });
  $("reviewSave").addEventListener("click", function () {
    var date = lastStats ? lastStats.today : today();
    var text = $("reviewText").value.trim();
    api("/api/review?date=" + encodeURIComponent(date) +
        "&mood=" + encodeURIComponent(moodValue) +
        "&text=" + encodeURIComponent(text))
      .then(function () {
        $("reviewModal").classList.remove("show");
        setStatus(text || moodValue ? "已记下今日回顾" : "已清除今日回顾", "ok");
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

  function openStats() {
    api("/api/stats").then(function (stats) {
      lastStats = stats;
      var heat = $("heat");
      heat.innerHTML = "";

      var days = stats.days;
      var first = new Date(days[0].date + "T00:00:00");
      var pad = (first.getDay() + 6) % 7; // 让每列从周一开始
      for (var p = 0; p < pad; p++) {
        var blank = document.createElement("i");
        blank.className = "blank";
        heat.appendChild(blank);
      }

      var cellIndex = 0;
      days.forEach(function (day) {
        var cell = document.createElement("i");
        var level = day.count === 0 ? 0 : day.count === 1 ? 1 : day.count === 2 ? 2 :
                    day.count <= 4 ? 3 : 4;
        if (level) cell.setAttribute("data-l", String(level));
        // 从左到右依次亮起，像一点点填色
        cell.classList.add("anim");
        cell.style.animationDelay = (cellIndex * 5) + "ms";
        cellIndex += 1;
        cell.addEventListener("mouseenter", function (event) { showHeatTip(event, day); });
        cell.addEventListener("mousemove", moveHeatTip);
        cell.addEventListener("mouseleave", hideHeatTip);
        heat.appendChild(cell);
      });

      // 概要数字
      var todayCount = days.length ? days[days.length - 1].count : 0;
      var streak = 0;
      for (var k = days.length - 1; k >= 0; k--) {
        if (days[k].count > 0) streak += 1;
        else break;
      }
      var ratio = stats.total ? Math.round((stats.done / stats.total) * 100) : 0;
      animateNumber($("statToday"), todayCount, "", 520);
      animateNumber($("statStreak"), streak, "", 620);
      animateNumber($("statRatio"), ratio, "%", 700);

      // 带点人情味的提示语
      var hint;
      if (!stats.total) {
        hint = "还没有任务，写下第一笔吧";
      } else if (todayCount === 0) {
        hint = "今天还是一张白纸，去写下第一笔吧！";
      } else {
        hint = "今天已完成 " + todayCount + " 项";
      }
      if (streak > 0 && streak % 7 === 0) {
        hint += " · 连续 " + streak + " 天，好习惯已经长出来了";
      } else if (streak >= 3) {
        hint += " · 已连续 " + streak + " 天";
      }
      if (stats.focus > 0) hint += " · 专注约 " + stats.focus + " 分钟";

      // 连续 7 / 30 天，盖一枚金色纪念印并撒纸屑
      var badge = $("milestone");
      if (badge) {
        var milestoneDays = streak >= 30 ? 30 : streak >= 7 ? 7 : 0;
        if (milestoneDays) {
          badge.innerHTML = "<div><b>连续 " + streak + " 天</b>好习惯纪念印</div>";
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
      $("statsHint").textContent = hint + "（累计 " + stats.done + " / " + stats.total + " 项）";
      // 每次打开给印章一个随手盖下的角度
      var seal = $("statsClose");
      if (seal) seal.style.setProperty("--seal-rot", (-14 + Math.random() * 9).toFixed(1) + "deg");
      $("statsModal").classList.add("show");
    }).catch(function (err) { setStatus(err.message, "err"); });
  }

  $("openStats").addEventListener("click", openStats);
  $("statsClose").addEventListener("click", function () {
    $("statsModal").classList.remove("show");
  });
  $("statsModal").addEventListener("click", function (event) {
    if (event.target === this) this.classList.remove("show");
  });
  $("pomo").addEventListener("click", function (event) {
    if (event.target === this) closePomo();
  });

  /* ---------- 提醒 ---------- */
  var reminded = false;
  function maybeRemind(tasks) {
    if (reminded) return;
    var todayStr = today();
    var soon = tasks.filter(function (task) {
      return !task.done && task.due && task.due <= tomorrow();
    });
    if (!soon.length) return;
    reminded = true;

    var hasOverdue = soon.some(function (t) { return t.due < todayStr; });
    var hasToday = soon.some(function (t) { return t.due === todayStr; });

    var icon = "⏰", text = "明天到期";
    if (hasOverdue) { icon = "⚠️"; text = "已逾期"; }
    else if (hasToday) { icon = "🔔"; text = "今天到期"; }
    $("remindIcon").textContent = icon;
    $("remindTitleText").textContent = text;
    $("remindTitle").classList.toggle("urgent", hasOverdue || hasToday);

    var hint = soon.length === 1
      ? "下面这项任务快到截止日了，记得收尾。"
      : "下面这些任务快到截止日了，记得收尾。";
    $("remindHint").textContent = hint;

    var list = $("remindList");
    list.innerHTML = "";
    soon.sort(function (a, b) { return a.due < b.due ? -1 : a.due > b.due ? 1 : 0; });
    soon.forEach(function (task) {
      var li = document.createElement("li");
      li.className = "remind-item";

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
      var title = el("div", "remind-title", task.title);
      var when = el("div", "remind-when");
      var label = task.due < todayStr ? "已逾期" : task.due === todayStr ? "今天" : "明天";
      if (task.due < todayStr) when.classList.add("overdue");
      when.innerHTML = "<span class='ico'>" +
        (task.due < todayStr ? "⚠️" : task.due === todayStr ? "🔔" : "⏰") +
        "</span>" + label + "（" + task.due.slice(5) + "）";

      body.appendChild(title);
      body.appendChild(when);
      li.appendChild(check);
      li.appendChild(body);
      li.addEventListener("click", function (event) {
        if (event.target.closest(".remind-check")) return;
        closeReminder();
        jumpToTask(task.id);
      });
      list.appendChild(li);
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
  $("remindClose").addEventListener("click", closeReminder);
  $("reminder").addEventListener("click", function (event) {
    if (event.target === this) closeReminder();
  });
  document.addEventListener("keydown", function (event) {
    if (event.key !== "Escape") return;
    closeReminder();
    closeDrawer();
    closeTrash();
    closeTags();
    closePomo();
    closeLightbox();
    closeImport();
    $("reviewModal").classList.remove("show");
    $("statsModal").classList.remove("show");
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
  function applyPaper(kind) {
    var key = PAPER_NAME[kind] ? kind : "plain";
    document.body.classList.remove("theme-lined", "theme-grid", "theme-kraft", "theme-white");
    if (key !== "plain") document.body.classList.add("theme-" + key);
    localStorage.setItem("tj_paper", key);
    Array.prototype.forEach.call(document.querySelectorAll("#paperMenu button[data-paper]"), function (btn) {
      btn.setAttribute("aria-pressed", String((btn.dataset.paper || "plain") === key));
    });
  }
  applyPaper(localStorage.getItem("tj_paper") || "plain");

  /* ---------- 打卡印记形状 ---------- */
  var MARK_NAME = { dot: "圆点", heart: "小爱心", clover: "四叶草", paw: "猫爪", star: "小星星" };
  function applyMarks(kind) {
    var key = MARK_NAME[kind] ? kind : "dot";
    document.body.classList.remove("marks-heart", "marks-clover", "marks-paw", "marks-star");
    if (key !== "dot") document.body.classList.add("marks-" + key);
    localStorage.setItem("tj_marks", key);
    var row = $("marksRow");
    if (row) {
      Array.prototype.forEach.call(row.querySelectorAll("button[data-mark]"), function (btn) {
        btn.setAttribute("aria-pressed", String(btn.dataset.mark === key));
      });
    }
  }
  applyMarks(localStorage.getItem("tj_marks") || "dot");
  if ($("marksRow")) {
    $("marksRow").addEventListener("click", function (event) {
      var btn = event.target.closest("button[data-mark]");
      if (btn) applyMarks(btn.dataset.mark);
    });
  }

  // 里程碑撒纸屑
  function spawnConfetti() {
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
      if (element.classList.contains("check")) return void playClip("pencil");
      if (element.id === "addBtn") return void playClip("pen");
      if (element.classList.contains("danger") || (element.title || "").indexOf("移除") >= 0) {
        return void playClip("punch");
      }
      if (element.id === "saveNotes" || element.id === "saveReview" ||
          element.closest(".note-actions") || element.id === "saveImport") {
        return void playClip("underline");
      }
      if (element.id === "openImport" || element.id === "openReview" || element.id === "openStats" ||
          element.id === "openTrash" || element.id === "openTags" || element.id === "openSound") {
        return void playClip("page");
      }
      return void playClip("wood");
    } catch (err) {}
  }

  function ensureBgm() {
    if (!sound.bgm || !sound.bgmUrl) {
      if (bgmEl) bgmEl.pause();
      return;
    }
    if (!bgmEl) {
      bgmEl = new Audio(sound.bgmUrl);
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
    $("bgmState").textContent = sound.bgmUrl ? "已自定义" : "未自定义";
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

  var now = new Date();
  $("noteDate").textContent = String(now.getMonth() + 1) + "/" + String(now.getDate());
  $("due").value = today();
  syncDateStyle($("due"));
  syncDateStyle($("target"));
  syncChipTexts();
  sortButtons();
  loadSound();
  loadDecor();
  refresh().catch(function (err) { setStatus(err.message, "err"); });
})();
</script>
</body>
</html>
)HTML";

// ---------- 字符串与 JSON 工具 ----------

std::string toLower(std::string text) {
    for (char& c : text) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return text;
}

std::string trim(const std::string& text) {
    std::size_t begin = 0;
    while (begin < text.size() && std::isspace(static_cast<unsigned char>(text[begin]))) ++begin;
    std::size_t end = text.size();
    while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1]))) --end;
    return text.substr(begin, end - begin);
}

std::string jsonEscape(const std::string& text) {
    std::ostringstream out;
    for (unsigned char c : text) {
        switch (c) {
        case '"': out << "\\\""; break;
        case '\\': out << "\\\\"; break;
        case '\n': out << "\\n"; break;
        case '\r': out << "\\r"; break;
        case '\t': out << "\\t"; break;
        default:
            if (c < 0x20) {
                char buffer[7];
                std::snprintf(buffer, sizeof(buffer), "\\u%04x", c);
                out << buffer;
            } else {
                out << static_cast<char>(c);
            }
        }
    }
    return out.str();
}

// ---------------- 极简 JSON 读取（只用于读自己导出的备份） ----------------
std::string jsonUnescapeAt(const std::string& text, std::size_t& pos) {
    std::string out;
    while (pos < text.size()) {
        const char c = text[pos++];
        if (c == '"') break;
        if (c != '\\') { out.push_back(c); continue; }
        if (pos >= text.size()) break;
        const char esc = text[pos++];
        switch (esc) {
        case 'n': out.push_back('\n'); break;
        case 'r': out.push_back('\r'); break;
        case 't': out.push_back('\t'); break;
        case 'b': out.push_back('\b'); break;
        case 'f': out.push_back('\f'); break;
        case 'u': {
            if (pos + 4 <= text.size()) {
                int code = 0;
                for (int i = 0; i < 4; ++i) {
                    const char h = text[pos + i];
                    code = code * 16 + (h >= '0' && h <= '9' ? h - '0'
                                        : h >= 'a' && h <= 'f' ? h - 'a' + 10
                                        : h >= 'A' && h <= 'F' ? h - 'A' + 10 : 0);
                }
                pos += 4;
                if (code < 0x80) {
                    out.push_back(static_cast<char>(code));
                } else if (code < 0x800) {
                    out.push_back(static_cast<char>(0xC0 | (code >> 6)));
                    out.push_back(static_cast<char>(0x80 | (code & 0x3F)));
                } else {
                    out.push_back(static_cast<char>(0xE0 | (code >> 12)));
                    out.push_back(static_cast<char>(0x80 | ((code >> 6) & 0x3F)));
                    out.push_back(static_cast<char>(0x80 | (code & 0x3F)));
                }
            }
            break;
        }
        default: out.push_back(esc);
        }
    }
    return out;
}

std::string jsonGetString(const std::string& object, const std::string& key, const std::string& fallback = "") {
    const std::string needle = "\"" + key + "\"";
    const std::size_t at = object.find(needle);
    if (at == std::string::npos) return fallback;
    std::size_t pos = object.find(':', at + needle.size());
    if (pos == std::string::npos) return fallback;
    ++pos;
    while (pos < object.size() && std::isspace(static_cast<unsigned char>(object[pos]))) ++pos;
    if (pos >= object.size() || object[pos] != '"') return fallback;
    ++pos;
    return jsonUnescapeAt(object, pos);
}

long jsonGetInt(const std::string& object, const std::string& key, long fallback) {
    const std::string needle = "\"" + key + "\"";
    const std::size_t at = object.find(needle);
    if (at == std::string::npos) return fallback;
    const std::size_t colon = object.find(':', at + needle.size());
    if (colon == std::string::npos) return fallback;
    std::size_t pos = colon + 1;
    while (pos < object.size() && std::isspace(static_cast<unsigned char>(object[pos]))) ++pos;
    long value = 0;
    bool any = false;
    while (pos < object.size() && std::isdigit(static_cast<unsigned char>(object[pos]))) {
        value = value * 10 + (object[pos] - '0');
        ++pos;
        any = true;
    }
    return any ? value : fallback;
}

bool jsonGetBool(const std::string& object, const std::string& key, bool fallback) {
    const std::string needle = "\"" + key + "\"";
    const std::size_t at = object.find(needle);
    if (at == std::string::npos) return fallback;
    const std::size_t colon = object.find(':', at + needle.size());
    if (colon == std::string::npos) return fallback;
    std::size_t pos = colon + 1;
    while (pos < object.size() && std::isspace(static_cast<unsigned char>(object[pos]))) ++pos;
    if (object.compare(pos, 4, "true") == 0) return true;
    if (object.compare(pos, 5, "false") == 0) return false;
    return fallback;
}

std::vector<std::string> jsonGetArray(const std::string& array) {
    std::vector<std::string> items;
    std::size_t pos = 0;
    while (pos < array.size()) {
        const std::size_t quote = array.find('"', pos);
        if (quote == std::string::npos) break;
        pos = quote + 1;
        items.push_back(jsonUnescapeAt(array, pos));
    }
    return items;
}

// 把对象数组里的每个 {...} 按花括号配对抠出来
std::vector<std::string> jsonSplitObjects(const std::string& text) {
    std::vector<std::string> objects;
    int depth = 0;
    std::size_t start = std::string::npos;
    bool inString = false;
    for (std::size_t i = 0; i < text.size(); ++i) {
        const char c = text[i];
        if (inString) {
            if (c == '\\') { ++i; continue; }
            if (c == '"') inString = false;
            continue;
        }
        if (c == '"') { inString = true; continue; }
        if (c == '{') {
            if (depth == 0) start = i;
            ++depth;
        } else if (c == '}') {
            --depth;
            if (depth == 0 && start != std::string::npos) {
                objects.push_back(text.substr(start, i - start + 1));
                start = std::string::npos;
            }
        }
    }
    return objects;
}

std::string urlDecode(const std::string& text) {
    std::string out;
    out.reserve(text.size());
    for (std::size_t i = 0; i < text.size(); ++i) {
        const char c = text[i];
        if (c == '+') {
            out.push_back(' ');
        } else if (c == '%' && i + 2 < text.size() &&
                   std::isxdigit(static_cast<unsigned char>(text[i + 1])) &&
                   std::isxdigit(static_cast<unsigned char>(text[i + 2]))) {
            const std::string hex = text.substr(i + 1, 2);
            out.push_back(static_cast<char>(std::stoi(hex, nullptr, 16)));
            i += 2;
        } else {
            out.push_back(c);
        }
    }
    return out;
}

using Query = std::vector<std::pair<std::string, std::string>>;

Query parseQuery(const std::string& text) {
    Query query;
    std::size_t start = 0;
    while (start <= text.size()) {
        std::size_t end = text.find('&', start);
        if (end == std::string::npos) end = text.size();
        const std::string item = text.substr(start, end - start);
        const std::size_t eq = item.find('=');
        if (eq != std::string::npos) {
            query.emplace_back(urlDecode(item.substr(0, eq)), urlDecode(item.substr(eq + 1)));
        } else if (!item.empty()) {
            query.emplace_back(urlDecode(item), std::string());
        }
        if (end == text.size()) break;
        start = end + 1;
    }
    return query;
}

std::string queryValue(const Query& query, const std::string& key, const std::string& fallback = "") {
    for (const auto& item : query) {
        if (item.first == key) return item.second;
    }
    return fallback;
}

bool parseInt(const std::string& text, int& value) {    if (text.empty()) return false;
    try {
        std::size_t used = 0;
        const int parsed = std::stoi(text, &used);
        if (used != text.size()) return false;
        value = parsed;
        return true;
    } catch (...) {
        return false;
    }
}

// 网页接口里 1/2/3 直接就是枚举值（1=低、2=中、3=高），
// 也接受「高/中/低」这类名字，和命令行保持一致。
bool priorityFromValue(const std::string& text, Priority& out) {
    int number = 0;
    if (parseInt(text, number)) {
        if (number < 1 || number > 3) return false;
        out = static_cast<Priority>(number);
        return true;
    }
    return parsePriority(text, out);
}

std::string tasksToJson(const std::vector<Task>& tasks) {
    std::ostringstream out;
    out << "{\"count\":" << tasks.size() << ",\"tasks\":[";
    for (std::size_t i = 0; i < tasks.size(); ++i) {
        const Task& task = tasks[i];
        if (i) out << ',';
        out << "{\"id\":" << task.id
            << ",\"title\":\"" << jsonEscape(task.title) << "\""
            << ",\"done\":" << (task.done ? "true" : "false")
            << ",\"priority\":" << static_cast<int>(task.priority)
            << ",\"due\":\"" << jsonEscape(task.due) << "\""
            << ",\"target\":\"" << jsonEscape(task.target) << "\""
            << ",\"subs\":[";
        std::size_t subDone = 0;
        for (std::size_t s = 0; s < task.subs.size(); ++s) {
            if (s) out << ',';
            if (task.subs[s].done) ++subDone;
            out << "{\"title\":\"" << jsonEscape(task.subs[s].title) << "\""
                << ",\"done\":" << (task.subs[s].done ? "true" : "false") << "}";
        }
        out << "],\"subTotal\":" << task.subs.size()
            << ",\"subDone\":" << subDone
            << ",\"notes\":\"" << jsonEscape(task.notes) << "\""
            << ",\"repeat\":\"" << jsonEscape(task.repeat) << "\""
            << ",\"doneAt\":\"" << jsonEscape(task.doneAt) << "\""
            << ",\"spent\":" << task.spent
            << ",\"sticker\":\"" << jsonEscape(task.sticker) << "\""
            << ",\"tags\":[";
        for (std::size_t t = 0; t < task.tags.size(); ++t) {
            if (t) out << ',';
            out << "\"" << jsonEscape(task.tags[t]) << "\"";
        }
        out << "],\"files\":[";
        for (std::size_t f = 0; f < task.files.size(); ++f) {
            if (f) out << ',';
            out << "\"" << jsonEscape(task.files[f]) << "\"";
        }
        out << "]}";
    }
    out << "]}";
    return out.str();
}

std::string errorJson(const std::string& message) {
    return "{\"error\":\"" + jsonEscape(message) + "\"}";
}

// ---------- HTTP ----------

std::string readRequestText(SOCKET client) {
    std::string request;
    char buffer[4096];
    while (request.find("\r\n\r\n") == std::string::npos && request.size() < 65536) {
        const int received = recv(client, buffer, sizeof(buffer), 0);
        if (received <= 0) break;
        request.append(buffer, static_cast<std::size_t>(received));
    }
    return request;
}

void writeAll(SOCKET client, const std::string& text) {
    std::size_t sent = 0;
    while (sent < text.size()) {
        const int chunk = send(client, text.data() + sent,
                               static_cast<int>(text.size() - sent), 0);
        if (chunk <= 0) return;
        sent += static_cast<std::size_t>(chunk);
    }
}

void respond(SOCKET client, int status, const char* statusText, const char* contentType,
             const std::string& body, const std::string& extraHeaders = "") {
    std::ostringstream head;
    head << "HTTP/1.1 " << status << " " << statusText << "\r\n"
         << "Content-Type: " << contentType << "; charset=utf-8\r\n";
    if (!extraHeaders.empty()) head << extraHeaders;
    head << "Content-Length: " << body.size() << "\r\n"
         << "Cache-Control: no-store\r\n"
         << "Connection: close\r\n\r\n";
    writeAll(client, head.str() + body);
}

// 数据文件放在可执行文件旁边，和命令行版共用同一份 tasks.txt。
std::string defaultDataPath(const char* argv0) {
    const std::string exe = argv0 ? argv0 : "";
    const std::size_t slash = exe.find_last_of("\\/");
    if (slash == std::string::npos) return "tasks.txt";
    return exe.substr(0, slash + 1) + "tasks.txt";
}

std::string dirOf(const std::string& path) {
    const std::size_t slash = path.find_last_of("\\/");
    return slash == std::string::npos ? std::string(".") : path.substr(0, slash);
}

#ifdef _WIN32
std::wstring toWide(const std::string& text) {
    if (text.empty()) return std::wstring();
    const int need = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, nullptr, 0);
    std::wstring out(static_cast<std::size_t>(need), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, &out[0], need);
    if (!out.empty() && out.back() == L'\0') out.pop_back();
    return out;
}
#endif

// 逐级创建目录，相当于 mkdir -p；已存在的层级会被忽略
void ensureDir(const std::string& path) {    if (path.empty()) return;
    for (std::size_t i = 1; i < path.size(); ++i) {
        if (path[i] != '/' && path[i] != '\\') continue;
        const std::string part = path.substr(0, i);
        if (part.empty() || part == ".") continue;
        CreateDirectoryA(part.c_str(), nullptr);
    }
    CreateDirectoryA(path.c_str(), nullptr);
}

// 跨进程写锁：POSIX 用 flock，Windows 靠独占打开同目录的 .lock 文件
class ScopedFileLock {
public:
    explicit ScopedFileLock(const std::string& path) {
        const std::string lockPath = path + ".lock";
#ifdef _WIN32
        const std::wstring wide = toWide(lockPath);
        handle_ = CreateFileW(wide.c_str(), GENERIC_WRITE, 0, nullptr,
                              OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
#else
        fd_ = ::open(lockPath.c_str(), O_CREAT | O_RDWR, 0644);
        if (fd_ >= 0) ::flock(fd_, LOCK_EX);
#endif
    }

    ~ScopedFileLock() {
#ifdef _WIN32
        if (handle_ != INVALID_HANDLE_VALUE) CloseHandle(handle_);
#else
        if (fd_ >= 0) {
            ::flock(fd_, LOCK_UN);
            ::close(fd_);
        }
#endif
    }

    ScopedFileLock(const ScopedFileLock&) = delete;
    ScopedFileLock& operator=(const ScopedFileLock&) = delete;

private:
#ifdef _WIN32
    HANDLE handle_ = INVALID_HANDLE_VALUE;
#else
    int fd_ = -1;
#endif
};

std::string attachmentsDir(const std::string& dataPath) {
    return dirOf(dataPath) + TJ_SEP + "attachments";
}

// 手账表面装饰（贴纸/照片）单独放一个目录，位置存在 decor.txt
struct Decor {
    std::string name;
    double x = 50;
    double y = 30;
    double scale = 1;
    double rot = 0;
};

std::string decorDir(const std::string& dataPath) { return dirOf(dataPath) + TJ_SEP + "decor"; }

// 用户自定义音效：点击音效 click.*、背景音乐 bgm.*，文件名记在 audio/list.txt
std::string audioDir(const std::string& dataPath) { return dirOf(dataPath) + TJ_SEP + "audio"; }
std::string audioListFile(const std::string& dataPath) { return audioDir(dataPath) + TJ_SEP + "list.txt"; }

std::map<std::string, std::string> loadAudioList(const std::string& dataPath) {
    std::map<std::string, std::string> items;
    std::ifstream in(audioListFile(dataPath));
    std::string line;
    while (std::getline(in, line)) {
        const std::size_t tab = line.find('\t');
        if (tab == std::string::npos) continue;
        items[line.substr(0, tab)] = line.substr(tab + 1);
    }
    return items;
}

bool saveAudioList(const std::string& dataPath, const std::map<std::string, std::string>& items) {
    ensureDir(audioDir(dataPath));
    std::ofstream out(audioListFile(dataPath));
    if (!out) return false;
    for (const auto& item : items) out << item.first << "\t" << item.second << "\n";
    return static_cast<bool>(out);
}std::string decorFile(const std::string& dataPath) { return dirOf(dataPath) + TJ_SEP + "decor.txt"; }

std::vector<Decor> loadDecor(const std::string& path) {
    std::vector<Decor> items;
    std::ifstream in(path);
    std::string line;
    while (std::getline(in, line)) {
        // 文件名里可能带空格，所以用制表符分隔
        std::vector<std::string> parts;
        std::size_t start = 0;
        while (true) {
            const std::size_t tab = line.find('\t', start);
            if (tab == std::string::npos) { parts.push_back(line.substr(start)); break; }
            parts.push_back(line.substr(start, tab - start));
            start = tab + 1;
        }
        if (parts.size() != 5 || parts[0].empty()) continue;

        Decor item;
        item.name = parts[0];
        try {
            item.x = std::stod(parts[1]);
            item.y = std::stod(parts[2]);
            item.scale = std::stod(parts[3]);
            item.rot = std::stod(parts[4]);
        } catch (...) {
            continue;
        }
        items.push_back(item);
    }
    return items;
}

bool saveDecor(const std::string& path, const std::vector<Decor>& items) {
    std::ofstream out(path);
    if (!out) return false;
    for (const Decor& item : items) {
        out << item.name << "\t" << item.x << "\t" << item.y << "\t"
            << item.scale << "\t" << item.rot << "\n";
    }
    return static_cast<bool>(out);
}

std::string decorJson(const std::vector<Decor>& items) {
    std::ostringstream out;
    out << "{\"count\":" << items.size() << ",\"items\":[";
    for (std::size_t i = 0; i < items.size(); ++i) {
        if (i) out << ',';
        out << "{\"name\":\"" << jsonEscape(items[i].name) << "\""
            << ",\"x\":" << items[i].x << ",\"y\":" << items[i].y
            << ",\"scale\":" << items[i].scale << ",\"rot\":" << items[i].rot << "}";
    }
    out << "]}";
    return out.str();
}

double queryNumber(const Query& query, const std::string& key, double fallback) {
    const std::string text = queryValue(query, key);
    if (text.empty()) return fallback;
    try {
        return std::stod(text);
    } catch (...) {
        return fallback;
    }
}

// 只保留能安全落盘的文件名字符，挡掉路径分隔符和 ..
std::string sanitizeName(const std::string& name) {
    std::string out;
    for (char c : name) {
        const unsigned char u = static_cast<unsigned char>(c);
        if (u < 0x20) continue;
        if (c == '\\' || c == '/' || c == ':' || c == '*' || c == '?' ||
            c == '"' || c == '<' || c == '>' || c == '|') continue;
        out.push_back(c);
    }
    if (out.empty() || out == "." || out == "..") out = "file";
    return out;
}

std::size_t contentLengthOf(const std::string& request) {
    const std::string key = "Content-Length:";
    std::size_t at = request.find(key);
    if (at == std::string::npos) return 0;
    at += key.size();
    while (at < request.size() && (request[at] == ' ' || request[at] == '\t')) ++at;
    std::size_t end = at;
    while (end < request.size() && std::isdigit(static_cast<unsigned char>(request[end]))) ++end;
    if (end == at) return 0;
    return static_cast<std::size_t>(std::stoull(request.substr(at, end - at)));
}

std::string readBody(SOCKET client, const std::string& request, std::size_t length) {
    std::string body;
    const std::size_t headEnd = request.find("\r\n\r\n");
    if (headEnd != std::string::npos) body = request.substr(headEnd + 4);
    while (body.size() < length) {
        char buffer[8192];
        const int received = recv(client, buffer, sizeof(buffer), 0);
        if (received <= 0) break;
        body.append(buffer, static_cast<std::size_t>(received));
    }
    if (body.size() > length) body.resize(length);
    return body;
}

bool writeFileBytes(const std::string& path, const std::string& data) {
    std::ofstream out(path, std::ios::binary);
    if (!out) return false;
    out.write(data.data(), static_cast<std::streamsize>(data.size()));
    return static_cast<bool>(out);
}

bool readFileBytes(const std::string& path, std::string& data) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;
    std::ostringstream buffer;
    buffer << in.rdbuf();
    data = buffer.str();
    return true;
}

// 本地日期字符串，offsetDays 可前后偏移。
std::string localDateString(int offsetDays = 0) {
    std::time_t now = std::time(nullptr);
    now += static_cast<std::time_t>(offsetDays) * 24 * 60 * 60;
    std::tm local{};
#ifdef _WIN32
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    char buffer[11] = {};
    std::snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d",
                  local.tm_year + 1900, local.tm_mon + 1, local.tm_mday);
    return buffer;
}

std::string reviewsPath(const std::string& dataPath) {
    return dirOf(dataPath) + "\\reviews.txt";
}

std::string escapeLine(const std::string& text) {
    std::string out;
    for (char c : text) {
        if (c == '\\') out += "\\\\";
        else if (c == '\n') out += "\\n";
        else if (c != '\r') out.push_back(c);
    }
    return out;
}

std::string unescapeLine(const std::string& text) {
    std::string out;
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (text[i] == '\\' && i + 1 < text.size()) {
            if (text[i + 1] == 'n') { out.push_back('\n'); ++i; continue; }
            if (text[i + 1] == '\\') { out.push_back('\\'); ++i; continue; }
        }
        out.push_back(text[i]);
    }
    return out;
}

struct Review {
    std::string date;
    std::string mood;
    std::string text;
};

// 读出全部复盘记录：日期 / 心情 / 感想
std::vector<Review> loadReviews(const std::string& path) {
    std::vector<Review> items;
    std::ifstream in(path);
    std::string line;
    while (std::getline(in, line)) {
        std::vector<std::string> parts;
        std::size_t start = 0;
        while (true) {
            const std::size_t tab = line.find('\t', start);
            if (tab == std::string::npos) { parts.push_back(line.substr(start)); break; }
            parts.push_back(line.substr(start, tab - start));
            start = tab + 1;
        }
        if (parts.empty()) continue;
        Review item;
        item.date = parts[0];
        if (parts.size() >= 3) {
            item.mood = parts[1];
            item.text = unescapeLine(parts[2]);
        } else if (parts.size() == 2) {
            item.text = unescapeLine(parts[1]); // 旧格式：只有日期和感想
        }
        items.push_back(item);
    }
    return items;
}

bool saveReviews(const std::string& path, const std::vector<Review>& items) {
    std::ofstream out(path);
    if (!out) return false;
    for (const Review& item : items) {
        out << item.date << "\t" << item.mood << "\t" << escapeLine(item.text) << "\n";
    }
    return static_cast<bool>(out);
}

// 重复任务的下一次日期：daily +1 天，weekly +7 天，monthly +1 个月（月末自动收敛）
int daysInMonth(int year, int month) {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2) {
        const bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
        return leap ? 29 : 28;
    }
    return days[month - 1];
}

std::string shiftDate(const std::string& date, const std::string& repeat) {
    if (date.size() != 10 || repeat.empty()) return date;
    int y = std::stoi(date.substr(0, 4));
    int m = std::stoi(date.substr(5, 2));
    int d = std::stoi(date.substr(8, 2));

    if (repeat == "monthly") {
        m += 1;
        if (m > 12) { m = 1; y += 1; }
        d = std::min(d, daysInMonth(y, m));
    } else if (repeat == "weekly") {
        d += 7;
    } else if (repeat == "daily") {
        d += 1;
    } else {
        return date;
    }

    while (d > daysInMonth(y, m)) {
        d -= daysInMonth(y, m);
        m += 1;
        if (m > 12) { m = 1; y += 1; }
    }

    char buffer[11] = {};
    std::snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d", y, m, d);
    return buffer;
}

// 写数据文件前先拿跨进程锁，避免两个实例同时写同一份 tasks.txt
// 每天保存一份 tasks.txt 快照到同目录的 backups.txt，只保留最近 14 份
void recordDailyBackup(const std::string& dataPath) {
    std::string current;
    if (!readFileBytes(dataPath, current) || current.empty()) return;

    const std::string path = dirOf(dataPath) + TJ_SEP + "backups.txt";
    const std::string marker = "@@ " + localDateString() + "\n";

    std::string history;
    readFileBytes(path, history);
    if (history.find(marker) != std::string::npos) return; // 今天已经存过

    history += marker + current;
    if (history.back() != '\n') history.push_back('\n');

    // 太长就只保留最近 14 段
    if (history.size() > 400 * 1024) {
        std::vector<std::size_t> marks;
        for (std::size_t pos = history.find("@@ "); pos != std::string::npos;
             pos = history.find("@@ ", pos + 3)) {
            marks.push_back(pos);
        }
        if (marks.size() > 14) {
            history = history.substr(marks[marks.size() - 14]);
        }
    }
    writeFileBytes(path, history);
}

void saveTasksLocked(TaskManager& manager, const std::string& path) {
    ScopedFileLock lock(path);
    recordDailyBackup(path);
    manager.save(path);
}

const char* mimeOf(const std::string& name) {    const std::size_t dot = name.find_last_of('.');
    std::string ext = dot == std::string::npos ? "" : name.substr(dot);
    for (char& c : ext) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (ext == ".png") return "image/png";
    if (ext == ".jpg" || ext == ".jpeg") return "image/jpeg";
    if (ext == ".gif") return "image/gif";
    if (ext == ".pdf") return "application/pdf";
    if (ext == ".m4a") return "audio/mp4";
    if (ext == ".mp3") return "audio/mpeg";
    if (ext == ".wav") return "audio/wav";
    if (ext == ".ogg" || ext == ".oga") return "audio/ogg";
    if (ext == ".flac") return "audio/flac";
    if (ext == ".txt" || ext == ".md") return "text/plain";
    return "application/octet-stream";
}

// ---------------- 账号与会话 ----------------
// 多用户模式下，每个账号的数据放在 <程序目录>/users/<用户名>/ 下。

struct Sha256 {
    std::uint32_t state[8];
    std::uint64_t bits = 0;
    unsigned char buffer[64];
    std::size_t used = 0;

    Sha256() {
        static const std::uint32_t init[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
                                              0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
        for (int i = 0; i < 8; ++i) state[i] = init[i];
    }

    static std::uint32_t rotr(std::uint32_t x, int n) { return (x >> n) | (x << (32 - n)); }

    void block(const unsigned char* p) {
        static const std::uint32_t k[64] = {
            0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
            0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
            0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
            0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
            0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
            0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
            0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
            0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};
        std::uint32_t w[64];
        for (int i = 0; i < 16; ++i) {
            w[i] = (static_cast<std::uint32_t>(p[i * 4]) << 24) |
                   (static_cast<std::uint32_t>(p[i * 4 + 1]) << 16) |
                   (static_cast<std::uint32_t>(p[i * 4 + 2]) << 8) |
                   static_cast<std::uint32_t>(p[i * 4 + 3]);
        }
        for (int i = 16; i < 64; ++i) {
            const std::uint32_t s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
            const std::uint32_t s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        std::uint32_t a = state[0], b = state[1], c = state[2], d = state[3];
        std::uint32_t e = state[4], f = state[5], g = state[6], h = state[7];
        for (int i = 0; i < 64; ++i) {
            const std::uint32_t s1 = rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25);
            const std::uint32_t ch = (e & f) ^ ((~e) & g);
            const std::uint32_t t1 = h + s1 + ch + k[i] + w[i];
            const std::uint32_t s0 = rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22);
            const std::uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
            const std::uint32_t t2 = s0 + maj;
            h = g; g = f; f = e; e = d + t1;
            d = c; c = b; b = a; a = t1 + t2;
        }
        state[0] += a; state[1] += b; state[2] += c; state[3] += d;
        state[4] += e; state[5] += f; state[6] += g; state[7] += h;
    }

    void update(const unsigned char* data, std::size_t len) {
        bits += static_cast<std::uint64_t>(len) * 8;
        while (len > 0) {
            const std::size_t take = std::min(len, 64 - used);
            std::memcpy(buffer + used, data, take);
            used += take;
            data += take;
            len -= take;
            if (used == 64) { block(buffer); used = 0; }
        }
    }

    std::string final() {
        const std::uint64_t totalBits = bits;
        const unsigned char pad = 0x80;
        update(&pad, 1);
        const unsigned char zero = 0;
        while (used != 56) update(&zero, 1);
        unsigned char length[8];
        for (int i = 0; i < 8; ++i) length[i] = static_cast<unsigned char>((totalBits >> (56 - i * 8)) & 0xff);
        update(length, 8);

        std::string out;
        out.reserve(64);
        for (int i = 0; i < 8; ++i) {
            for (int shift = 28; shift >= 0; shift -= 4) {
                const int digit = (state[i] >> shift) & 0xf;
                out.push_back(static_cast<char>(digit < 10 ? '0' + digit : 'a' + digit - 10));
            }
        }
        return out;
    }
};

std::string sha256Hex(const std::string& text) {
    Sha256 sha;
    sha.update(reinterpret_cast<const unsigned char*>(text.data()), text.size());
    return sha.final();
}

// 口令哈希：新格式 s2$<hash>，多轮拉伸；老的单轮哈希仍然可以校验，登录时顺便升级
const int kHashRounds = 4000;

std::string stretchHash(const std::string& salt, const std::string& pass) {
    std::string value = sha256Hex(salt + pass);
    for (int i = 1; i < kHashRounds; ++i) {
        value = sha256Hex(value + salt);
    }
    return "s2$" + value;
}

bool verifyPassword(const std::string& salt, const std::string& pass, const std::string& stored) {
    if (stored.compare(0, 3, "s2$") == 0) return stored == stretchHash(salt, pass);
    return stored == sha256Hex(salt + pass);
}

bool passwordNeedsUpgrade(const std::string& stored) {
    return stored.compare(0, 3, "s2$") != 0;
}

std::string randomToken() {
    static std::mt19937_64 rng(static_cast<std::uint64_t>(std::time(nullptr)) ^
                               std::random_device{}());
    std::uniform_int_distribution<int> dist(0, 15);
    const char* hex = "0123456789abcdef";
    std::string token;
    for (int i = 0; i < 40; ++i) token.push_back(hex[dist(rng)]);
    return token;
}

// 会话带过期时间，避免 sessions.txt 无限增长
struct Session {
    std::string user;
    std::int64_t expires = 0;
};

std::int64_t nowSeconds() { return static_cast<std::int64_t>(std::time(nullptr)); }

const std::int64_t kSessionTtl = 30 * 24 * 60 * 60; // 30 天

std::string headerValue(const std::string& request, const std::string& name);

// 简单的滑动窗口限流：同一 IP 对登录/注册/找回的尝试次数
struct RateLimiter {
    std::mutex mutex;
    std::map<std::string, std::deque<std::int64_t>> hits;

    bool allow(const std::string& key, std::size_t limit, std::int64_t windowSeconds) {
        std::lock_guard<std::mutex> guard(mutex);
        std::deque<std::int64_t>& queue = hits[key];
        const std::int64_t now = nowSeconds();
        while (!queue.empty() && now - queue.front() > windowSeconds) queue.pop_front();
        if (queue.size() >= limit) return false;
        queue.push_back(now);
        return true;
    }
};

RateLimiter gRateLimiter;

std::string clientAddress(const std::string& request) {
    std::string ip = headerValue(request, "X-Real-IP:");
    if (ip.empty()) ip = headerValue(request, "X-Forwarded-For:");
    if (ip.empty()) return "local";
    const std::size_t comma = ip.find(',');
    if (comma != std::string::npos) ip = ip.substr(0, comma);
    return trim(ip);
}

std::string usersFilePath(const std::string& base) { return base + TJ_SEP + "users.txt"; }
std::string sessionsFilePath(const std::string& base) { return base + TJ_SEP + "sessions.txt"; }
std::string recoveryFilePath(const std::string& base) { return base + TJ_SEP + "recovery.txt"; }

void saveUsersFile(const std::string& baseDir,
                   const std::map<std::string, std::pair<std::string, std::string>>& users) {
    ScopedFileLock lock(usersFilePath(baseDir));
    const std::string path = usersFilePath(baseDir);
    const std::string temp = path + ".tmp";
    {
        std::ofstream out(temp);
        if (!out) return;
        for (const auto& item : users) {
            out << item.first << "\t" << item.second.first << "\t" << item.second.second << "\n";
        }
    }
    std::remove(path.c_str());
    std::rename(temp.c_str(), path.c_str());
}

// 密保：recovery.txt 每行 账号\t盐\t答案哈希\t问题
struct Recovery {
    std::string salt;
    std::string hash;
    std::string question;
};

std::map<std::string, Recovery> loadRecovery(const std::string& baseDir) {
    std::map<std::string, Recovery> items;
    std::ifstream in(recoveryFilePath(baseDir));
    std::string line;
    while (std::getline(in, line)) {
        const std::size_t a = line.find('\t');
        if (a == std::string::npos) continue;
        const std::size_t b = line.find('\t', a + 1);
        if (b == std::string::npos) continue;
        const std::size_t c = line.find('\t', b + 1);
        if (c == std::string::npos) continue;
        Recovery item;
        item.salt = line.substr(a + 1, b - a - 1);
        item.hash = line.substr(b + 1, c - b - 1);
        item.question = line.substr(c + 1);
        items[line.substr(0, a)] = item;
    }
    return items;
}

bool saveRecovery(const std::string& baseDir, const std::map<std::string, Recovery>& items) {
    const std::string temp = recoveryFilePath(baseDir) + ".tmp";
    {
        std::ofstream out(temp);
        if (!out) return false;
        for (const auto& item : items) {
            out << item.first << "\t" << item.second.salt << "\t" << item.second.hash << "\t"
                << item.second.question << "\n";
        }
    }
    std::remove(recoveryFilePath(baseDir).c_str());
    return std::rename(temp.c_str(), recoveryFilePath(baseDir).c_str()) == 0;
}

std::string normalizeAnswer(std::string answer) {
    // 答案忽略大小写和首尾空格
    answer = trim(answer);
    for (char& c : answer) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return answer;
}

std::string userDataDir(const std::string& base, const std::string& user) {
    return base + TJ_SEP + "users" + TJ_SEP + user;
}

// 只允许字母数字、下划线、短横线、汉字等安全字符，防止路径穿越
std::string sanitizeUser(const std::string& name) {
    std::string out;
    for (unsigned char c : name) {
        if (c >= 0x80) { out.push_back(static_cast<char>(c)); continue; }
        if (std::isalnum(c) || c == '_' || c == '-') out.push_back(static_cast<char>(c));
    }
    if (out.size() > 32) out.resize(32);
    return out;
}

// 注册/登录只认 ^[A-Za-z0-9_]{3,20}$，从源头挡掉 ../ 之类的名字
bool validAccountName(const std::string& name) {
    if (name.size() < 3 || name.size() > 20) return false;
    for (unsigned char c : name) {
        if (!(std::isalnum(c) || c == '_')) return false;
    }
    return true;
}

// 会话 Cookie 的属性：HTTPS 下加 Secure，防中间人偷 cookie
std::string sessionCookie(const std::string& token, bool secure, int maxAge) {
    std::string cookie = "Set-Cookie: tj_session=" + token + "; Path=/; HttpOnly; SameSite=Lax; Max-Age=" +
                         std::to_string(maxAge);
    if (secure) cookie += "; Secure";
    return cookie + "\r\n";
}

// CSRF 双提交 Cookie：前端读得到，用于写操作随请求头带上
std::string csrfCookie(const std::string& value, bool secure, int maxAge) {
    std::string cookie = "Set-Cookie: tj_csrf=" + value + "; Path=/; SameSite=Lax; Max-Age=" +
                         std::to_string(maxAge);
    if (secure) cookie += "; Secure";
    return cookie + "\r\n";
}

// 服务器本地控制台用：重置某个账号的密码
int resetPassword(const std::string& baseDir, const std::string& name) {
    if (!validAccountName(name)) {
        std::cerr << "invalid account name (3-20 letters, digits or underscore)\n";
        return 2;
    }

    std::vector<std::pair<std::string, std::string>> lines; // name -> "salt\thash"
    bool found = false;
    {
        std::ifstream in(usersFilePath(baseDir));
        std::string line;
        while (std::getline(in, line)) {
            const std::size_t a = line.find('\t');
            const std::size_t b = a == std::string::npos ? std::string::npos : line.find('\t', a + 1);
            if (a == std::string::npos || b == std::string::npos) continue;
            const std::string key = line.substr(0, a);
            if (key == name) found = true;
            lines.emplace_back(key, line /* 保留整行 */);
        }
    }
    if (!found) {
        std::cerr << "no such account: " << name << "\n";
        return 1;
    }

    std::cout << "new password for " << name << ": " << std::flush;
    std::string pass;
    if (!std::getline(std::cin, pass) || pass.size() < 4) {
        std::cerr << "password too short (>= 4)\n";
        return 2;
    }

    const std::string salt = randomToken().substr(0, 16);
    const std::string hash = stretchHash(salt, pass);

    std::ofstream out(usersFilePath(baseDir));
    for (const auto& item : lines) {
        if (item.first == name) {
            out << name << "\t" << salt << "\t" << hash << "\n";
        } else {
            out << item.second << "\n";
        }
    }
    out.close();

    // 该账号的旧会话全部作废
    std::vector<std::string> kept;
    {
        std::ifstream in(sessionsFilePath(baseDir));
        std::string line;
        while (std::getline(in, line)) {
            const std::size_t first = line.find('\t');
            if (first == std::string::npos) continue;
            const std::size_t second = line.find('\t', first + 1);
            const std::string user = line.substr(first + 1, second == std::string::npos
                                                             ? std::string::npos
                                                             : second - first - 1);
            if (user != name) kept.push_back(line);
        }
    }
    std::ofstream sout(sessionsFilePath(baseDir));
    for (const std::string& line : kept) sout << line << "\n";

    std::cout << "password updated for " << name << "\n";
    return 0;
}

std::string headerValue(const std::string& request, const std::string& name) {
    std::size_t at = request.find("\r\n" + name);
    if (at == std::string::npos) {
        if (request.compare(0, name.size(), name) == 0) at = 0;
        else return {};
    } else {
        at += 2;
    }
    std::size_t start = at + name.size();
    while (start < request.size() && (request[start] == ' ' || request[start] == '\t')) ++start;
    std::size_t end = start;
    while (end < request.size() && request[end] != '\r' && request[end] != '\n') ++end;
    return request.substr(start, end - start);
}

std::string cookieValue(const std::string& cookies, const std::string& key) {
    std::size_t start = 0;
    while (start <= cookies.size()) {
        const std::size_t end = cookies.find(';', start);
        const std::string item = end == std::string::npos ? cookies.substr(start)
                                                          : cookies.substr(start, end - start);
        const std::size_t eq = item.find('=');
        if (eq != std::string::npos) {
            std::string name = item.substr(0, eq);
            while (!name.empty() && name[0] == ' ') name.erase(0, 1);
            if (name == key) {
                std::string value = item.substr(eq + 1);
                while (!value.empty() && (value.back() == ' ' || value.back() == '\r')) value.pop_back();
                return value;
            }
        }
        if (end == std::string::npos) break;
        start = end + 1;
    }
    return {};
}

const char kLoginHtml[] = R"HTML(<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>任务手账 · 登录</title>
<style>
  :root { --paper:#fffdf4; --ink:#2b2a26; --soft:#6d6656; --red:#9e4232; --desk:#e8dcc4; }
  * { box-sizing: border-box; }
  body {
    margin: 0; min-height: 100vh; display: flex; align-items: center; justify-content: center;
    background: var(--desk); color: var(--ink);
    font: 16px/1.8 "KaiTi","STKaiti","楷体",Georgia,serif;
    background-image: repeating-linear-gradient(92deg, rgba(160,140,100,.05) 0 1px, transparent 1px 7px);
  }
  .card {
    width: min(380px, 92vw); background: var(--paper); border: 1px solid #e3d8bd;
    box-shadow: 0 18px 34px -22px rgba(90,74,40,.6); padding: 30px 30px 24px; position: relative;
  }
  h1 { margin: 0 0 4px; font-size: 26px; letter-spacing: .06em; transform: rotate(-.7deg); }
  .sub { color: var(--soft); font-size: 13px; margin-bottom: 18px; }
  label { display: block; font-size: 12px; letter-spacing: .16em; color: var(--soft);
          font-family: "Segoe UI", system-ui, sans-serif; margin-bottom: 2px; }
  input {
    width: 100%; font: inherit; color: var(--ink); background: transparent;
    border: 0; border-bottom: 1px solid rgba(205,193,165,.6); padding: 5px 2px; outline: none;
    margin-bottom: 16px;
  }
  input:focus { border-bottom: 1.5px solid var(--red); }
  button {
    font: inherit; font-size: 15px; letter-spacing: .12em; cursor: pointer;
    border-radius: 5px; padding: 9px 18px; border: 1px solid var(--red);
  }
  #loginBtn { background: var(--red); color: #fff6e6; }
  #registerBtn { background: transparent; color: var(--red); margin-left: 8px; }
  .msg { min-height: 20px; color: var(--red); font-size: 13px; margin-top: 10px; }
  footer { text-align: center; color: #9d9179; font-size: 12px; margin-top: 18px; }
</style>
</head>
<body>
<div class="card">
  <h1>任务手账</h1>
  <div class="sub">登录后你的任务只有自己能看到</div>
  <form id="form">
    <label>账号</label>
    <input id="user" autocomplete="username" maxlength="32" required>
    <label>密码</label>
    <input id="pass" type="password" autocomplete="current-password" maxlength="64" required>
    <div>
      <button type="submit" id="loginBtn">登录</button>
    </div>
  </form>
  <div class="msg" id="msg"></div>
  <div class="switch">还没有账号？<a href="/register">去注册</a> · <a href="/recover">忘记密码</a></div>
  <footer>— 本地部署 · 数据仅存于本站 —</footer>
</div>
<script>
(function () {
  var msg = document.getElementById("msg");
  if (location.search.indexOf("registered") >= 0) {
    msg.style.color = "#3f6140";
    msg.textContent = "注册成功，请用新账号登录";
  }
  document.getElementById("form").addEventListener("submit", function (e) {
    e.preventDefault();
    var body = "user=" + encodeURIComponent(document.getElementById("user").value) +
               "&pass=" + encodeURIComponent(document.getElementById("pass").value);
    fetch("/api/login", { method: "POST", body: body })
      .then(function (r) { return r.json().then(function (d) { return { ok: r.ok, data: d }; }); })
      .then(function (res) {
        if (!res.ok) { msg.style.color = "#9e4232"; msg.textContent = res.data.error || "登录失败"; return; }
        location.href = "/";
      })
      .catch(function () { msg.textContent = "连接失败，请稍后再试"; });
  });
})();
</script>
</body>
</html>
)HTML";

const char kRegisterHtml[] = R"HTML(<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>任务手账 · 注册</title>
<style>
  :root { --paper:#fffdf4; --ink:#2b2a26; --soft:#6d6656; --red:#9e4232; --desk:#e8dcc4; }
  * { box-sizing: border-box; }
  body {
    margin: 0; min-height: 100vh; display: flex; align-items: center; justify-content: center;
    background: var(--desk); color: var(--ink);
    font: 16px/1.8 "KaiTi","STKaiti","楷体",Georgia,serif;
    background-image: repeating-linear-gradient(92deg, rgba(160,140,100,.05) 0 1px, transparent 1px 7px);
  }
  .card {
    width: min(380px, 92vw); background: var(--paper); border: 1px solid #e3d8bd;
    box-shadow: 0 18px 34px -22px rgba(90,74,40,.6); padding: 30px 30px 24px; position: relative;
  }
  h1 { margin: 0 0 4px; font-size: 26px; letter-spacing: .06em; transform: rotate(-.7deg); }
  .sub { color: var(--soft); font-size: 13px; margin-bottom: 18px; }
  label { display: block; font-size: 12px; letter-spacing: .16em; color: var(--soft);
          font-family: "Segoe UI", system-ui, sans-serif; margin-bottom: 2px; }
  input {
    width: 100%; font: inherit; color: var(--ink); background: transparent;
    border: 0; border-bottom: 1px solid rgba(205,193,165,.6); padding: 5px 2px; outline: none;
    margin-bottom: 14px;
  }
  input:focus { border-bottom: 1.5px solid var(--red); }
  button {
    font: inherit; font-size: 15px; letter-spacing: .12em; cursor: pointer;
    border-radius: 5px; padding: 9px 18px; border: 1px solid var(--red);
    background: var(--red); color: #fff6e6;
  }
  .msg { min-height: 20px; color: var(--red); font-size: 13px; margin-top: 10px; }
  .switch { font-size: 13.5px; color: var(--soft); margin-top: 8px; }
  .switch a { color: var(--red); }
  footer { text-align: center; color: #9d9179; font-size: 12px; margin-top: 16px; }
</style>
</head>
<body>
<div class="card">
  <h1>注册账号</h1>
  <div class="sub">账号 3-20 位字母、数字或下划线；密码至少 4 位</div>
  <form id="form">
    <label>账号</label>
    <input id="user" autocomplete="username" maxlength="32" required>
    <label>密码</label>
    <input id="pass" type="password" autocomplete="new-password" maxlength="64" required>
    <label>确认密码</label>
    <input id="pass2" type="password" autocomplete="new-password" maxlength="64" required>
    <label>密保问题（可选，用于找回密码）</label>
    <input id="question" maxlength="40" placeholder="例如：我小学的名字">
    <label>密保答案</label>
    <input id="answer" maxlength="64" autocomplete="off" placeholder="答案不区分大小写">
    <div><button type="submit">注册</button></div>
  </form>
  <div class="msg" id="msg"></div>
  <div class="switch">已有账号？<a href="/login">去登录</a></div>
  <footer>— 本地部署 · 数据仅存于本站 —</footer>
</div>
<script>
(function () {
  var msg = document.getElementById("msg");
  document.getElementById("form").addEventListener("submit", function (e) {
    e.preventDefault();
    var user = document.getElementById("user").value;
    var pass = document.getElementById("pass").value;
    var pass2 = document.getElementById("pass2").value;
    var question = document.getElementById("question").value.trim();
    var answer = document.getElementById("answer").value.trim();
    if (pass !== pass2) { msg.textContent = "两次输入的密码不一致"; return; }
    if (question && !answer) { msg.textContent = "填了密保问题就要填答案"; return; }
    var body = "user=" + encodeURIComponent(user) + "&pass=" + encodeURIComponent(pass);
    if (question && answer) {
      body += "&question=" + encodeURIComponent(question) + "&answer=" + encodeURIComponent(answer);
    }
    fetch("/api/register", { method: "POST", body: body })
      .then(function (r) { return r.json().then(function (d) { return { ok: r.ok, data: d }; }); })
      .then(function (res) {
        if (!res.ok) { msg.textContent = res.data.error || "注册失败"; return; }
        location.href = "/login?registered=1";
      })
      .catch(function () { msg.textContent = "连接失败，请稍后再试"; });
  });
})();
</script>
</body>
</html>
)HTML";

const char kRecoverHtml[] = R"HTML(<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>任务手账 · 找回密码</title>
<style>
  :root { --paper:#fffdf4; --ink:#2b2a26; --soft:#6d6656; --red:#9e4232; --desk:#e8dcc4; }
  * { box-sizing: border-box; }
  body {
    margin: 0; min-height: 100vh; display: flex; align-items: center; justify-content: center;
    background: var(--desk); color: var(--ink);
    font: 16px/1.8 "KaiTi","STKaiti","楷体",Georgia,serif;
    background-image: repeating-linear-gradient(92deg, rgba(160,140,100,.05) 0 1px, transparent 1px 7px);
  }
  .card {
    width: min(390px, 92vw); background: var(--paper); border: 1px solid #e3d8bd;
    box-shadow: 0 18px 34px -22px rgba(90,74,40,.6); padding: 30px 30px 24px;
    border-radius: 10px;
  }
  h1 { margin: 0 0 4px; font-size: 26px; letter-spacing: .06em; transform: rotate(-.7deg); }
  .sub { color: var(--soft); font-size: 13px; margin-bottom: 18px; }
  label { display: block; font-size: 12px; letter-spacing: .16em; color: var(--soft);
          font-family: "Segoe UI", system-ui, sans-serif; margin-bottom: 2px; }
  input {
    width: 100%; font: inherit; color: var(--ink); background: transparent;
    border: 0; border-bottom: 1px solid rgba(205,193,165,.6); padding: 5px 2px; outline: none;
    margin-bottom: 14px;
  }
  input:focus { border-bottom: 1.5px solid var(--red); }
  button {
    font: inherit; font-size: 15px; letter-spacing: .12em; cursor: pointer;
    border-radius: 5px; padding: 9px 20px; border: 1px solid var(--red);
    background: var(--red); color: #fff6e6; transition: filter .16s;
  }
  button:hover { filter: brightness(1.06); }
  button.ghost { background: transparent; color: var(--red); }
  .msg { min-height: 20px; color: var(--red); font-size: 13px; margin-top: 10px; }
  .msg.ok { color: #3f6140; }
  .switch { font-size: 13.5px; color: var(--soft); margin-top: 10px; }
  .switch a { color: var(--red); }
  .qbox {
    background: rgba(255, 246, 214, .65); border: 1px dashed rgba(158,66,50,.35);
    border-radius: 6px; padding: 8px 12px; font-size: 14px; margin-bottom: 14px;
  }
  footer { text-align: center; color: #9d9179; font-size: 12px; margin-top: 16px; }
  .hidden { display: none; }
</style>
</head>
<body>
<div class="card">
  <h1>找回密码</h1>
  <div class="sub">用注册时设置的密保问题重设密码</div>

  <div id="step1">
    <form id="form1">
      <label>账号</label>
      <input id="user" autocomplete="username" maxlength="32" required>
      <div><button type="submit">下一步</button></div>
    </form>
    <div class="msg" id="msg1"></div>
  </div>

  <div id="step2" class="hidden">
    <div class="qbox" id="question"></div>
    <form id="form2">
      <label>密保答案</label>
      <input id="answer" autocomplete="off" maxlength="64" required>
      <label>新密码</label>
      <input id="pass" type="password" autocomplete="new-password" maxlength="64" required>
      <label>确认新密码</label>
      <input id="pass2" type="password" autocomplete="new-password" maxlength="64" required>
      <div><button type="submit">重设密码</button></div>
    </form>
    <div class="msg" id="msg2"></div>
  </div>

  <div class="switch">想起来了？<a href="/login">回登录页</a></div>
  <footer>— 本地部署 · 数据仅存于本站 —</footer>
</div>
<script>
(function () {
  var account = "";
  var msg1 = document.getElementById("msg1");
  var msg2 = document.getElementById("msg2");

  document.getElementById("form1").addEventListener("submit", function (e) {
    e.preventDefault();
    account = document.getElementById("user").value.trim();
    msg1.textContent = "";
    fetch("/api/recover/question?user=" + encodeURIComponent(account))
      .then(function (r) { return r.json(); })
      .then(function (data) {
        if (!data.question) {
          msg1.textContent = "该账号未设置密保，请联系管理员重置";
          return;
        }
        document.getElementById("question").textContent = "密保问题：" + data.question;
        document.getElementById("step1").classList.add("hidden");
        document.getElementById("step2").classList.remove("hidden");
      })
      .catch(function () { msg1.textContent = "连接失败，请稍后再试"; });
  });

  document.getElementById("form2").addEventListener("submit", function (e) {
    e.preventDefault();
    var answer = document.getElementById("answer").value;
    var pass = document.getElementById("pass").value;
    var pass2 = document.getElementById("pass2").value;
    if (pass !== pass2) { msg2.textContent = "两次输入的密码不一致"; return; }
    var body = "user=" + encodeURIComponent(account) +
               "&answer=" + encodeURIComponent(answer) +
               "&pass=" + encodeURIComponent(pass);
    fetch("/api/recover", { method: "POST", body: body })
      .then(function (r) { return r.json().then(function (d) { return { ok: r.ok, data: d }; }); })
      .then(function (res) {
        if (!res.ok) { msg2.textContent = res.data.error || "重设失败"; return; }
        msg2.className = "msg ok";
        msg2.textContent = "密码已重设，正在跳转登录…";
        setTimeout(function () { location.href = "/login"; }, 1200);
      })
      .catch(function () { msg2.textContent = "连接失败，请稍后再试"; });
  });
})();
</script>
</body>
</html>
)HTML";

} // namespace


int main(int argc, char* argv[]) {
    const std::string baseDir = dirOf(defaultDataPath(argc > 0 ? argv[0] : nullptr));
    const std::string localDataPath = baseDir + TJ_SEP + "tasks.txt";

    // 本机控制台专用：taskjournal --reset-password <账号>
    if (argc > 2 && std::string(argv[1]) == "--reset-password") {
        return resetPassword(baseDir, argv[2]);
    }

    int port = 8080;
    if (argc > 1) parseInt(argv[1], port);

    // 账号：<程序目录>/users.txt，每行 name\tsalt\thash；有账号即进入多用户模式
    std::map<std::string, std::pair<std::string, std::string>> users;
    {
        std::ifstream in(usersFilePath(baseDir));
        std::string line;
        while (std::getline(in, line)) {
            const std::size_t a = line.find('\t');
            const std::size_t b = a == std::string::npos ? std::string::npos : line.find('\t', a + 1);
            if (a == std::string::npos || b == std::string::npos) continue;
            users[line.substr(0, a)] = std::make_pair(line.substr(a + 1, b - a - 1), line.substr(b + 1));
        }
    }

    std::map<std::string, Session> sessions; // token -> {user, expires}
    {
        std::ifstream in(sessionsFilePath(baseDir));
        std::string line;
        while (std::getline(in, line)) {
            const std::size_t first = line.find('\t');
            if (first == std::string::npos) continue;
            const std::size_t second = line.find('\t', first + 1);
            Session session;
            session.user = line.substr(first + 1, second == std::string::npos
                                                     ? std::string::npos
                                                     : second - first - 1);
            if (second != std::string::npos) {
                try { session.expires = std::stoll(line.substr(second + 1)); } catch (...) { session.expires = 0; }
            }
            if (session.expires == 0) session.expires = nowSeconds() + kSessionTtl; // 旧格式：补一个期限
            if (session.expires > nowSeconds()) sessions[line.substr(0, first)] = session;
        }
    }
    // 启动时清掉过期会话并回写，避免文件只增不减
    {
        std::ofstream out(sessionsFilePath(baseDir));
        for (const auto& item : sessions) {
            out << item.first << "\t" << item.second.user << "\t" << item.second.expires << "\n";
        }
    }

    std::map<std::string, TaskManager> managers;
    std::map<std::string, std::vector<Task>> trashes;
    std::set<std::string> loadedUsers;
    const bool multiUser = !users.empty() || std::getenv("TJ_USERS") != nullptr;
    TaskManager localManager;
    std::vector<Task> localTrash;
    if (localManager.load(localDataPath)) {
        std::cout << "Loaded " << localManager.size() << " task(s) from " << localDataPath << "\n";
    }

    WSADATA wsa{};
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        std::cerr << "WSAStartup failed\n";
        return 1;
    }

    SOCKET server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server == INVALID_SOCKET) {
        std::cerr << "cannot create socket\n";
        WSACleanup();
        return 1;
    }

    BOOL reuse = TRUE;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&reuse), sizeof(reuse));

    const bool bindAll = std::getenv("TJ_BIND_ALL") != nullptr;
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(static_cast<unsigned short>(port));
    address.sin_addr.s_addr = htonl(bindAll ? INADDR_ANY : INADDR_LOOPBACK);

    if (bind(server, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == SOCKET_ERROR) {
        std::cerr << "cannot bind port " << port << " (already in use?)\n";
        closesocket(server);
        WSACleanup();
        return 1;
    }
    if (listen(server, 16) == SOCKET_ERROR) {
        std::cerr << "cannot listen\n";
        closesocket(server);
        WSACleanup();
        return 1;
    }

    const std::string url = (bindAll ? "http://0.0.0.0:" : "http://127.0.0.1:") + std::to_string(port) + "/";
    std::cout << "Task server: " << url << "\n"
              << "Accounts:    " << (users.empty() ? "off (single user)" : std::to_string(users.size()) + " user(s)") << "\n"
              << "Data dir:    " << baseDir << "\n"
              << "Close this window to stop.\n";
    std::cout.flush();

#ifdef _WIN32
    // 用默认浏览器打开页面；失败也不影响服务本身。
    ShellExecuteA(nullptr, "open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
#else
    // Linux 桌面环境下自动拉起浏览器；服务器（有 TJ_BIND_ALL）不打开
    if (!bindAll && (std::getenv("DISPLAY") != nullptr || std::getenv("WAYLAND_DISPLAY") != nullptr)) {
        const std::string cmd = "xdg-open '" + url + "' >/dev/null 2>&1 &";
        std::system(cmd.c_str());
    }
#endif

    std::mutex queueMutex;
    std::condition_variable queueCv;
    std::deque<SOCKET> pending;
    std::mutex mapsMutex;                                        // 保护 managers / trashes / loadedUsers
    std::mutex sessionsMutex;                                    // 保护 sessions / users
    std::map<std::string, std::shared_ptr<std::mutex>> userLocks; // 每个账号一把锁
    std::mutex userLocksMutex;

    // 取（或创建）某个账号的互斥锁；同一账号的请求会排队，不同账号并行
    auto lockForUser = [&](const std::string& key) -> std::shared_ptr<std::mutex> {
        std::lock_guard<std::mutex> guard(userLocksMutex);
        std::shared_ptr<std::mutex>& slot = userLocks[key];
        if (!slot) slot = std::make_shared<std::mutex>();
        return slot;
    };

    auto handleClient = [&](SOCKET client) {
        const std::string request = readRequestText(client);
        std::string method = "GET";
        std::string target = "/";
        if (!request.empty()) {
            std::istringstream line(request.substr(0, request.find("\r\n")));
            line >> method >> target;
        }

        std::string path = target;
        std::string rawQuery;
        const std::size_t question = target.find('?');
        if (question != std::string::npos) {
            path = target.substr(0, question);
            rawQuery = target.substr(question + 1);
        }
        const Query query = parseQuery(rawQuery);

        // ---- 登录状态与数据目录 ----
        std::string currentUser;
        {
            std::lock_guard<std::mutex> guard(sessionsMutex);
            if (multiUser) {
                const std::string cookies = headerValue(request, "Cookie:");
                const std::string token = cookieValue(cookies, "tj_session");
                if (!token.empty()) {
                    const std::map<std::string, Session>::const_iterator it = sessions.find(token);
                    if (it != sessions.end() && it->second.expires > nowSeconds()) {
                        currentUser = it->second.user;
                    }
                }
            }
        }
        const bool publicPath = (path == "/login" || path == "/register" || path == "/recover" ||
                                 path == "/api/login" || path == "/api/register" ||
                                 path == "/api/recover" || path == "/api/recover/question");
        if (multiUser && currentUser.empty() && !publicPath) {
            if (path.rfind("/api/", 0) == 0) {
                respond(client, 401, "Unauthorized", "application/json", errorJson("login required"));
            } else {
                respond(client, 200, "OK", "text/html", kLoginHtml);
            }
            shutdown(client, SD_SEND);
            closesocket(client);
            return;
        }

        // 每个账号一把锁：同一账号的请求串行，不同账号可以并行
        const std::string lockKey = (multiUser && !currentUser.empty())
                                        ? sanitizeUser(currentUser)
                                        : std::string("__local__");
        std::shared_ptr<std::mutex> userLock = lockForUser(lockKey);
        std::unique_lock<std::mutex> userGuard(*userLock);

        std::string dataPath;
        TaskManager* managerPtr = nullptr;
        std::vector<Task>* trashPtr = nullptr;
        if (users.empty() || currentUser.empty()) {
            dataPath = localDataPath;
            managerPtr = &localManager;
            trashPtr = &localTrash;
        } else {
            const std::string dir = userDataDir(baseDir, lockKey);
            ensureDir(dir);
            dataPath = dir + TJ_SEP + "tasks.txt";
            {
                std::lock_guard<std::mutex> guard(mapsMutex);
                if (loadedUsers.find(currentUser) == loadedUsers.end()) {
                    managers[currentUser].load(dataPath);
                    loadedUsers.insert(currentUser);
                }
                managerPtr = &managers[currentUser];
                trashPtr = &trashes[currentUser];
            }
        }
        TaskManager& manager = *managerPtr;
        std::vector<Task>& trash = *trashPtr;

        const bool isUpload = method == "POST" && path.rfind("/api/", 0) == 0;
        const bool secureCookie = headerValue(request, "X-Forwarded-Proto:") == "https" ||
                                  std::getenv("TJ_SECURE") != nullptr;

        // 登录 / 注册 / 找回：同一 IP 5 分钟内最多 12 次
        const bool limitedPath = (path == "/api/login" || path == "/api/register" ||
                                  path == "/api/recover");
        if (limitedPath && !gRateLimiter.allow(clientAddress(request) + path, 12, 300)) {
            respond(client, 429, "Too Many Requests", "application/json",
                    errorJson("尝试太频繁了，请 5 分钟后再试"));
            shutdown(client, SD_SEND);
            closesocket(client);
            return;
        }

        // 写操作只接受 POST；GET 一律 405，避免被预取/爬虫/跨站触发
        if (method == "GET") {
            static const char* kWritePaths[] = {
                "/api/add",       "/api/done",   "/api/remove",  "/api/update",  "/api/subadd",
                "/api/subtoggle", "/api/subremove", "/api/notes", "/api/detach", "/api/spent",
                "/api/sticker",   "/api/tagadd", "/api/tagremove", "/api/review", "/api/restore",
                "/api/undo",      "/api/clear-done", "/api/decor/update", "/api/decor/remove",
                "/api/logout",    "/api/account/delete"};
            for (const char* writePath : kWritePaths) {
                if (path == writePath) {
                    respond(client, 405, "Method Not Allowed", "application/json",
                            errorJson("use POST"));
                    shutdown(client, SD_SEND);
                    closesocket(client);
                    return;
                }
            }
        }

        // 写操作必须是 POST，并校验 CSRF（双提交 Cookie）
        if (multiUser && method == "POST" && path.rfind("/api/", 0) == 0 &&
            path != "/api/login" && path != "/api/register" && path != "/api/recover") {
            const std::string cookieCsrf = cookieValue(headerValue(request, "Cookie:"), "tj_csrf");
            const std::string headerCsrf = headerValue(request, "X-CSRF:");
            if (cookieCsrf.empty() || cookieCsrf != headerCsrf) {
                respond(client, 403, "Forbidden", "application/json", errorJson("csrf blocked"));
                shutdown(client, SD_SEND);
                closesocket(client);
                return;
            }
        }

        if (path == "/login") {
            respond(client, 200, "OK", "text/html", kLoginHtml);
        } else if (path == "/register") {
            respond(client, 200, "OK", "text/html", kRegisterHtml);
        } else if (path == "/api/register" || path == "/api/login") {
            std::lock_guard<std::mutex> authGuard(sessionsMutex);
            const std::string body = readBody(client, request, contentLengthOf(request));
            const Query form = parseQuery(body);
            const std::string name = trim(queryValue(form, "user"));
            const std::string pass = queryValue(form, "pass");
            const std::string key = name;

            if (!validAccountName(key)) {
                respond(client, 400, "Bad Request", "application/json",
                        errorJson("账号需为 3-20 位字母、数字或下划线"));
            } else if (pass.size() < 4) {
                respond(client, 400, "Bad Request", "application/json", errorJson("密码至少 4 位"));
            } else if (path == "/api/register") {
                if (users.find(key) != users.end()) {
                    respond(client, 409, "Conflict", "application/json", errorJson("账号已存在"));
                } else {
                    const std::string salt = randomToken().substr(0, 16);
                    const std::string hash = stretchHash(salt, pass);
                    users[key] = std::make_pair(salt, hash);
                    std::ofstream out(usersFilePath(baseDir), std::ios::app);
                    out << key << "\t" << salt << "\t" << hash << "\n";
                    out.close();

                    // 可选：同时保存密保问题，用于找回密码
                    const std::string question = trim(queryValue(form, "question"));
                    const std::string answer = normalizeAnswer(queryValue(form, "answer"));
                    if (!question.empty() && !answer.empty()) {
                        std::map<std::string, Recovery> items = loadRecovery(baseDir);
                        Recovery item;
                        item.salt = randomToken().substr(0, 16);
                        item.hash = stretchHash(item.salt, answer);
                        item.question = question;
                        items[key] = item;
                        saveRecovery(baseDir, items);
                    }

                    // 注册不自动登录，引导用户回登录页
                    respond(client, 200, "OK", "application/json", "{\"ok\":true}");
                }
            } else {
                const std::map<std::string, std::pair<std::string, std::string>>::const_iterator it =
                    users.find(key);
                if (it == users.end() || !verifyPassword(it->second.first, pass, it->second.second)) {
                    respond(client, 401, "Unauthorized", "application/json", errorJson("账号或密码不对"));
                } else {
                    // 老格式哈希顺手升级成多轮拉伸
                    if (passwordNeedsUpgrade(it->second.second)) {
                        users[key] = std::make_pair(it->second.first, stretchHash(it->second.first, pass));
                        saveUsersFile(baseDir, users);
                    }
                    const std::string token = randomToken();
                    const std::int64_t expires = nowSeconds() + kSessionTtl;
                    sessions[token] = Session{key, expires};
                    std::ofstream sout(sessionsFilePath(baseDir), std::ios::app);
                    sout << token << "\t" << key << "\t" << expires << "\n";
                    respond(client, 200, "OK", "application/json", "{\"ok\":true}",
                            sessionCookie(token, secureCookie, 2592000) +
                                csrfCookie(randomToken(), secureCookie, 2592000));
                }
            }
        } else if (path == "/api/logout") {
            std::lock_guard<std::mutex> authGuard(sessionsMutex);
            const std::string token = cookieValue(headerValue(request, "Cookie:"), "tj_session");
            sessions.erase(token);
            std::ofstream out(sessionsFilePath(baseDir));
            for (const auto& item : sessions) {
                out << item.first << "\t" << item.second.user << "\t" << item.second.expires << "\n";
            }
            respond(client, 200, "OK", "application/json", "{\"ok\":true}",
                    sessionCookie("", secureCookie, 0));
        } else if (path == "/recover") {
            respond(client, 200, "OK", "text/html", kRecoverHtml);
        } else if (path == "/api/recover/question") {
            std::lock_guard<std::mutex> authGuard(sessionsMutex);
            const std::string key = trim(queryValue(query, "user"));
            const std::map<std::string, Recovery> items = loadRecovery(baseDir);
            const std::map<std::string, Recovery>::const_iterator it = items.find(key);
            if (it == items.end()) {
                respond(client, 200, "OK", "application/json", "{\"question\":\"\"}");
            } else {
                respond(client, 200, "OK", "application/json",
                        "{\"question\":\"" + jsonEscape(it->second.question) + "\"}");
            }
        } else if (path == "/api/recover") {
            std::lock_guard<std::mutex> authGuard(sessionsMutex);
            const std::string body = readBody(client, request, contentLengthOf(request));
            const Query form = parseQuery(body);
            const std::string key = trim(queryValue(form, "user"));
            const std::string answer = normalizeAnswer(queryValue(form, "answer"));
            const std::string pass = queryValue(form, "pass");

            std::map<std::string, Recovery> items = loadRecovery(baseDir);
            const std::map<std::string, Recovery>::const_iterator it = items.find(key);
            if (!validAccountName(key)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("账号格式不对"));
            } else if (users.find(key) == users.end()) {
                respond(client, 400, "Bad Request", "application/json", errorJson("账号不存在"));
            } else if (it == items.end()) {
                respond(client, 400, "Bad Request", "application/json",
                        errorJson("该账号没有设置密保问题，请找管理员重置"));
            } else if (!verifyPassword(it->second.salt, answer, it->second.hash)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("密保答案不对"));
            } else if (pass.size() < 4) {
                respond(client, 400, "Bad Request", "application/json", errorJson("新密码至少 4 位"));
            } else {
                const std::string salt = randomToken().substr(0, 16);
                const std::string hash = stretchHash(salt, pass);
                users[key] = std::make_pair(salt, hash);

                std::vector<std::string> lines;
                {
                    std::ifstream in(usersFilePath(baseDir));
                    std::string line;
                    while (std::getline(in, line)) {
                        const std::size_t tab = line.find('\t');
                        if (tab != std::string::npos && line.substr(0, tab) == key) continue;
                        if (!line.empty()) lines.push_back(line);
                    }
                }
                lines.push_back(key + "\t" + salt + "\t" + hash);
                std::ofstream out(usersFilePath(baseDir));
                for (const std::string& line : lines) out << line << "\n";

                // 该账号所有旧会话失效
                for (std::map<std::string, Session>::iterator s = sessions.begin(); s != sessions.end();) {
                    if (s->second.user == key) s = sessions.erase(s);
                    else ++s;
                }
                std::ofstream sout(sessionsFilePath(baseDir));
                for (const auto& item : sessions) {
                    sout << item.first << "\t" << item.second.user << "\t" << item.second.expires << "\n";
                }

                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (path == "/api/recovery") {
            std::lock_guard<std::mutex> authGuard(sessionsMutex);
            const std::string body = readBody(client, request, contentLengthOf(request));
            const Query form = parseQuery(body);
            const std::string question = trim(queryValue(form, "question"));
            const std::string answer = normalizeAnswer(queryValue(form, "answer"));
            if (currentUser.empty()) {
                respond(client, 401, "Unauthorized", "application/json", errorJson("login required"));
            } else if (question.size() < 2 || answer.size() < 1) {
                respond(client, 400, "Bad Request", "application/json",
                        errorJson("请填写密保问题和答案"));
            } else {
                std::map<std::string, Recovery> items = loadRecovery(baseDir);
                Recovery item;
                item.salt = randomToken().substr(0, 16);
                item.hash = stretchHash(item.salt, answer);
                item.question = question;
                items[currentUser] = item;
                saveRecovery(baseDir, items);
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (method != "GET" && !isUpload) {
            respond(client, 405, "Method Not Allowed", "application/json",
                    errorJson("only GET is supported"));
        } else if (path == "/" || path == "/index.html") {
            std::string page = kIndexHtml;
            if (multiUser) {
                // 注入标记（放在 <head> 里，确保页面脚本执行前就已存在）
                const std::size_t at = page.find("<head>");
                if (at != std::string::npos) {
                    page.insert(at + 6, "<script>window.TJ_MULTI=true;</script>");
                }
            }
            respond(client, 200, "OK", "text/html", page);
        } else if (path == "/api/tasks") {
            const std::string sortKey = toLower(queryValue(query, "sort", "id"));
            SortMode mode = SortMode::Id;
            if (sortKey == "priority") mode = SortMode::Priority;
            else if (sortKey == "date") mode = SortMode::DueDate;

            std::vector<Task> tasks = manager.sorted(mode);
            const std::string keyword = toLower(queryValue(query, "q"));
            if (!keyword.empty()) {
                tasks.erase(std::remove_if(tasks.begin(), tasks.end(), [&](const Task& task) {
                    return toLower(task.title).find(keyword) == std::string::npos;
                }), tasks.end());
            }
            respond(client, 200, "OK", "application/json", tasksToJson(tasks));
        } else if (path == "/api/import") {
            // 批量导入：每行一条，字段用制表符或 | 分隔：标题、优先级、截止、目标、标签
            const std::string body = readBody(client, request, contentLengthOf(request));

            // 先看是不是自己导出的 JSON 备份
            if (!body.empty() && body[0] == '{' && body.find("\"tasks\"") != std::string::npos) {
                int addedJson = 0;
                int skippedJson = 0;
                std::ostringstream jsonIds;
                for (const std::string& obj : jsonSplitObjects(body)) {
                    const std::string title = trim(jsonGetString(obj, "title"));
                    if (title.empty()) { ++skippedJson; continue; }
                    long priority = jsonGetInt(obj, "priority", 2);
                    if (priority < 1 || priority > 3) priority = 2;
                    std::string due = jsonGetString(obj, "due");
                    std::string target = jsonGetString(obj, "target");
                    if (!due.empty() && !isValidDate(due)) due.clear();
                    if (!target.empty() && !isValidDate(target)) target.clear();
                    if (!datesConsistent(due, target)) target.clear();
                    const std::string repeat = jsonGetString(obj, "repeat");
                    if (!manager.add(title, static_cast<Priority>(priority), due, target, repeat)) {
                        ++skippedJson;
                        continue;
                    }
                    const std::vector<Task> all = manager.sorted(SortMode::Id);
                    const int newId = all.empty() ? 0 : all.back().id;
                    if (jsonIds.tellp() > 0) jsonIds << ',';
                    jsonIds << newId;

                    const std::string notes = jsonGetString(obj, "notes");
                    if (!notes.empty()) manager.setNotes(newId, notes);
                    const std::size_t tagsAt = obj.find("\"tags\":");
                    if (tagsAt != std::string::npos) {
                        const std::size_t open = obj.find('[', tagsAt);
                        const std::size_t close = open == std::string::npos
                                                      ? std::string::npos
                                                      : obj.find(']', open);
                        if (open != std::string::npos && close != std::string::npos) {
                            for (const std::string& tag : jsonGetArray(obj.substr(open, close - open + 1))) {
                                if (!tag.empty()) manager.addTag(newId, tag);
                            }
                        }
                    }
                    ++addedJson;
                }
                saveTasksLocked(manager, dataPath);
                respond(client, 200, "OK", "application/json",
                        "{\"ok\":true,\"added\":" + std::to_string(addedJson) +
                            ",\"skipped\":" + std::to_string(skippedJson) +
                            ",\"ids\":[" + jsonIds.str() + "]}");
                shutdown(client, SD_SEND);
                closesocket(client);
                return;
            }

            std::istringstream lines(body);
            std::string line;
            int added = 0;
            int skipped = 0;
            std::ostringstream ids;

            while (std::getline(lines, line)) {
                if (!line.empty() && line.back() == '\r') line.pop_back();
                std::string text = trim(line);
                if (text.empty() || text[0] == '#') continue;

                // 兼容 Markdown 待办： "- [ ] 标题" / "- [x] 标题"
                if (text.rfind("- [", 0) == 0 && text.size() > 5 && text[4] == ']') {
                    bool doneMark = text[3] == 'x' || text[3] == 'X';
                    text = trim(text.substr(5));
                    if (doneMark) { /* 保持未完成，导入后再手动勾选 */ }
                }

                std::vector<std::string> fields;
                char separator = text.find('\t') != std::string::npos ? '\t' : '|';
                std::size_t start = 0;
                while (true) {
                    const std::size_t at = text.find(separator, start);
                    if (at == std::string::npos) { fields.push_back(text.substr(start)); break; }
                    fields.push_back(text.substr(start, at - start));
                    start = at + 1;
                }

                const std::string title = trim(fields[0]);
                if (title.empty()) { ++skipped; continue; }

                Priority priority = Priority::Medium;
                if (fields.size() > 1 && !trim(fields[1]).empty()) {
                    priorityFromValue(trim(fields[1]), priority);
                }
                const std::string due = fields.size() > 2 ? trim(fields[2]) : "";
                const std::string target = fields.size() > 3 ? trim(fields[3]) : "";
                const std::string tags = fields.size() > 4 ? trim(fields[4]) : "";

                const bool datesOk = (due.empty() || isValidDate(due)) &&
                                     (target.empty() || isValidDate(target)) &&
                                     datesConsistent(due, target);
                if (!datesOk) { ++skipped; continue; }

                if (!manager.add(title, priority, due, target, "")) { ++skipped; continue; }

                const std::vector<Task> all = manager.sorted(SortMode::Id);
                const int newId = all.empty() ? 0 : all.back().id;
                if (ids.tellp() > 0) ids << ',';
                ids << newId;

                std::string token;
                for (char c : tags) {
                    if (c == ',' || c == ' ' || c == '\t') {
                        if (!token.empty()) manager.addTag(newId, token);
                        token.clear();
                    } else if (static_cast<unsigned char>(c) >= 0x20) {
                        token.push_back(c);
                    }
                }
                if (!token.empty()) manager.addTag(newId, token);
                ++added;
            }

            saveTasksLocked(manager, dataPath);
            respond(client, 200, "OK", "application/json",
                    "{\"ok\":true,\"added\":" + std::to_string(added) +
                    ",\"skipped\":" + std::to_string(skipped) +
                    ",\"ids\":[" + ids.str() + "]}");
        } else if (path == "/api/help") {
            std::ostringstream out;
            out << "{\"name\":\"Task Journal\",\"port\":" << port << ",\"endpoints\":["
                << "\"GET /api/tasks?sort=id|priority|date&q=关键词\","
                << "\"GET /api/add?title=&priority=1-3&due=YYYY-MM-DD&target=YYYY-MM-DD&repeat=daily|weekly|monthly&tags=工作 生活\","
                << "\"POST /api/import  (正文每行一条：标题[\\t优先级][\\t截止][\\t目标][\\t标签]，也接受 - [ ] 标题)\","
                << "\"GET /api/done?id=\",\"GET /api/remove?id=\",\"GET /api/update?id=&priority=&due=&target=\","
                << "\"GET /api/subadd?id=&title=\",\"GET /api/subtoggle?id=&index=\",\"GET /api/subremove?id=&index=\","
                << "\"GET /api/notes?id=&notes=\",\"POST /api/attach?id=&name=\",\"GET /api/attach?name=\",\"GET /api/detach?id=&name=\","
                << "\"GET /api/tags 用 /api/tasks 的 tags 字段\",\"GET /api/stats\",\"GET /api/reviews\",\"GET /api/review?date=&mood=&text=\","
                << "\"GET /api/trash\",\"GET /api/restore?index=\",\"GET /api/clear-done\",\"GET /api/undo\",\"GET /api/export.md\","
                << "\"GET /api/decor\",\"POST /api/decor?name=\",\"GET /api/decor/update?name=&x=&y=&scale=&rot=\",\"GET /api/decor/remove?name=\","
                << "\"GET /api/sticker?id=&sticker=\",\"GET /api/spent?id=&seconds=\""
                << "]}";
            respond(client, 200, "OK", "application/json", out.str());
        } else if (path == "/api/add") {
            const std::string title = queryValue(query, "title");
            const std::string due = queryValue(query, "due");
            std::string target = queryValue(query, "target");
            if (target == "-") target.clear();
            const std::string repeat = queryValue(query, "repeat");
            Priority priority = Priority::Medium;
            priorityFromValue(queryValue(query, "priority", "2"), priority);

            if (title.empty() || title.find_first_not_of(" \t") == std::string::npos) {
                respond(client, 400, "Bad Request", "application/json", errorJson("title is empty"));
            } else if (!target.empty() && !isValidDate(target)) {
                respond(client, 400, "Bad Request", "application/json",
                        errorJson("invalid target date, expected YYYY-MM-DD"));
            } else if (!datesConsistent(due, target)) {
                respond(client, 400, "Bad Request", "application/json",
                        errorJson("target completion date must not be later than the due date"));
            } else if (!manager.add(title, priority, due, target, repeat)) {
                respond(client, 400, "Bad Request", "application/json",
                        errorJson("invalid date or repeat rule"));
            } else {
                const std::vector<Task> all = manager.sorted(SortMode::Id);
                const int newId = all.empty() ? 0 : all.back().id;

                // 可选：创建时带标签，空格或逗号分隔
                std::string token;
                const std::string tagsText = queryValue(query, "tags");
                for (char c : tagsText) {
                    if (c == ' ' || c == ',' || c == '\t') {
                        if (!token.empty()) manager.addTag(newId, token);
                        token.clear();
                    } else {
                        token.push_back(c);
                    }
                }
                if (!token.empty()) manager.addTag(newId, token);

                saveTasksLocked(manager, dataPath);
                respond(client, 200, "OK", "application/json",
                        "{\"ok\":true,\"id\":" + std::to_string(newId) + "}");
            }
        } else if (path == "/api/stats") {
            std::vector<std::pair<std::string, int>> days;
            for (int i = 83; i >= 0; --i) days.emplace_back(localDateString(-i), 0);

            std::size_t totalDone = 0;
            std::size_t total = 0;
            long long focusSeconds = 0;
            for (const Task& task : manager.sorted(SortMode::Id)) {
                ++total;
                focusSeconds += task.spent;
                if (task.doneAt.empty()) continue;
                ++totalDone;
                for (auto& day : days) {
                    if (day.first == task.doneAt) { ++day.second; break; }
                }
            }

            std::ostringstream out;
            out << "{\"today\":\"" << localDateString() << "\",\"done\":" << totalDone
                << ",\"total\":" << total << ",\"focus\":" << (focusSeconds / 60) << ",\"days\":[";
            for (std::size_t i = 0; i < days.size(); ++i) {
                if (i) out << ',';
                out << "{\"date\":\"" << days[i].first << "\",\"count\":" << days[i].second << "}";
            }
            out << "]}";
            respond(client, 200, "OK", "application/json", out.str());
        } else if (path == "/api/reviews") {
            std::vector<Review> items = loadReviews(reviewsPath(dataPath));
            std::sort(items.begin(), items.end(),
                      [](const Review& a, const Review& b) { return a.date < b.date; });
            std::reverse(items.begin(), items.end());

            std::ostringstream out;
            out << "{\"count\":" << items.size() << ",\"items\":[";
            for (std::size_t i = 0; i < items.size(); ++i) {
                if (i) out << ',';
                out << "{\"date\":\"" << jsonEscape(items[i].date) << "\""
                    << ",\"mood\":\"" << jsonEscape(items[i].mood) << "\""
                    << ",\"text\":\"" << jsonEscape(items[i].text) << "\"}";
            }
            out << "]}";
            respond(client, 200, "OK", "application/json", out.str());
        } else if (path == "/api/review") {
            const std::string date = queryValue(query, "date", localDateString());
            const std::string mood = queryValue(query, "mood");
            const std::string text = queryValue(query, "text");

            std::vector<Review> items = loadReviews(reviewsPath(dataPath));
            bool found = false;
            for (Review& item : items) {
                if (item.date == date) {
                    item.mood = mood;
                    item.text = text;
                    found = true;
                }
            }
            if (!found && (!text.empty() || !mood.empty())) {
                items.push_back(Review{date, mood, text});
            }
            items.erase(std::remove_if(items.begin(), items.end(),
                                       [](const Review& item) {
                                           return item.text.empty() && item.mood.empty();
                                       }),
                        items.end());
            std::sort(items.begin(), items.end(),
                      [](const Review& a, const Review& b) { return a.date < b.date; });

            if (!saveReviews(reviewsPath(dataPath), items)) {
                respond(client, 500, "Internal Server Error", "application/json",
                        errorJson("cannot write reviews"));
            } else {
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (path == "/api/trash") {
            std::ostringstream out;
            out << "{\"count\":" << trash.size() << ",\"items\":[";
            for (std::size_t i = 0; i < trash.size(); ++i) {
                const Task& item = trash[trash.size() - 1 - i]; // 最近删除的排前面
                if (i) out << ',';
                out << "{\"title\":\"" << jsonEscape(item.title) << "\""
                    << ",\"priority\":" << static_cast<int>(item.priority)
                    << ",\"due\":\"" << jsonEscape(item.due) << "\"}";
            }
            out << "]}";
            respond(client, 200, "OK", "application/json", out.str());
        } else if (path == "/api/restore") {
            int index = 0;
            if (!parseInt(queryValue(query, "index"), index) || index < 0 ||
                static_cast<std::size_t>(index) >= trash.size()) {
                respond(client, 400, "Bad Request", "application/json", errorJson("invalid index"));
            } else {
                const std::size_t at = trash.size() - 1 - static_cast<std::size_t>(index);
                const Task task = trash[at];
                trash.erase(trash.begin() + static_cast<std::ptrdiff_t>(at));
                manager.restore(task);
                saveTasksLocked(manager, dataPath);
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (path == "/api/clear-done") {
            const std::size_t removed = manager.removeDone();
            saveTasksLocked(manager, dataPath);
            respond(client, 200, "OK", "application/json",
                    "{\"ok\":true,\"removed\":" + std::to_string(removed) + "}");
        } else if (path == "/api/undo") {
            if (trash.empty()) {
                respond(client, 400, "Bad Request", "application/json", errorJson("nothing to undo"));
            } else {
                const Task task = trash.back();
                trash.pop_back();
                manager.restore(task);
                saveTasksLocked(manager, dataPath);
                respond(client, 200, "OK", "application/json",
                        "{\"ok\":true,\"id\":" + std::to_string(task.id) + "}");
            }
        } else if (path == "/api/export.json") {
            std::ostringstream out;
            out << "{\"app\":\"taskjournal\",\"version\":1,\"tasks\":[";
            bool first = true;
            for (const Task& task : manager.sorted(SortMode::Id)) {
                if (!first) out << ",";
                first = false;
                out << "{\"title\":\"" << jsonEscape(task.title) << "\""
                    << ",\"priority\":" << static_cast<int>(task.priority)
                    << ",\"due\":\"" << jsonEscape(task.due) << "\""
                    << ",\"target\":\"" << jsonEscape(task.target) << "\""
                    << ",\"repeat\":\"" << jsonEscape(task.repeat) << "\""
                    << ",\"notes\":\"" << jsonEscape(task.notes) << "\""
                    << ",\"done\":" << (task.done ? "true" : "false")
                    << ",\"tags\":[";
                for (std::size_t i = 0; i < task.tags.size(); ++i) {
                    if (i) out << ",";
                    out << "\"" << jsonEscape(task.tags[i]) << "\"";
                }
                out << "],\"subs\":[";
                for (std::size_t i = 0; i < task.subs.size(); ++i) {
                    if (i) out << ",";
                    out << "{\"title\":\"" << jsonEscape(task.subs[i].title) << "\",\"done\":"
                        << (task.subs[i].done ? "true" : "false") << "}";
                }
                out << "]}";
            }
            out << "]}";
            respond(client, 200, "OK", "application/json", out.str(),
                    "Content-Disposition: attachment; filename=\"taskjournal-backup.json\"\r\n");
        } else if (path == "/api/backup.txt") {
            std::string history;
            if (!readFileBytes(dirOf(dataPath) + TJ_SEP + "backups.txt", history)) history = "";
            if (history.empty()) {
                respond(client, 200, "OK", "text/plain; charset=utf-8", "（还没有每日快照）",
                        "Content-Disposition: attachment; filename=\"backups.txt\"\r\n");
            } else {
                respond(client, 200, "OK", "text/plain; charset=utf-8", history,
                        "Content-Disposition: attachment; filename=\"backups.txt\"\r\n");
            }
        } else if (path == "/api/account/delete") {
            std::lock_guard<std::mutex> authGuard(sessionsMutex);
            const std::string body = readBody(client, request, contentLengthOf(request));
            const Query form = parseQuery(body);
            const std::string pass = queryValue(form, "pass");
            const std::map<std::string, std::pair<std::string, std::string>>::const_iterator it =
                users.find(currentUser);

            if (currentUser.empty()) {
                respond(client, 401, "Unauthorized", "application/json", errorJson("login required"));
            } else if (it == users.end() || !verifyPassword(it->second.first, pass, it->second.second)) {
                respond(client, 403, "Forbidden", "application/json", errorJson("密码不对"));
            } else {
                const std::string name = currentUser;
                const std::string dir = userDataDir(baseDir, sanitizeUser(name));
                // 目录里还有附件/装饰，直接交给系统命令递归删除
                std::string cmd;
#ifdef _WIN32
                cmd = "rmdir /s /q \"" + dir + "\"";
#else
                cmd = "rm -rf '" + dir + "'";
#endif
                std::system(cmd.c_str());

                // 内存与文件里都抹掉这个账号
                {
                    std::lock_guard<std::mutex> guard(mapsMutex);
                    managers.erase(name);
                    trashes.erase(name);
                    loadedUsers.erase(name);
                }
                users.erase(name);
                saveUsersFile(baseDir, users);

                std::map<std::string, Recovery> items = loadRecovery(baseDir);
                items.erase(name);
                saveRecovery(baseDir, items);

                for (std::map<std::string, Session>::iterator s = sessions.begin(); s != sessions.end();) {
                    if (s->second.user == name) s = sessions.erase(s);
                    else ++s;
                }
                std::ofstream sout(sessionsFilePath(baseDir));
                for (const auto& item : sessions) {
                    sout << item.first << "\t" << item.second.user << "\t" << item.second.expires << "\n";
                }

                respond(client, 200, "OK", "application/json", "{\"ok\":true}",
                        sessionCookie("", secureCookie, 0) + csrfCookie("", secureCookie, 0));
            }
        } else if (path == "/api/export.md") {
            std::ostringstream md;
            md << "# 任务手账\n\n";
            const std::vector<Task> all = manager.sorted(SortMode::Id);
            const char* groups[2][2] = {{"## 未完成\n", "## 已完成\n"}, {"- [ ] ", "- [x] "}};
            for (int done = 0; done < 2; ++done) {
                bool header = false;
                for (const Task& task : all) {
                    if ((done == 1) != task.done) continue;
                    if (!header) { md << groups[0][done]; header = true; }
                    md << groups[1][done] << task.title;
                    md << "　`" << priorityText(task.priority) << "`";
                    if (!task.target.empty()) md << "　🎯 " << task.target;
                    if (!task.due.empty()) md << "　⏳ " << task.due;
                    md << "\n";
                }
                if (header) md << "\n";
            }
            respond(client, 200, "OK", "text/markdown", md.str(),
                    "Content-Disposition: attachment; filename=tasks.md\r\n");
        } else if (path == "/api/detach") {
            int id = 0;
            if (!parseInt(queryValue(query, "id"), id)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("invalid id"));
            } else if (!manager.contains(id)) {
                respond(client, 404, "Not Found", "application/json", errorJson("task not found"));
            } else if (!manager.removeFile(id, queryValue(query, "name"))) {
                respond(client, 404, "Not Found", "application/json", errorJson("no such attachment"));
            } else {
                saveTasksLocked(manager, dataPath);
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (path == "/api/tagadd" || path == "/api/tagremove") {
            int id = 0;
            const std::string tag = queryValue(query, "tag");
            if (!parseInt(queryValue(query, "id"), id)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("invalid id"));
            } else if (!manager.contains(id)) {
                respond(client, 404, "Not Found", "application/json", errorJson("task not found"));
            } else if (tag.empty()) {
                respond(client, 400, "Bad Request", "application/json", errorJson("empty tag"));
            } else {
                const bool ok = path == "/api/tagadd" ? manager.addTag(id, tag)
                                                      : manager.removeTag(id, tag);
                saveTasksLocked(manager, dataPath);
                respond(client, ok ? 200 : 400, ok ? "OK" : "Bad Request", "application/json",
                        ok ? "{\"ok\":true}" : errorJson("tag unchanged"));
            }
        } else if (path == "/api/spent") {
            int id = 0;
            int seconds = 0;
            if (!parseInt(queryValue(query, "id"), id) ||
                !parseInt(queryValue(query, "seconds"), seconds) || seconds <= 0) {
                respond(client, 400, "Bad Request", "application/json", errorJson("invalid id or seconds"));
            } else if (!manager.contains(id)) {
                respond(client, 404, "Not Found", "application/json", errorJson("task not found"));
            } else {
                manager.addSpent(id, seconds);
                saveTasksLocked(manager, dataPath);
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (path == "/api/sticker") {
            int id = 0;
            if (!parseInt(queryValue(query, "id"), id)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("invalid id"));
            } else if (!manager.contains(id)) {
                respond(client, 404, "Not Found", "application/json", errorJson("task not found"));
            } else {
                manager.setSticker(id, queryValue(query, "sticker"));
                saveTasksLocked(manager, dataPath);
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (path == "/api/notes") {            int id = 0;
            if (!parseInt(queryValue(query, "id"), id)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("invalid id"));
            } else if (!manager.contains(id)) {
                respond(client, 404, "Not Found", "application/json", errorJson("task not found"));
            } else {
                manager.setNotes(id, queryValue(query, "notes"));
                saveTasksLocked(manager, dataPath);
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (path == "/api/audio") {
            const std::map<std::string, std::string> items = loadAudioList(dataPath);
            if (method == "POST") {
                const std::string kind = queryValue(query, "kind");
                const std::string rawName = queryValue(query, "name", "audio.mp3");
                const bool kindOk = (kind == "click" || kind == "bgm" || kind == "amb_rain" ||
                                     kind == "amb_fire" || kind == "amb_cafe" || kind == "amb_white");
                if (!kindOk) {
                    respond(client, 400, "Bad Request", "application/json",
                            errorJson("kind must be click, bgm or amb_*"));
                } else {
                    const std::string body = readBody(client, request, contentLengthOf(request));
                    if (body.empty()) {
                        respond(client, 400, "Bad Request", "application/json", errorJson("empty audio"));
                    } else {
                        ensureDir(audioDir(dataPath));
                        const std::size_t dot = rawName.find_last_of('.');
                        std::string ext = dot == std::string::npos ? ".mp3" : rawName.substr(dot);
                        for (char& c : ext) {
                            if (!std::isalnum(static_cast<unsigned char>(c)) && c != '.') c = '_';
                        }
                        const std::string stored = kind + ext;
                        if (!writeFileBytes(audioDir(dataPath) + TJ_SEP + stored, body)) {
                            respond(client, 500, "Internal Server Error", "application/json",
                                    errorJson("cannot write audio"));
                        } else {
                            std::map<std::string, std::string> updated = items;
                            updated[kind] = stored;
                            saveAudioList(dataPath, updated);
                            respond(client, 200, "OK", "application/json", "{\"ok\":true}");
                        }
                    }
                }
            } else {
                std::ostringstream out;
                out << "{";
                bool first = true;
                for (const auto& item : items) {
                    if (!first) out << ",";
                    first = false;
                    out << "\"" << item.first << "\":\"" << jsonEscape(item.second) << "\"";
                }
                out << "}";
                respond(client, 200, "OK", "application/json", out.str());
            }
        } else if (path.rfind("/sounds/", 0) == 0) {
            const std::string safe = sanitizeName(path.substr(8));
            std::string data;
#ifdef _WIN32
            // Windows 版本把音效嵌进 exe，单文件即可带走
            const std::map<std::string, std::wstring> embedded = {
                {"pencil.mp3", L"SND_PENCIL"},
                {"pen-click.mp3", L"SND_PEN"},
                {"hole-punch.mp3", L"SND_PUNCH"},
                {"wooden-click.mp3", L"SND_WOOD"},
                {"underline.mp3", L"SND_UNDERLINE"},
                {"page-flip.mp3", L"SND_PAGE"}};
            const std::map<std::string, std::wstring>::const_iterator foundName = embedded.find(safe);
            if (foundName != embedded.end()) {
                HRSRC info = FindResourceW(nullptr, foundName->second.c_str(), MAKEINTRESOURCEW(10));
                if (info != nullptr) {
                    HGLOBAL handle = LoadResource(nullptr, info);
                    const DWORD size = SizeofResource(nullptr, info);
                    if (handle != nullptr && size > 0) {
                        const char* bytes = static_cast<const char*>(LockResource(handle));
                        data.assign(bytes, static_cast<std::size_t>(size));
                    }
                }
            }
#endif
            if (data.empty()) {
                readFileBytes(baseDir + TJ_SEP + "sounds" + TJ_SEP + safe, data);
            }
            if (data.empty()) {
                respond(client, 404, "Not Found", "application/json", errorJson("no such sound"));
            } else {
                respond(client, 200, "OK", mimeOf(safe), data,
                        "Cache-Control: max-age=86400\r\nAccept-Ranges: none\r\n");
            }
        } else if (path == "/audio") {
            const std::string kind = queryValue(query, "kind");
            const std::map<std::string, std::string> items = loadAudioList(dataPath);
            const std::map<std::string, std::string>::const_iterator it = items.find(kind);
            if (it == items.end()) {
                respond(client, 404, "Not Found", "application/json", errorJson("no audio"));
            } else {
                std::string data;
                if (!readFileBytes(audioDir(dataPath) + TJ_SEP + it->second, data)) {
                    respond(client, 404, "Not Found", "application/json", errorJson("no audio"));
                } else {
                    respond(client, 200, "OK", mimeOf(it->second), data,
                            "Accept-Ranges: none\r\n");
                }
            }
        } else if (path == "/api/decor") {
            if (method == "POST") {
                const std::string body = readBody(client, request, contentLengthOf(request));
                if (body.empty()) {
                    respond(client, 400, "Bad Request", "application/json", errorJson("empty image"));
                } else {
                    const std::string dir = decorDir(dataPath);
                    ensureDir(dir);
                    const std::string base = "decor-" + std::to_string(static_cast<long long>(std::time(nullptr))) +
                                             "-" + sanitizeName(queryValue(query, "name", "image.png"));
                    std::string stored = base;
                    {
                        std::string probe;
                        for (int n = 2; readFileBytes(dir + TJ_SEP + stored, probe); ++n) {
                            const std::size_t dot = base.find_last_of('.');
                            stored = dot == std::string::npos
                                         ? base + "-" + std::to_string(n)
                                         : base.substr(0, dot) + "-" + std::to_string(n) + base.substr(dot);
                        }
                    }
                    if (!writeFileBytes(dir + TJ_SEP + stored, body)) {
                        respond(client, 500, "Internal Server Error", "application/json",
                                errorJson("cannot write decoration"));
                    } else {
                        std::vector<Decor> items = loadDecor(decorFile(dataPath));
                        Decor item;
                        item.name = stored;
                        item.x = 50;
                        item.y = 34;
                        item.scale = 1;
                        item.rot = 0;
                        items.push_back(item);
                        saveDecor(decorFile(dataPath), items);
                        respond(client, 200, "OK", "application/json", decorJson(items));
                    }
                }
            } else {
                respond(client, 200, "OK", "application/json",
                        decorJson(loadDecor(decorFile(dataPath))));
            }
        } else if (path == "/api/decor/update") {
            const std::string name = queryValue(query, "name");
            std::vector<Decor> items = loadDecor(decorFile(dataPath));
            bool found = false;
            for (Decor& item : items) {
                if (item.name != name) continue;
                item.x = queryNumber(query, "x", item.x);
                item.y = queryNumber(query, "y", item.y);
                item.scale = queryNumber(query, "scale", item.scale);
                item.rot = queryNumber(query, "rot", item.rot);
                found = true;
            }
            if (!found) {
                respond(client, 404, "Not Found", "application/json", errorJson("no such decoration"));
            } else {
                saveDecor(decorFile(dataPath), items);
                respond(client, 200, "OK", "application/json", decorJson(items));
            }
        } else if (path == "/api/decor/remove") {
            const std::string name = queryValue(query, "name");
            std::vector<Decor> items = loadDecor(decorFile(dataPath));
            const std::size_t before = items.size();
            items.erase(std::remove_if(items.begin(), items.end(),
                                       [&](const Decor& item) { return item.name == name; }),
                        items.end());
            if (items.size() == before) {
                respond(client, 404, "Not Found", "application/json", errorJson("no such decoration"));
            } else {
                saveDecor(decorFile(dataPath), items);
                DeleteFileA((decorDir(dataPath) + TJ_SEP + sanitizeName(name)).c_str());
                respond(client, 200, "OK", "application/json", decorJson(items));
            }
        } else if (path == "/decor") {
            const std::string name = sanitizeName(queryValue(query, "name"));
            std::string data;
            if (!readFileBytes(decorDir(dataPath) + TJ_SEP + name, data)) {
                respond(client, 404, "Not Found", "application/json", errorJson("no such file"));
            } else {
                respond(client, 200, "OK", mimeOf(name), data,
                        "Content-Disposition: inline; filename=\"" + name + "\"\r\n");
            }
        } else if (path == "/api/attach") {
            int id = 0;
            if (!parseInt(queryValue(query, "id"), id)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("invalid id"));
            } else if (!manager.contains(id)) {
                respond(client, 404, "Not Found", "application/json", errorJson("task not found"));
            } else {
                const std::string body = readBody(client, request, contentLengthOf(request));
                if (body.empty()) {
                    respond(client, 400, "Bad Request", "application/json", errorJson("empty file"));
                } else {
                    const std::string dir = attachmentsDir(dataPath);
                    ensureDir(dir);
                    const std::string stored = std::to_string(id) + "_" +
                                               sanitizeName(queryValue(query, "name", "file"));
                    if (!writeFileBytes(dir + TJ_SEP + stored, body)) {
                        respond(client, 500, "Internal Server Error", "application/json",
                                errorJson("cannot write attachment"));
                    } else {
                        manager.addFile(id, stored);
                        saveTasksLocked(manager, dataPath);
                        respond(client, 200, "OK", "application/json",
                                "{\"ok\":true,\"name\":\"" + jsonEscape(stored) + "\"}");
                    }
                }
            }
        } else if (path == "/attach") {
            const std::string name = sanitizeName(queryValue(query, "name"));
            std::string data;
            if (!readFileBytes(attachmentsDir(dataPath) + TJ_SEP + name, data)) {
                respond(client, 404, "Not Found", "application/json", errorJson("no such file"));
            } else {
                respond(client, 200, "OK", mimeOf(name), data,
                        "Content-Disposition: inline; filename=\"" + name + "\"\r\n");
            }
        } else if (path == "/api/subadd" || path == "/api/subtoggle" || path == "/api/subremove") {            int id = 0;
            int index = 0;
            const bool needIndex = path != "/api/subadd";
            if (!parseInt(queryValue(query, "id"), id) ||
                (needIndex && (!parseInt(queryValue(query, "index"), index) || index < 0))) {
                respond(client, 400, "Bad Request", "application/json", errorJson("invalid id or index"));
            } else if (!manager.contains(id)) {
                respond(client, 404, "Not Found", "application/json", errorJson("task not found"));
            } else {
                bool ok = false;
                if (path == "/api/subadd") {
                    ok = manager.addSub(id, queryValue(query, "title"));
                } else if (path == "/api/subtoggle") {
                    ok = manager.toggleSub(id, static_cast<std::size_t>(index));
                } else {
                    ok = manager.removeSub(id, static_cast<std::size_t>(index));
                }
                if (ok) saveTasksLocked(manager, dataPath);
                respond(client, ok ? 200 : 400, ok ? "OK" : "Bad Request", "application/json",
                        ok ? "{\"ok\":true}" : errorJson("invalid subtask"));
            }
        } else if (path == "/api/done" || path == "/api/remove" || path == "/api/update") {
            int id = 0;
            if (!parseInt(queryValue(query, "id"), id)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("invalid id"));
            } else if (!manager.contains(id)) {
                respond(client, 404, "Not Found", "application/json", errorJson("task not found"));
            } else {
                bool ok = true;
                std::string errorText = "invalid priority";
                if (path == "/api/done") {
                    // 同一个接口做开关：已完成就取消，未完成就标记完成
                    bool wasDone = false;
                    for (const Task& task : manager.sorted(SortMode::Id)) {
                        if (task.id == id) wasDone = task.done;
                    }
                    ok = wasDone ? manager.markUndone(id) : manager.markDone(id);
                    if (ok) manager.setDoneAt(id, wasDone ? "" : localDateString());

                    // 重复任务：刚被勾选完成时，自动生成下一次
                    if (ok && !wasDone) {
                        const Task* live = manager.find(id);
                        if (live != nullptr && !live->repeat.empty()) {
                            const Task source = *live; // 复制一份，add 会让迭代器失效
                            const std::string nextDue = shiftDate(source.due, source.repeat);
                            const std::string nextTarget = source.target.empty()
                                                               ? std::string()
                                                               : shiftDate(source.target, source.repeat);
                            if (manager.add(source.title, source.priority, nextDue, nextTarget,
                                            source.repeat)) {
                                const std::vector<Task> all = manager.sorted(SortMode::Id);
                                if (!all.empty()) {
                                    const int newId = all.back().id;
                                    manager.setNotes(newId, source.notes);
                                    for (const SubTask& sub : source.subs) {
                                        manager.addSub(newId, sub.title);
                                    }
                                }
                            }
                        }
                    }
                } else if (path == "/api/remove") {
                    const Task* victim = manager.find(id);
                    if (victim) {
                        trash.push_back(*victim); // 留着给撤销用
                        if (trash.size() > 30) trash.erase(trash.begin());
                    }
                    ok = manager.remove(id);
                } else {
                    const std::string priorityText = queryValue(query, "priority");
                    if (!priorityText.empty()) {
                        Priority priority = Priority::Medium;
                        if (!priorityFromValue(priorityText, priority)) ok = false;
                        else manager.setPriority(id, priority);
                    }

                    // 先算出生效后的日期再校验，避免出现目标晚于截止的半成品
                    std::string effectiveDue;
                    std::string effectiveTarget;
                    for (const Task& task : manager.sorted(SortMode::Id)) {
                        if (task.id == id) {
                            effectiveDue = task.due;
                            effectiveTarget = task.target;
                        }
                    }
                    const std::string due = queryValue(query, "due");
                    if (!due.empty()) effectiveDue = (due == "-") ? "" : due;
                    const std::string target = queryValue(query, "target");
                    if (!target.empty()) effectiveTarget = (target == "-") ? "" : target;

                    if (ok && !datesConsistent(effectiveDue, effectiveTarget)) {
                        ok = false;
                        errorText = "target completion date must not be later than the due date";
                    }
                    if (ok && !due.empty()) manager.setDue(id, effectiveDue);
                    if (ok && !target.empty()) manager.setTarget(id, effectiveTarget);
                }
                saveTasksLocked(manager, dataPath);
                respond(client, ok ? 200 : 400, ok ? "OK" : "Bad Request", "application/json",
                        ok ? "{\"ok\":true}" : errorJson(errorText));
            }
        } else {
            respond(client, 404, "Not Found", "application/json", errorJson("unknown path"));
        }

        shutdown(client, SD_SEND);
        closesocket(client);
    };

    // 固定的工作线程池
    unsigned workerCount = std::thread::hardware_concurrency();
    if (workerCount < 4) workerCount = 4;
    if (workerCount > 16) workerCount = 16;
    std::vector<std::thread> workers;
    workers.reserve(workerCount);
    for (unsigned i = 0; i < workerCount; ++i) {
        workers.emplace_back([&]() {
            while (true) {
                SOCKET client;
                {
                    std::unique_lock<std::mutex> lock(queueMutex);
                    queueCv.wait(lock, [&]() { return !pending.empty(); });
                    client = pending.front();
                    pending.pop_front();
                }
                handleClient(client);
            }
        });
    }

    while (true) {
        SOCKET client = accept(server, nullptr, nullptr);
        if (client == INVALID_SOCKET) continue;
        {
            std::lock_guard<std::mutex> lock(queueMutex);
            pending.push_back(client);
        }
        queueCv.notify_one();
    }

    for (std::thread& worker : workers) worker.join();
    closesocket(server);
    WSACleanup();
    return 0;
}
