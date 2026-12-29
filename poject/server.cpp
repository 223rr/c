// 用一个极简 HTTP 服务把任务管理器暴露给网页。
// 默认只监听 127.0.0.1；设置环境变量 TJ_BIND_ALL=1 可监听所有网卡（部署到服务器时用）。
// 公网访问时的鉴权交给 nginx 与账号体系（见 http.cpp / page_html.h）。
#include "platform.h"

#include "task.h"

#include "http.h"
#include "files.h"
#include "auth.h"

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

#include "page_html.h"
#include "marketing_html.h"

// ---------- 字符串与 JSON 工具 ----------


// 网页接口里 1/2/3 直接就是枚举值（1=低、2=中、3=高），
// 也接受「高/中/低」这类名字，和命令行保持一致。
bool isIsoDateString(const std::string& s) {
    if (s.size() != 10 || s[4] != '-' || s[7] != '-') return false;
    for (int i = 0; i < 10; ++i) {
        if (i == 4 || i == 7) continue;
        if (!std::isdigit(static_cast<unsigned char>(s[i]))) return false;
    }
    return true;
}

// 周期任务：下一期按完成日算出的出现日期（hiddenUntil）未到前不显示、不计数；周期任务没有截止/目标日期
bool isFutureRepeatHidden(const Task& task, const std::string& today) {
    return !task.done && !task.repeat.empty() && !task.hiddenUntil.empty() && task.hiddenUntil > today;
}

// 旧数据兼容：周期任务不应有截止/目标日期；未完成且原截止日在未来的，转为内部 hiddenUntil；其余清空
void migrateRepeatTasks(TaskManager& manager, const std::string& dataPath) {
    const std::string today = localDateString();
    bool changed = false;
    for (const Task& task : manager.sorted(SortMode::Id)) {
        if (task.repeat.empty()) continue;
        if (task.due.empty() && task.target.empty()) continue;
        std::string hu = task.hiddenUntil;
        if (!task.done && hu.empty() && !task.due.empty() && task.due > today) hu = task.due;
        manager.setHiddenUntil(task.id, hu);
        manager.setDue(task.id, "");
        manager.setTarget(task.id, "");
        changed = true;
    }
    if (changed) manager.save(dataPath);
}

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


// 数据文件放在可执行文件旁边，和命令行版共用同一份 tasks.txt。



const char kLoginHtml[] = R"HTML(<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<link rel="icon" href="data:image/svg+xml,%3Csvg xmlns=%27http://www.w3.org/2000/svg%27 viewBox=%270 0 32 32%27%3E%3Crect width=%2732%27 height=%2732%27 rx=%275%27 fill=%27%23fffdf4%27 stroke=%27%239e4232%27 stroke-width=%272%27/%3E%3Cpath d=%27M8 10h16M8 16h16M8 22h10%27 stroke=%27%239e4232%27 stroke-width=%272.4%27 stroke-linecap=%27round%27/%3E%3C/svg%3E">
<title>任务手账 · 登录</title>
<style>
  :root { --paper:#fffdf4; --ink:#2b2a26; --soft:#6d6656; --red:#9e4232; --red2:#8b3a2b; --desk:#e8dcc4; --line:#e3d8bd; }
  * { box-sizing: border-box; }
  body {
    margin: 0; min-height: 100vh; display: flex; align-items: center; justify-content: center;
    padding: 32px 16px; background: var(--desk); color: var(--ink);
    font: 16px/1.8 "KaiTi","STKaiti","楷体",Georgia,serif;
    background-image: repeating-linear-gradient(92deg, rgba(160,140,100,.05) 0 1px, transparent 1px 7px);
  }
  .auth {
    width: min(980px, 96vw); display: grid; grid-template-columns: 1fr 1fr;
    background: var(--paper); border: 1px solid var(--line); border-radius: 16px;
    box-shadow: 0 30px 60px -34px rgba(90,74,40,.7); overflow: hidden; position: relative;
  }
  .auth-brand {
    position: relative; padding: 40px 38px 32px;
    background: linear-gradient(160deg, #f9edd8 0%, #f7eadf 55%, #f6e7ee 100%);
    border-right: 1px dashed rgba(158,66,50,.18);
  }
  .auth-brand .tape {
    position: absolute; top: -10px; left: 34px; width: 96px; height: 26px;
    background: rgba(238,219,148,.72); transform: rotate(-3deg);
    box-shadow: 0 4px 8px -6px rgba(90,74,40,.6);
  }
  .logo { display: flex; align-items: center; gap: 10px; margin-bottom: 26px; }
  .stamp {
    font: 700 10px/1.2 "Segoe UI", system-ui, sans-serif; letter-spacing: .2em;
    color: var(--red); border: 1.6px solid var(--red); border-radius: 2px;
    padding: 5px 9px; transform: rotate(-2deg);
  }
  .logo strong { font-size: 19px; letter-spacing: .06em; }
  .auth-brand h1 {
    margin: 0 0 12px; font-size: 32px; line-height: 1.5; letter-spacing: .04em;
  }
  .auth-brand h1 em { color: var(--red); font-style: normal; }
  .lead { margin: 0 0 22px; font-size: 13.5px; line-height: 1.9; color: var(--soft); }
  .art { margin: 6px 0 18px; color: #b9a281; }
  .art svg { width: 100%; max-width: 330px; height: auto; display: block; }
  .quote {
    display: inline-block; font-size: 12.5px; color: #7a5b2a;
    background: rgba(247,224,150,.6); border-radius: 2px; padding: 5px 12px;
    transform: rotate(-1.4deg); margin-bottom: 18px;
  }
  .features { list-style: none; margin: 0; padding: 0; font-size: 12.5px; color: var(--soft); }
  .features li { display: flex; align-items: center; gap: 8px; margin-bottom: 8px; }
  .features .fi {
    width: 22px; height: 22px; border-radius: 50%; background: rgba(255,253,244,.85);
    border: 1px solid rgba(158,66,50,.35); color: var(--red);
    display: inline-flex; align-items: center; justify-content: center; font-size: 11px;
  }
  .auth-form { padding: 40px 44px 30px; display: flex; flex-direction: column; }
  .auth-tabs {
    display: grid; grid-template-columns: 1fr 1fr; gap: 8px;
    background: #faf3e3; border: 1px solid #eee3c9; border-radius: 10px;
    padding: 5px; margin-bottom: 24px;
  }
  .auth-tabs a {
    text-align: center; font-size: 14px; letter-spacing: .18em; color: var(--soft);
    padding: 7px 0; border-radius: 7px; text-decoration: none;
  }
  .auth-tabs a.on {
    background: var(--paper); color: var(--ink); font-weight: 700;
    box-shadow: 0 4px 10px -8px rgba(90,74,40,.8);
  }
  label { display: block; font-size: 12px; letter-spacing: .16em; color: var(--soft);
          font-family: "Segoe UI", system-ui, sans-serif; margin-bottom: 6px; }
  .req { color: var(--red); margin-left: 2px; }
  .field {
    display: flex; align-items: center; gap: 8px; margin-bottom: 16px;
    background: #fffef9; border: 1px solid var(--line); border-radius: 10px;
    padding: 0 12px; transition: border-color .15s, box-shadow .15s;
  }
  .field:focus-within { border-color: var(--red); box-shadow: 0 0 0 3px rgba(158,66,50,.08); }
  .field .fico { font-size: 13px; opacity: .6; }
  .field input {
    flex: 1 1 auto; min-width: 0; font: inherit; font-size: 14px; color: var(--ink);
    background: transparent; border: 0; outline: none; padding: 11px 0;
  }
  .field .eye {
    border: 0; background: transparent; cursor: pointer; font-size: 14px;
    color: var(--soft); padding: 4px;
  }
  .rowline {
    display: flex; align-items: center; justify-content: space-between;
    font-size: 12.5px; color: var(--soft); margin: -4px 0 18px;
  }
  .rowline label { display: inline-flex; align-items: center; gap: 6px; margin: 0;
                   letter-spacing: 0; font-family: inherit; font-size: 12.5px; }
  .rowline input[type=checkbox] { width: auto; margin: 0; accent-color: var(--red); }
  a { color: var(--red); text-decoration: none; }
  a:hover { text-decoration: underline; }
  .primary {
    width: 100%; font: inherit; font-size: 16px; letter-spacing: .3em;
    color: #fff6e6; cursor: pointer; padding: 12px 20px; border-radius: 10px;
    border: 1px solid rgba(120,45,32,.5);
    background: linear-gradient(180deg, #b5534a, #9e4232 60%, #8b3a2b);
    box-shadow: 0 12px 22px -14px rgba(110,42,30,.95), inset 0 1px 0 rgba(255,255,255,.18);
  }
  .primary:hover { filter: brightness(1.05); }
  .msg { min-height: 20px; color: var(--red); font-size: 13px; margin-top: 10px; }
  .divider { display: flex; align-items: center; gap: 12px; color: #b3a88e; font-size: 12px; margin: 18px 0 10px; }
  .divider::before, .divider::after { content: ""; flex: 1; height: 1px; background: #efe5cc; }
  .foot { text-align: center; font-size: 13.5px; color: var(--soft); }
  .auth-form footer { margin-top: auto; text-align: center; color: #9d9179; font-size: 11.5px; padding-top: 22px; }
  @media (max-width: 860px) {
    .auth { grid-template-columns: 1fr; }
    .auth-brand { display: none; }
    .auth-form { padding: 30px 22px 22px; }
    .auth-tabs { margin-bottom: 18px; }
  }
  /* ===== 墨印手账 · 墨色品牌区 + 朱砂印章 ===== */
  :root { --paper:#F2E9D6; --ink:#2F2720; --soft:#5F5446; --red:#A83A2A; --red2:#8A2C1E; --desk:#E4D9C0; --line:#D9CDB4; }
  body { font-family:"Noto Sans SC","PingFang SC","Hiragino Sans GB","Microsoft YaHei","Segoe UI",system-ui,sans-serif; background:var(--desk); color:var(--ink); }
  .auth { background:#FBF6EA; border:1px solid var(--line); border-radius:14px; box-shadow:6px 6px 0 rgba(47,39,32,.16); }
  .auth-brand { background:linear-gradient(160deg,#2F2720 0%,#3A3128 60%,#443A2E 100%); color:#F2E9D6; border-right:0; }
  .auth-brand::after { content:"手账"; position:absolute; right:26px; bottom:24px; width:58px; height:58px; border-radius:50%; border:2px solid #D39A3C; color:#FBF6EA; background:#A83A2A; display:flex; align-items:center; justify-content:center; font-family:"Noto Serif SC","Songti SC","SimSun",serif; font-weight:900; font-size:22px; letter-spacing:.08em; transform:rotate(-8deg); box-shadow:3px 3px 0 rgba(0,0,0,.22); }
  .auth-brand .tape { background:rgba(211,154,60,.82); box-shadow:2px 2px 0 rgba(0,0,0,.18); }
  .auth-brand .stamp { color:#F2D8B0; border-color:#D39A3C; }
  .auth-brand .logo strong { color:#FBF6EA; font-family:"Noto Serif SC","Songti SC","SimSun",serif; font-weight:900; }
  .auth-brand h1 { font-family:"Noto Serif SC","Songti SC","SimSun",serif; font-weight:900; color:#FBF6EA; letter-spacing:.06em; }
  .auth-brand h1 em { color:#E8B45A; }
  .lead { color:rgba(242,233,214,.72); }
  .art { color:rgba(211,154,60,.5); }
  .quote { color:#F3E2B8; background:rgba(211,154,60,.2); border:1px dashed rgba(211,154,60,.5); }
  .features { color:rgba(242,233,214,.72); }
  .features .fi { background:rgba(211,154,60,.16); border-color:rgba(211,154,60,.5); color:#E8B45A; }
  .auth-form { background:#FBF6EA; }
  .auth-form h1, .auth-form h2 { font-family:"Noto Serif SC","Songti SC","SimSun",serif; font-weight:900; letter-spacing:.04em; }
  .auth-tabs { background:#F2E9D6; border-color:#D9CDB4; }
  .auth-tabs a.on { background:#FBF6EA; box-shadow:2px 2px 0 rgba(47,39,32,.12); }
  .field { background:#FFFDF8; border-color:#D9CDB4; border-radius:8px; }
  .field:focus-within { border-color:var(--red); box-shadow:0 0 0 3px rgba(168,58,42,.10); }
  .primary { background:var(--red); border:1px solid var(--red2); border-radius:8px; box-shadow:3px 3px 0 rgba(47,39,32,.20); font-family:"Noto Serif SC","Songti SC","SimSun",serif; font-weight:900; }
  .primary:hover { filter:brightness(1.07); }
  .primary:active { transform:translate(2px,2px); box-shadow:1px 1px 0 rgba(47,39,32,.20); }
</style>
</head>
<body>
<div class="auth">
  <aside class="auth-brand">
    <span class="tape"></span>
    <div class="logo"><span class="stamp">TO-DO DIARY</span><strong>任务手账</strong></div>
    <h1>把每天的小事，<br>贴进<em>手账</em>里。</h1>
    <p class="lead">任务、复盘、集邮、信箱——像翻一本纸质手账一样，记录你认真度过的每一天。</p>
    <div class="art" aria-hidden="true">
      <svg viewBox="0 0 340 190" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linecap="round" stroke-linejoin="round">
        <rect x="46" y="28" width="150" height="120" rx="6" fill="#fffdf4" stroke="#c9b491"/>
        <rect x="60" y="44" width="60" height="6" rx="3" fill="#f2c9c1" stroke="none"/>
        <path d="M62 68l6 6 10-12" stroke="#5f7f4e"/>
        <path d="M88 70h82" stroke="#d8c9a6"/>
        <circle cx="66" cy="92" r="5" stroke="#c9b491"/>
        <path d="M88 94h74" stroke="#d8c9a6"/>
        <circle cx="66" cy="116" r="5" stroke="#c9b491"/>
        <path d="M88 118h58" stroke="#d8c9a6"/>
        <path d="M214 52l44 8-6 42-44-8z" fill="#f7e3a8" stroke="#d9bf7d"/>
        <path d="M228 70l10 13 10-8" stroke="#b5534a"/>
        <path d="M196 148h96" stroke="#c9b491"/>
        <path d="M206 148c0-14 10-24 22-24s22 10 22 24" fill="#fffdf4" stroke="#c9b491"/>
        <path d="M250 148v-12h9a6 6 0 0 1 0 12h-9" stroke="#c9b491"/>
        <path d="M28 148c10-6 8-18 14-24 6 6 4 18 14 24" fill="#e7f0dc" stroke="#9db48a"/>
        <path d="M42 148v-20" stroke="#9db48a"/>
      </svg>
    </div>
    <div class="quote">今天也要加油呀 ✨</div>
    <ul class="features">
      <li><span class="fi">✓</span>默认仅自己可见，可在集邮册调整可见范围</li>
      <li><span class="fi">✉</span>每日复盘，像写纸质手账</li>
      <li><span class="fi">👥</span>手账搭子互相加油打卡（不排名、不监督）</li>
    </ul>
  </aside>

  <section class="auth-form">
    <div class="auth-tabs" role="tablist">
      <a class="on" href="/login" aria-current="page">登录</a>
      <a href="/register">注册</a>
    </div>
    <form id="form">
      <label>账号<span class="req">*</span></label>
      <div class="field">
        <span class="fico" aria-hidden="true">👤</span>
        <input id="user" autocomplete="username" maxlength="32" placeholder="请输入账号" aria-label="账号" required>
      </div>
      <label>密码<span class="req">*</span></label>
      <div class="field">
        <span class="fico" aria-hidden="true">🔒</span>
        <input id="pass" type="password" autocomplete="current-password" maxlength="64" placeholder="请输入密码" aria-label="密码" required>
        <button type="button" class="eye" id="showpass" title="显示密码" aria-label="显示密码">👁</button>
      </div>
      <div class="rowline">
        <label><input type="checkbox" id="remember"> 记住账号</label>
        <a href="/recover">忘记密码？</a>
      </div>
      <button type="submit" class="primary" id="loginBtn">登 录</button>
    </form>
    <div class="msg" id="msg"></div>
    <div style="font-size:11.5px;line-height:1.75;color:#8a7d63;margin:4px 0 6px">遇到问题？<b>账号或密码不对</b> → 检查大小写/密码，或点「忘记密码」；<b>尝试太频繁</b> → 等 1 分钟；<b>连不上/超时</b> → 检查网络后重试；<b>服务器暂时忙不过来（HTTP 5xx）</b> → 不是你的问题，稍后再试。</div>
    <div class="divider"><span>还没有账号</span></div>
    <div class="foot">新用户？<a href="/register">立即注册</a></div>
    <footer>数据存储于服务器，默认仅自己可见 · <a href="/plans">计划与场景模板</a> · <a href="/share">分享手账</a></footer>
  </section>
</div>
<script>
(function () {
  var msg = document.getElementById("msg");
  if (location.search.indexOf("registered") >= 0) {
    msg.style.color = "#3f6140";
    msg.textContent = "注册成功，请用新账号登录";
  }
  var remember = document.getElementById("remember");
  var saved = localStorage.getItem("tj_last_user");
  if (saved && remember) { document.getElementById("user").value = saved; remember.checked = true; }
  var showBtn = document.getElementById("showpass");
  if (showBtn) showBtn.addEventListener("click", function () {
    var pass = document.getElementById("pass");
    var show = pass.type === "password";
    pass.type = show ? "text" : "password";
    this.textContent = show ? "🙈" : "👁";
    this.title = show ? "隐藏密码" : "显示密码";
  });
  document.getElementById("form").addEventListener("submit", function (e) {
    e.preventDefault();
    var body = "user=" + encodeURIComponent(document.getElementById("user").value) +
               "&pass=" + encodeURIComponent(document.getElementById("pass").value);
    var ctrl = (typeof AbortController !== "undefined") ? new AbortController() : null;
    var timer = ctrl ? setTimeout(function () { ctrl.abort(); }, 12000) : null;
    fetch("/api/login", { method: "POST", body: body, signal: ctrl ? ctrl.signal : undefined })
      .then(function (r) { return r.text().then(function (txt) { var d = {}; try { d = txt ? JSON.parse(txt) : {}; } catch (e) { d = {}; } return { ok: r.ok, status: r.status, data: d }; }); })
      .then(function (res) {
        if (timer) clearTimeout(timer);
        if (!res.ok) {
          msg.style.color = "#9e4232";
          var m;
          if (res.status === 429) m = res.data.error || "尝试太频繁了，请 1 分钟后再试";
          else if (res.status >= 500) m = "服务器暂时忙不过来（HTTP " + res.status + "），不是你操作的问题，请稍后再试";
          else if (res.status === 401) m = (res.data.error || "账号或密码不正确") + "。请检查账号大小写和密码；忘了可以点「找回密码」";
          else m = res.data.error || ("登录没成功（HTTP " + res.status + "），请检查后重试");
          msg.textContent = m;
          return;
        }
        if (remember && remember.checked) localStorage.setItem("tj_last_user", document.getElementById("user").value);
        location.href = "/";
      })
      .catch(function (err) {
        if (timer) clearTimeout(timer);
        msg.style.color = "#9e4232";
        if (err && err.name === "AbortError") msg.textContent = "请求超时（12 秒没回应）：网络可能不稳，请检查网络后再试";
        else msg.textContent = "连不上服务器：请检查网络/Wi-Fi 后再试；如果网络正常，可能是服务暂时不可达";
      });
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
<link rel="icon" href="data:image/svg+xml,%3Csvg xmlns=%27http://www.w3.org/2000/svg%27 viewBox=%270 0 32 32%27%3E%3Crect width=%2732%27 height=%2732%27 rx=%275%27 fill=%27%23fffdf4%27 stroke=%27%239e4232%27 stroke-width=%272%27/%3E%3Cpath d=%27M8 10h16M8 16h16M8 22h10%27 stroke=%27%239e4232%27 stroke-width=%272.4%27 stroke-linecap=%27round%27/%3E%3C/svg%3E">
<title>任务手账 · 注册</title>
<style>
  :root { --paper:#fffdf4; --ink:#2b2a26; --soft:#6d6656; --red:#9e4232; --desk:#e8dcc4; --line:#e3d8bd; }
  * { box-sizing: border-box; }
  body {
    margin: 0; min-height: 100vh; display: flex; align-items: center; justify-content: center;
    padding: 32px 16px; background: var(--desk); color: var(--ink);
    font: 16px/1.8 "KaiTi","STKaiti","楷体",Georgia,serif;
    background-image: repeating-linear-gradient(92deg, rgba(160,140,100,.05) 0 1px, transparent 1px 7px);
  }
  .auth {
    width: min(980px, 96vw); display: grid; grid-template-columns: 1fr 1fr;
    background: var(--paper); border: 1px solid var(--line); border-radius: 16px;
    box-shadow: 0 30px 60px -34px rgba(90,74,40,.7); overflow: hidden;
  }
  .auth-brand {
    position: relative; padding: 40px 38px 32px;
    background: linear-gradient(160deg, #f9edd8 0%, #f7eadf 55%, #f6e7ee 100%);
    border-right: 1px dashed rgba(158,66,50,.18);
  }
  .auth-brand .tape {
    position: absolute; top: -10px; left: 34px; width: 96px; height: 26px;
    background: rgba(238,219,148,.72); transform: rotate(-3deg);
  }
  .logo { display: flex; align-items: center; gap: 10px; margin-bottom: 26px; }
  .stamp {
    font: 700 10px/1.2 "Segoe UI", system-ui, sans-serif; letter-spacing: .2em;
    color: var(--red); border: 1.6px solid var(--red); border-radius: 2px;
    padding: 5px 9px; transform: rotate(-2deg);
  }
  .logo strong { font-size: 19px; letter-spacing: .06em; }
  .auth-brand h1 { margin: 0 0 12px; font-size: 32px; line-height: 1.5; }
  .auth-brand h1 em { color: var(--red); font-style: normal; }
  .lead { margin: 0 0 20px; font-size: 13.5px; line-height: 1.9; color: var(--soft); }
  .art { margin: 4px 0 16px; color: #b9a281; }
  .art svg { width: 100%; max-width: 320px; height: auto; display: block; }
  .quote {
    display: inline-block; font-size: 12.5px; color: #7a5b2a;
    background: rgba(247,224,150,.6); border-radius: 2px; padding: 5px 12px;
    transform: rotate(-1.4deg); margin-bottom: 16px;
  }
  .features { list-style: none; margin: 0; padding: 0; font-size: 12.5px; color: var(--soft); }
  .features li { display: flex; align-items: center; gap: 8px; margin-bottom: 8px; }
  .features .fi {
    width: 22px; height: 22px; border-radius: 50%; background: rgba(255,253,244,.85);
    border: 1px solid rgba(158,66,50,.35); color: var(--red);
    display: inline-flex; align-items: center; justify-content: center; font-size: 11px;
  }
  .auth-form { padding: 36px 44px 28px; display: flex; flex-direction: column; }
  .auth-tabs {
    display: grid; grid-template-columns: 1fr 1fr; gap: 8px;
    background: #faf3e3; border: 1px solid #eee3c9; border-radius: 10px;
    padding: 5px; margin-bottom: 22px;
  }
  .auth-tabs a {
    text-align: center; font-size: 14px; letter-spacing: .18em; color: var(--soft);
    padding: 7px 0; border-radius: 7px; text-decoration: none;
  }
  .auth-tabs a.on {
    background: var(--paper); color: var(--ink); font-weight: 700;
    box-shadow: 0 4px 10px -8px rgba(90,74,40,.8);
  }
  label { display: block; font-size: 12px; letter-spacing: .16em; color: var(--soft);
          font-family: "Segoe UI", system-ui, sans-serif; margin-bottom: 6px; }
  .req { color: var(--red); margin-left: 2px; }
  .field {
    display: flex; align-items: center; gap: 8px; margin-bottom: 14px;
    background: #fffef9; border: 1px solid var(--line); border-radius: 10px; padding: 0 12px;
  }
  .field:focus-within { border-color: var(--red); box-shadow: 0 0 0 3px rgba(158,66,50,.08); }
  .field .fico { font-size: 13px; opacity: .6; }
  .field input {
    flex: 1 1 auto; min-width: 0; font: inherit; font-size: 14px; color: var(--ink);
    background: transparent; border: 0; outline: none; padding: 10px 0;
  }
  .strength { height: 4px; border-radius: 2px; background: #eee5cf; margin: -8px 0 12px; overflow: hidden; }
  .strength i { display: block; height: 100%; width: 0; background: #b5534a; transition: width .2s; }
  details { margin: 0 0 12px; font-size: 13px; color: var(--soft); }
  details summary { cursor: pointer; color: var(--red); font-size: 12.5px; letter-spacing: .1em; margin-bottom: 8px; }
  .agree { display: flex; gap: 8px; align-items: center; font-size: 12.5px; color: var(--soft); margin-bottom: 16px; }
  .agree input { width: auto; margin: 0; accent-color: var(--red); }
  .primary {
    width: 100%; font: inherit; font-size: 16px; letter-spacing: .3em;
    color: #fff6e6; cursor: pointer; padding: 12px 20px; border-radius: 10px;
    border: 1px solid rgba(120,45,32,.5);
    background: linear-gradient(180deg, #b5534a, #9e4232 60%, #8b3a2b);
    box-shadow: 0 12px 22px -14px rgba(110,42,30,.95), inset 0 1px 0 rgba(255,255,255,.18);
  }
  .primary:hover { filter: brightness(1.05); }
  .msg { min-height: 20px; color: var(--red); font-size: 13px; margin-top: 8px; }
  .divider { display: flex; align-items: center; gap: 12px; color: #b3a88e; font-size: 12px; margin: 14px 0 10px; }
  .divider::before, .divider::after { content: ""; flex: 1; height: 1px; background: #efe5cc; }
  .foot { text-align: center; font-size: 13.5px; color: var(--soft); }
  a { color: var(--red); text-decoration: none; }
  a:hover { text-decoration: underline; }
  .auth-form footer { margin-top: auto; text-align: center; color: #9d9179; font-size: 11.5px; padding-top: 18px; }
  @media (max-width: 860px) {
    .auth { grid-template-columns: 1fr; }
    .auth-brand { display: none; }
    .auth-form { padding: 28px 22px 22px; }
  }
  /* ===== 墨印手账 · 墨色品牌区 + 朱砂印章 ===== */
  :root { --paper:#F2E9D6; --ink:#2F2720; --soft:#5F5446; --red:#A83A2A; --red2:#8A2C1E; --desk:#E4D9C0; --line:#D9CDB4; }
  body { font-family:"Noto Sans SC","PingFang SC","Hiragino Sans GB","Microsoft YaHei","Segoe UI",system-ui,sans-serif; background:var(--desk); color:var(--ink); }
  .auth { background:#FBF6EA; border:1px solid var(--line); border-radius:14px; box-shadow:6px 6px 0 rgba(47,39,32,.16); }
  .auth-brand { background:linear-gradient(160deg,#2F2720 0%,#3A3128 60%,#443A2E 100%); color:#F2E9D6; border-right:0; }
  .auth-brand::after { content:"手账"; position:absolute; right:26px; bottom:24px; width:58px; height:58px; border-radius:50%; border:2px solid #D39A3C; color:#FBF6EA; background:#A83A2A; display:flex; align-items:center; justify-content:center; font-family:"Noto Serif SC","Songti SC","SimSun",serif; font-weight:900; font-size:22px; letter-spacing:.08em; transform:rotate(-8deg); box-shadow:3px 3px 0 rgba(0,0,0,.22); }
  .auth-brand .tape { background:rgba(211,154,60,.82); box-shadow:2px 2px 0 rgba(0,0,0,.18); }
  .auth-brand .stamp { color:#F2D8B0; border-color:#D39A3C; }
  .auth-brand .logo strong { color:#FBF6EA; font-family:"Noto Serif SC","Songti SC","SimSun",serif; font-weight:900; }
  .auth-brand h1 { font-family:"Noto Serif SC","Songti SC","SimSun",serif; font-weight:900; color:#FBF6EA; letter-spacing:.06em; }
  .auth-brand h1 em { color:#E8B45A; }
  .lead { color:rgba(242,233,214,.72); }
  .art { color:rgba(211,154,60,.5); }
  .quote { color:#F3E2B8; background:rgba(211,154,60,.2); border:1px dashed rgba(211,154,60,.5); }
  .features { color:rgba(242,233,214,.72); }
  .features .fi { background:rgba(211,154,60,.16); border-color:rgba(211,154,60,.5); color:#E8B45A; }
  .auth-form { background:#FBF6EA; }
  .auth-form h1, .auth-form h2 { font-family:"Noto Serif SC","Songti SC","SimSun",serif; font-weight:900; letter-spacing:.04em; }
  .auth-tabs { background:#F2E9D6; border-color:#D9CDB4; }
  .auth-tabs a.on { background:#FBF6EA; box-shadow:2px 2px 0 rgba(47,39,32,.12); }
  .field { background:#FFFDF8; border-color:#D9CDB4; border-radius:8px; }
  .field:focus-within { border-color:var(--red); box-shadow:0 0 0 3px rgba(168,58,42,.10); }
  .primary { background:var(--red); border:1px solid var(--red2); border-radius:8px; box-shadow:3px 3px 0 rgba(47,39,32,.20); font-family:"Noto Serif SC","Songti SC","SimSun",serif; font-weight:900; }
  .primary:hover { filter:brightness(1.07); }
  .primary:active { transform:translate(2px,2px); box-shadow:1px 1px 0 rgba(47,39,32,.20); }
</style>
</head>
<body>
<div class="auth">
  <aside class="auth-brand">
    <span class="tape"></span>
    <div class="logo"><span class="stamp">TO-DO DIARY</span><strong>任务手账</strong></div>
    <h1>从今天起，<br>认真记录<em>每一天</em>。</h1>
    <p class="lead">账号只在你自己手里：密码加盐哈希保存；内容默认仅自己可见，共写清单与寄信只对相关搭子可见。</p>
    <div class="art" aria-hidden="true">
      <svg viewBox="0 0 340 180" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linecap="round" stroke-linejoin="round">
        <rect x="52" y="26" width="150" height="118" rx="6" fill="#fffdf4" stroke="#c9b491"/>
        <rect x="66" y="42" width="54" height="6" rx="3" fill="#f2c9c1" stroke="none"/>
        <circle cx="70" cy="68" r="5" stroke="#c9b491"/><path d="M92 70h80" stroke="#d8c9a6"/>
        <circle cx="70" cy="92" r="5" stroke="#c9b491"/><path d="M92 94h66" stroke="#d8c9a6"/>
        <circle cx="70" cy="116" r="5" stroke="#c9b491"/><path d="M92 118h48" stroke="#d8c9a6"/>
        <path d="M218 58l46 10-8 44-46-10z" fill="#f7e3a8" stroke="#d9bf7d"/>
        <path d="M232 74l8 14 12-8" stroke="#b5534a"/>
        <path d="M196 150h100" stroke="#c9b491"/>
        <path d="M250 150c0-13 9-22 20-22s20 9 20 22" fill="#fffdf4" stroke="#c9b491"/>
        <path d="M34 150c10-6 8-18 14-24 6 6 4 18 14 24" fill="#e7f0dc" stroke="#9db48a"/>
      </svg>
    </div>
    <div class="quote">慢慢来，比较快</div>
    <ul class="features">
      <li><span class="fi">✓</span>密码加盐哈希保存</li>
      <li><span class="fi">🔒</span>默认完全私密，可设隐私等级</li>
      <li><span class="fi">✉</span>可设置密保，忘记密码时找回</li>
    </ul>
  </aside>

  <section class="auth-form">
    <div class="auth-tabs" role="tablist">
      <a href="/login">登录</a>
      <a class="on" href="/register" aria-current="page">注册</a>
    </div>
    <form id="form">
      <label>账号<span class="req">*</span></label>
      <div class="field">
        <span class="fico" aria-hidden="true">👤</span>
        <input id="user" autocomplete="username" maxlength="32" placeholder="3-20 位字母、数字或下划线" aria-label="账号" required>
      </div>
      <label>密码<span class="req">*</span></label>
      <div class="field">
        <span class="fico" aria-hidden="true">🔒</span>
        <input id="pass" type="password" autocomplete="new-password" minlength="8" maxlength="64" placeholder="至少 8 位，别用常见弱密码" aria-label="密码" required>
      </div>
      <div class="strength"><i id="strengthBar"></i></div>
      <label>确认密码<span class="req">*</span></label>
      <div class="field">
        <span class="fico" aria-hidden="true">🔒</span>
        <input id="pass2" type="password" autocomplete="new-password" minlength="8" maxlength="64" placeholder="再输一次密码" aria-label="确认密码" required>
      </div>
      <div id="inviteRow" hidden>
        <label>邀请码<span class="req">*</span></label>
        <div class="field">
          <span class="fico" aria-hidden="true">🎟</span>
          <input id="invite" maxlength="32" placeholder="站点开启了邀请制，需要邀请码" aria-label="邀请码">
        </div>
      </div>
      <details>
        <summary>可选：设置密保问题，忘记密码时用</summary>
        <label>密保问题</label>
        <div class="field">
          <span class="fico" aria-hidden="true">❓</span>
          <input id="question" maxlength="40" placeholder="例如：我小学的名字" aria-label="密保问题">
        </div>
        <label>密保答案</label>
        <div class="field">
          <span class="fico" aria-hidden="true">✎</span>
          <input id="answer" maxlength="64" autocomplete="off" placeholder="答案不区分大小写" aria-label="密保答案">
        </div>
      </details>
      <label class="agree">
        <input type="checkbox" id="agree">
        <span>我已阅读并同意<a href="/privacy" target="_blank">《隐私与使用说明》</a></span>
      </label>
      <button type="submit" class="primary" id="regBtn">注 册</button>
    </form>
    <div class="msg" id="msg"></div>
    <div style="font-size:11.5px;line-height:1.75;color:#8a7d63;margin:4px 0 6px">注册遇到问题？<b>账号已存在</b> → 直接登录或换个账号；<b>密码不满足</b> → 至少 8 位、别用常见弱密码；<b>邀请码不对</b> → 向管理员确认；<b>尝试太频繁</b> → 等 1 分钟；<b>连不上/超时</b> → 检查网络；<b>HTTP 5xx</b> → 稍后再试。</div>
    <div class="divider"><span>已有账号</span></div>
    <div class="foot">回到 <a href="/login">登录</a></div>
    <footer>数据存储于服务器，默认仅自己可见 · <a href="/plans">计划与场景模板</a> · <a href="/share">分享手账</a></footer>
  </section>
</div>
<script>
(function () {
  var msg = document.getElementById("msg");
  fetch("/api/config").then(function (r) { return r.json(); }).then(function (data) {
    if (data && data.inviteRequired) document.getElementById("inviteRow").hidden = false;
  }).catch(function () {});
  var passInput = document.getElementById("pass");
  passInput.addEventListener("input", function () {
    var v = this.value, score = 0;
    if (v.length >= 8) score += 1;
    if (v.length >= 12) score += 1;
    if (/[A-Za-z]/.test(v) && /[0-9]/.test(v)) score += 1;
    if (/[^A-Za-z0-9]/.test(v)) score += 1;
    var bar = document.getElementById("strengthBar");
    bar.style.width = (score * 25) + "%";
    bar.style.background = score <= 1 ? "#b5534a" : score === 2 ? "#b39143" : "#6f8f5c";
  });
  document.getElementById("form").addEventListener("submit", function (e) {
    e.preventDefault();
    var user = document.getElementById("user").value.trim();
    var pass = document.getElementById("pass").value;
    var pass2 = document.getElementById("pass2").value;
    if (pass !== pass2) { msg.textContent = "两次输入的密码不一致"; return; }
    if (pass.length < 8) { msg.textContent = "密码至少 8 位"; return; }
    if (document.getElementById("agree") && !document.getElementById("agree").checked) {
      msg.textContent = "请先勾选同意隐私与使用说明";
      return;
    }
    var invite = document.getElementById("invite") ? document.getElementById("invite").value.trim() : "";
    var body = "user=" + encodeURIComponent(user) + "&pass=" + encodeURIComponent(pass) +
               (invite ? "&invite=" + encodeURIComponent(invite) : "");
    var question = document.getElementById("question").value.trim();
    var answer = document.getElementById("answer").value;
    if (question && answer) {
      body += "&question=" + encodeURIComponent(question) + "&answer=" + encodeURIComponent(answer);
    }
    var ctrl = (typeof AbortController !== "undefined") ? new AbortController() : null;
    var timer = ctrl ? setTimeout(function () { ctrl.abort(); }, 12000) : null;
    fetch("/api/register", { method: "POST", body: body, signal: ctrl ? ctrl.signal : undefined })
      .then(function (r) { return r.text().then(function (txt) { var d = {}; try { d = txt ? JSON.parse(txt) : {}; } catch (e) { d = {}; } return { ok: r.ok, status: r.status, data: d }; }); })
      .then(function (res) {
        if (timer) clearTimeout(timer);
        if (!res.ok) {
          var m;
          if (res.status === 429) m = res.data.error || "尝试太频繁了，请 1 分钟后再试";
          else if (res.status >= 500) m = "服务器暂时忙不过来（HTTP " + res.status + "），不是你操作的问题，请稍后再试";
          else if (res.status === 409) m = (res.data.error || "账号已存在") + "，请直接登录或换一个账号名";
          else m = res.data.error || ("注册没成功（HTTP " + res.status + "），请检查后重试");
          msg.textContent = m;
          return;
        }
        location.href = "/login?registered=1";
      })
      .catch(function (err) {
        if (timer) clearTimeout(timer);
        if (err && err.name === "AbortError") msg.textContent = "请求超时（12 秒没回应）：网络可能不稳，请检查网络后再试";
        else msg.textContent = "连不上服务器：请检查网络/Wi-Fi 后再试；如果网络正常，可能是服务暂时不可达";
      });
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
<link rel="icon" href="data:image/svg+xml,%3Csvg xmlns=%27http://www.w3.org/2000/svg%27 viewBox=%270 0 32 32%27%3E%3Crect width=%2732%27 height=%2732%27 rx=%275%27 fill=%27%23fffdf4%27 stroke=%27%239e4232%27 stroke-width=%272%27/%3E%3Cpath d=%27M8 10h16M8 16h16M8 22h10%27 stroke=%27%239e4232%27 stroke-width=%272.4%27 stroke-linecap=%27round%27/%3E%3C/svg%3E">
<title>任务手账 · 找回密码</title>
<style>
  :root { --paper:#fffdf4; --ink:#2b2a26; --soft:#6d6656; --red:#9e4232; --desk:#e8dcc4; --line:#e3d8bd; }
  * { box-sizing: border-box; }
  body {
    margin: 0; min-height: 100vh; display: flex; align-items: center; justify-content: center;
    padding: 32px 16px; background: var(--desk); color: var(--ink);
    font: 16px/1.8 "KaiTi","STKaiti","楷体",Georgia,serif;
    background-image: repeating-linear-gradient(92deg, rgba(160,140,100,.05) 0 1px, transparent 1px 7px);
  }
  .auth {
    width: min(980px, 96vw); display: grid; grid-template-columns: 1fr 1fr;
    background: var(--paper); border: 1px solid var(--line); border-radius: 16px;
    box-shadow: 0 30px 60px -34px rgba(90,74,40,.7); overflow: hidden;
  }
  .auth-brand {
    position: relative; padding: 40px 38px 32px;
    background: linear-gradient(160deg, #f9edd8 0%, #f7eadf 55%, #f6e7ee 100%);
    border-right: 1px dashed rgba(158,66,50,.18);
  }
  .auth-brand .tape {
    position: absolute; top: -10px; left: 34px; width: 96px; height: 26px;
    background: rgba(238,219,148,.72); transform: rotate(-3deg);
  }
  .logo { display: flex; align-items: center; gap: 10px; margin-bottom: 26px; }
  .stamp {
    font: 700 10px/1.2 "Segoe UI", system-ui, sans-serif; letter-spacing: .2em;
    color: var(--red); border: 1.6px solid var(--red); border-radius: 2px;
    padding: 5px 9px; transform: rotate(-2deg);
  }
  .logo strong { font-size: 19px; letter-spacing: .06em; }
  .auth-brand h1 { margin: 0 0 12px; font-size: 30px; line-height: 1.5; }
  .auth-brand h1 em { color: var(--red); font-style: normal; }
  .lead { margin: 0 0 20px; font-size: 13.5px; line-height: 1.9; color: var(--soft); }
  .art { margin: 4px 0 16px; color: #b9a281; }
  .art svg { width: 100%; max-width: 300px; height: auto; display: block; }
  .quote {
    display: inline-block; font-size: 12.5px; color: #7a5b2a;
    background: rgba(247,224,150,.6); border-radius: 2px; padding: 5px 12px;
    transform: rotate(-1.4deg); margin-bottom: 16px;
  }
  .features { list-style: none; margin: 0; padding: 0; font-size: 12.5px; color: var(--soft); }
  .features li { display: flex; align-items: center; gap: 8px; margin-bottom: 8px; }
  .features .fi {
    width: 22px; height: 22px; border-radius: 50%; background: rgba(255,253,244,.85);
    border: 1px solid rgba(158,66,50,.35); color: var(--red);
    display: inline-flex; align-items: center; justify-content: center; font-size: 11px;
  }
  .auth-form { padding: 40px 44px 28px; display: flex; flex-direction: column; }
  .auth-tabs {
    display: grid; grid-template-columns: 1fr 1fr; gap: 8px;
    background: #faf3e3; border: 1px solid #eee3c9; border-radius: 10px;
    padding: 5px; margin-bottom: 22px;
  }
  .auth-tabs a {
    text-align: center; font-size: 14px; letter-spacing: .18em; color: var(--soft);
    padding: 7px 0; border-radius: 7px; text-decoration: none;
  }
  .auth-tabs a.on {
    background: var(--paper); color: var(--ink); font-weight: 700;
    box-shadow: 0 4px 10px -8px rgba(90,74,40,.8);
  }
  label { display: block; font-size: 12px; letter-spacing: .16em; color: var(--soft);
          font-family: "Segoe UI", system-ui, sans-serif; margin-bottom: 6px; }
  .field {
    display: flex; align-items: center; gap: 8px; margin-bottom: 14px;
    background: #fffef9; border: 1px solid var(--line); border-radius: 10px; padding: 0 12px;
  }
  .field:focus-within { border-color: var(--red); box-shadow: 0 0 0 3px rgba(158,66,50,.08); }
  .field .fico { font-size: 13px; opacity: .6; }
  .field input {
    flex: 1 1 auto; min-width: 0; font: inherit; font-size: 14px; color: var(--ink);
    background: transparent; border: 0; outline: none; padding: 10px 0;
  }
  .strength { height: 4px; border-radius: 2px; background: #eee5cf; margin: -8px 0 12px; overflow: hidden; }
  .strength i { display: block; height: 100%; width: 0; background: #b5534a; }
  .qbox {
    background: rgba(255, 246, 214, .7); border: 1px dashed rgba(158,66,50,.35);
    border-radius: 8px; padding: 10px 14px; font-size: 14px; margin-bottom: 14px;
  }
  .primary {
    width: 100%; font: inherit; font-size: 16px; letter-spacing: .3em;
    color: #fff6e6; cursor: pointer; padding: 12px 20px; border-radius: 10px;
    border: 1px solid rgba(120,45,32,.5);
    background: linear-gradient(180deg, #b5534a, #9e4232 60%, #8b3a2b);
    box-shadow: 0 12px 22px -14px rgba(110,42,30,.95), inset 0 1px 0 rgba(255,255,255,.18);
  }
  .primary:hover { filter: brightness(1.05); }
  .msg { min-height: 20px; color: var(--red); font-size: 13px; margin-top: 8px; }
  .msg.ok { color: #3f6140; }
  .foot { text-align: center; font-size: 13.5px; color: var(--soft); margin-top: 12px; }
  a { color: var(--red); text-decoration: none; }
  a:hover { text-decoration: underline; }
  .auth-form footer { margin-top: auto; text-align: center; color: #9d9179; font-size: 11.5px; padding-top: 18px; }
  .hidden { display: none; }
  @media (max-width: 860px) {
    .auth { grid-template-columns: 1fr; }
    .auth-brand { display: none; }
    .auth-form { padding: 28px 22px 22px; }
  }
  /* ===== 墨印手账 · 墨色品牌区 + 朱砂印章 ===== */
  :root { --paper:#F2E9D6; --ink:#2F2720; --soft:#5F5446; --red:#A83A2A; --red2:#8A2C1E; --desk:#E4D9C0; --line:#D9CDB4; }
  body { font-family:"Noto Sans SC","PingFang SC","Hiragino Sans GB","Microsoft YaHei","Segoe UI",system-ui,sans-serif; background:var(--desk); color:var(--ink); }
  .auth { background:#FBF6EA; border:1px solid var(--line); border-radius:14px; box-shadow:6px 6px 0 rgba(47,39,32,.16); }
  .auth-brand { background:linear-gradient(160deg,#2F2720 0%,#3A3128 60%,#443A2E 100%); color:#F2E9D6; border-right:0; }
  .auth-brand::after { content:"手账"; position:absolute; right:26px; bottom:24px; width:58px; height:58px; border-radius:50%; border:2px solid #D39A3C; color:#FBF6EA; background:#A83A2A; display:flex; align-items:center; justify-content:center; font-family:"Noto Serif SC","Songti SC","SimSun",serif; font-weight:900; font-size:22px; letter-spacing:.08em; transform:rotate(-8deg); box-shadow:3px 3px 0 rgba(0,0,0,.22); }
  .auth-brand .tape { background:rgba(211,154,60,.82); box-shadow:2px 2px 0 rgba(0,0,0,.18); }
  .auth-brand .stamp { color:#F2D8B0; border-color:#D39A3C; }
  .auth-brand .logo strong { color:#FBF6EA; font-family:"Noto Serif SC","Songti SC","SimSun",serif; font-weight:900; }
  .auth-brand h1 { font-family:"Noto Serif SC","Songti SC","SimSun",serif; font-weight:900; color:#FBF6EA; letter-spacing:.06em; }
  .auth-brand h1 em { color:#E8B45A; }
  .lead { color:rgba(242,233,214,.72); }
  .art { color:rgba(211,154,60,.5); }
  .quote { color:#F3E2B8; background:rgba(211,154,60,.2); border:1px dashed rgba(211,154,60,.5); }
  .features { color:rgba(242,233,214,.72); }
  .features .fi { background:rgba(211,154,60,.16); border-color:rgba(211,154,60,.5); color:#E8B45A; }
  .auth-form { background:#FBF6EA; }
  .auth-form h1, .auth-form h2 { font-family:"Noto Serif SC","Songti SC","SimSun",serif; font-weight:900; letter-spacing:.04em; }
  .auth-tabs { background:#F2E9D6; border-color:#D9CDB4; }
  .auth-tabs a.on { background:#FBF6EA; box-shadow:2px 2px 0 rgba(47,39,32,.12); }
  .field { background:#FFFDF8; border-color:#D9CDB4; border-radius:8px; }
  .field:focus-within { border-color:var(--red); box-shadow:0 0 0 3px rgba(168,58,42,.10); }
  .primary { background:var(--red); border:1px solid var(--red2); border-radius:8px; box-shadow:3px 3px 0 rgba(47,39,32,.20); font-family:"Noto Serif SC","Songti SC","SimSun",serif; font-weight:900; }
  .primary:hover { filter:brightness(1.07); }
  .primary:active { transform:translate(2px,2px); box-shadow:1px 1px 0 rgba(47,39,32,.20); }
</style>
</head>
<body>
<div class="auth">
  <aside class="auth-brand">
    <span class="tape"></span>
    <div class="logo"><span class="stamp">TO-DO DIARY</span><strong>任务手账</strong></div>
    <h1>忘了密码，<br>手账也<em>等你回来</em>。</h1>
    <p class="lead">用注册时设的密保问题重设密码；没有设置密保的账号，请联系站点管理员。</p>
    <div class="art" aria-hidden="true">
      <svg viewBox="0 0 320 170" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linecap="round" stroke-linejoin="round">
        <rect x="44" y="24" width="140" height="112" rx="6" fill="#fffdf4" stroke="#c9b491"/>
        <rect x="58" y="40" width="50" height="6" rx="3" fill="#f2c9c1" stroke="none"/>
        <path d="M58 70h96M58 92h70M58 114h48" stroke="#d8c9a6"/>
        <circle cx="176" cy="60" r="26" fill="#f7e3a8" stroke="#d9bf7d"/>
        <path d="M176 48v14M170 55h12" stroke="#b5534a"/>
        <path d="M36 148h150" stroke="#c9b491"/>
        <path d="M206 148c0-13 9-22 20-22s20 9 20 22" fill="#fffdf4" stroke="#c9b491"/>
      </svg>
    </div>
    <div class="quote">别急，慢慢来就好</div>
    <ul class="features">
      <li><span class="fi">🔑</span>密保答案加盐哈希，不存明文</li>
      <li><span class="fi">⏱</span>同一账号 15 分钟内最多尝试 6 次，超出将暂时锁定</li>
    </ul>
  </aside>

  <section class="auth-form">
    <div class="auth-tabs" role="tablist">
      <a class="on" href="/recover" aria-current="page">找回密码</a>
      <a href="/login">返回登录</a>
    </div>

    <div id="step1">
      <form id="form1">
        <label>账号<span class="req">*</span></label>
        <div class="field">
          <span class="fico" aria-hidden="true">👤</span>
          <input id="user" autocomplete="username" maxlength="32" placeholder="请输入账号" aria-label="账号" required>
        </div>
        <button type="submit" class="primary">下一步</button>
      </form>
      <div class="msg" id="msg1"></div>
    </div>

    <div id="step2" class="hidden">
      <div class="qbox" id="question"></div>
      <form id="form2">
        <label>密保答案</label>
        <div class="field">
          <span class="fico" aria-hidden="true">✎</span>
          <input id="answer" autocomplete="off" maxlength="64" placeholder="不区分大小写" aria-label="密保答案" required>
        </div>
        <label>新密码</label>
        <div class="field">
          <span class="fico" aria-hidden="true">🔒</span>
          <input id="pass" type="password" autocomplete="new-password" minlength="8" maxlength="64" placeholder="至少 8 位" aria-label="新密码" required>
        </div>
        <div class="strength"><i id="strengthBar"></i></div>
        <label>确认新密码</label>
        <div class="field">
          <span class="fico" aria-hidden="true">🔒</span>
          <input id="pass2" type="password" autocomplete="new-password" minlength="8" maxlength="64" placeholder="再输一次" aria-label="确认新密码" required>
        </div>
        <button type="submit" class="primary">重设密码</button>
      </form>
      <div class="msg" id="msg2"></div>
    <div style="font-size:11.5px;line-height:1.75;color:#8a7d63;margin:4px 0 6px">重设遇到问题？<b>密保答案不对</b> → 检查答案或稍后再试；<b>账号不存在/没有密保</b> → 联系管理员重置；<b>尝试次数过多</b> → 等 15 分钟；<b>连不上/超时</b> → 检查网络；<b>HTTP 5xx</b> → 稍后再试。</div>
    </div>

    <footer>数据存储于服务器，默认仅自己可见 · <a href="/plans">计划与场景模板</a> · <a href="/share">分享手账</a></footer>
  </section>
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
    var ctrl = (typeof AbortController !== "undefined") ? new AbortController() : null;
    var timer = ctrl ? setTimeout(function () { ctrl.abort(); }, 12000) : null;
    fetch("/api/recover/question?user=" + encodeURIComponent(account), { signal: ctrl ? ctrl.signal : undefined })
      .then(function (r) { return r.text().then(function (txt) { var d = {}; try { d = txt ? JSON.parse(txt) : {}; } catch (e) { d = {}; } return { ok: r.ok, status: r.status, data: d }; }); })
      .then(function (res) {
        if (timer) clearTimeout(timer);
        if (!res.ok) { msg1.textContent = res.status >= 500 ? ("服务器暂时忙不过来（HTTP " + res.status + "），请稍后再试") : (res.data.error || ("查询没成功（HTTP " + res.status + "），请检查后重试")); return; }
        if (!res.data.question) {
          msg1.textContent = "若该账号已注册且未设置密保，请联系管理员重置；已设置密保请核对账号后重试";
          return;
        }
        document.getElementById("question").textContent = "密保问题：" + res.data.question;
        document.getElementById("step1").classList.add("hidden");
        document.getElementById("step2").classList.remove("hidden");
      })
      .catch(function (err) {
        if (timer) clearTimeout(timer);
        msg1.textContent = (err && err.name === "AbortError") ? "请求超时：网络可能不稳，请检查网络后再试" : "连不上服务器：请检查网络/Wi-Fi 后再试；如果网络正常，可能是服务暂时不可达";
      });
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
    var ctrl = (typeof AbortController !== "undefined") ? new AbortController() : null;
    var timer = ctrl ? setTimeout(function () { ctrl.abort(); }, 12000) : null;
    fetch("/api/recover", { method: "POST", body: body, signal: ctrl ? ctrl.signal : undefined })
      .then(function (r) { return r.text().then(function (txt) { var d = {}; try { d = txt ? JSON.parse(txt) : {}; } catch (e) { d = {}; } return { ok: r.ok, status: r.status, data: d }; }); })
      .then(function (res) {
        if (timer) clearTimeout(timer);
        if (!res.ok) {
          var m;
          if (res.status === 429) m = res.data.error || "尝试次数过多，请 15 分钟后再试";
          else if (res.status >= 500) m = "服务器暂时忙不过来（HTTP " + res.status + "），不是你操作的问题，请稍后再试";
          else m = res.data.error || ("重设没成功（HTTP " + res.status + "），请检查后重试");
          msg2.textContent = m;
          return;
        }
        msg2.className = "msg ok";
        msg2.textContent = "密码已重设，正在跳转登录…";
        setTimeout(function () { location.href = "/login"; }, 1200);
      })
      .catch(function (err) {
        if (timer) clearTimeout(timer);
        msg2.textContent = (err && err.name === "AbortError") ? "请求超时：网络可能不稳，请检查网络后再试" : "连不上服务器：请检查网络/Wi-Fi 后再试；如果网络正常，可能是服务暂时不可达";
      });
  });
})();
</script>
</body>
</html>
)HTML";


std::string nowText() {
    std::time_t t = std::time(nullptr);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%04d-%02d-%02d %02d:%02d:%02d",
                  tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday,
                  tm.tm_hour, tm.tm_min, tm.tm_sec);
    return std::string(buf);
}

// ---------------- 输入校验 ----------------
bool strongEnoughPassword(const std::string& pass) {
    if (pass.size() < 8) return false;
    std::string lower;
    for (char c : pass) lower.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
    static const char* weak[] = {"12345678", "123456789", "password", "password1", "qwertyui",
                                 "11111111", "00000000", "abc12345", "iloveyou", "admin123",
                                 "1234abcd", "aaaaaaaa", "88888888"};
    for (const char* item : weak) {
        if (lower == item) return false;
    }
    bool allSame = true;
    for (char c : pass) {
        if (c != pass[0]) { allSame = false; break; }
    }
    return !allSame;
}

std::string extensionOf(const std::string& name) {
    const std::size_t dot = name.find_last_of('.');
    if (dot == std::string::npos) return "";
    std::string ext = name.substr(dot);
    for (char& c : ext) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return ext;
}

bool isImageExtension(const std::string& ext) {
    return ext == ".png" || ext == ".jpg" || ext == ".jpeg" || ext == ".gif" || ext == ".webp";
}

// 允许上传的扩展名白名单（不含 html/svg 等可执行脚本的类型）
bool isAllowedUploadExtension(const std::string& ext) {
    static const char* allowed[] = {".png", ".jpg", ".jpeg", ".gif", ".webp", ".pdf",
                                    ".txt", ".md", ".mp3", ".wav", ".ogg", ".m4a", ".flac"};
    for (const char* item : allowed) {
        if (ext == item) return true;
    }
    return false;
}

// 用魔数粗校验，防止改扩展名上传脚本
bool magicMatchesExtension(const std::string& ext, const std::string& data) {
    const unsigned char* p = reinterpret_cast<const unsigned char*>(data.data());
    const std::size_t n = data.size();
    if (ext == ".png") return n >= 8 && p[0] == 0x89 && p[1] == 'P' && p[2] == 'N' && p[3] == 'G';
    if (ext == ".jpg" || ext == ".jpeg") return n >= 3 && p[0] == 0xFF && p[1] == 0xD8 && p[2] == 0xFF;
    if (ext == ".gif") return n >= 4 && std::memcmp(p, "GIF8", 4) == 0;
    if (ext == ".webp") return n >= 12 && std::memcmp(p, "RIFF", 4) == 0 && std::memcmp(p + 8, "WEBP", 4) == 0;
    if (ext == ".pdf") return n >= 4 && std::memcmp(p, "%PDF", 4) == 0;
    if (ext == ".wav") return n >= 12 && std::memcmp(p, "RIFF", 4) == 0 && std::memcmp(p + 8, "WAVE", 4) == 0;
    if (ext == ".ogg") return n >= 4 && std::memcmp(p, "OggS", 4) == 0;
    if (ext == ".mp3") return (n >= 3 && std::memcmp(p, "ID3", 3) == 0) || (n >= 2 && p[0] == 0xFF && (p[1] & 0xE0) == 0xE0);
    if (ext == ".m4a") return n >= 12 && std::memcmp(p + 4, "ftyp", 4) == 0;
    if (ext == ".flac") return n >= 4 && std::memcmp(p, "fLaC", 4) == 0;
    return true; // txt / md 只看扩展名
}

std::string mediaHeaders(const std::string& ext, const std::string& name, bool forceDownload) {
    std::string headers;
    const bool inlineOk = isImageExtension(ext) && !forceDownload;
    headers += "Cache-Control: private, max-age=86400\r\n";
    headers += "X-Content-Type-Options: nosniff\r\n";
    headers += std::string("Content-Disposition: ") + (inlineOk ? "inline" : "attachment") +
               "; filename=\"" + name + "\"\r\n";
    return headers;
}
// ---------------- 手账搭子 ----------------
std::string buddyListFile(const std::string& dataPath) { return dirOf(dataPath) + TJ_SEP + "buddies.txt"; }
std::string blockListFile(const std::string& dataPath) { return dirOf(dataPath) + TJ_SEP + "blocks.txt"; }
std::string stampFile(const std::string& dataPath) { return dirOf(dataPath) + TJ_SEP + "stamps.txt"; }
std::string prefsFile(const std::string& dataPath) { return dirOf(dataPath) + TJ_SEP + "prefs.txt"; }
std::string lettersFile(const std::string& dataPath) { return dirOf(dataPath) + TJ_SEP + "letters.txt"; }

// ---------------- 随手记 / 碎碎念（轻量笔记） ----------------
// memos.txt 每行：id\tat\tmood\ttext（text 里的 \t 与换行转义）
struct MemoItem { std::string id, at, mood, text; };
std::string memosFile(const std::string& dataPath) { return dirOf(dataPath) + TJ_SEP + "memos.txt"; }
std::string memoEscape(const std::string& text) {
    std::string out;
    out.reserve(text.size() + 8);
    for (char c : text) {
        if (c == '\\') out += "\\\\";
        else if (c == '\n') out += "\\n";
        else if (c == '\t') out += "\\t";
        else if (c == '\r') continue;
        else out += c;
    }
    return out;
}
std::string memoUnescape(const std::string& text) {
    std::string out;
    out.reserve(text.size());
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (text[i] == '\\' && i + 1 < text.size()) {
            char n = text[++i];
            if (n == 'n') out += '\n';
            else if (n == 't') out += '\t';
            else if (n == '\\') out += '\\';
            else { out += '\\'; out += n; }
        } else {
            out += text[i];
        }
    }
    return out;
}
std::vector<MemoItem> loadMemos(const std::string& dataPath) {
    std::vector<MemoItem> items;
    std::ifstream in(memosFile(dataPath));
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        std::vector<std::string> parts;
        std::size_t start = 0;
        while (parts.size() < 3) {
            std::size_t tab = line.find('\t', start);
            if (tab == std::string::npos) { parts.push_back(line.substr(start)); start = line.size(); break; }
            parts.push_back(line.substr(start, tab - start));
            start = tab + 1;
        }
        if (start <= line.size()) parts.push_back(line.substr(start));
        if (parts.size() < 4) continue;
        MemoItem item;
        item.id = parts[0];
        item.at = parts[1];
        item.mood = parts[2];
        item.text = memoUnescape(parts[3]);
        if (item.id.empty() || item.text.empty()) continue;
        items.push_back(item);
    }
    return items;
}
void saveMemos(const std::string& dataPath, const std::vector<MemoItem>& items) {
    ScopedFileLock lock(memosFile(dataPath));
    std::ofstream out(memosFile(dataPath));
    for (const MemoItem& item : items) {
        out << item.id << "\t" << item.at << "\t" << item.mood << "\t" << memoEscape(item.text) << "\n";
    }
}
// ---------------- 分享图片临时链接（自动过期 + 可撤回；仅上传的分享图，不涉及任务数据） ----------------
struct ShareImageLink { std::string token, owner, file; std::int64_t createdAt = 0, expiresAt = 0; int views = 0; };
std::string shareImagesDir(const std::string& baseDir) { return baseDir + TJ_SEP + "share_images"; }
std::string shareLinksFile(const std::string& baseDir) { return shareImagesDir(baseDir) + TJ_SEP + "links.txt"; }
std::string formatUnixMinute(std::int64_t ts) {
    std::time_t t = static_cast<std::time_t>(ts);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%04d-%02d-%02d %02d:%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday, tm.tm_hour, tm.tm_min);
    return std::string(buf);
}
std::vector<ShareImageLink> loadShareLinks(const std::string& baseDir) {
    std::vector<ShareImageLink> links;
    std::ifstream in(shareLinksFile(baseDir));
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        std::vector<std::string> parts;
        std::size_t start = 0;
        for (int i = 0; i < 6; ++i) {
            std::size_t tab = line.find('\t', start);
            if (tab == std::string::npos) { parts.push_back(line.substr(start)); start = line.size(); break; }
            parts.push_back(line.substr(start, tab - start));
            start = tab + 1;
        }
        if (start < line.size()) parts.push_back(line.substr(start));
        if (parts.size() < 6) continue;
        ShareImageLink link;
        link.token = parts[0]; link.owner = parts[1];
        try { link.createdAt = std::stoll(parts[2]); link.expiresAt = std::stoll(parts[3]); link.views = std::stoi(parts[4]); } catch (...) { continue; }
        link.file = parts[5];
        if (link.token.empty() || link.file.empty()) continue;
        links.push_back(link);
    }
    return links;
}
void saveShareLinks(const std::string& baseDir, const std::vector<ShareImageLink>& links) {
    ensureDir(shareImagesDir(baseDir));
    ScopedFileLock lock(shareLinksFile(baseDir));
    std::ofstream out(shareLinksFile(baseDir));
    for (const ShareImageLink& l : links) out << l.token << "\t" << l.owner << "\t" << l.createdAt << "\t" << l.expiresAt << "\t" << l.views << "\t" << l.file << "\n";
}
std::string shareLinkJson(const ShareImageLink& l, std::int64_t now) {
    const std::int64_t left = l.expiresAt > now ? l.expiresAt - now : 0;
    return std::string("{\"token\":\"") + jsonEscape(l.token) + "\",\"url\":\"/s/" + jsonEscape(l.token) + ".png\",\"createdAt\":" +
           std::to_string(l.createdAt) + ",\"expiresAt\":" + std::to_string(l.expiresAt) + ",\"expiresIn\":" + std::to_string(left) +
           ",\"expiresLabel\":\"" + jsonEscape(formatUnixMinute(l.expiresAt)) + "\",\"views\":" + std::to_string(l.views) + "}";
}
std::string memoJson(const MemoItem& item) {
    return std::string("{\"id\":\"") + jsonEscape(item.id) + "\",\"at\":\"" + jsonEscape(item.at) +
           "\",\"mood\":\"" + jsonEscape(item.mood) + "\",\"text\":\"" + jsonEscape(item.text) + "\"}";
}

// prefs.txt: key=value；privacy=private|buddies（旧的 public 读取时归一为 buddies）
std::map<std::string, std::string> loadPrefs(const std::string& dataPath) {
    std::map<std::string, std::string> prefs;
    std::ifstream in(prefsFile(dataPath));
    std::string line;
    while (std::getline(in, line)) {
        const std::size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        prefs[line.substr(0, eq)] = trim(line.substr(eq + 1));
    }
    return prefs;
}

void savePrefs(const std::string& dataPath, const std::map<std::string, std::string>& prefs) {
    ScopedFileLock lock(prefsFile(dataPath));
    std::ofstream out(prefsFile(dataPath));
    for (const auto& item : prefs) out << item.first << "=" << item.second << "\n";
}

std::string privacyOf(const std::string& baseDir, const std::string& name) {
    const std::map<std::string, std::string> prefs =
        loadPrefs(userDataDir(baseDir, sanitizeUser(name)) + TJ_SEP + "tasks.txt");
    const std::map<std::string, std::string>::const_iterator it = prefs.find("privacy");
    if (it == prefs.end() || it->second.empty()) return "buddies";
    // 只保留两档：private / buddies；旧的 public 实际=仅搭子，统一归一
    return it->second == "private" ? "private" : "buddies";
}

// leaves.txt：每行一个 YYYY-MM-DD，提前预约的休息日（只能预约未来日期，不能事后补）。
// 它是连续节奏的“桥”：休息日不增加完成天数，但不断开连续；不属于任务，也不对外展示。
std::string leavesFile(const std::string& dataPath) { return dirOf(dataPath) + TJ_SEP + "leaves.txt"; }

std::vector<std::string> loadLeaveDays(const std::string& dataPath) {
    std::vector<std::string> leaves;
    std::ifstream in(leavesFile(dataPath));
    std::string line;
    const std::string keepFrom = localDateString(-1300);
    while (std::getline(in, line)) {
        line = trim(line);
        if (!isValidDate(line) || line < keepFrom) continue;
        leaves.push_back(line);
    }
    std::sort(leaves.begin(), leaves.end());
    leaves.erase(std::unique(leaves.begin(), leaves.end()), leaves.end());
    return leaves;
}

bool saveLeaveDays(const std::string& dataPath, const std::vector<std::string>& leaves) {
    ScopedFileLock lock(leavesFile(dataPath));
    std::ofstream out(leavesFile(dataPath));
    if (!out) return false;
    for (const std::string& day : leaves) out << day << "\n";
    return static_cast<bool>(out);
}

// letters.txt 每行：from\tyyyy-mm-dd\tstyle\ttext（text 里的换行用 \n 转义）
std::vector<std::string> loadLetters(const std::string& dataPath) {
    std::vector<std::string> lines;
    std::ifstream in(lettersFile(dataPath));
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty()) lines.push_back(line);
    }
    return lines;
}

bool appendLetter(const std::string& dataPath, const std::string& record) {
    ScopedFileLock lock(lettersFile(dataPath));
    std::ofstream out(lettersFile(dataPath), std::ios::app);
    if (!out) return false;
    out << record << "\n";
    return static_cast<bool>(out);
}


std::vector<std::string> loadBuddyNames(const std::string& dataPath) {
    std::vector<std::string> names;
    std::ifstream in(buddyListFile(dataPath));
    std::string line;
    while (std::getline(in, line)) {
        line = trim(line);
        if (!line.empty()) names.push_back(line);
    }
    return names;
}

bool saveBuddyNames(const std::string& dataPath, const std::vector<std::string>& names) {
    ScopedFileLock lock(buddyListFile(dataPath));
    std::ofstream out(buddyListFile(dataPath));
    if (!out) return false;
    for (const std::string& name : names) out << name << "\n";
    return static_cast<bool>(out);
}

// 只泄露“今天完成几项、连续几天”，不暴露任何任务内容
std::vector<std::string> loadBlockedNames(const std::string& dataPath) {
    std::vector<std::string> names;
    std::ifstream in(blockListFile(dataPath));
    std::string line;
    while (std::getline(in, line)) {
        line = trim(line);
        if (!line.empty()) names.push_back(line);
    }
    return names;
}

bool saveBlockedNames(const std::string& dataPath, const std::vector<std::string>& names) {
    ScopedFileLock lock(blockListFile(dataPath));
    std::ofstream out(blockListFile(dataPath));
    if (!out) return false;
    for (const std::string& name : names) out << name << "\n";
    return static_cast<bool>(out);
}
struct BuddyState {
    std::string name;
    int today = 0;
    int streak = 0;
};

BuddyState buddyStateOf(const std::string& baseDir, const std::string& name) {
    BuddyState state;
    state.name = name;
    TaskManager tm;
    const std::string path = userDataDir(baseDir, sanitizeUser(name)) + TJ_SEP + "tasks.txt";
    if (!tm.load(path)) return state;

    const std::string todayStr = localDateString();
    std::set<std::string> days;
    for (const Task& task : tm.sorted(SortMode::Id)) {
        if (task.doneAt.empty()) continue;
        if (task.doneAt == todayStr) ++state.today;
        days.insert(task.doneAt);
    }
    for (int offset = 0; offset < 400; ++offset) {
        if (days.find(localDateString(-offset)) == days.end()) break;
        ++state.streak;
    }
    return state;
}

// stamps.txt 每行：from\tyyyy-mm-dd\tkind
std::vector<std::string> loadStampLines(const std::string& targetDataPath) {
    std::vector<std::string> lines;
    std::ifstream in(stampFile(targetDataPath));
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty()) lines.push_back(line);
    }
    return lines;
}

bool writeStampLines(const std::string& targetDataPath, const std::vector<std::string>& lines) {
    ScopedFileLock lock(stampFile(targetDataPath));
    std::ofstream out(stampFile(targetDataPath));
    if (!out) return false;
    for (const std::string& line : lines) out << line << "\n";
    return static_cast<bool>(out);
}

// ---------------- 共享清单 ----------------
std::string sharedRoot(const std::string& baseDir, const std::string& owner) {
    return userDataDir(baseDir, sanitizeUser(owner)) + TJ_SEP + "shared";
}
std::string sharedListDir(const std::string& baseDir, const std::string& owner, const std::string& id) {
    return sharedRoot(baseDir, owner) + TJ_SEP + sanitizeName(id);
}
std::string sharedRefsFile(const std::string& dataPath) { return dirOf(dataPath) + TJ_SEP + "shared_refs.txt"; }

// meta.txt：第一行清单名，第二行所有者，第三行逗号分隔的成员
bool loadSharedMeta(const std::string& dir, std::string& name, std::string& owner,
                    std::vector<std::string>& members) {
    std::ifstream in(dir + TJ_SEP + "meta.txt");
    if (!in) return false;
    std::string nameLine, ownerLine, membersLine;
    if (!std::getline(in, nameLine)) return false;
    if (!std::getline(in, ownerLine)) return false;
    if (!std::getline(in, membersLine)) return false;
    name = nameLine;
    owner = ownerLine;
    members.clear();
    std::string token;
    for (char c : membersLine) {
        if (c == ',') {
            if (!token.empty()) members.push_back(token);
            token.clear();
        } else if (c != ' ') {
            token.push_back(c);
        }
    }
    if (!token.empty()) members.push_back(token);
    return true;
}

void saveSharedMeta(const std::string& dir, const std::string& name, const std::string& owner,
                    const std::vector<std::string>& members) {
    std::ofstream out(dir + TJ_SEP + "meta.txt");
    out << name << "\n" << owner << "\n";
    for (std::size_t i = 0; i < members.size(); ++i) {
        if (i) out << ",";
        out << members[i];
    }
    out << "\n";
}

std::vector<std::pair<std::string, std::string>> loadSharedRefs(const std::string& dataPath) {
    std::vector<std::pair<std::string, std::string>> refs;
    std::ifstream in(sharedRefsFile(dataPath));
    std::string line;
    while (std::getline(in, line)) {
        const std::size_t tab = line.find('\t');
        if (tab == std::string::npos) continue;
        refs.emplace_back(line.substr(0, tab), line.substr(tab + 1));
    }
    return refs;
}

void appendSharedRef(const std::string& dataPath, const std::string& owner, const std::string& id) {
    std::vector<std::pair<std::string, std::string>> refs = loadSharedRefs(dataPath);
    for (const auto& ref : refs) {
        if (ref.first == owner && ref.second == id) return;
    }
    ScopedFileLock lock(sharedRefsFile(dataPath));
    std::ofstream out(sharedRefsFile(dataPath), std::ios::app);
    out << owner << "\t" << id << "\n";
}

bool sharedAccess(const std::string& baseDir, const std::string& me, const std::string& owner,
                  const std::string& id, std::vector<std::string>& members) {
    std::string name, realOwner;
    if (!loadSharedMeta(sharedListDir(baseDir, owner, id), name, realOwner, members)) return false;
    if (realOwner != owner) return false;
    for (const std::string& member : members) {
        if (member == me) return true;
    }
    return false;
}

// notes.txt：任务号\t作者\t日期\t内容
std::vector<std::string> loadSharedNotes(const std::string& dir) {
    std::vector<std::string> lines;
    std::ifstream in(dir + TJ_SEP + "notes.txt");
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty()) lines.push_back(line);
    }
    return lines;
}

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

    // ---- 性能优化：把主页面拆成可长期缓存的 CSS/JS，并预计算 ETag ----
    auto fnv1aHex = [](const std::string& text) -> std::string {
        unsigned long long hash = 1469598103934665603ULL;
        for (unsigned char c : text) {
            hash ^= c;
            hash *= 1099511628211ULL;
        }
        char buf[24];
        std::snprintf(buf, sizeof(buf), "%016llx", hash);
        return std::string(buf);
    };
    std::string appCss, appJs, appPage, appCssHash, appJsHash, appPageHash;
    {
        std::string page = kIndexHtml;
        const std::size_t cs = page.find("<style>");
        const std::size_t ce = (cs == std::string::npos) ? std::string::npos : page.find("</style>", cs);
        if (cs != std::string::npos && ce != std::string::npos) {
            appCss = page.substr(cs + 7, ce - (cs + 7));
            appCssHash = fnv1aHex(appCss);
            page.replace(cs, ce + 8 - cs,
                         "<link rel=\"stylesheet\" href=\"/app.css?v=" + appCssHash + "\">");
        }
        const std::size_t js = page.find("<script>");
        const std::size_t je = (js == std::string::npos) ? std::string::npos : page.find("</script>", js);
        if (js != std::string::npos && je != std::string::npos) {
            appJs = page.substr(js + 8, je - (js + 8));
            appJsHash = fnv1aHex(appJs);
            page.replace(js, je + 9 - js,
                         "<script src=\"/app.js?v=" + appJsHash + "\" defer></script>");
        }
        if (multiUser) {
            const std::size_t at = page.find("<head>");
            if (at != std::string::npos) {
                page.insert(at + 6, "<script>window.TJ_MULTI=true;</script>");
            }
        }
        // 首屏优化：内联关键 CSS（首帧不等外部样式）+ 静态骨架屏
        const std::string criticalCss =
            "<style>"
            ":root{--desk:#e8dcc4;--paper:#fffdf4;--ink:#2b2a26;--ink-soft:#6d6656;--red:#9e4232;--rule:#e7ddc6;--line:#e3d8bd}"
            "*{box-sizing:border-box}"
            "body{margin:0;min-height:100vh;color:var(--ink);font:16px/1.85 \"KaiTi\",\"STKaiti\",\"楷体\",Georgia,serif;background-color:var(--desk)}"
            ".appbar{display:flex;align-items:center;gap:26px;padding:10px 26px;background:rgba(255,253,244,.97);border-bottom:1px solid #e7ddc6}"
            ".wrap{max-width:780px;margin:0 auto;position:relative;z-index:1}"
            ".sheet{position:relative;background:var(--paper);border:1px solid #e3d8bd;border-radius:3px;padding:26px 30px 24px 46px;box-shadow:0 18px 34px -22px rgba(90,74,40,.5)}"
            ".skeleton-row{padding:14px 6px;border-bottom:1px dashed var(--rule)}"
            ".skeleton-line{height:11px;border-radius:4px;margin:6px 0;background:linear-gradient(90deg,#efe6cf 0%,#f8f0da 50%,#efe6cf 100%);background-size:200% 100%;animation:shimmer 1.3s linear infinite}"
            ".skeleton-line.w60{width:60%}.skeleton-line.w30{width:30%}"
            "@keyframes shimmer{0%{background-position:0 0}100%{background-position:-200% 0}}"
            "</style>";
        {
            // 关键样式放在外部 CSS 之前，保证 app.css 加载后可以正常覆盖
            const std::size_t linkAt = page.find("<link rel=\"stylesheet\"");
            if (linkAt != std::string::npos) {
                page.insert(linkAt, criticalCss);
            } else {
                const std::size_t he = page.find("</head>");
                if (he != std::string::npos) page.insert(he, criticalCss);
            }
            // 预加载主脚本，和样式并行下载
            const std::size_t he2 = page.find("</head>");
            if (he2 != std::string::npos) {
                page.insert(he2, "<link rel=\"preload\" as=\"script\" href=\"/app.js?v=" + appJsHash + "\">");
            }
            const std::string emptyList = "<ul id=\"tasks\"></ul>";
            const std::size_t ul = page.find(emptyList);
            if (ul != std::string::npos) {
                page.replace(ul, emptyList.size(),
                    "<ul id=\"tasks\">"
                    "<li class=\"skeleton-row\"><div class=\"skeleton-line w60\"></div><div class=\"skeleton-line w30\"></div></li>"
                    "<li class=\"skeleton-row\"><div class=\"skeleton-line w60\"></div><div class=\"skeleton-line w30\"></div></li>"
                    "<li class=\"skeleton-row\"><div class=\"skeleton-line w60\"></div><div class=\"skeleton-line w30\"></div></li>"
                    "</ul>");
            }
        }
        appPage = page;
        appPageHash = fnv1aHex(appPage);
    }
    TaskManager localManager;
    std::vector<Task> localTrash;
    if (localManager.load(localDataPath)) {
        std::cout << "Loaded " << localManager.size() << " task(s) from " << localDataPath << "\n";
        migrateRepeatTasks(localManager, localDataPath);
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
        std::string currentToken;
        {
            std::lock_guard<std::mutex> guard(sessionsMutex);
            if (multiUser) {
                const std::string cookies = headerValue(request, "Cookie:");
                const std::string token = cookieValue(cookies, "tj_session");
                if (!token.empty()) {
                    std::map<std::string, Session>::iterator it = sessions.find(token);
                    const std::int64_t nowTs = nowSeconds();
                    const std::int64_t idleLimit = 2 * 24 * 60 * 60; // 2 天不动就失效
                    if (it != sessions.end() && it->second.expires > nowTs) {
                        if (it->second.seen > 0 && nowTs - it->second.seen > idleLimit) {
                            sessions.erase(it); // 空闲超时
                        } else {
                            currentUser = it->second.user;
                            currentToken = token;
                            it->second.seen = nowTs;
                            it->second.expires = nowTs + kSessionTtl; // 滑动续期
                        }
                    }
                }
            }
        }
        const bool publicPath = (path == "/login" || path == "/register" || path == "/recover" || path == "/privacy" || path == "/plans" || path == "/share" || path.rfind("/s/", 0) == 0 || path == "/sitemap.xml" || path == "/robots.txt" || path == "/manifest.webmanifest" || path == "/icon.svg" || path == "/favicon.ico" || path == "/api/client-error" ||
                                 path == "/app.css" || path == "/app.js" || path == "/sw.js" || path == "/api/config" ||
                                 path == "/api/login" || path == "/api/register" ||
                                 path == "/api/recover" || path == "/api/recover/question");
        if (multiUser && currentUser.empty() && !publicPath) {
            if (path.rfind("/api/", 0) == 0) {
                respond(client, 401, "Unauthorized", "application/json", errorJson("login required"));
            } else if (path == "/" || path == "/index.html") {
                respond(client, 200, "OK", "text/html", kLoginHtml);
            } else {
                // 未知路径即使在未登录状态也返回 404，避免探测请求被兜成登录页
                respond(client, 404, "Not Found", "text/html",
                        "<!DOCTYPE html><html lang=\"zh-CN\"><head><meta charset=\"utf-8\"><title>404</title></head>"
                        "<body style=\"font:16px KaiTi,serif;background:#e8dcc4;display:grid;place-items:center;"
                        "height:100vh;margin:0\"><div style=\"background:#fffdf4;padding:30px 40px;"
                        "border:1px solid #e3d8bd\"><h1 style=\"color:#9e4232;margin:0\">404</h1>"
                        "<p>这张纸不在手账本里</p><p><a href=\"/\" style=\"color:#9e4232\">回首页</a></p>"
                        "</div></body></html>");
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
                    migrateRepeatTasks(managers[currentUser], dataPath);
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

        // 登录 / 注册 / 找回：同一 IP 每分钟最多 5 次
        const bool limitedPath = (path == "/api/login" || path == "/api/register" ||
                                  path == "/api/recover");
        if (limitedPath && !gRateLimiter.allow(clientAddress(request) + path, 5, 60)) {
            respond(client, 429, "Too Many Requests", "application/json",
                    errorJson("尝试太频繁了，请 1 分钟后再试"));
            shutdown(client, SD_SEND);
            closesocket(client);
            return;
        }

        // 写操作只接受 POST；GET 一律 405，避免被预取/爬虫/跨站触发
        if (method == "GET") {
            static const char* kWritePaths[] = {
                "/api/add",       "/api/done",   "/api/remove",  "/api/update",  "/api/subadd",
                "/api/subtoggle", "/api/subremove", "/api/notes", "/api/detach", "/api/spent",
                "/api/sticker",   "/api/tagadd", "/api/tagremove", "/api/review", "/api/restore", "/api/trash/purge",
                "/api/undo",      "/api/clear-done", "/api/decor/update", "/api/decor/remove",
                "/api/logout",    "/api/account/delete", "/api/buddy/add", "/api/buddy/remove", "/api/buddy/stamp", "/api/prefs", "/api/letter/send",
"/api/password", "/api/email/set", "/api/logout-all", "/api/reorder", "/api/shared/remind",
"/api/leave/add", "/api/leave/cancel"};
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
            path != "/api/login" && path != "/api/register" && path != "/api/recover" &&
            path != "/api/client-error") {
            const std::string cookieCsrf = cookieValue(headerValue(request, "Cookie:"), "tj_csrf");
            const std::string headerCsrf = headerValue(request, "X-CSRF:");
            if (cookieCsrf.empty() || cookieCsrf != headerCsrf) {
                respond(client, 403, "Forbidden", "application/json", errorJson("csrf blocked"), "X-CSRF-Failed: 1\r\n");
                shutdown(client, SD_SEND);
                closesocket(client);
                return;
            }
        }

        if (path == "/sw.js") {
            // Service Worker：静态资源缓存优先、页面网络优先并离线回退
            std::string sw = R"SW(const VERSION = ")SW";
            sw += appCssHash.substr(0, 8);
            sw += R"SW(";
const STATIC_CACHE = "tj-static-" + VERSION;
const PAGE_CACHE = "tj-page-" + VERSION;
const ASSETS = ["/app.css?v=)SW";
            sw += appCssHash;
            sw += R"SW(", "/app.js?v=)SW";
            sw += appJsHash;
            sw += R"SW("];
self.addEventListener("install", function (event) {
  self.skipWaiting();
  event.waitUntil(caches.open(STATIC_CACHE).then(function (cache) {
    return cache.addAll(ASSETS).catch(function () {});
  }));
});
self.addEventListener("activate", function (event) {
  event.waitUntil(caches.keys().then(function (keys) {
    return Promise.all(keys.map(function (key) {
      if (key !== STATIC_CACHE && key !== PAGE_CACHE) return caches.delete(key);
      return null;
    }));
  }).then(function () { return self.clients.claim(); }));
});
self.addEventListener("fetch", function (event) {
  var request = event.request;
  if (request.method !== "GET") return;
  var url = new URL(request.url);
  if (url.origin !== self.location.origin) return;
  if (url.pathname === "/sw.js" || url.pathname.indexOf("/api/") === 0 || url.pathname.indexOf("/attach") === 0) return;
  if (url.pathname === "/app.css" || url.pathname === "/app.js" ||
      url.pathname.indexOf("/sounds/") === 0 || url.pathname === "/favicon.ico") {
    event.respondWith(caches.match(request).then(function (hit) {
      if (hit) return hit;
      return fetch(request).then(function (res) {
        if (res && res.ok) {
          var copy = res.clone();
          caches.open(STATIC_CACHE).then(function (cache) { cache.put(request, copy); });
        }
        return res;
      });
    }));
    return;
  }
  if (request.mode === "navigate") {
    event.respondWith(fetch(request).then(function (res) {
      if (res && res.ok) {
        var copy = res.clone();
        caches.open(PAGE_CACHE).then(function (cache) { cache.put(request, copy); });
      }
      return res;
    }).catch(function () {
      return caches.match(request).then(function (hit) {
        return hit || caches.match("/") || new Response("离线中，稍后再试", { status: 503, headers: { "Content-Type": "text/plain; charset=utf-8" } });
      });
    }));
  }
});
)SW";
            respond(client, 200, "OK", "application/javascript", sw,
                    "Cache-Control: no-cache\r\nService-Worker-Allowed: /\r\n");
        } else if (path == "/app.css" || path == "/app.js") {
            const bool isCss = (path == "/app.css");
            const std::string& body = isCss ? appCss : appJs;
            const std::string& hash = isCss ? appCssHash : appJsHash;
            const std::string etag = "\"" + hash + "\"";
            const std::string inm = trim(headerValue(request, "If-None-Match:"));
            if (!inm.empty() && (inm == etag || inm == "W/" + etag)) {
                respond(client, 304, "Not Modified", isCss ? "text/css" : "application/javascript", "",
                        "ETag: " + etag + "\r\nCache-Control: public, max-age=31536000, immutable\r\n");
            } else {
                respond(client, 200, "OK", isCss ? "text/css" : "application/javascript", body,
                        "ETag: " + etag + "\r\nCache-Control: public, max-age=31536000, immutable\r\n");
            }
        } else if (path == "/api/config") {
            const bool inviteRequired = std::getenv("TJ_INVITE") != nullptr;
            respond(client, 200, "OK", "application/json",
                    std::string("{\"inviteRequired\":") + (inviteRequired ? "true" : "false") + "}");
        } else if (path == "/api/config") {
            const bool inviteRequired = std::getenv("TJ_INVITE") != nullptr;
            respond(client, 200, "OK", "application/json",
                    std::string("{\"inviteRequired\":") + (inviteRequired ? "true" : "false") + "}");
        } else if (path == "/favicon.ico") {
            respond(client, 200, "OK", "image/svg+xml",
                    "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 32 32\">"
                    "<rect width=\"32\" height=\"32\" rx=\"5\" fill=\"#fffdf4\" stroke=\"#9e4232\" stroke-width=\"2\"/>"
                    "<path d=\"M8 10h16M8 16h16M8 22h10\" stroke=\"#9e4232\" stroke-width=\"2.4\" stroke-linecap=\"round\"/>"
                    "</svg>");
        } else if (path == "/api/client-error") {
            const std::string body = readBody(client, request, contentLengthOf(request));
            if (!gRateLimiter.allow("clienterr:" + clientAddress(request), 30, 300)) {
                respond(client, 200, "OK", "application/json", "{\"ok\":false}");
            } else {
                const std::string dir = baseDir + TJ_SEP + "logs";
                ensureDir(dir);
                std::ofstream out(dir + TJ_SEP + "client-errors.txt", std::ios::app);
                if (out) {
                    out << nowText() << "\t" << clientAddress(request) << "\t" << escapeLine(body.substr(0, 600)) << "\n";
                }
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }        } else if (path == "/manifest.webmanifest") {
            respond(client, 200, "OK", "application/manifest+json; charset=utf-8",
                    "{\"name\":\"任务手账\",\"short_name\":\"任务手账\",\"description\":\"反焦虑的轻手账：写一件小事、记一句心情、做一张想发的卡片。\",\"start_url\":\"/\",\"scope\":\"/\",\"display\":\"standalone\",\"orientation\":\"portrait\",\"background_color\":\"#e8dcc4\",\"theme_color\":\"#e8dcc4\",\"lang\":\"zh-CN\",\"icons\":[{\"src\":\"/icon.svg\",\"sizes\":\"any\",\"type\":\"image/svg+xml\",\"purpose\":\"any\"}]}");
        } else if (path == "/icon.svg") {
            respond(client, 200, "OK", "image/svg+xml; charset=utf-8",
                    "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 512 512\"><rect width=\"512\" height=\"512\" rx=\"96\" fill=\"#fbf6ea\"/><rect x=\"40\" y=\"40\" width=\"432\" height=\"432\" rx=\"64\" fill=\"#fffdf4\" stroke=\"#a83a2a\" stroke-width=\"14\"/><path d=\"M132 176h248M132 256h248M132 336h160\" stroke=\"#8c2f22\" stroke-width=\"26\" stroke-linecap=\"round\"/><rect x=\"332\" y=\"330\" width=\"84\" height=\"84\" rx=\"16\" fill=\"none\" stroke=\"#a83a2a\" stroke-width=\"14\" transform=\"rotate(-8 374 372)\"/><circle cx=\"152\" cy=\"112\" r=\"12\" fill=\"#d39a3c\"/></svg>");
        } else if (path.rfind("/s/", 0) == 0) {
            // 公开临时分享图：/s/<token>.png（到期 410、撤回/不存在 404；不暴露任何任务数据）
            std::string token = path.substr(3);
            const std::size_t dot = token.find('.');
            if (dot != std::string::npos) token = token.substr(0, dot);
            bool safe = !token.empty() && token.size() <= 64;
            for (char c : token) {
                if (!(std::isalnum(static_cast<unsigned char>(c)) || c == '-' || c == '_')) { safe = false; break; }
            }
            const std::int64_t now = nowSeconds();
            std::vector<ShareImageLink> links = loadShareLinks(baseDir);
            if (!safe) {
                respond(client, 404, "Not Found", "text/html; charset=utf-8", "<!DOCTYPE html><html><head><meta charset=\"utf-8\"><title>链接不存在</title></head><body>链接不存在。</body></html>");
            } else {
                int found = -1;
                for (std::size_t i = 0; i < links.size(); ++i) if (links[i].token == token) { found = static_cast<int>(i); break; }
                if (found < 0) {
                    respond(client, 404, "Not Found", "text/html; charset=utf-8", "<!DOCTYPE html><html><head><meta charset=\"utf-8\"><title>链接不存在或已撤回</title></head><body style=\"font:16px KaiTi,serif;background:#e8dcc4;text-align:center;padding:40px\"><h2>这个分享链接不存在，或已被撤回</h2><p>可以找分享的人再要一张。</p></body></html>");
                } else if (links[static_cast<std::size_t>(found)].expiresAt <= now) {
                    respond(client, 410, "Gone", "text/html; charset=utf-8", "<!DOCTYPE html><html><head><meta charset=\"utf-8\"><title>链接已过期</title></head><body style=\"font:16px KaiTi,serif;background:#e8dcc4;text-align:center;padding:40px\"><h2>这个分享链接已经过期了</h2><p>临时链接会按设置自动失效；想再看这张图，可以找分享的人重新生成。</p></body></html>");
                } else {
                    std::string bytes;
                    if (!readFileBytes(shareImagesDir(baseDir) + TJ_SEP + links[static_cast<std::size_t>(found)].file, bytes) || bytes.empty()) {
                        respond(client, 404, "Not Found", "text/html; charset=utf-8", "<!DOCTYPE html><html><head><meta charset=\"utf-8\"><title>图片不存在</title></head><body>图片已经不在啦。</body></html>");
                    } else {
                        links[static_cast<std::size_t>(found)].views += 1;
                        saveShareLinks(baseDir, links);
                        respond(client, 200, "OK", "image/png", bytes, "Content-Disposition: inline; filename=\"taskjournal-share.png\"\r\nX-Robots-Tag: noindex, nofollow\r\n");
                    }
                }
            }
        } else if (path == "/plans") {
            respond(client, 200, "OK", "text/html; charset=utf-8", kPlansHtml);
        } else if (path == "/share") {
            respond(client, 200, "OK", "text/html; charset=utf-8", kShareHtml);
        } else if (path == "/sitemap.xml") {
            respond(client, 200, "OK", "application/xml; charset=utf-8", kSitemapXml);
        } else if (path == "/robots.txt") {
            respond(client, 200, "OK", "text/plain; charset=utf-8", kRobotsTxt);
        } else if (path == "/privacy") {
            respond(client, 200, "OK", "text/html; charset=utf-8", R"HTML(<!DOCTYPE html><html lang="zh-CN"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1"><title>隐私与数据说明 · 任务手账</title><style>
body{font:15px/1.9 "Noto Sans SC","PingFang SC","Microsoft YaHei",sans-serif;background:#e8dcc4;margin:0;padding:40px 16px;color:#2b2a26}
.card{max-width:700px;margin:0 auto;background:#fffdf4;border:1px solid #e3d8bd;padding:30px 34px;box-shadow:0 18px 34px -22px rgba(90,74,40,.6);border-radius:8px}
h1{font-family:"Noto Serif SC",serif;font-size:22px;color:#9e4232;margin:0 0 6px}
h2{font-family:"Noto Serif SC",serif;font-size:16px;margin:20px 0 4px;color:#5a3e2c}
h3{font-size:14px;margin:12px 0 2px;color:#6d5942}
p,li{color:#4a4438;margin:4px 0}
ul{padding-left:22px;margin:4px 0}
li{margin:3px 0}
.note{background:#FBF3E2;border:1px dashed #E3D2AE;border-radius:8px;padding:9px 12px;margin:10px 0;font-size:13px;line-height:1.8}
.updated{font-size:12px;color:#8a7d63;margin-bottom:8px}
a{color:#9e4232}
code{background:#F5EEDC;padding:1px 5px;border-radius:4px;font-size:12.5px}
</style></head><body><div class="card">
<h1>隐私与数据说明</h1>
<p class="updated">更新日期：2026-12-29 · 任务手账（反焦虑的轻手账）</p>
<div class="note">先说结论：这是<b>私有手账</b>。默认只有你自己能看到；我们<b>不接广告、不卖数据、不接第三方统计/画像 SDK</b>。只有你主动分享（寄给搭子、共写清单、派活、分享卡片、生成临时链接）时，对应内容才会被相关的人看到。</div>

<h2>一、数据存在哪里</h2>
<ul>
<li>你的账号、任务（含子任务/备注/标签/优先级/截止与周期）、每日复盘与心情、随手记（碎碎念）、假条（提前预约的休息日）、偏好设置、搭子与信件、共写清单、附件与贴纸，保存在<b>本站自己的云服务器</b>（单区域部署，不经过第三方云笔记/待办服务）。</li>
<li><b>假条（休息日）</b>：仅保存你提前预约的未来日期（独立文件 <code>leaves.txt</code>，每行一个日期）。每月最多 2 天，只能提前预约，不能当天补或事后补；休息日只用于连续节奏衔接，不增加完成天数，也不展示给搭子。到期前可撤回，到期后不能撤回；删除账号时一并删除。</li>
<li><b>桌角纸花与今日一页</b>：纸花成长值只记录「历史累计完成过的小事数的高水位」（存在偏好设置里，只增不减；删除/清空已完成任务不会让它缩小）；它只用于装饰和鼓励，不用于排行、不收费。日卡册（已收下的日期）只存在你这台设备的浏览器 localStorage，不上传服务器，清理浏览器数据会重置。</li>
<li>每个账号在自己的独立目录里；程序按登录账号隔离读取。</li>
<li><b>自动快照</b>：每次保存前，服务器会把当时的任务文件存一份到同目录的 <code>backups.txt</code>，同一天只存一次，最多保留最近 14 份。快照和你的数据在<b>同一台服务器</b>，只能防误操作/短时回看，<b>不能替代你导出的离线备份</b>。</li>
<li><b>本机离线快照</b>：浏览器 localStorage 里会留一份最近同步的任务，用于断网时只读查看；不上传到别处。</li>
<li><b>临时分享图</b>：只有你在分享页主动点「生成临时链接」并再次确认后，图片才会上传到服务器，保存在 <code>share_images</code>；到期（1 小时 / 24 小时 / 7 天）或你撤回后删除。不生成链接则只存在你的设备上。</li>
</ul>

<h2>二、会自动采集什么 / 不采集什么</h2>
<h3>只在你操作时保存</h3>
<ul>
<li>账号与登录：账号名、密码加盐哈希（不保存明文）、密保问题与答案哈希、邮箱（你绑定才存）、登录会话 Cookie（HttpOnly 会话 + CSRF 令牌）。</li>
<li>你写下的内容：任务、备注、复盘、随手记、标签、图片/附件、假条（预约休息日）、搭子名片、信件、共写内容、偏好设置。</li>
<li>防滥用：登录/注册/找回的短时尝试计数；分享链接的查看次数。</li>
</ul>
<h3>不会主动采集</h3>
<ul>
<li>不读取通讯录、相册、剪贴板、麦克风、摄像头、精确定位；没有这些权限请求。</li>
<li>不接第三方广告、第三方统计/分析、第三方崩溃上报 SDK；页面字体用系统自带字体，不请求外部字体服务。</li>
<li>不抓取点赞数/社交平台数据；「标记已发布」只是你自己在本机的记录。</li>
</ul>
<h3>需要如实说明的</h3>
<ul>
<li>和其他网站一样，服务器/反向代理可能记录常规访问日志（IP、时间、请求路径、User-Agent），仅用于安全防护与故障排查；我们未接入第三方分析，也不会把这些日志用于广告或用户画像。日志按服务器运维默认周期轮转，不长期保存。</li>
<li>站点管理员/运维在技术上能接触服务器文件；正常不会查看你的手账内容，排障时也只做必要范围检查；密码是加盐哈希，管理员看不到明文，但<b>你写下的任务/复盘不是端到端加密</b>。特别敏感的内容请别写进来。</li>
</ul>

<h2>三、保存多久</h2>
<ul>
<li>任务、复盘、随手记、信件、共写清单、偏好、附件等：<b>保留到你主动删除</b>（单条删除/清空回收站/删除账号）。</li>
<li>删除账号：会清理你的账号目录及任务、附件、信件、搭子关系、每日快照、随手记、假条、偏好等数据；同时登出所有会话。<b>删除后无法恢复</b>，请先导出备份。共写清单里由你写入的条目可能仍留在其他成员的清单中（需你主动删除）。</li>
<li>自动每日快照：最多最近 14 份，随账号删除；每日快照下载文件（.txt）只包含最近 14 份快照历史。</li>
<li>登录会话：长期不活跃自动失效；退出所有设备会立即使其它会话失效。</li>
<li>临时分享图：到期或撤回即删除；过期链接会返回「已过期」，不再显示图片。</li>
<li>本机离线快照/草稿：存在你的浏览器里，直到被新快照覆盖、你清理浏览器数据或退出登录清理。</li>
</ul>

<h2>四、哪些内容会被别人看到</h2>
<ul>
<li><b>完全私密</b>（新账号默认）：只有你自己能看到；搭子也看不到打卡。</li>
<li><b>仅搭子</b>：搭子可以看到你今天完成几项、是否在写，以及今日收到的印章数；<b>看不到具体任务和连续天数</b>（已不再向搭子展示）。没有公开主页、公开排行或公开打卡墙。</li>
<li><b>共写清单</b>：对清单成员可见；<b>派活</b>：任务会出现在对方手账里；<b>信件/明信片</b>：只有收件人可见；<b>同目标搭子名片</b>：你开启后，同目标的人能看到昵称、目标、一句话和是否在写；<b>「在写」</b>：非完全私密且有搭子时可被搭子看到。</li>
<li><b>分享手账/临时链接</b>：由你主动导出或上传；图片/文案一旦发出，对方可保存和转发，图片不能撤回或过期；临时链接在有效期内可被持链接者查看，到期或撤回即失效。导出前会列出包含内容和风险并要你确认；公开版会尝试对手机号/校名/门牌等自动打码，但不会识别照片背景，请自己再看一眼。</li>
</ul>

<h2>五、数据安全与兜底建议</h2>
<ul>
<li>服务器端：密码加盐哈希、HttpOnly 会话、写操作 CSRF 校验、账号目录隔离、登录限流；但这些不等于绝对安全。</li>
<li>自动每日快照只能在同一台服务器上保底，<b>不能防服务器损坏/账号被删/误操作覆盖太久</b>。</li>
<li>建议：每月去「更多 → 备份与恢复」下载一次 <b>JSON 备份</b>（可再导入恢复）和 <b>纯文本备份 .txt</b>（人读/留档），放到你自己的电脑/网盘。</li>
<li>页面会按你的记录显示备份提醒；长期不提醒也请记得备份。</li>
</ul>

<h2>六、你能做什么</h2>
<ul>
<li>导出：更多 → 备份与导出（.md / .json / .txt / .ics / 每日快照历史）。</li>
<li>恢复：更多 → 导入任务 → 选择自己导出的 JSON 备份。</li>
<li>删除/更正：任务、备注、附件、随手记、信件等可自行删除；删除账号在「更多 → 账号设置」危险操作。</li>
<li>撤回：分享页「我的临时链接」可随时撤回；分享给搭子/寄信后不能撤回（发前有确认提醒）。</li>
</ul>

<h2>七、登录/保存出问题时怎么排查</h2>
<ul>
<li>提示「账号或密码不对」→ 检查账号大小写/密码；多次失败可稍后再试或走「找回密码」。</li>
<li>提示「尝试太频繁」→ 同一 IP 每分钟最多 5 次，等 1 分钟或 15 分钟再试。</li>
<li>提示「连不上服务器/请求超时」→ 检查网络/Wi-Fi；已输入的备注会存在本机草稿，联网后自动保存。</li>
<li>提示「服务器暂时忙不过来（HTTP 5xx）」→ 不是你的操作问题，稍后再试；如持续出现请联系站点管理员。</li>
</ul>

<h2>八、说明更新</h2>
<p>若数据实践有重大变化，会在站内提示并更新本页日期。继续使用即表示你了解以上说明。数据相关疑问可通过站点管理员反馈。</p>
<p style="margin-top:18px"><a href="/">返回首页</a></p>
</div></body></html>)HTML");        } else if (path == "/login") {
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
            } else if (path == "/api/register" && std::getenv("TJ_INVITE") != nullptr &&
                       trim(queryValue(form, "invite")) != std::getenv("TJ_INVITE")) {
                respond(client, 403, "Forbidden", "application/json", errorJson("邀请码不对"));
            } else if (!strongEnoughPassword(pass)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("密码至少 8 位，且不能用常见弱密码"));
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

                    // 新账号默认「完全私密」：只有自己能看到打卡，社恐也能安心用，之后随时可改
                    {
                        const std::string newDir = userDataDir(baseDir, sanitizeUser(key));
                        ensureDir(newDir);
                        std::map<std::string, std::string> newPrefs = loadPrefs(newDir + TJ_SEP + "tasks.txt");
                        if (newPrefs.find("privacy") == newPrefs.end()) newPrefs["privacy"] = "private";
                        savePrefs(newDir + TJ_SEP + "tasks.txt", newPrefs);
                    }

                    // 注册不自动登录，引导用户回登录页
                    respond(client, 200, "OK", "application/json", "{\"ok\":true}");
                }
            } else {
                const std::map<std::string, std::pair<std::string, std::string>>::const_iterator it =
                    users.find(key);
                if (gRateLimiter.count("bad:" + key, 900) >= 6) {
                    respond(client, 429, "Too Many Requests", "application/json",
                            errorJson("失败次数过多，请 15 分钟后再试"));
                } else if (it == users.end() || !verifyPassword(it->second.first, pass, it->second.second)) {
                    gRateLimiter.note("bad:" + key);
                    const int badLeft = 6 - static_cast<int>(gRateLimiter.count("bad:" + key, 900));
                    respond(client, 401, "Unauthorized", "application/json",
                            errorJson("账号或密码不对" + (badLeft > 0 ? "（还可尝试 " + std::to_string(badLeft) + " 次）" : "")));
                } else {
                    // 老格式哈希顺手升级成多轮拉伸
                    if (passwordNeedsUpgrade(it->second.second)) {
                        users[key] = std::make_pair(it->second.first, stretchHash(it->second.first, pass));
                        saveUsersFile(baseDir, users);
                    }
                    const std::string token = randomToken();
                    const std::int64_t expires = nowSeconds() + kSessionTtl;
                    sessions[token] = Session{key, expires, nowSeconds()};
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
            } else if (gRateLimiter.count("rec:" + key, 900) >= 6) {
                respond(client, 429, "Too Many Requests", "application/json",
                        errorJson("尝试次数过多，请 15 分钟后再试"));
            } else if (!verifyPassword(it->second.salt, answer, it->second.hash)) {
                gRateLimiter.note("rec:" + key);
                const int recLeft = 6 - static_cast<int>(gRateLimiter.count("rec:" + key, 900));
                respond(client, 400, "Bad Request", "application/json",
                        errorJson("密保答案不对" + (recLeft > 0 ? "（还可尝试 " + std::to_string(recLeft) + " 次）" : "")));
            } else if (path == "/api/register" && std::getenv("TJ_INVITE") != nullptr &&
                       trim(queryValue(form, "invite")) != std::getenv("TJ_INVITE")) {
                respond(client, 403, "Forbidden", "application/json", errorJson("邀请码不对"));
            } else if (!strongEnoughPassword(pass)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("新密码至少 8 位，且不能用常见弱密码"));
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
            // 页面已预生成；仅做 ETag 协商，未改动时回 304，重复访问几乎零流量
            const std::string pageEtag = "\"" + appPageHash + "\"";
            const std::string inm = trim(headerValue(request, "If-None-Match:"));
            if (!inm.empty() && (inm == pageEtag || inm == "W/" + pageEtag)) {
                respond(client, 304, "Not Modified", "text/html", "",
                        "ETag: " + pageEtag + "\r\nCache-Control: no-cache\r\n");
            } else {
                respond(client, 200, "OK", "text/html", appPage,
                        "ETag: " + pageEtag + "\r\nCache-Control: no-cache\r\n");
            }
        } else if (path == "/api/tasks") {
            const std::string sortKey = toLower(queryValue(query, "sort", "id"));
            SortMode mode = SortMode::Id;
            if (sortKey == "priority") mode = SortMode::Priority;
            else if (sortKey == "date") mode = SortMode::DueDate;

            const bool customOrder = (sortKey == "custom");
            std::vector<Task> tasks = customOrder ? manager.inFileOrder() : manager.sorted(mode);
            const std::string keyword = toLower(queryValue(query, "q"));
            if (!keyword.empty()) {
                tasks.erase(std::remove_if(tasks.begin(), tasks.end(), [&](const Task& task) {
                    return toLower(task.title).find(keyword) == std::string::npos;
                }), tasks.end());
            }
            std::string tasksToday = trim(queryValue(query, "today"));
            if (!isIsoDateString(tasksToday)) tasksToday = localDateString();
            tasks.erase(std::remove_if(tasks.begin(), tasks.end(), [&](const Task& task) {
                return isFutureRepeatHidden(task, tasksToday);
            }), tasks.end());
            respond(client, 200, "OK", "application/json", tasksToJson(tasks));
        } else if (path == "/api/bootstrap") {
            // 首屏聚合接口：一次请求拿齐 任务 + 统计 + 装饰，减少首屏往返
            const std::string sortKey = toLower(queryValue(query, "sort", "id"));
            SortMode mode = SortMode::Id;
            if (sortKey == "priority") mode = SortMode::Priority;
            else if (sortKey == "date") mode = SortMode::DueDate;
            const bool customOrder = (sortKey == "custom");
            std::vector<Task> tasks = customOrder ? manager.inFileOrder() : manager.sorted(mode);
            const std::string keyword = toLower(queryValue(query, "q"));
            if (!keyword.empty()) {
                tasks.erase(std::remove_if(tasks.begin(), tasks.end(), [&](const Task& task) {
                    return toLower(task.title).find(keyword) == std::string::npos;
                }), tasks.end());
            }
            std::string clientToday = trim(queryValue(query, "today"));
            bool todayOk = clientToday.size() == 10 && clientToday[4] == '-' && clientToday[7] == '-';
            for (int i = 0; todayOk && i < 10; ++i) {
                if (i == 4 || i == 7) continue;
                if (!std::isdigit(static_cast<unsigned char>(clientToday[i]))) todayOk = false;
            }
            const std::string serverToday = localDateString();
            if (!todayOk) clientToday = serverToday;
            int dayShift = 0;
            if (clientToday != serverToday) dayShift = clientToday > serverToday ? 1 : -1;
            std::vector<std::pair<std::string, int>> days;
            for (int i = 363; i >= 0; --i) days.emplace_back(localDateString(-i + dayShift), 0);
            tasks.erase(std::remove_if(tasks.begin(), tasks.end(), [&](const Task& task) {
                return isFutureRepeatHidden(task, clientToday);
            }), tasks.end());
            std::size_t totalDone = 0;
            std::size_t total = 0;
            long long focusSeconds = 0;
            for (const Task& task : manager.sorted(SortMode::Id)) {
                if (isFutureRepeatHidden(task, clientToday)) continue;
                ++total;
                focusSeconds += task.spent;
                if (task.doneAt.empty()) continue;
                ++totalDone;
                for (auto& day : days) {
                    if (day.first == task.doneAt) { ++day.second; break; }
                }
            }
            std::ostringstream stats;
            stats << "{\"today\":\"" << clientToday << "\",\"done\":" << totalDone
                  << ",\"total\":" << total << ",\"focus\":" << (focusSeconds / 60) << ",\"days\":[";
            for (std::size_t i = 0; i < days.size(); ++i) {
                if (i) stats << ',';
                stats << "{\"date\":\"" << days[i].first << "\",\"count\":" << days[i].second << "}";
            }
            stats << "]}";
            std::string body = tasksToJson(tasks);
            if (!body.empty() && body.back() == '}') body.pop_back();
            body += ",\"stats\":" + stats.str();
            body += ",\"decor\":" + decorJson(loadDecor(decorFile(dataPath)));
            body += "}";
            respond(client, 200, "OK", "application/json", body);
        } else if (path == "/api/reorder") {
            const std::string order = queryValue(query, "order");
            std::vector<int> ids;
            std::istringstream parts(order);
            std::string piece;
            while (std::getline(parts, piece, ',')) {
                int id = 0;
                if (parseInt(trim(piece), id)) ids.push_back(id);
            }
            if (ids.empty()) {
                respond(client, 400, "Bad Request", "application/json", errorJson("order 不能为空"));
            } else {
                std::string reorderToday = trim(queryValue(query, "today"));
                if (!isIsoDateString(reorderToday)) reorderToday = localDateString();
                std::set<int> given(ids.begin(), ids.end());
                for (const Task& t : manager.sorted(SortMode::Id)) {
                    if (!given.count(t.id) && isFutureRepeatHidden(t, reorderToday)) ids.push_back(t.id);
                }
                if (!manager.reorder(ids)) {
                    respond(client, 400, "Bad Request", "application/json", errorJson("顺序里必须包含全部任务"));
                } else {
                    saveTasksLocked(manager, dataPath);
                    respond(client, 200, "OK", "application/json", "{\"ok\":true}");
                }
            }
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
            std::string due = queryValue(query, "due");
            std::string target = queryValue(query, "target");
            if (target == "-") target.clear();
            const std::string repeat = queryValue(query, "repeat");
            // 周期任务没有截止日期和目标日期：即使传了也忽略
            if (!repeat.empty()) { due.clear(); target.clear(); }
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
            // 前端可传本地日期；服务器与用户跨时区时按 ±1 天对齐，避免跨日归属错误
            std::string clientToday = trim(queryValue(query, "today"));
            bool todayOk = clientToday.size() == 10 && clientToday[4] == '-' && clientToday[7] == '-';
            for (int i = 0; todayOk && i < 10; ++i) {
                if (i == 4 || i == 7) continue;
                if (!std::isdigit(static_cast<unsigned char>(clientToday[i]))) todayOk = false;
            }
            const std::string serverToday = localDateString();
            if (!todayOk) clientToday = serverToday;
            int dayShift = 0;
            if (clientToday != serverToday) dayShift = clientToday > serverToday ? 1 : -1;
            std::vector<std::pair<std::string, int>> days;
            for (int i = 363; i >= 0; --i) days.emplace_back(localDateString(-i + dayShift), 0);

            std::size_t total = 0;
            std::size_t totalDone = 0;
            long long focusSeconds = 0;
            std::size_t todayDone = 0;
            std::size_t todayTotal = 0;
            std::set<std::string> doneDates;
            for (const Task& task : manager.sorted(SortMode::Id)) {
                if (isFutureRepeatHidden(task, clientToday)) continue;
                ++total;
                focusSeconds += task.spent;
                const bool doneToday = task.doneAt == clientToday;
                const bool dueToday = task.due == clientToday;
                // 今日口径：今天完成的 ∪ 今天到期的 ∪ 还没做完、且没定日期或已逾期的（都算今天要面对的事）
                // 没有截止日的随手记不算「今日应完成」，避免给随手记加隐形期限；已过原定日期仍未完成、今天到期仍计入
                const bool waitingToday = !task.done && !task.due.empty() && task.due < clientToday;
                // 周期任务没有截止日期，不参与「今日应完成」；完成当天仍计入已完成
                if (doneToday || (task.repeat.empty() && (dueToday || waitingToday))) ++todayTotal;
                if (task.doneAt.empty()) continue;
                ++totalDone;
                doneDates.insert(task.doneAt);
                if (doneToday) ++todayDone;
                for (auto& day : days) {
                    if (day.first == task.doneAt) { ++day.second; break; }
                }
            }
            // 假条（提前预约的休息日）：只衔接连续，不增加完成天数；旧日期在 loadLeaveDays 中已裁剪
            const std::vector<std::string> leaves = loadLeaveDays(dataPath);
            const std::set<std::string> leaveDates(leaves.begin(), leaves.end());

            // 最佳连续：按完成日统计历史最长连续；预约的休息日视为衔接（不计数、不清零）
            std::size_t bestStreak = 0;
            std::size_t run = 0;
            for (int offset = 1199; offset >= 0; --offset) {
                const std::string day = localDateString(-offset + dayShift);
                if (doneDates.count(day)) {
                    ++run;
                    if (run > bestStreak) bestStreak = run;
                } else if (!leaveDates.count(day)) {
                    run = 0;
                }
            }
            // 连着写：从今天往回数；今天还没写不算断；休息日跳过但不计数
            std::size_t streak = 0;
            for (int offset = 0; offset < 1200; ++offset) {
                const std::string day = localDateString(-offset + dayShift);
                if (doneDates.count(day)) {
                    ++streak;
                } else if (leaveDates.count(day)) {
                    continue;
                } else if (offset == 0) {
                    continue;
                } else {
                    break;
                }
            }
            std::size_t done12w = 0;
            for (std::size_t i = days.size() > 84 ? days.size() - 84 : 0; i < days.size(); ++i) {
                done12w += days[i].second;
            }
            // 桌角纸花成长值：历史高水位，只增不减——删除/清空已完成任务不会让它枯萎
            std::map<std::string, std::string> plantPrefs = loadPrefs(dataPath);
            long long plantStored = 0;
            {
                const auto plantIt = plantPrefs.find("plantink");
                if (plantIt != plantPrefs.end()) {
                    try { plantStored = std::stoll(plantIt->second); } catch (...) {}
                }
            }
            const long long plantInk = std::max<long long>(plantStored, static_cast<long long>(totalDone));
            if (plantInk > plantStored) {
                plantPrefs["plantink"] = std::to_string(plantInk);
                savePrefs(dataPath, plantPrefs);
            }

            std::ostringstream out;
            out << "{\"today\":\"" << clientToday << "\",\"done\":" << totalDone
                << ",\"total\":" << total << ",\"focus\":" << (focusSeconds / 60)
                << ",\"todayDone\":" << todayDone << ",\"todayTotal\":" << todayTotal
                << ",\"done12w\":" << done12w << ",\"bestStreak\":" << bestStreak
                << ",\"streak\":" << streak << ",\"plantInk\":" << plantInk << ",\"leaves\":[";
            for (std::size_t i = 0; i < leaves.size(); ++i) {
                if (i) out << ',';
                out << "\"" << jsonEscape(leaves[i]) << "\"";
            }
            out << "]"
                << ",\"days\":[";            for (std::size_t i = 0; i < days.size(); ++i) {
                if (i) out << ',';
                out << "{\"date\":\"" << days[i].first << "\",\"count\":" << days[i].second << "}";
            }
            out << "]}";
            respond(client, 200, "OK", "application/json", out.str());
        } else if (path == "/api/leave/add" || path == "/api/leave/cancel") {
            // 假条：只能提前预约未来的休息日（不能当天补/事后补），每个自然月最多 2 天；未来日期可撤回
            const std::string date = trim(queryValue(query, "date"));
            std::string todayRef = trim(queryValue(query, "today"));
            if (!isValidDate(todayRef)) todayRef = localDateString();
            if (!isValidDate(date)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("日期格式不对"));
            } else if (date <= todayRef) {
                respond(client, 400, "Bad Request", "application/json",
                        errorJson(path == "/api/leave/add"
                                      ? "假条只能提前贴给未来的休息日；当天和过去不能补"
                                      : "已经到期的假条不能撤回"));
            } else {
                std::vector<std::string> leaves = loadLeaveDays(dataPath);
                if (path == "/api/leave/add") {
                    if (std::find(leaves.begin(), leaves.end(), date) != leaves.end()) {
                        respond(client, 400, "Bad Request", "application/json", errorJson("这一天已经贴过假条了"));
                    } else {
                        const std::string month = date.substr(0, 7);
                        int sameMonth = 0;
                        for (const std::string& day : leaves) {
                            if (day.substr(0, 7) == month) ++sameMonth;
                        }
                        if (sameMonth >= 2) {
                            respond(client, 400, "Bad Request", "application/json", errorJson("这个月的 2 张假条已经用完了"));
                        } else {
                            leaves.push_back(date);
                            std::sort(leaves.begin(), leaves.end());
                            if (!saveLeaveDays(dataPath, leaves)) {
                                respond(client, 500, "Internal Server Error", "application/json", errorJson("保存假条失败"));
                            } else {
                                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
                            }
                        }
                    }
                } else {
                    auto it = std::find(leaves.begin(), leaves.end(), date);
                    if (it == leaves.end()) {
                        respond(client, 404, "Not Found", "application/json", errorJson("没有找到这一天的假条"));
                    } else {
                        leaves.erase(it);
                        if (!saveLeaveDays(dataPath, leaves)) {
                            respond(client, 500, "Internal Server Error", "application/json", errorJson("保存假条失败"));
                        } else {
                            respond(client, 200, "OK", "application/json", "{\"ok\":true}");
                        }
                    }
                }
            }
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
        } else if (path == "/api/trash/purge") {
            const std::string indexText = trim(queryValue(query, "index"));
            if (indexText.empty()) {
                trash.clear(); // 清空回收站
            } else {
                int index = 0;
                if (!parseInt(indexText, index) || index < 0 ||
                    static_cast<std::size_t>(index) >= trash.size()) {
                    respond(client, 400, "Bad Request", "application/json", errorJson("invalid index"));
                    shutdown(client, SD_SEND);
                    closesocket(client);
                    return;
                }
                const std::size_t at = trash.size() - 1 - static_cast<std::size_t>(index);
                trash.erase(trash.begin() + static_cast<std::ptrdiff_t>(at));
            }
            saveTasksLocked(manager, dataPath);
            respond(client, 200, "OK", "application/json", "{\"ok\":true}");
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
                if (isFutureRepeatHidden(task, localDateString())) continue;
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
        } else if (path == "/api/backup-info") {
            // 自动每日快照的元信息（不返回内容）：份数/最新日期/体积；备份文件与数据同服务器
            std::string history;
            readFileBytes(dirOf(dataPath) + TJ_SEP + "backups.txt", history);
            std::vector<std::string> dates;
            std::size_t pos = 0;
            while ((pos = history.find("@@ ", pos)) != std::string::npos) {
                if (pos + 13 <= history.size()) {
                    std::string date = history.substr(pos + 3, 10);
                    if (isIsoDateString(date) && std::find(dates.begin(), dates.end(), date) == dates.end()) dates.push_back(date);
                }
                pos += 3;
            }
            std::sort(dates.begin(), dates.end());
            std::ostringstream out;
            out << "{\"ok\":true,\"count\":" << dates.size() << ",\"bytes\":" << history.size() << ",\"max\":14,\"latest\":\"" << (dates.empty() ? std::string() : dates.back()) << "\",\"dates\":[";
            for (std::size_t i = 0; i < dates.size(); ++i) { if (i) out << ","; out << "\"" << jsonEscape(dates[i]) << "\""; }
            out << "]}";
            respond(client, 200, "OK", "application/json", out.str());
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
        } else if (path == "/api/buddies") {
            std::ostringstream out;
            out << "{\"presence\":";
            std::vector<std::string> names;
            if (!currentUser.empty()) names = loadBuddyNames(dataPath);

            const std::string todayStr = localDateString();
            std::vector<std::string> mine = loadStampLines(dataPath);
            int presence = 0;
            std::ostringstream items;
            bool firstItem = true;
            for (const std::string& name : names) {
                if (users.find(name) == users.end()) continue; // 对方账号已注销
                const std::string privacy = privacyOf(baseDir, name);
                const bool hidden = (privacy == "private");
                const BuddyState state = hidden ? BuddyState{ name, -1, -1 } : buddyStateOf(baseDir, name);
                bool atDesk = false;
                std::string buddyGoal, buddyBio;
                if (!hidden) {
                    const std::map<std::string, std::string> bp2 = loadPrefs(userDataDir(baseDir, sanitizeUser(name)) + TJ_SEP + "tasks.txt");
                    auto offIt = bp2.find("offdesk");
                    const std::string buddyOff = offIt == bp2.end() ? std::string() : offIt->second;
                    bool focusingNow = false;
                    auto fIt = bp2.find("focusing");
                    if (fIt != bp2.end()) {
                        long long ts = atoll(fIt->second.c_str());
                        long long nowTs = static_cast<long long>(std::time(nullptr));
                        if (ts > 0 && nowTs >= ts && nowTs - ts <= 1800) focusingNow = true;
                    }
                    atDesk = buddyOff != todayStr && (state.today > 0 || focusingNow);
                    auto gIt = bp2.find("buddygoal"); if (gIt != bp2.end()) buddyGoal = gIt->second;
                    auto bIt = bp2.find("buddybio"); if (bIt != bp2.end()) buddyBio = bIt->second;
                }
                if (atDesk) ++presence;
                if (!firstItem) items << ",";
                firstItem = false;
                items << "{\"name\":\"" << jsonEscape(name) << "\""
                      << ",\"today\":" << state.today
                      << ",\"desk\":" << (atDesk ? "true" : "false");
                // 我有没有给 TA 盖过章、TA 今天收到几枚
                std::string myStamp;
                const std::vector<std::string> targetStamps =
                    loadStampLines(userDataDir(baseDir, sanitizeUser(name)) + TJ_SEP + "tasks.txt");
                int todayStamps = 0;
                int totalStamps = 0;
                for (const std::string& line : targetStamps) {
                    std::istringstream parts(line);
                    std::string from, day, kind;
                    if (!std::getline(parts, from, '\t')) continue;
                    if (!std::getline(parts, day, '\t')) continue;
                    if (!std::getline(parts, kind)) continue;
                    ++totalStamps;
                    ++totalStamps;
                    if (!hidden && day == todayStr) ++todayStamps;
                    if (from == currentUser && day == todayStr) myStamp = kind;
                }
                items << ",\"stamps\":" << todayStamps
                      << ",\"totalStamps\":" << totalStamps
                      << ",\"goal\":\"" << jsonEscape(buddyGoal) << "\""
                      << ",\"bio\":\"" << jsonEscape(buddyBio) << "\""
                      << ",\"mine\":\"" << jsonEscape(myStamp) << "\"}";
            }
            (void)mine;
            out << presence << ",\"items\":[" << items.str() << "]}";
            respond(client, 200, "OK", "application/json", out.str());
        } else if (path == "/api/buddies/discover") {
            if (!multiUser || currentUser.empty()) {
                respond(client, 401, "Unauthorized", "application/json", errorJson("login required"));
            } else {
                const std::string goal = trim(queryValue(query, "goal"));
                std::vector<std::string> mine = loadBuddyNames(dataPath);
                std::vector<std::string> blocked = loadBlockedNames(dataPath);
                const std::string todayStr = localDateString();
                int count = 0;
                std::ostringstream items;
                bool first = true;
                for (const auto& u : users) {
                    const std::string& name = u.first;
                    if (name == currentUser) continue;
                    if (std::find(mine.begin(), mine.end(), name) != mine.end()) continue;
                    if (std::find(blocked.begin(), blocked.end(), name) != blocked.end()) continue;
                    if (privacyOf(baseDir, name) == "private") continue;
                    std::map<std::string, std::string> bp = loadPrefs(userDataDir(baseDir, sanitizeUser(name)) + TJ_SEP + "tasks.txt");
                    auto dIt = bp.find("discover");
                    if (dIt == bp.end() || dIt->second != "1") continue;
                    std::string g = bp.count("buddygoal") ? bp["buddygoal"] : "";
                    std::string b = bp.count("buddybio") ? bp["buddybio"] : "";
                    if (g.empty()) continue;
                    if (!goal.empty() && g != goal) continue;
                    if (count >= 12) break;
                    bool atDesk = false;
                    auto oIt = bp.find("offdesk");
                    std::string off = oIt == bp.end() ? "" : oIt->second;
                    BuddyState st = buddyStateOf(baseDir, name);
                    bool focusingNow = false;
                    auto fIt = bp.find("focusing");
                    if (fIt != bp.end()) {
                        long long ts = atoll(fIt->second.c_str());
                        long long nowTs = static_cast<long long>(std::time(nullptr));
                        if (ts > 0 && nowTs >= ts && nowTs - ts <= 1800) focusingNow = true;
                    }
                    atDesk = off != todayStr && (st.today > 0 || focusingNow);
                    ++count;
                    if (!first) items << ",";
                    first = false;
                    items << "{\"name\":\"" << jsonEscape(name) << "\",\"goal\":\"" << jsonEscape(g) << "\",\"bio\":\"" << jsonEscape(b) << "\",\"desk\":" << (atDesk ? "true" : "false") << "}";
                }
                respond(client, 200, "OK", "application/json", "{\"items\":[" + items.str() + "],\"count\":" + std::to_string(count) + "}");
            }
        } else if (path == "/api/buddy/block") {
            const std::string name = trim(queryValue(query, "name"));
            if (!multiUser || currentUser.empty()) {
                respond(client, 401, "Unauthorized", "application/json", errorJson("login required"));
            } else if (name.empty() || name == currentUser) {
                respond(client, 400, "Bad Request", "application/json", errorJson("不能拉黑这个账号"));
            } else {
                std::vector<std::string> blocked = loadBlockedNames(dataPath);
                if (std::find(blocked.begin(), blocked.end(), name) == blocked.end()) {
                    blocked.push_back(name);
                    saveBlockedNames(dataPath, blocked);
                }
                std::vector<std::string> names = loadBuddyNames(dataPath);
                names.erase(std::remove(names.begin(), names.end(), name), names.end());
                saveBuddyNames(dataPath, names);
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (path == "/api/buddy/unblock") {
            const std::string name = trim(queryValue(query, "name"));
            std::vector<std::string> blocked = loadBlockedNames(dataPath);
            blocked.erase(std::remove(blocked.begin(), blocked.end(), name), blocked.end());
            saveBlockedNames(dataPath, blocked);
            respond(client, 200, "OK", "application/json", "{\"ok\":true}");
        } else if (path == "/api/buddy/add") {
            const std::string name = trim(queryValue(query, "name"));
            if (!multiUser || currentUser.empty()) {
                respond(client, 401, "Unauthorized", "application/json", errorJson("login required"));
            } else if (name == currentUser) {
                respond(client, 400, "Bad Request", "application/json", errorJson("不能加自己"));
            } else if (users.find(name) == users.end()) {
                respond(client, 400, "Bad Request", "application/json", errorJson("没有这个账号"));
            } else {
                // 手动加回被拉黑的人 = 解除拉黑，保持集邮册与信箱状态一致
                std::vector<std::string> blocked = loadBlockedNames(dataPath);
                if (std::find(blocked.begin(), blocked.end(), name) != blocked.end()) {
                    blocked.erase(std::remove(blocked.begin(), blocked.end(), name), blocked.end());
                    saveBlockedNames(dataPath, blocked);
                }
                std::vector<std::string> names = loadBuddyNames(dataPath);
                if (std::find(names.begin(), names.end(), name) == names.end()) {
                    names.push_back(name);
                    saveBuddyNames(dataPath, names);
                }
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (path == "/api/buddy/remove") {
            const std::string name = trim(queryValue(query, "name"));
            std::vector<std::string> names = loadBuddyNames(dataPath);
            names.erase(std::remove(names.begin(), names.end(), name), names.end());
            saveBuddyNames(dataPath, names);
            respond(client, 200, "OK", "application/json", "{\"ok\":true}");
        } else if (path == "/api/buddy/stamp") {
            const std::string name = trim(queryValue(query, "name"));
            const std::string kind = trim(queryValue(query, "kind"));
            const bool kindOk = (kind == "great" || kind == "fire" || kind == "hug");
            if (!multiUser || currentUser.empty()) {
                respond(client, 401, "Unauthorized", "application/json", errorJson("login required"));
            } else if (!kindOk) {
                respond(client, 400, "Bad Request", "application/json", errorJson("无效的印章"));
            } else if (users.find(name) == users.end() || name == currentUser) {
                respond(client, 400, "Bad Request", "application/json", errorJson("搭子不存在"));
            } else {
                const std::string targetDir = userDataDir(baseDir, sanitizeUser(name));
                ensureDir(targetDir);
                const std::string todayStr = localDateString();
                std::vector<std::string> lines = loadStampLines(targetDir + TJ_SEP + "tasks.txt");
                std::vector<std::string> kept;
                for (const std::string& line : lines) {
                    std::istringstream parts(line);
                    std::string from, day, stampKind;
                    if (!std::getline(parts, from, '\t')) continue;
                    if (!std::getline(parts, day, '\t')) continue;
                    if (!std::getline(parts, stampKind)) continue;
                    if (from == currentUser && day == todayStr) continue; // 今天盖过就替换
                    kept.push_back(line);
                }
                kept.push_back(currentUser + "\t" + todayStr + "\t" + kind);
                writeStampLines(targetDir + TJ_SEP + "tasks.txt", kept);
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (path == "/api/prefs") {
            std::map<std::string, std::string> prefs = loadPrefs(dataPath);
            const std::string wanted = trim(queryValue(query, "privacy"));
            if (!wanted.empty()) {
                if (wanted != "private" && wanted != "buddies" && wanted != "public") {
                    respond(client, 400, "Bad Request", "application/json", errorJson("privacy 取值不对"));
                    shutdown(client, SD_SEND);
                    closesocket(client);
                    return;
                }
                // 旧的 public 实际效果=仅搭子；统一存为 buddies，前端只展示两档
                prefs["privacy"] = wanted == "public" ? "buddies" : wanted;
                savePrefs(dataPath, prefs);
            }
            // 自定义标签列表（标签抽屉里新建、删除时维护；逗号或空格分隔）
            bool hasTagsParam = false;
            for (const auto& item : query) {
                if (item.first == "tags") { hasTagsParam = true; break; }
            }
            if (hasTagsParam) {
                std::string cleaned = queryValue(query, "tags");
                std::replace(cleaned.begin(), cleaned.end(), ',', ' ');
                std::istringstream parts(cleaned);
                std::string tag;
                std::vector<std::string> uniqueTags;
                std::string joined;
                while (parts >> tag) {
                    while (!tag.empty() && tag[0] == '#') tag.erase(tag.begin());
                    if (tag.empty()) continue;
                    if (tag.size() > 12) tag = tag.substr(0, 12);
                    if (std::find(uniqueTags.begin(), uniqueTags.end(), tag) != uniqueTags.end()) continue;
                    uniqueTags.push_back(tag);
                    if (uniqueTags.size() >= 20) break;
                    if (!joined.empty()) joined += ' ';
                    joined += tag;
                }
                prefs["tags"] = joined;
                savePrefs(dataPath, prefs);
            }
            // 外观偏好：纸面 / 字体 / 强调色（跨设备同步）
            auto saveAppearance = [&](const std::string& key, const std::vector<std::string>& allowed) {
                bool present = false;
                std::string value;
                for (const auto& item : query) {
                    if (item.first == key) { present = true; value = trim(item.second); break; }
                }
                if (!present) return;
                if (std::find(allowed.begin(), allowed.end(), value) == allowed.end()) return;
                prefs[key] = value;
                savePrefs(dataPath, prefs);
            };
            saveAppearance("paper", {"plain", "lined", "grid", "kraft", "white"});
            saveAppearance("font", {"hand", "print", "round"});
            saveAppearance("accent", {"red", "blue", "green", "warm", "mist"}); // 配色（含低饱和暖棕/雾蓝）
            saveAppearance("mark", {"dot", "heart", "clover", "paw", "star"});
            saveAppearance("lite", {"0", "1"});
            saveAppearance("hidestats", {"0", "1"});
            saveAppearance("hidedue", {"0", "1"});
            saveAppearance("discover", {"0", "1"});
            saveAppearance("foot", {"1", "26", "52"}); // 足迹/日历视图偏好：1周 / 6月 / 1年
            saveAppearance("fx", {"calm", "full", "off"}); // 完成反馈：克制划线 / 盖章 / 关闭动画
            saveAppearance("fs", {"m", "l", "xl"}); // 字号：标准 / 大 / 特大
            saveAppearance("roomy", {"0", "1"}); // 宽松留白
            saveAppearance("texture", {"0", "1"}); // 手账纸感纹理
            saveAppearance("datasaver", {"0", "1"}); // 省流量模式
            // 考试倒计时：name|YYYY-MM-DD（空值=清除）
            for (const auto& item : query) {
                if (item.first != "exam") continue;
                std::string value = trim(item.second);
                if (value.empty()) {
                    prefs.erase("exam");
                    savePrefs(dataPath, prefs);
                    break;
                }
                size_t bar = value.find("|");
                if (bar == std::string::npos || bar == 0 || bar > 24) break;
                std::string datePart = value.substr(bar + 1);
                bool dateOk = (datePart.size() == 10 && datePart.compare(4, 1, "-") == 0 && datePart.compare(7, 1, "-") == 0);
                for (size_t q = 0; dateOk && q < datePart.size(); ++q) {
                    if (q == 4 || q == 7) continue;
                    if (datePart[q] < 48 || datePart[q] > 57) dateOk = false;
                }
                if (dateOk) {
                    prefs["exam"] = value;
                    savePrefs(dataPath, prefs);
                }
                break;
            }
            // 搭子名片：buddygoal / buddybio（可空；限制长度，避免破坏 JSON/文件）
            for (const auto& item : query) {
                if (item.first == "buddygoal") {
                    std::string v = trim(item.second);
                    if (v.size() > 30) continue;
                    if (v.empty()) prefs.erase("buddygoal"); else prefs["buddygoal"] = v;
                    savePrefs(dataPath, prefs);
                    continue;
                }
                if (item.first == "buddybio") {
                    std::string v = trim(item.second);
                    if (v.size() > 96) continue;
                    if (v.empty()) prefs.erase("buddybio"); else prefs["buddybio"] = v;
                    savePrefs(dataPath, prefs);
                    continue;
                }
            }
            // 专注中：unix 时间戳（30 分钟内算「在写」；空值=清除）
            for (const auto& item : query) {
                if (item.first != "focusing") continue;
                std::string v = trim(item.second);
                if (v.empty()) {
                    prefs.erase("focusing");
                    savePrefs(dataPath, prefs);
                    break;
                }
                if (v.size() > 12) break;
                bool digitsOk = true;
                for (char ch : v) if (ch < 48 || ch > 57) digitsOk = false;
                if (digitsOk) {
                    prefs["focusing"] = v;
                    savePrefs(dataPath, prefs);
                }
                break;
            }
            // 手账桌「收工」'：记录今天已结束在场（空值=回到桌前）
            for (const auto& item : query) {
                if (item.first != "offdesk") continue;
                const std::string value = trim(item.second);
                if (value.empty()) {
                    prefs.erase("offdesk");
                    savePrefs(dataPath, prefs);
                } else if (value.size() == 10 && value[4] == '-' && value[7] == '-') {
                    prefs["offdesk"] = value;
                    savePrefs(dataPath, prefs);
                }
            }
            // 新手引导是否已看过（跨设备持久化，避免换浏览器/清缓存后重复弹出）
            for (const auto& item : query) {
                if (item.first != "guided") continue;
                const std::string value = trim(item.second);
                if (value == "0" || value == "1") {
                    prefs["guided"] = value;
                    savePrefs(dataPath, prefs);
                }
            }
            std::string privacy = "buddies";
            if (prefs.count("privacy") && !prefs["privacy"].empty()) privacy = prefs["privacy"] == "private" ? "private" : "buddies";
            std::string email;
            if (prefs.count("email")) email = prefs["email"];
            std::string tagList;
            if (prefs.count("tags")) tagList = prefs["tags"];
            std::string paperPref, fontPref, accentPref, guidedPref, offDeskPref, markPref, litePref, examPref, hideStatsPref, hideDuePref, buddyGoalPref, buddyBioPref, discoverPref, footPref, fxPref, fsPref, roomyPref, texturePref, dataSaverPref;
            if (prefs.count("paper") && !prefs["paper"].empty()) paperPref = prefs["paper"];
            if (prefs.count("font") && !prefs["font"].empty()) fontPref = prefs["font"];
            if (prefs.count("accent") && !prefs["accent"].empty()) accentPref = prefs["accent"];
            if (prefs.count("guided")) guidedPref = prefs["guided"];
            if (prefs.count("offdesk")) offDeskPref = prefs["offdesk"];
            if (prefs.count("mark")) markPref = prefs["mark"];
            if (prefs.count("lite")) litePref = prefs["lite"];
            if (prefs.count("exam")) examPref = prefs["exam"];
            if (prefs.count("hidestats")) hideStatsPref = prefs["hidestats"];
            if (prefs.count("hidedue")) hideDuePref = prefs["hidedue"];
            if (prefs.count("buddygoal")) buddyGoalPref = prefs["buddygoal"];
            if (prefs.count("buddybio")) buddyBioPref = prefs["buddybio"];
            if (prefs.count("discover")) discoverPref = prefs["discover"];
            if (prefs.count("foot") && (prefs["foot"] == "1" || prefs["foot"] == "26" || prefs["foot"] == "52")) footPref = prefs["foot"];
            if (prefs.count("fx") && (prefs["fx"] == "calm" || prefs["fx"] == "full" || prefs["fx"] == "off")) fxPref = prefs["fx"];
            if (prefs.count("fs") && (prefs["fs"] == "m" || prefs["fs"] == "l" || prefs["fs"] == "xl")) fsPref = prefs["fs"];
            if (prefs.count("roomy") && (prefs["roomy"] == "0" || prefs["roomy"] == "1")) roomyPref = prefs["roomy"];
            if (prefs.count("texture") && (prefs["texture"] == "0" || prefs["texture"] == "1")) texturePref = prefs["texture"];
            if (prefs.count("datasaver") && (prefs["datasaver"] == "0" || prefs["datasaver"] == "1")) dataSaverPref = prefs["datasaver"];
            if (prefs.count("exam")) examPref = prefs["exam"];
            if (prefs.count("hidestats")) hideStatsPref = prefs["hidestats"];
            if (prefs.count("hidedue")) hideDuePref = prefs["hidedue"];
            if (prefs.count("buddygoal")) buddyGoalPref = prefs["buddygoal"];
            if (prefs.count("buddybio")) buddyBioPref = prefs["buddybio"];
            if (prefs.count("discover")) discoverPref = prefs["discover"];
            respond(client, 200, "OK", "application/json",
                    "{\"privacy\":\"" + jsonEscape(privacy) + "\",\"email\":\"" + jsonEscape(email) +
                    "\",\"tags\":\"" + jsonEscape(tagList) +
                    "\",\"paper\":\"" + jsonEscape(paperPref) +
                    "\",\"font\":\"" + jsonEscape(fontPref) +
                    "\",\"accent\":\"" + jsonEscape(accentPref) +
                    "\",\"guided\":\"" + jsonEscape(guidedPref) +
                    "\",\"offdesk\":\"" + jsonEscape(offDeskPref) +
                    "\",\"mark\":\"" + jsonEscape(markPref) +
                    "\",\"lite\":\"" + jsonEscape(litePref) +
                    "\",\"exam\":\"" + jsonEscape(examPref) +
                    "\",\"hidestats\":\"" + jsonEscape(hideStatsPref) +
                    "\",\"hidedue\":\"" + jsonEscape(hideDuePref) +
                    "\",\"buddygoal\":\"" + jsonEscape(buddyGoalPref) +
                    "\",\"buddybio\":\"" + jsonEscape(buddyBioPref) +
                    "\",\"discover\":\"" + jsonEscape(discoverPref) +
                    "\",\"exam\":\"" + jsonEscape(examPref) +
                    "\",\"hidestats\":\"" + jsonEscape(hideStatsPref) +
                    "\",\"hidedue\":\"" + jsonEscape(hideDuePref) +
                    "\",\"buddygoal\":\"" + jsonEscape(buddyGoalPref) +
                    "\",\"buddybio\":\"" + jsonEscape(buddyBioPref) +
                    "\",\"discover\":\"" + jsonEscape(discoverPref) +
                    "\",\"foot\":\"" + jsonEscape(footPref) +
                    "\",\"fx\":\"" + jsonEscape(fxPref) +
                    "\",\"fs\":\"" + jsonEscape(fsPref) +
                    "\",\"roomy\":\"" + jsonEscape(roomyPref) +
                    "\",\"texture\":\"" + jsonEscape(texturePref) +
                    "\",\"datasaver\":\"" + jsonEscape(dataSaverPref) +
                    "\",\"me\":\"" + jsonEscape(currentUser) + "\"}");
        } else if (path == "/api/letters") {
            std::ostringstream out;
            out << "{\"items\":[";
            const std::vector<std::string> lines = loadLetters(dataPath);
            const std::vector<std::string> blockedForLetters = loadBlockedNames(dataPath);
            bool firstLetter = true;
            for (const std::string& line : lines) {
                std::istringstream parts(line);
                std::string from, day, style, text;
                if (!std::getline(parts, from, '\t')) continue;
                if (!std::getline(parts, day, '\t')) continue;
                if (!std::getline(parts, style, '\t')) continue;
                if (!std::getline(parts, text)) continue;
                if (std::find(blockedForLetters.begin(), blockedForLetters.end(), from) != blockedForLetters.end()) continue;
                if (!firstLetter) out << ",";
                firstLetter = false;
                out << "{\"from\":\"" << jsonEscape(from) << "\""
                    << ",\"date\":\"" << jsonEscape(day) << "\""
                    << ",\"style\":\"" << jsonEscape(style) << "\""
                    << ",\"mine\":" << (from == currentUser ? "true" : "false")
                    << ",\"text\":\"" << jsonEscape(unescapeLine(text)) << "\"}";
            }
            out << "]}";
            respond(client, 200, "OK", "application/json", out.str());
        } else if (path == "/api/letter/send") {
            std::string to = trim(queryValue(query, "to"));
            std::string text = queryValue(query, "text");
            std::string style = trim(queryValue(query, "style"));
            // 写给自己的私密信：to 传 @me / self / 自己的账号
            const bool selfLetter = (to == "@me" || to == "self" || to == currentUser);
            if (selfLetter) to = currentUser;
            std::vector<std::string> myBlockedSend = loadBlockedNames(dataPath);
            std::vector<std::string> theirBlockedSend;
            if (!selfLetter && users.find(to) != users.end()) theirBlockedSend = loadBlockedNames(userDataDir(baseDir, sanitizeUser(to)) + TJ_SEP + "tasks.txt");
            if (!multiUser || currentUser.empty()) {
                respond(client, 401, "Unauthorized", "application/json", errorJson("login required"));
            } else if (!selfLetter && users.find(to) == users.end()) {
                respond(client, 400, "Bad Request", "application/json", errorJson("收件人不存在"));
            } else if (!selfLetter && (std::find(myBlockedSend.begin(), myBlockedSend.end(), to) != myBlockedSend.end() || std::find(theirBlockedSend.begin(), theirBlockedSend.end(), currentUser) != theirBlockedSend.end())) {
                respond(client, 403, "Forbidden", "application/json", errorJson("这封信暂时寄不出去，先不打扰对方吧"));
            } else if (text.empty()) {
                respond(client, 400, "Bad Request", "application/json", errorJson("写点内容再寄"));
            } else if (!selfLetter && privacyOf(baseDir, to) == "private") {
                respond(client, 403, "Forbidden", "application/json", errorJson("对方开启了完全私密，暂时收不到信"));
            } else {
                // 信纸「随机 / 都行」：没选或选了随机就按日期轮换一种
                if (style != "postcard" && style != "kraft" && style != "letter") {
                    static const char* kStyles[] = {"postcard", "kraft", "letter"};
                    const std::time_t nowT = std::time(nullptr);
                    style = kStyles[static_cast<std::size_t>(nowT) % 3];
                }
                if (text.size() > 400) text.resize(400);
                const std::string targetDir = userDataDir(baseDir, sanitizeUser(to));
                ensureDir(targetDir);
                const std::string todayStr = localDateString();
                bool duplicated = false;
                // 写给自己的信不限次数；给搭子的信同一对好友每天最多一封，避免刷屏
                if (!selfLetter) {
                    for (const std::string& line : loadLetters(targetDir + TJ_SEP + "tasks.txt")) {
                        const std::size_t firstTab = line.find('\t');
                        if (firstTab == std::string::npos || line.substr(0, firstTab) != currentUser) continue;
                        const std::size_t secondTab = line.find('\t', firstTab + 1);
                        if (secondTab == std::string::npos) continue;
                        if (line.substr(firstTab + 1, secondTab - firstTab - 1) == todayStr) {
                            duplicated = true;
                            break;
                        }
                    }
                }
                if (duplicated) {
                    respond(client, 429, "Too Many Requests", "application/json", errorJson("今天已经给 TA 寄过一封了，明天再写吧"));
                } else {
                    appendLetter(targetDir + TJ_SEP + "tasks.txt",
                                 currentUser + "\t" + todayStr + "\t" + style + "\t" + escapeLine(text));
                    respond(client, 200, "OK", "application/json", "{\"ok\":true,\"self\":" + std::string(selfLetter ? "true" : "false") + "}");
                }
            }
        } else if (path == "/api/shared/create") {
            const std::string name = trim(queryValue(query, "name"));
            if (!multiUser || currentUser.empty()) {
                respond(client, 401, "Unauthorized", "application/json", errorJson("login required"));
            } else if (name.empty()) {
                respond(client, 400, "Bad Request", "application/json", errorJson("清单要有名字"));
            } else {
                const std::string id = randomToken().substr(0, 8);
                const std::string dir = sharedListDir(baseDir, currentUser, id);
                ensureDir(dir);
                saveSharedMeta(dir, name, currentUser, {currentUser});
                {
                    ScopedFileLock lock(sharedRoot(baseDir, currentUser) + TJ_SEP + "index.txt");
                    std::ofstream index(sharedRoot(baseDir, currentUser) + TJ_SEP + "index.txt", std::ios::app);
                    index << id << "\n";
                }
                respond(client, 200, "OK", "application/json",
                        "{\"ok\":true,\"id\":\"" + id + "\",\"owner\":\"" + jsonEscape(currentUser) + "\"}");
            }
        } else if (path == "/api/shared/invite") {
            const std::string owner = trim(queryValue(query, "owner"));
            const std::string id = trim(queryValue(query, "id"));
            const std::string target = trim(queryValue(query, "user"));
            std::vector<std::string> members;
            if (!multiUser || currentUser.empty()) {
                respond(client, 401, "Unauthorized", "application/json", errorJson("login required"));
            } else if (owner != currentUser) {
                respond(client, 403, "Forbidden", "application/json", errorJson("只有创建者能邀请"));
            } else if (!sharedAccess(baseDir, currentUser, owner, id, members)) {
                respond(client, 404, "Not Found", "application/json", errorJson("清单不存在"));
            } else if (target.empty() || users.find(target) == users.end() || target == currentUser) {
                respond(client, 400, "Bad Request", "application/json", errorJson("要邀请的账号不存在"));
            } else {
                std::string name, realOwner;
                loadSharedMeta(sharedListDir(baseDir, owner, id), name, realOwner, members);
                if (std::find(members.begin(), members.end(), target) == members.end()) {
                    members.push_back(target);
                    saveSharedMeta(sharedListDir(baseDir, owner, id), name, realOwner, members);
                    ensureDir(userDataDir(baseDir, sanitizeUser(target)));
                    appendSharedRef(userDataDir(baseDir, sanitizeUser(target)) + TJ_SEP + "tasks.txt",
                                    owner, id);
                }
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (path == "/api/shared/remind") {
            // 给清单里还没完成的搭子各寄一封提醒信（不走每日一封信额度，仅限清单成员）
            const std::string owner = trim(queryValue(query, "owner"));
            const std::string id = trim(queryValue(query, "id"));
            std::vector<std::string> members;
            if (!multiUser || currentUser.empty()) {
                respond(client, 401, "Unauthorized", "application/json", errorJson("login required"));
            } else if (!sharedAccess(baseDir, currentUser, owner, id, members)) {
                respond(client, 404, "Not Found", "application/json", errorJson("清单不存在或没有权限"));
            } else {
                std::string listName, realOwner;
                loadSharedMeta(sharedListDir(baseDir, owner, id), listName, realOwner, members);
                TaskManager sharedTasks;
                sharedTasks.load(sharedListDir(baseDir, owner, id) + TJ_SEP + "tasks.txt");
                int openCount = 0;
                for (const Task& task : sharedTasks.sorted(SortMode::Id)) {
                    if (!task.done) ++openCount;
                }
                if (openCount == 0) {
                    respond(client, 400, "Bad Request", "application/json", errorJson("清单里的任务都完成了，不用提醒啦"));
                } else {
                    int sent = 0;
                    const std::string text = "「" + (listName.empty() ? id : listName) + "」还有 " +
                                             std::to_string(openCount) + " 项没完成，一起收个尾吧";
                    for (const std::string& member : members) {
                        if (member == currentUser) continue;
                        if (users.find(member) == users.end()) continue;
                        if (privacyOf(baseDir, member) == "private") continue;
                        const std::string dir = userDataDir(baseDir, sanitizeUser(member));
                        ensureDir(dir);
                        appendLetter(dir + TJ_SEP + "tasks.txt",
                                     currentUser + "\t" + localDateString() + "\tdove\t" + escapeLine(text));
                        ++sent;
                    }
                    respond(client, 200, "OK", "application/json",
                            "{\"ok\":true,\"sent\":" + std::to_string(sent) + ",\"open\":" + std::to_string(openCount) + "}");
                }
            }
        } else if (path == "/api/shared/list") {
            std::ostringstream out;
            out << "{\"items\":[";
            bool firstList = true;
            if (multiUser && !currentUser.empty()) {
                std::vector<std::pair<std::string, std::string>> refs;
                // 自己创建的
                const std::string root = sharedRoot(baseDir, currentUser);
                refs.emplace_back(currentUser, ""); // 占位，稍后扫描
                refs.clear();
                for (const auto& ref : loadSharedRefs(dataPath)) refs.push_back(ref);
                // 扫描自己的 shared 目录
                {
                    std::vector<std::string> ownIds;
                    std::ifstream index(root + TJ_SEP + "index.txt");
                    std::string line;
                    while (std::getline(index, line)) {
                        line = trim(line);
                        if (!line.empty()) ownIds.push_back(line);
                    }
                    for (const std::string& id : ownIds) refs.emplace_back(currentUser, id);
                }
                for (const auto& ref : refs) {
                    std::string name, owner;
                    std::vector<std::string> members;
                    if (!loadSharedMeta(sharedListDir(baseDir, ref.first, ref.second), name, owner, members)) {
                        continue;
                    }
                    bool isMember = false;
                    for (const std::string& member : members) {
                        if (member == currentUser) isMember = true;
                    }
                    if (!isMember) continue;
                    TaskManager sharedTasks;
                    sharedTasks.load(sharedListDir(baseDir, ref.first, ref.second) + TJ_SEP + "tasks.txt");
                    std::size_t doneCount = 0;
                    const std::vector<Task> all = sharedTasks.sorted(SortMode::Id);
                    for (const Task& task : all) {
                        if (task.done) ++doneCount;
                    }
                    if (!firstList) out << ",";
                    firstList = false;
                    out << "{\"owner\":\"" << jsonEscape(ref.first) << "\""
                        << ",\"id\":\"" << jsonEscape(ref.second) << "\""
                        << ",\"name\":\"" << jsonEscape(name) << "\""
                        << ",\"total\":" << all.size()
                        << ",\"done\":" << doneCount
                        << ",\"members\":" << members.size()
                        << ",\"mine\":" << (ref.first == currentUser ? "true" : "false") << "}";
                }
            }
            out << "]}";
            respond(client, 200, "OK", "application/json", out.str());
        } else if (path == "/api/shared/tasks" || path == "/api/shared/add" ||
                   path == "/api/shared/done" || path == "/api/shared/remove" ||
                   path == "/api/shared/note") {
            const std::string owner = trim(queryValue(query, "owner"));
            const std::string id = trim(queryValue(query, "id"));
            std::vector<std::string> members;
            if (!multiUser || currentUser.empty()) {
                respond(client, 401, "Unauthorized", "application/json", errorJson("login required"));
                shutdown(client, SD_SEND);
                closesocket(client);
                return;
            }
            if (!sharedAccess(baseDir, currentUser, owner, id, members)) {
                respond(client, 404, "Not Found", "application/json", errorJson("清单不存在或没有权限"));
                shutdown(client, SD_SEND);
                closesocket(client);
                return;
            }
            const std::string dir = sharedListDir(baseDir, owner, id);
            const std::string tasksPath = dir + TJ_SEP + "tasks.txt";
            TaskManager sharedTasks;
            sharedTasks.load(tasksPath);

            if (path == "/api/shared/tasks") {
                std::ostringstream out;
                out << "{\"tasks\":" << tasksToJson(sharedTasks.sorted(SortMode::Id)).substr(std::string("{\"count\":0,\"tasks\":").size() - 1);
                // tasksToJson 返回 {"count":N,"tasks":[...]}，这里把内侧数组拼进响应
                out.str("");
                out << tasksToJson(sharedTasks.sorted(SortMode::Id));
                std::string body = out.str();
                const std::string key = "\"tasks\":";
                const std::size_t at = body.find(key);
                body = "{\"tasks\":" + body.substr(at + key.size());
                body.pop_back(); // 去掉最外层多余 '}'
                // 追加便利贴
                std::ostringstream notes;
                notes << ",\"notes\":[";
                bool firstNote = true;
                for (const std::string& line : loadSharedNotes(dir)) {
                    std::istringstream parts(line);
                    std::string taskId, from, day, text;
                    if (!std::getline(parts, taskId, '\t')) continue;
                    if (!std::getline(parts, from, '\t')) continue;
                    if (!std::getline(parts, day, '\t')) continue;
                    if (!std::getline(parts, text)) continue;
                    if (!firstNote) notes << ",";
                    firstNote = false;
                    notes << "{\"task\":" << (taskId.empty() ? "0" : taskId)
                          << ",\"from\":\"" << jsonEscape(from) << "\""
                          << ",\"date\":\"" << jsonEscape(day) << "\""
                          << ",\"mine\":" << (from == currentUser ? "true" : "false")
                    << ",\"text\":\"" << jsonEscape(unescapeLine(text)) << "\"}";
                }
                notes << "],\"me\":\"" << jsonEscape(currentUser) << "\"}";
                respond(client, 200, "OK", "application/json", body + notes.str());
            } else if (path == "/api/shared/add") {
                const std::string title = trim(queryValue(query, "title"));
                long priority = jsonGetInt("{\"priority\":" + queryValue(query, "priority", "2") + "}", "priority", 2);
                if (priority < 1 || priority > 3) priority = 2;
                const std::string due = queryValue(query, "due");
                if (title.empty()) {
                    respond(client, 400, "Bad Request", "application/json", errorJson("写点什么"));
                } else if (!sharedTasks.add(title, static_cast<Priority>(priority), due, "", "")) {
                    respond(client, 500, "Internal Server Error", "application/json", errorJson("添加失败"));
                } else {
                    const std::vector<Task> all = sharedTasks.sorted(SortMode::Id);
                    ScopedFileLock lock(tasksPath);
                    sharedTasks.save(tasksPath);
                    respond(client, 200, "OK", "application/json",
                            "{\"ok\":true,\"id\":" + std::to_string(all.empty() ? 0 : all.back().id) + "}");
                }
            } else if (path == "/api/shared/done") {
                int taskId = 0;
                parseInt(queryValue(query, "task"), taskId);
                const bool wasDone = sharedTasks.isDone(taskId);
                const bool ok = wasDone ? sharedTasks.markUndone(taskId) : sharedTasks.markDone(taskId);
                if (ok) {
                    // 记录是谁完成的，联名清单里显示「某某完成」
                    sharedTasks.removeTag(taskId, "by:" + currentUser);
                    if (!wasDone) sharedTasks.addTag(taskId, "by:" + currentUser);
                    ScopedFileLock lock(tasksPath);
                    sharedTasks.save(tasksPath);
                }
                respond(client, ok ? 200 : 400, ok ? "OK" : "Bad Request", "application/json",
                        ok ? "{\"ok\":true}" : errorJson("任务不存在"));
            } else if (path == "/api/shared/remove") {
                int taskId = 0;
                parseInt(queryValue(query, "task"), taskId);
                const bool ok = sharedTasks.remove(taskId);
                if (ok) {
                    ScopedFileLock lock(tasksPath);
                    sharedTasks.save(tasksPath);
                }
                respond(client, ok ? 200 : 400, ok ? "OK" : "Bad Request", "application/json",
                        ok ? "{\"ok\":true}" : errorJson("任务不存在"));
            } else { // note
                int taskId = 0;
                parseInt(queryValue(query, "task"), taskId);
                std::string text = trim(queryValue(query, "text"));
                if (text.empty()) {
                    respond(client, 400, "Bad Request", "application/json", errorJson("写点什么"));
                } else {
                    if (text.size() > 200) text.resize(200);
                    ScopedFileLock lock(dir + TJ_SEP + "notes.txt");
                    std::ofstream out(dir + TJ_SEP + "notes.txt", std::ios::app);
                    out << taskId << "\t" << currentUser << "\t" << localDateString() << "\t"
                        << escapeLine(text) << "\n";
                    respond(client, 200, "OK", "application/json", "{\"ok\":true}");
                }
            }
        } else if (path == "/api/dispatch") {
            const std::string to = trim(queryValue(query, "to"));
            const std::string title = trim(queryValue(query, "title"));
            const std::string due = queryValue(query, "due");
            if (!multiUser || currentUser.empty()) {
                respond(client, 401, "Unauthorized", "application/json", errorJson("login required"));
            } else if (users.find(to) == users.end() || to == currentUser) {
                respond(client, 400, "Bad Request", "application/json", errorJson("收件人不存在"));
            } else if (title.empty()) {
                respond(client, 400, "Bad Request", "application/json", errorJson("写点内容"));
            } else if (privacyOf(baseDir, to) == "private") {
                respond(client, 403, "Forbidden", "application/json", errorJson("对方开启了完全私密"));
            } else {
                const std::string targetDir = userDataDir(baseDir, sanitizeUser(to));
                ensureDir(targetDir);
                const std::string targetTasks = targetDir + TJ_SEP + "tasks.txt";
                TaskManager targetManager;
                targetManager.load(targetTasks);
                if (!targetManager.add(title, Priority::Medium, due, "", "")) {
                    respond(client, 500, "Internal Server Error", "application/json", errorJson("派发失败"));
                } else {
                    const std::vector<Task> all = targetManager.sorted(SortMode::Id);
                    const int newId = all.empty() ? 0 : all.back().id;
                    targetManager.addTag(newId, "派发:" + currentUser);
                    {
                        ScopedFileLock lock(targetTasks);
                        targetManager.save(targetTasks);
                    }
                    appendLetter(targetDir + TJ_SEP + "tasks.txt",
                                 currentUser + "\t" + localDateString() + "\tdove\t" +
                                     escapeLine("派给你一项任务：" + title));
                    respond(client, 200, "OK", "application/json",
                            "{\"ok\":true,\"id\":" + std::to_string(newId) + "}");
                }
            }
        } else if (path == "/api/password") {
            std::lock_guard<std::mutex> authGuard(sessionsMutex);
            const std::string body = readBody(client, request, contentLengthOf(request));
            const Query form = parseQuery(body);
            const std::string oldPass = queryValue(form, "old");
            const std::string newPass = queryValue(form, "new");
            const std::map<std::string, std::pair<std::string, std::string>>::const_iterator it =
                users.find(currentUser);
            if (currentUser.empty() || it == users.end()) {
                respond(client, 401, "Unauthorized", "application/json", errorJson("login required"));
            } else if (!verifyPassword(it->second.first, oldPass, it->second.second)) {
                respond(client, 403, "Forbidden", "application/json", errorJson("旧密码不对"));
            } else if (!strongEnoughPassword(newPass)) {
                respond(client, 400, "Bad Request", "application/json",
                        errorJson("新密码至少 8 位，且不能用常见弱密码"));
            } else {
                const std::string salt = randomToken().substr(0, 16);
                users[currentUser] = std::make_pair(salt, stretchHash(salt, newPass));
                saveUsersFile(baseDir, users);
                for (std::map<std::string, Session>::iterator s = sessions.begin(); s != sessions.end();) {
                    if (s->second.user == currentUser && s->first != currentToken) s = sessions.erase(s);
                    else ++s;
                }
                std::ofstream sout(sessionsFilePath(baseDir));
                for (const auto& item : sessions) {
                    sout << item.first << "\t" << item.second.user << "\t" << item.second.expires << "\n";
                }
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (path == "/api/email/set") {
            std::lock_guard<std::mutex> authGuard(sessionsMutex);
            const std::string body = readBody(client, request, contentLengthOf(request));
            const Query form = parseQuery(body);
            const std::string email = trim(queryValue(form, "email"));
            if (currentUser.empty()) {
                respond(client, 401, "Unauthorized", "application/json", errorJson("login required"));
            } else if (!email.empty() &&
                       (email.find('@') == std::string::npos || email.find('.') == std::string::npos ||
                        email.size() > 120)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("邮箱格式不对"));
            } else {
                std::map<std::string, std::string> prefs = loadPrefs(dataPath);
                prefs["email"] = email;
                savePrefs(dataPath, prefs);
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (path == "/api/logout-all") {
            std::lock_guard<std::mutex> authGuard(sessionsMutex);
            for (std::map<std::string, Session>::iterator s = sessions.begin(); s != sessions.end();) {
                if (s->second.user == currentUser) s = sessions.erase(s);
                else ++s;
            }
            std::ofstream sout(sessionsFilePath(baseDir));
            for (const auto& item : sessions) {
                sout << item.first << "\t" << item.second.user << "\t" << item.second.expires << "\n";
            }
            respond(client, 200, "OK", "application/json", "{\"ok\":true}",
                    sessionCookie("", secureCookie, 0) + csrfCookie("", secureCookie, 0));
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
        } else if (path == "/api/export.ics") {
            auto icsEsc = [](const std::string& s) {
                std::string out;
                for (char c : s) {
                    if (c == '\\') out += "\\\\";
                    else if (c == ';') out += "\\;";
                    else if (c == ',') out += "\\,";
                    else if (c == '\n' || c == '\r') out += "\\n";
                    else out += c;
                }
                return out;
            };
            auto icsDate = [](const std::string& d) {
                std::string out;
                for (char c : d) if (c >= '0' && c <= '9') out += c;
                return out;
            };
            auto nextDay = [](const std::string& d) {
                if (d.size() != 10) return d;
                int y = atoi(d.substr(0, 4).c_str()), m = atoi(d.substr(5, 2).c_str()), day = atoi(d.substr(8, 2).c_str());
                static const int mdays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
                bool leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
                if (m == 2 && leap) day += 1;
                day += 1;
                if (m < 1 || m > 12) { day = 1; m = 1; }
                else if (day > mdays[m - 1]) { day = 1; m += 1; if (m > 12) { m = 1; y += 1; } }
                char buf[16];
                snprintf(buf, sizeof(buf), "%04d-%02d-%02d", y, m, day);
                return std::string(buf);
            };
            std::ostringstream ics;
            ics << "BEGIN:VCALENDAR\r\nVERSION:2.0\r\nPRODID:-//TaskJournal//CN\r\nCALSCALE:GREGORIAN\r\nMETHOD:PUBLISH\r\nX-WR-CALNAME:任务手账\r\nX-WR-TIMEZONE:Asia/Shanghai\r\n";
            int icsIdx = 0;
            for (const Task& task : manager.sorted(SortMode::Id)) {
                if (task.done) continue;
                if (!task.repeat.empty()) continue; // 周期任务没有截止日期，不进系统日历
                if (isFutureRepeatHidden(task, localDateString())) continue;
                std::string day = !task.due.empty() ? task.due : task.target;
                if (day.size() != 10 || icsDate(day).size() != 8) continue;
                ++icsIdx;
                ics << "BEGIN:VEVENT\r\nUID:task-" << icsIdx << "-" << icsDate(day) << "@ptptsz.top\r\nDTSTAMP:20260101T000000Z\r\n";
                ics << "DTSTART;VALUE=DATE:" << icsDate(day) << "\r\n";
                ics << "DTEND;VALUE=DATE:" << icsDate(nextDay(day)) << "\r\n";
                ics << "SUMMARY:" << icsEsc((task.due.empty() ? "目标日 · " : "截止 · ") + task.title) << "\r\n";
                ics << "DESCRIPTION:" << icsEsc(std::string("任务手账 · ") + (task.due.empty() ? "目标日" : "截止日") + " · 优先级 " + priorityText(task.priority)) << "\r\n";
                ics << "END:VEVENT\r\n";
            }
            std::map<std::string, std::string> icsPrefs = loadPrefs(dataPath);
            if (icsPrefs.count("exam") && !icsPrefs["exam"].empty()) {
                std::string ev = icsPrefs["exam"];
                size_t bar = ev.find("|");
                if (bar != std::string::npos && ev.size() >= bar + 11) {
                    std::string nm = ev.substr(0, bar), day = ev.substr(bar + 1);
                    if (day.size() == 10 && icsDate(day).size() == 8) {
                        ics << "BEGIN:VEVENT\r\nUID:exam-" << icsDate(day) << "@ptptsz.top\r\nDTSTAMP:20260101T000000Z\r\n";
                        ics << "DTSTART;VALUE=DATE:" << icsDate(day) << "\r\nDTEND;VALUE=DATE:" << icsDate(nextDay(day)) << "\r\n";
                        ics << "SUMMARY:考试：" << icsEsc(nm) << "\r\nDESCRIPTION:任务手账 · 考试倒计时（记得带证件和文具）\r\nEND:VEVENT\r\n";
                    }
                }
            }
            ics << "END:VCALENDAR\r\n";
            respond(client, 200, "OK", "text/calendar; charset=utf-8", ics.str(),
                    "Content-Disposition: attachment; filename=taskjournal.ics\r\n");
        } else if (path == "/api/export.md") {
            std::ostringstream md;
            md << "# 任务手账\n\n";
            const std::vector<Task> all = manager.sorted(SortMode::Id);
            const char* groups[2][2] = {{"## 未完成\n", "## 已完成\n"}, {"- [ ] ", "- [x] "}};
            for (int done = 0; done < 2; ++done) {
                bool header = false;
                for (const Task& task : all) {
                    if (isFutureRepeatHidden(task, localDateString())) continue;
                    if ((done == 1) != task.done) continue;
                    if (!header) { md << groups[0][done]; header = true; }
                    md << groups[1][done] << task.title;
                    md << "　`" << priorityText(task.priority) << "`";
                    if (task.repeat.empty()) { // 周期任务没有截止/目标日期
                        if (!task.target.empty()) md << "　🎯 " << task.target;
                        if (!task.due.empty()) md << "　⏳ " << task.due;
                    } else {
                        md << "　↻ " << task.repeat;
                    }
                    md << "\n";
                }
                if (header) md << "\n";
            }
            respond(client, 200, "OK", "text/markdown", md.str(),
                    "Content-Disposition: attachment; filename=tasks.md\r\n");
        } else if (path == "/api/export.txt") {
            // 人类可读的纯文本备份：任务 + 子任务 + 备注 + 今日复盘 + 随手记（不含附件/图片二进制）
            std::ostringstream tx;
            tx << "任务手账 · 文字备份\n";
            tx << "导出时间：" << nowText() << "\n";
            tx << "说明：这是一份纯文本备份，不含附件/图片；可直接复制到备忘录，或留作底稿。\n\n";
            const std::vector<Task> all = manager.sorted(SortMode::Id);
            const char* groups[2][2] = {{"【未完成】\n", "- [ ] "}, {"【已完成】\n", "- [x] "}};
            for (int done = 0; done < 2; ++done) {
                bool header = false;
                for (const Task& task : all) {
                    if (isFutureRepeatHidden(task, localDateString())) continue;
                    if ((done == 1) != task.done) continue;
                    if (!header) { tx << groups[done][0]; header = true; }
                    tx << groups[done][1] << task.title;
                    tx << "（" << priorityText(task.priority);
                    if (!task.repeat.empty()) tx << " · 重复：" << task.repeat;
                    else {
                        if (!task.due.empty()) tx << " · 截止：" << task.due;
                        if (!task.target.empty()) tx << " · 目标：" << task.target;
                    }
                    if (!task.tags.empty()) {
                        tx << " · 标签：";
                        for (std::size_t ti = 0; ti < task.tags.size(); ++ti) { if (ti) tx << " "; tx << "#" << task.tags[ti]; }
                    }
                    if (!task.doneAt.empty()) tx << " · 完成于：" << task.doneAt;
                    tx << "）\n";
                    for (const SubTask& sub : task.subs) tx << "    " << (sub.done ? "[x] " : "[ ] ") << sub.title << "\n";
                    if (!task.notes.empty()) tx << "    备注：" << task.notes << "\n";
                }
                if (header) tx << "\n";
            }
            std::vector<Review> reviews = loadReviews(reviewsPath(dataPath));
            std::sort(reviews.begin(), reviews.end(), [](const Review& a, const Review& b) { return a.date > b.date; });
            if (!reviews.empty()) {
                tx << "【今日复盘 / 心情】\n";
                for (const Review& r : reviews) {
                    tx << r.date << (r.mood.empty() ? "" : "  " + r.mood) << "\n";
                    if (!r.text.empty()) tx << r.text << "\n";
                    tx << "\n";
                }
            }
            std::vector<MemoItem> memos = loadMemos(dataPath);
            if (!memos.empty()) {
                tx << "【随手记 / 碎碎念】\n";
                for (const MemoItem& m : memos) {
                    tx << m.at << (m.mood.empty() ? "" : "  [" + m.mood + "]") << "\n";
                    tx << m.text << "\n\n";
                }
            }
            respond(client, 200, "OK", "text/plain", tx.str(),
                    "Content-Disposition: attachment; filename=taskjournal-text-backup.txt\r\n");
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
        } else if (path == "/api/memos") {
            // 随手记：带 text 参数=新增一条；不带=读取最近 80 条（按时间倒序）
            std::vector<MemoItem> items = loadMemos(dataPath);
            std::string text = trim(queryValue(query, "text"));
            if (!text.empty()) {
                if (text.size() > 8000) text = text.substr(0, 8000);
                MemoItem item;
                item.at = nowText().substr(0, 16);
                item.mood = trim(queryValue(query, "mood"));
                if (item.mood.size() > 16) item.mood = item.mood.substr(0, 16);
                item.text = text;
                std::string base = std::to_string(std::time(nullptr));
                std::string id = base;
                int suffix = 1;
                for (;;) {
                    bool used = false;
                    for (const MemoItem& old : items) { if (old.id == id) { used = true; break; } }
                    if (!used) break;
                    id = base + "-" + std::to_string(++suffix);
                }
                item.id = id;
                items.insert(items.begin(), item);
                if (items.size() > 300) items.resize(300);
                saveMemos(dataPath, items);
                respond(client, 200, "OK", "application/json", std::string("{\"ok\":true,\"item\":") + memoJson(item) + "}");
            } else {
                std::ostringstream out;
                out << "{\"count\":" << items.size() << ",\"items\":[";
                std::size_t shown = items.size() > 80 ? 80 : items.size();
                for (std::size_t i = 0; i < shown; ++i) {
                    if (i) out << ",";
                    out << memoJson(items[i]);
                }
                out << "]}";
                respond(client, 200, "OK", "application/json", out.str());
            }
        } else if (path == "/api/memos/delete") {
            const std::string memoId = trim(queryValue(query, "id"));
            std::vector<MemoItem> items = loadMemos(dataPath);
            const std::size_t before = items.size();
            items.erase(std::remove_if(items.begin(), items.end(), [&](const MemoItem& m) { return m.id == memoId; }), items.end());
            if (items.size() != before) saveMemos(dataPath, items);
            respond(client, 200, "OK", "application/json", items.size() != before ? "{\"ok\":true}" : errorJson("memo not found"));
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
                {"page-flip.mp3", L"SND_PAGE"},
                {"bgm.mp3", L"SND_BGM"}};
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
                        "Cache-Control: public, max-age=31536000, immutable\r\nAccept-Ranges: none\r\n");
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
                        mediaHeaders(extensionOf(name), name, false));
            }
        } else if (path == "/api/share-image" || path == "/api/share-image/revoke" || path == "/api/share-image/list") {
            if (multiUser && currentUser.empty()) {
                respond(client, 401, "Unauthorized", "application/json", errorJson("login required"));
            } else {
                const std::string owner = currentUser.empty() ? std::string("local") : currentUser;
                std::int64_t now = nowSeconds();
                std::vector<ShareImageLink> links = loadShareLinks(baseDir);
                if (path == "/api/share-image") {
                    const std::string body = readBody(client, request, contentLengthOf(request));
                    int ttl = 86400;
                    parseInt(queryValue(query, "ttl"), ttl);
                    const std::string pngSig = std::string("\x89PNG\r\n\x1a\n", 8);
                    if (body.size() < 8) {
                        respond(client, 400, "Bad Request", "application/json", errorJson("empty image"));
                    } else if (body.size() > 8u * 1024u * 1024u) {
                        respond(client, 413, "Payload Too Large", "application/json", errorJson("图片超过 8MB"));
                    } else if (body.compare(0, pngSig.size(), pngSig) != 0) {
                        respond(client, 415, "Unsupported Media Type", "application/json", errorJson("只支持 PNG 图片"));
                    } else if (ttl != 3600 && ttl != 86400 && ttl != 604800) {
                        respond(client, 400, "Bad Request", "application/json", errorJson("有效期只能是 1 小时 / 24 小时 / 7 天"));
                    } else {
                        ensureDir(shareImagesDir(baseDir));
                        // 顺手清理过期的链接与文件
                        std::vector<ShareImageLink> kept;
                        for (const ShareImageLink& l : links) {
                            if (l.expiresAt <= now) { std::remove((shareImagesDir(baseDir) + TJ_SEP + l.file).c_str()); }
                            else kept.push_back(l);
                        }
                        std::string token = randomToken().substr(0, 24);
                        bool clash = true;
                        for (int guard = 0; guard < 8 && clash; ++guard) {
                            clash = false;
                            for (const ShareImageLink& l : kept) if (l.token == token) { clash = true; break; }
                            if (clash) token = randomToken().substr(0, 24);
                        }
                        const std::string file = token + ".png";
                        if (!writeFileBytes(shareImagesDir(baseDir) + TJ_SEP + file, body)) {
                            respond(client, 500, "Internal Server Error", "application/json", errorJson("图片没存上"));
                        } else {
                            ShareImageLink link;
                            link.token = token; link.owner = owner; link.file = file;
                            link.createdAt = now; link.expiresAt = now + ttl; link.views = 0;
                            kept.push_back(link);
                            saveShareLinks(baseDir, kept);
                            respond(client, 200, "OK", "application/json", std::string("{\"ok\":true,\"link\":") + shareLinkJson(link, now) + "}");
                        }
                    }
                } else if (path == "/api/share-image/revoke") {
                    const std::string token = trim(queryValue(query, "token"));
                    bool found = false;
                    for (auto it = links.begin(); it != links.end(); ++it) {
                        if (it->token == token && it->owner == owner) {
                            std::remove((shareImagesDir(baseDir) + TJ_SEP + it->file).c_str());
                            links.erase(it);
                            found = true;
                            break;
                        }
                    }
                    if (found) saveShareLinks(baseDir, links);
                    respond(client, found ? 200 : 404, found ? "OK" : "Not Found", "application/json", found ? "{\"ok\":true}" : errorJson("link not found"));
                } else {
                    // list：只返回当前账号仍有效的链接
                    std::ostringstream out;
                    out << "{\"items\":[";
                    bool first = true;
                    for (const ShareImageLink& l : links) {
                        if (l.owner != owner || l.expiresAt <= now) continue;
                        if (!first) out << ",";
                        first = false;
                        out << shareLinkJson(l, now);
                    }
                    out << "]}";
                    respond(client, 200, "OK", "application/json", out.str());
                }
            }
        } else if (path == "/api/attach") {
            int id = 0;
            if (!parseInt(queryValue(query, "id"), id)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("invalid id"));
            } else if (!manager.contains(id)) {
                respond(client, 404, "Not Found", "application/json", errorJson("task not found"));
            } else {
                const std::string body = readBody(client, request, contentLengthOf(request));
                const std::string originalName = queryValue(query, "name", "file");
                const std::string ext = extensionOf(originalName);
                if (body.empty()) {
                    respond(client, 400, "Bad Request", "application/json", errorJson("empty file"));
                } else if (body.size() > 20u * 1024u * 1024u) {
                    respond(client, 413, "Payload Too Large", "application/json", errorJson("文件超过 20MB"));
                } else if (!isAllowedUploadExtension(ext)) {
                    respond(client, 415, "Unsupported Media Type", "application/json",
                            errorJson("只支持图片、PDF、文本和音频"));
                } else if (!magicMatchesExtension(ext, body)) {
                    respond(client, 415, "Unsupported Media Type", "application/json",
                            errorJson("文件内容和扩展名不符"));
                } else {
                    const std::string dir = attachmentsDir(dataPath);
                    ensureDir(dir);
                    // 随机存储名，只保留扩展名；原始文件名不参与路径
                    const std::string stored = std::to_string(id) + "_" + randomToken().substr(0, 10) + ext;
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
                        mediaHeaders(extensionOf(name), name, false));
            }
        } else if (path == "/api/subadd" || path == "/api/subtoggle" || path == "/api/subremove" || path == "/api/subrename" || path == "/api/submove") {            int id = 0;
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
                } else if (path == "/api/subrename") {
                    std::string newSubTitle = trim(queryValue(query, "title"));
                    if (newSubTitle.size() > 120) newSubTitle = newSubTitle.substr(0, 120);
                    ok = manager.renameSub(id, static_cast<std::size_t>(index), newSubTitle);
                } else if (path == "/api/submove") {
                    int delta = 0;
                    if (parseInt(queryValue(query, "delta"), delta)) {
                        ok = manager.moveSub(id, static_cast<std::size_t>(index), delta);
                    }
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
                    std::string dispatchedBy;
                    std::string dispatchedTitle;
                    std::string prevDoneAt;
                    for (const Task& task : manager.sorted(SortMode::Id)) {
                        if (task.id != id) continue;
                        wasDone = task.done;
                        prevDoneAt = task.doneAt;
                        dispatchedTitle = task.title;
                        for (const std::string& tag : task.tags) {
                            if (tag.rfind("派发:", 0) == 0) dispatchedBy = tag.substr(std::string("派发:").size());
                        }
                    }
                    ok = wasDone ? manager.markUndone(id) : manager.markDone(id);
                    if (ok) manager.setDoneAt(id, wasDone ? "" : localDateString());

                    // 被派发的任务完成：给派发者回一封「已完成」的信
                    if (ok && !wasDone && !dispatchedBy.empty() && users.find(dispatchedBy) != users.end()) {
                        const std::string senderDir = userDataDir(baseDir, sanitizeUser(dispatchedBy));
                        ensureDir(senderDir);
                        appendLetter(senderDir + TJ_SEP + "tasks.txt",
                                     currentUser + "\t" + localDateString() + "\tfeedback\t" +
                                         escapeLine("「" + dispatchedTitle + "」已经完成啦 🎉"));
                    }

                    // 周期任务：没有截止/目标日期；完成后按「完成日」算出下一次出现日（hiddenUntil），到那天才显示
                    if (ok && !wasDone) {
                        const Task* live = manager.find(id);
                        if (live != nullptr && !live->repeat.empty()) {
                            const Task source = *live; // 复制一份，add 会让迭代器失效
                            const std::string todayStr = localDateString();
                            const std::string nextAt = shiftDate(todayStr, source.repeat);
                            bool alreadyNext = false;
                            for (const Task& t : manager.sorted(SortMode::Id)) {
                                if (!t.done && t.repeat == source.repeat && t.hiddenUntil == nextAt && t.title == source.title) { alreadyNext = true; break; }
                            }
                            if (!alreadyNext && isIsoDateString(nextAt) && nextAt > todayStr && manager.add(source.title, source.priority, "", "", source.repeat)) {
                                const std::vector<Task> all = manager.sorted(SortMode::Id);
                                if (!all.empty()) {
                                    const int newId = all.back().id;
                                    manager.setNotes(newId, source.notes);
                                    for (const SubTask& sub : source.subs) {
                                        manager.addSub(newId, sub.title);
                                    }
                                    manager.setHiddenUntil(newId, nextAt);
                                    for (const std::string& tag : source.tags) {
                                        if (tag.rfind("派发:", 0) == 0) continue;
                                        manager.addTag(newId, tag);
                                    }
                                }
                            }
                        }
                    } else if (ok && wasDone) {
                        // 取消勾选：把由这次完成产生的那一期撤掉（还没出现的隐藏下一期，或已经到日期但还没做的下一次）
                        const Task* live = manager.find(id);
                        if (live != nullptr && !live->repeat.empty()) {
                            const Task source = *live; // 复制一份：remove 会重排 tasks，指针会失效
                            const std::string todayStr = localDateString();
                            // 正常情况：下一期的 hiddenUntil = 完成日 + 周期（prevDoneAt 来自取消前的 doneAt）
                            const std::string nextFromDone = shiftDate(prevDoneAt.empty() ? todayStr : prevDoneAt, source.repeat);
                            const std::string nextFromToday = shiftDate(todayStr, source.repeat);
                            for (int guard = 0; guard < 20; ++guard) {
                                int found = 0;
                                for (const Task& t : manager.sorted(SortMode::Id)) {
                                    if (t.id == id || t.done || t.repeat != source.repeat || t.title != source.title || t.hiddenUntil.empty()) continue;
                                    if (t.hiddenUntil == nextFromDone || t.hiddenUntil == nextFromToday) { found = t.id; break; }
                                }
                                if (!found) break;
                                manager.remove(found);
                            }
                        }
                    }
                } else if (path == "/api/remove") {
                    const Task* victim = manager.find(id);
                    std::string victimTitle, victimRepeat;
                    if (victim) {
                        victimTitle = victim->title;
                        victimRepeat = victim->repeat;
                        trash.push_back(*victim); // 留着给撤销用
                        if (trash.size() > 30) trash.erase(trash.begin());
                    }
                    ok = manager.remove(id);
                    // 删除周期任务时，把还没到日期的隐藏下一期一起撤掉（隐藏任务无法在界面里单独删除）
                    if (ok && !victimRepeat.empty()) {
                        const std::string todayStr = localDateString();
                        for (int guard = 0; guard < 20; ++guard) {
                            int found = 0;
                            for (const Task& t : manager.sorted(SortMode::Id)) {
                                if (!t.done && t.repeat == victimRepeat && t.title == victimTitle && t.hiddenUntil > todayStr) { found = t.id; break; }
                            }
                            if (!found) break;
                            manager.remove(found);
                        }
                    }
                } else {
                    // 先记下修改前的标题/重复规则，后面处理隐藏的下一期
                    std::string oldTitle, oldRepeat;
                    bool oldDone = false;
                    for (const Task& task : manager.sorted(SortMode::Id)) {
                        if (task.id == id) { oldTitle = task.title; oldRepeat = task.repeat; oldDone = task.done; }
                    }
                    const std::string newTitle = queryValue(query, "title");
                    if (!newTitle.empty()) manager.setTitle(id, newTitle);
                    const std::string priorityText = queryValue(query, "priority");
                    if (!priorityText.empty()) {
                        Priority priority = Priority::Medium;
                        if (!priorityFromValue(priorityText, priority)) ok = false;
                        else manager.setPriority(id, priority);
                    }

                    // 重复规则：支持修改 / 清除；改为周期任务时清空截止与目标日期
                    bool hasRepeat = false;
                    std::string newRepeat = oldRepeat;
                    for (const auto& item : query) {
                        if (item.first == "repeat") { hasRepeat = true; newRepeat = trim(item.second); }
                    }
                    if (hasRepeat) {
                        if (newRepeat == "-") newRepeat.clear();
                        if (newRepeat == "daily" || newRepeat == "weekly" || newRepeat == "monthly" || newRepeat.empty()) {
                            manager.setRepeat(id, newRepeat);
                            manager.setHiddenUntil(id, "");
                            if (!newRepeat.empty()) {
                                manager.setDue(id, "");
                                manager.setTarget(id, "");
                            }
                        } else {
                            ok = false;
                            errorText = "invalid repeat rule";
                        }
                    }
                    // 重复规则变了（或清除了）：旧的隐藏下一期一起撤掉，避免它按旧周期冒出来
                    if (ok && hasRepeat && !oldRepeat.empty() && oldRepeat != newRepeat) {
                        const std::string todayStr = localDateString();
                        for (int guard = 0; guard < 20; ++guard) {
                            int found = 0;
                            for (const Task& t : manager.sorted(SortMode::Id)) {
                                if (!t.done && t.repeat == oldRepeat && t.title == oldTitle && t.hiddenUntil > todayStr) { found = t.id; break; }
                            }
                            if (!found) break;
                            manager.remove(found);
                        }
                    }
                    // 改了标题：同一周期还没出现的下一期也跟着改名，避免以后重复判定/显示不一致
                    if (ok && !newTitle.empty() && newTitle != oldTitle && !oldRepeat.empty()) {
                        const std::string todayStr = localDateString();
                        for (const Task& t : manager.sorted(SortMode::Id)) {
                            if (!t.done && t.repeat == oldRepeat && t.title == oldTitle && t.hiddenUntil > todayStr) manager.setTitle(t.id, newTitle);
                        }
                    }
                    // 已完成的任务改了重复规则（或给已完成任务新设重复）：按新周期重新排下一期，避免周期悄悄停掉
                    if (ok && oldDone && hasRepeat && !newRepeat.empty() && oldRepeat != newRepeat) {
                        const Task* live = manager.find(id);
                        if (live != nullptr) {
                            const Task source = *live; // 复制一份：manager.add 可能让 tasks 扩容，指针会失效
                            const std::string todayStr = localDateString();
                            const std::string nextAt = shiftDate(todayStr, newRepeat);
                            bool existsNext = false;
                            for (const Task& t : manager.sorted(SortMode::Id)) {
                                if (!t.done && t.repeat == newRepeat && t.title == source.title && t.hiddenUntil == nextAt) { existsNext = true; break; }
                            }
                            if (!existsNext && isIsoDateString(nextAt) && nextAt > todayStr && manager.add(source.title, source.priority, "", "", newRepeat)) {
                                const std::vector<Task> all = manager.sorted(SortMode::Id);
                                if (!all.empty()) {
                                    const int newId = all.back().id;
                                    manager.setNotes(newId, source.notes);
                                    for (const SubTask& sub : source.subs) manager.addSub(newId, sub.title);
                                    manager.setHiddenUntil(newId, nextAt);
                                    for (const std::string& tag : source.tags) {
                                        if (tag.rfind("派发:", 0) == 0) continue;
                                        manager.addTag(newId, tag);
                                    }
                                }
                            }
                        }
                    }

                    // 先算出当前生效的日期再校验；周期任务不接受 due/target
                    std::string effectiveDue, effectiveTarget, currentRepeat;
                    for (const Task& task : manager.sorted(SortMode::Id)) {
                        if (task.id == id) {
                            effectiveDue = task.due;
                            effectiveTarget = task.target;
                            currentRepeat = task.repeat;
                        }
                    }
                    const std::string due = queryValue(query, "due");
                    const std::string target = queryValue(query, "target");
                    if (currentRepeat.empty()) {
                        if (!due.empty()) effectiveDue = (due == "-") ? "" : due;
                        if (!target.empty()) effectiveTarget = (target == "-") ? "" : target;
                        if (ok && !datesConsistent(effectiveDue, effectiveTarget)) {
                            ok = false;
                            errorText = "target completion date must not be later than the due date";
                        }
                        if (ok && !due.empty()) manager.setDue(id, effectiveDue);
                        if (ok && !target.empty()) manager.setTarget(id, effectiveTarget);
                    }
                }                saveTasksLocked(manager, dataPath);
                respond(client, ok ? 200 : 400, ok ? "OK" : "Bad Request", "application/json",
                        ok ? "{\"ok\":true}" : errorJson(errorText));
            }
        } else {
            if (path.rfind("/api/", 0) == 0) {
                respond(client, 404, "Not Found", "application/json", errorJson("unknown path"));
            } else {
                respond(client, 404, "Not Found", "text/html", "<!DOCTYPE html><html lang=\"zh-CN\"><head><meta charset=\"utf-8\"><title>页面走丢了</title><style>body{font:16px/1.8 KaiTi,serif;background:#e8dcc4;display:grid;place-items:center;height:100vh;margin:0;color:#2b2a26}.card{background:#fffdf4;border:1px solid #e3d8bd;padding:36px 42px;text-align:center;box-shadow:0 18px 34px -22px rgba(90,74,40,.6);transform:rotate(-.6deg)}h1{margin:0 0 6px;font-size:26px;color:#9e4232}p{color:#6d6656;font-size:13px}a{color:#9e4232}</style></head><body><div class=\"card\"><h1>404</h1><p>这张纸不在手账本里</p><p><a href=\"/\">回首页</a></p></div></body></html>");
            }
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
