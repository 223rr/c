#pragma once
// 公开落地页：场景模板与周复盘 / 分享手账（无需登录，便于搜索与分享回流）
// 不使用内联脚本，避免与 CSP script-src 冲突。

const char kPlansHtml[] = R"HTML(<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>场景模板与周复盘｜学期计划 · 期末复习 · 考证打卡 · 休息充电 · 四六级考研 — 任务手账</title>
<meta name="description" content="把学习和休息都拆成一件件小事：学期计划 16 周、期末复习 14 天、考证打卡 21 天、休息充电 7 天、周复盘 4 周，以及四六级、初级会计、期末周、考研模板，一键排进任务手账。周报自动算到期完成率与耗时分布，休息也算数。新账号默认完全私密、没有排行榜、断更不用补卡。">
<meta name="keywords" content="学期计划表,期末复习计划,考证打卡,休息清单,周复盘模板,周报统计,四六级计划表,初级会计备考计划,期末周复习计划,考研计划表,备考打卡,手账模板,任务手账">
<meta property="og:title" content="场景模板与周复盘 — 任务手账">
<meta property="og:description" content="学期、期末、考证、休息、复盘都有现成节奏；周报自动算完成率与耗时，休息也算数。">
<style>
:root{--desk:#e8dcc4;--paper:#fffdf4;--card:#fbf6ea;--ink:#2b2a26;--soft:#6d6656;--red:#9e4232;--gold:#c08a2e;--green:#6c7d52;--line:#e3d8bd}
*{box-sizing:border-box}body{margin:0;background:var(--desk);color:var(--ink);font:15px/1.85 "PingFang SC","Microsoft YaHei",system-ui,sans-serif;background-image:radial-gradient(rgba(158,66,50,.06) 1px,transparent 1px);background-size:18px 18px}
.wrap{max-width:880px;margin:0 auto;padding:34px 16px 60px}
.top{display:flex;align-items:center;gap:10px;margin-bottom:22px}.top b{font:900 19px/1 "Songti SC","SimSun",serif;letter-spacing:.04em}.top a{margin-left:auto;color:var(--red);text-decoration:none;font-size:13px}
.hero{background:var(--paper);border:1px solid var(--line);border-radius:14px;padding:30px 30px 26px;box-shadow:4px 4px 0 rgba(47,39,32,.12);position:relative;overflow:hidden}
.hero::after{content:"";position:absolute;right:-30px;top:-30px;width:160px;height:160px;border:1px dashed rgba(158,66,50,.25);border-radius:50%}
.eyebrow{font-size:11px;letter-spacing:.22em;text-transform:uppercase;color:var(--red);font-weight:700}
h1{font:900 31px/1.35 "Songti SC","SimSun",serif;margin:8px 0 8px;letter-spacing:.02em}
.lead{color:var(--soft);font-size:14px;margin:0 0 16px;max-width:620px}
.cta{display:flex;gap:10px;flex-wrap:wrap}.btn{display:inline-block;text-decoration:none;font-size:14px;border-radius:8px;padding:9px 20px;border:1px solid var(--line);color:var(--ink);background:#fffdf7;box-shadow:2px 2px 0 rgba(47,39,32,.12);font-weight:700}
.btn.primary{background:var(--red);border-color:#7d3427;color:#fff7ec}.btn.ghost{font-weight:500}
.note{font-size:12px;color:#857660;margin-top:12px}
.plans{display:grid;gap:16px;margin-top:20px}
.plan{background:var(--paper);border:1px solid var(--line);border-radius:12px;padding:20px 22px;box-shadow:3px 3px 0 rgba(47,39,32,.10)}
.plan-head{display:flex;align-items:center;gap:10px;flex-wrap:wrap}
.plan-head h2{font:900 20px/1.4 "Songti SC","SimSun",serif;margin:0;color:#8c2f22}
.pill{font-size:11px;font-weight:800;border-radius:999px;padding:2px 10px;background:#f2e9d6;color:var(--soft)}
.pill.red{background:#f7e3d8;color:#9e4232}.pill.blue{background:#e3e8ef;color:#33465c}.pill.green{background:#e8eedf;color:#55643f}.pill.gold{background:#f7ecd5;color:#8a6a2a}
.plan p{margin:6px 0 4px;font-size:13.5px;color:var(--soft)}
.plan ol{margin:10px 0 0;padding-left:22px;font-size:13px;line-height:1.95;columns:2;column-gap:30px}
.plan li{break-inside:avoid}.plan li b{color:var(--red);font-weight:700;margin-right:4px}
details{margin-top:10px}summary{cursor:pointer;font-size:12.5px;color:var(--red);font-weight:700}
.steps{display:grid;grid-template-columns:repeat(3,1fr);gap:12px;margin-top:20px}
.step{background:rgba(255,253,244,.72);border:1px dashed #d8c9a7;border-radius:10px;padding:12px 14px}
.step b{display:block;font-size:13px;color:var(--ink)}.step span{font-size:12px;color:var(--soft);line-height:1.7}
.foot{margin-top:26px;text-align:center;font-size:12px;color:#857660}.foot a{color:var(--red);text-decoration:none;margin:0 6px}
@media(max-width:640px){.wrap{padding:20px 12px 40px}.hero{padding:22px 18px}h1{font-size:25px}.plan{padding:16px 16px}.plan ol{columns:1}.steps{grid-template-columns:1fr}.top b{font-size:17px}}
</style>
</head>
<body>
<div class="wrap">
  <div class="top"><b>任务手账</b><span style="font-size:12px;color:#857660">反焦虑的轻手账</span><a href="/share">看看分享手账 →</a></div>
  <section class="hero">
    <div class="eyebrow">study planner · 场景模板与周复盘</div>
    <h1>把学习、休息和复盘，都排进手账里。</h1>
    <p class="lead">不用再想“今天该学什么”，也不用为休息愧疚。学期 / 期末 / 考证 / 休息 / 周复盘都有现成节奏，一键排成一件件最小的小事；周末打开周报，就能看到本周完成率、耗时分布和休息件数。分享图默认用手账体讲这一周，也能切回数据版。新账号默认完全私密，没有排行榜，断更不用补卡。</p>
    <div class="cta"><a class="btn primary" href="/register">免费开始用手账</a><a class="btn ghost" href="/login">已有账号，去登录</a></div>
    <div class="note">登录后：我的 → 计划与场景模板 / 倒计时 → 一键套用；周报在「更多 → 本周周报 / 周复盘」，支持手账体 / 数据版图片、文字版与批量导出；在进度足迹里还能提前给未来的自己贴「假条」（每月 2 张，只能提前预约休息日）。</div>
  </section>

  <div class="plans">
    <section class="plan" id="cet4">
      <div class="plan-head"><h2>四级 30 天 · 慢慢来也能过</h2><span class="pill red">30 天</span><span class="pill">30 天 · 16 件小事</span></div>
      <p>适合：第一次考四级 / 上次差一点 / 想每天碰一下英语但不想背一整本单词书。词汇 + 听力 + 阅读 + 写作翻译，每周一次小模考。</p>
      <ol>
        <li><b>D1</b>背 30 个高频词，看 1 篇四级阅读（只对答案，不纠结）</li>
        <li><b>D2</b>精听 1 套真题听力（听两遍，对原文）</li>
        <li><b>D4</b>背 30 个高频词 + 抄 5 个阅读生词</li>
        <li><b>D6</b>做 1 篇仔细阅读，标出定位句</li>
        <li><b>D8</b>精听 1 套听力 + 跟读 5 句</li>
        <li><b>D10</b>写 1 段翻译（先自己写，再对照）</li>
        <li><b>D12</b>背 1 篇作文开头 + 3 个句型</li>
        <li><b>D14</b>限时做 1 套阅读（只求做完）</li>
        <li><b>D16</b>精听 1 套听力 + 整理错题</li>
        <li><b>D18</b>写 1 篇作文（不查词，先写完）</li>
        <li><b>D20</b>做 1 段翻译 + 复习 20 个旧词</li>
        <li><b>D22</b>按考试时间做半套真题（听力 + 阅读）</li>
        <li><b>D24</b>只复习错题和生词本</li>
        <li><b>D26</b>背作文万能句 + 仿写 2 句</li>
        <li><b>D28</b>完整模考 1 次（按考试时间）</li>
        <li><b>D30</b>看错题 + 早点睡，考试当天带好耳机和证件</li>
      </ol>
      <details><summary>不想用 App？复制这套计划到备忘录</summary><p>D1 背 30 个高频词，看 1 篇四级阅读；D2 精听 1 套真题听力；D4 背 30 词+抄 5 个生词；D6 做 1 篇仔细阅读；D8 精听 1 套听力+跟读；D10 写 1 段翻译；D12 背作文开头+句型；D14 限时 1 套阅读；D16 精听+错题；D18 写 1 篇作文；D20 翻译+复习旧词；D22 半套真题；D24 复习错题；D26 作文万能句；D28 完整模考；D30 看错题+早点睡。</p></details>
    </section>

    <section class="plan" id="cet6">
      <div class="plan-head"><h2>六级 30 天 · 听力阅读先拿稳</h2><span class="pill blue">30 天</span><span class="pill">30 天 · 16 件小事</span></div>
      <p>适合：四级已过 / 六级考过一次 / 想冲 425 或再高一点。重点放在听力精听、阅读长难句、写作翻译各 1 篇。</p>
      <ol>
        <li><b>D1</b>背 30 个六级高频词，精听 1 套听力 Section A</li>
        <li><b>D2</b>做 1 篇长篇阅读（匹配题），标关键词</li>
        <li><b>D4</b>精听 1 套听力 + 跟读 5 句</li>
        <li><b>D6</b>做 1 篇仔细阅读，拆 3 个长难句</li>
        <li><b>D8</b>写 1 段翻译（文化/社会类）</li>
        <li><b>D10</b>背 1 篇作文结构 + 5 个连接词</li>
        <li><b>D12</b>限时做 2 篇阅读（不查词）</li>
        <li><b>D14</b>精听 2 套听力 + 整理错题</li>
        <li><b>D16</b>写 1 篇作文（30 分钟）</li>
        <li><b>D18</b>做 2 段翻译 + 对照</li>
        <li><b>D20</b>背 20 个旧词 + 复习错题</li>
        <li><b>D22</b>按考试时间做半套真题</li>
        <li><b>D24</b>只复习听力错题 + 生词</li>
        <li><b>D26</b>背作文模板 + 仿写</li>
        <li><b>D28</b>完整模考 1 次</li>
        <li><b>D30</b>看错题 + 早点睡，带好耳机和证件</li>
      </ol>
      <details><summary>不想用 App？复制这套计划到备忘录</summary><p>D1 背 30 词+精听 Section A；D2 长篇阅读；D4 精听+跟读；D6 仔细阅读+长难句；D8 翻译；D10 作文结构；D12 限时 2 篇阅读；D14 精听 2 套+错题；D16 写作文；D18 2 段翻译；D20 复习旧词+错题；D22 半套真题；D24 听力错题；D26 作文模板；D28 完整模考；D30 看错题+早点睡。</p></details>
    </section>

    <section class="plan" id="kj">
      <div class="plan-head"><h2>初级会计 14 天 · 先过一遍再刷题</h2><span class="pill green">14 天</span><span class="pill">14 天 · 14 件小事</span></div>
      <p>适合：初会报名后还没开始 / 上班族 / 想先搭框架再刷题。经济法基础 + 初级会计实务交替，每天 1–2 个章节或 1 套题。</p>
      <ol>
        <li><b>D1</b>看经济法基础：总论 + 会计法律制度（只划重点）</li>
        <li><b>D2</b>刷 20 道经济法基础选择题，错题抄关键词</li>
        <li><b>D3</b>看初级会计实务：资产（存货、固定资产）</li>
        <li><b>D4</b>刷 20 道资产选择题 + 1 道不定项</li>
        <li><b>D5</b>看经济法：支付结算 + 增值税/消费税</li>
        <li><b>D6</b>刷 20 道税法选择题</li>
        <li><b>D7</b>复盘前 6 天错题（只看错题本）</li>
        <li><b>D8</b>看实务：负债 + 所有者权益</li>
        <li><b>D9</b>看实务：收入、费用、利润 + 刷 20 题</li>
        <li><b>D10</b>看经济法：企业所得税 + 个人所得税</li>
        <li><b>D11</b>刷 20 道所得税题 + 1 道不定项</li>
        <li><b>D12</b>看实务：财务报告 + 管理会计基础</li>
        <li><b>D13</b>做 1 套完整模拟卷（先做完再对答案）</li>
        <li><b>D14</b>只看错题 + 记 10 个必背公式/税率，早点睡</li>
      </ol>
      <details><summary>不想用 App？复制这套计划到备忘录</summary><p>D1 经济法总论+会计法律制度；D2 刷 20 道经济法题；D3 实务资产；D4 20 道资产题+不定项；D5 支付结算+增值税消费税；D6 20 道税法题；D7 复盘错题；D8 负债+所有者权益；D9 收入费用利润+20 题；D10 企业所得税+个税；D11 20 道所得税题；D12 财务报告+管理会计；D13 完整模拟卷；D14 错题+必背公式。</p></details>
    </section>

    <section class="plan" id="final">
      <div class="plan-head"><h2>期末周 7 天 · 不挂科版</h2><span class="pill gold">7 天</span><span class="pill">7 天 · 10 件小事</span></div>
      <p>适合：期末周才开始 / 科目多 / 想稳住不挂科。每天只排两件：一小段复习 + 一小段自我照顾，别熬穿。</p>
      <ol>
        <li><b>D1</b>列出所有考试科目和日期；先复习最没底的那门第一章</li>
        <li><b>D2</b>整理重点笔记/老师划的重点；做 1 套往年题</li>
        <li><b>D3</b>复习第二门第一章；背 5 个必考知识点</li>
        <li><b>D4</b>做第二门 1 套题；把错题抄 1 页</li>
        <li><b>D5</b>快速过第三门重点；留 30 分钟散步/早睡</li>
        <li><b>D6</b>只看错题 + 公式/定义；不学新内容</li>
        <li><b>D7</b>考前 30 分钟看错题，带齐证件，深呼吸</li>
      </ol>
      <details><summary>不想用 App？复制这套计划到备忘录</summary><p>D1 列考试科目+最没底那门第一章；D2 整理重点+1 套往年题；D3 第二门第一章+5 个知识点；D4 第二门 1 套题+错题；D5 第三门重点+早点睡；D6 只看错题+公式；D7 考前看错题，带齐证件。</p></details>
    </section>

    <section class="plan" id="kaoyan">
      <div class="plan-head"><h2>考研 21 天 · 稳住节奏版</h2><span class="pill blue">21 天</span><span class="pill">21 天 · 21 件小事</span></div>
      <p>适合：考研冲刺阶段 / 不想再堆新资料。真题、错题、背诵、作息四件事交替，最后一周只做回顾。</p>
      <ol>
        <li><b>D1</b>做 1 套真题（按考试时间，不求分高）</li>
        <li><b>D2</b>只对答案 + 整理错题（不焦虑分数）</li>
        <li><b>D3</b>背 1 篇作文/政治大题要点</li>
        <li><b>D4</b>回顾错题本 + 1 篇阅读</li>
        <li><b>D5</b>专业课 1 个章节框架（手写关键词）</li>
        <li><b>D6</b>背 20 个单词 + 1 篇作文</li>
        <li><b>D7</b>休息半天，散步 20 分钟，保证睡眠</li>
        <li><b>D8</b>真题半套（数学/专业课）</li>
        <li><b>D9</b>错题回看 + 政治选择题 20 道</li>
        <li><b>D10</b>背政治大题 2 个专题</li>
        <li><b>D11</b>英语作文 1 篇 + 翻译 1 段</li>
        <li><b>D12</b>专业课框架默写 1 页</li>
        <li><b>D13</b>真题错题回顾（只看错题）</li>
        <li><b>D14</b>政治选择题 20 道 + 错题</li>
        <li><b>D15</b>背作文模板 + 高频词</li>
        <li><b>D16</b>按考试时间做 1 套完整真题</li>
        <li><b>D17</b>只对答案 + 标出错题</li>
        <li><b>D18</b>专业课重点回顾</li>
        <li><b>D19</b>政治大题 + 英语作文各 1</li>
        <li><b>D20</b>看错题 + 准备证件文具</li>
        <li><b>D21</b>只看错题，早睡；考场上先拿稳能拿的分</li>
      </ol>
      <details><summary>不想用 App？复制这套计划到备忘录</summary><p>D1 真题 1 套；D2 对答案+错题；D3 作文/政治大题；D4 错题+阅读；D5 专业课框架；D6 单词+作文；D7 休息半天；D8 真题半套；D9 错题+政治选择；D10 政治大题；D11 英语作文+翻译；D12 专业课默写；D13 错题回顾；D14 政治选择；D15 作文模板；D16 完整真题；D17 对答案+错题；D18 专业课重点；D19 政治+作文；D20 错题+证件；D21 看错题+早睡。</p></details>
    </section>

    <section class="plan" id="semester">
      <div class="plan-head"><h2>学期计划 · 16 周</h2><span class="pill green">16 周</span><span class="pill">12 件小事</span></div>
      <p>适合：刚开学 / 想把一学期过得有节奏但不想排满。12 件小事分布在 16 周：定目标、双周回看、期中自查、期末收尾；不设考试倒计时，也留了喘息日。</p>
      <ol>
        <li><b>D1</b>写下这学期最想守住的 3 件小事</li>
        <li><b>D8</b>第一周回看：哪件小事让你觉得值得</li>
        <li><b>D22</b>三周小结：把太满的安排减掉一件</li>
        <li><b>D36</b>这个月回看：精力主要花在哪里</li>
        <li><b>D50</b>期中前：把要考的重点过一遍</li>
        <li><b>D57</b>期中周：只保底最要紧的一科</li>
        <li><b>D64</b>期中后：给自己留一天喘息</li>
        <li><b>D78</b>下半学期：挑一件最想推进的事</li>
        <li><b>D92</b>考前四周：把复习拆成每周一件</li>
        <li><b>D99</b>考前两周：列一张最小复习清单</li>
        <li><b>D107</b>考前一周：只回看错题和高频考点</li>
        <li><b>D113</b>学期收尾：写一段给下学期的自己</li>
      </ol>
      <details><summary>不想用 App？复制这套计划到备忘录</summary><p>D1 写下最想守住的 3 件小事；D8 第一周回看；D22 三周小结减一件；D36 月度回看；D50 期中前过重点；D57 期中周保底一科；D64 期中后喘息一天；D78 挑一件最想推进的事；D92 把复习拆成每周一件；D99 最小复习清单；D107 只回看错题和高频考点；D113 写给下学期的自己。</p></details>
    </section>

    <section class="plan" id="final14">
      <div class="plan-head"><h2>期末复习 · 14 天</h2><span class="pill gold">14 天</span><span class="pill">10 件小事</span></div>
      <p>适合：离期末还有两周 / 科目多 / 想先过重点再刷题。先过重点、再刷真题、错题回看，也留出睡眠和早睡；不设考试倒计时。</p>
      <ol>
        <li><b>D1</b>整理各科重点清单（只列最可能考的）</li>
        <li><b>D2</b>先攻克最没底的一科，看 1 章</li>
        <li><b>D3</b>刷 1 套真题（限时做完，不查书）</li>
        <li><b>D5</b>错题回看：只挑最常错的 3 个点</li>
        <li><b>D6</b>换个科目换换脑子：过一遍重点</li>
        <li><b>D8</b>做第 2 套真题，按考试时间</li>
        <li><b>D9</b>把公式 / 模板抄成一张小抄</li>
        <li><b>D11</b>重看错题本和易混点</li>
        <li><b>D13</b>考前调整：早睡 + 准备证件文具</li>
        <li><b>D14</b>轻松回看一遍，不再开新题</li>
      </ol>
      <details><summary>不想用 App？复制这套计划到备忘录</summary><p>D1 列各科重点；D2 最没底一科看 1 章；D3 限时 1 套真题；D5 错题回看 3 个点；D6 换科目过重点；D8 第 2 套真题；D9 公式模板小抄；D11 重看错题易混点；D13 早睡+证件文具；D14 轻松回看。</p></details>
    </section>

    <section class="plan" id="cert21">
      <div class="plan-head"><h2>考证打卡 · 21 天</h2><span class="pill blue">21 天</span><span class="pill">每天 1 件 + 3 个检查点</span></div>
      <p>适合：四六级 / 教资 / 计算机 / 专业证书等需要每天碰一下的考证。每天 10 分钟那条按周期自动出现，另有每周小测、错题回看、考前整理；可设考试倒计时。</p>
      <ol>
        <li><b>每天</b>今天碰一下：10 分钟讲义或 5 个考点</li>
        <li><b>D7</b>本周小测：做一套小练习，只对答案</li>
        <li><b>D14</b>错题回看：只挑 3 个最常错的</li>
        <li><b>D21</b>考前整理：证件、路线、用品</li>
      </ol>
      <details><summary>不想用 App？复制这套计划到备忘录</summary><p>每天：碰一下 10 分钟讲义或 5 个考点；D7 小测一套；D14 只看 3 个常错点；D21 整理证件路线用品。</p></details>
    </section>

    <section class="plan" id="rest7">
      <div class="plan-head"><h2>休息充电 · 7 天</h2><span class="pill green">7 天</span><span class="pill">7 件不算目标的小事</span></div>
      <p>适合：最近绷得太紧 / 一休息就愧疚 / 想给手账里留一点不努力的空间。散步、看综艺、发呆、早睡都算一件小事；优先级是「不急」，不设截止日、不设倒计时。</p>
      <ol>
        <li><b>D1</b>散步 10 分钟，不数步数</li>
        <li><b>D2</b>看一集想看的综艺，不带着愧疚</li>
        <li><b>D3</b>发呆 / 晒太阳 10 分钟</li>
        <li><b>D4</b>给自己泡杯热的，慢慢喝</li>
        <li><b>D5</b>和信任的人说一句话</li>
        <li><b>D6</b>早点睡，把手机放远一点</li>
        <li><b>D7</b>写下这周让你舒服的一个瞬间</li>
      </ol>
      <details><summary>不想用 App？复制这套计划到备忘录</summary><p>D1 散步 10 分钟；D2 看一集综艺不带着愧疚；D3 发呆/晒太阳 10 分钟；D4 泡杯热的慢慢喝；D5 和信任的人说一句话；D6 早点睡；D7 写下舒服的一个瞬间。</p></details>
    </section>

    <section class="plan" id="review4">
      <div class="plan-head"><h2>周复盘 · 4 周</h2><span class="pill gold">4 周</span><span class="pill">看周报 + 写一句 + 只留一件</span></div>
      <p>适合：想养成复盘习惯 / 每周过完就忘 / 周报只看数字不行动。每周日看本周周报（完成率 + 耗时分布），写一句舒服的事，给下周只留一件最重要的小事；第 4 周回看这一个月。不设考试倒计时。</p>
      <ol>
        <li><b>每周日</b>看本周周报（完成率 + 耗时分布）</li>
        <li><b>D2</b>写一句：这周让我舒服的一刻</li>
        <li><b>D9</b>给下周只留一件最重要的小事</li>
        <li><b>D28</b>第 4 周回看：这 4 周里哪件小事最值得继续</li>
      </ol>
      <details><summary>不想用 App？复制这套计划到备忘录</summary><p>每周日：看周报的完成率与耗时，写一句舒服的事，给下周只留一件最重要的小事；第 4 周回看哪件小事最值得继续。</p></details>
    </section>
  </div>

  <section class="plan" id="weekly-review" style="margin-top:16px">
    <div class="plan-head"><h2>周报 · 周复盘：用数据看见自己，而不是给你打分</h2><span class="pill green">周统计</span></div>
    <p>打开「更多 → 本周周报 / 周复盘」，会自动汇总本周：完成件数、有记录的天数、到期任务完成率、专注时长与按标签的耗时分布、休息 / 充电件数。没有设截止日的小事不计入完成率；没有到期任务时显示「—」，不会硬算成 0%。</p>
    <p>对外分享默认是「手账体 · 叙事」：用这一周真实的细节说话（比如最投入的一天、休息了几件、专注了多久），也可以一键切回「数据版」。数据复盘留在应用内和文字版里，不拿数据给你打分。</p>
    <ol>
      <li><b>完成率</b>只统计本周有截止日、且不是周期重复的任务</li>
      <li><b>耗时分布</b>来自本周完成的任务里记录的专注时间（「开始专注」/「专注模式」），按标签归类</li>
      <li><b>休息也算数</b>：带「休息 / 放松」标签的完成项单独计数，不被拿去和“够不够努力”比较</li>
      <li><b>复盘模板</b>：今日复盘里可一键套用「轻量 · 今天 / 周复盘 / 期末复盘 / 考证备考 / 休息周」</li>
      <li><b>可以回看</b>：周报支持往前翻 11 周，保存图片、复制或导出文字版、批量 ZIP；首页也能随手记「散步 10 分钟 / 看一集综艺 / 早点睡」</li>
      <li><b>假条</b>：每月 2 张，只能提前贴给未来的休息日；休息日不用完成也不算断签，不能当天补或事后补，未到期可撤回</li>
      <li><b>桌角纸花 · 今日一页</b>：每完成 3 件小事长一片叶子、每 25 件开一朵纸花；不浇水、不枯萎、没有货币和排行榜。今天写到这儿，就能把这一页收进本机日卡册（也可以做成日卡图）</li>
      <li><b>纸花卡片系统</b>：周计划卡（本周起三周，任务与休息日落格）、任务手账卡（日期、当前小事、心情与子任务进度）、复盘卡（本周完成 / 继续推进 / 一点心情）和导出分享卡（本周手账摘要），共用同一套纸花与枝叶 SVG</li>
    </ol>
  </section>

  <div class="steps">
    <div class="step"><b>① 选一个模板</b><span>学习、休息、复盘都有现成节奏，选一个最接近你现在状态的。</span></div>
    <div class="step"><b>② 一键排进手账</b><span>自动生成每天的小任务；考试类模板可设倒计时，休息类不设。都能改、能删。</span></div>
    <div class="step"><b>③ 每天只做一件</b><span>做完打个勾，写下当天心情；周末打开周报，看完成率、耗时分布和休息件数，分享图默认手账体叙事。</span></div>
  </div>

  <div class="foot">
    任务手账 · 反焦虑的轻手账 · 休息也算数 · 新账号默认完全私密 · 无排行榜 · 断更不清零<br>
    <a href="/">打开手账</a><a href="/plans">场景模板</a><a href="/share">分享手账</a><a href="/register">注册</a><a href="/login">登录</a><a href="/privacy">隐私说明</a>
  </div>
</div>
</body>
</html>)HTML";

const char kShareHtml[] = R"HTML(<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>分享手账｜把普通日子，做成想发的卡片 — 任务手账</title>
<meta name="description" content="任务手账的分享手账：把今天完成的小事、复盘金句、本周节奏或一个月的情绪，做成 1080×1440（或长图）的手账卡片。5 种模板（含备考版）、今日 Plog / 本周周报 / 本月小结、匿名署名、发布前隐私扫描打码、小红书文案助手。">
<meta name="keywords" content="手账卡片,小红书plog,周报图片,分享手账,手账模板,任务手账">
<meta property="og:title" content="分享手账 — 把普通日子做成一张卡片">
<meta property="og:description" content="今日 Plog / 本周周报 / 本月小结 · 亮点版 / 封面大字 / 数据版 / 备考版 / 私密版 · 匿名署名 · 1080×1440 与长图导出。">
<style>
:root{--desk:#e8dcc4;--paper:#fffdf4;--card:#fbf6ea;--ink:#2b2a26;--soft:#6d6656;--red:#9e4232;--gold:#c08a2e;--green:#6c7d52;--blue:#33465c;--line:#e3d8bd}
*{box-sizing:border-box}body{margin:0;background:var(--desk);color:var(--ink);font:15px/1.85 "PingFang SC","Microsoft YaHei",system-ui,sans-serif;background-image:radial-gradient(rgba(158,66,50,.06) 1px,transparent 1px);background-size:18px 18px}
.wrap{max-width:920px;margin:0 auto;padding:34px 16px 60px}
.top{display:flex;align-items:center;gap:10px;margin-bottom:22px}.top b{font:900 19px/1 "Songti SC","SimSun",serif;letter-spacing:.04em}.top a{margin-left:auto;color:var(--red);text-decoration:none;font-size:13px}
.hero{background:var(--paper);border:1px solid var(--line);border-radius:14px;padding:30px 30px 26px;box-shadow:4px 4px 0 rgba(47,39,32,.12)}
.eyebrow{font-size:11px;letter-spacing:.22em;text-transform:uppercase;color:var(--red);font-weight:700}
h1{font:900 31px/1.35 "Songti SC","SimSun",serif;margin:8px 0 8px;letter-spacing:.02em}
.lead{color:var(--soft);font-size:14px;margin:0 0 16px;max-width:620px}
.cta{display:flex;gap:10px;flex-wrap:wrap}.btn{display:inline-block;text-decoration:none;font-size:14px;border-radius:8px;padding:9px 20px;border:1px solid var(--line);color:var(--ink);background:#fffdf7;box-shadow:2px 2px 0 rgba(47,39,32,.12);font-weight:700}
.btn.primary{background:var(--red);border-color:#7d3427;color:#fff7ec}.btn.ghost{font-weight:500}
.cards{display:flex;gap:22px;justify-content:center;flex-wrap:wrap;margin-top:24px}
.card{width:300px;background:#faf3e3;border:1px solid #e2d5ba;border-radius:14px;padding:18px 16px 12px;box-shadow:5px 5px 0 rgba(47,39,32,.14);position:relative;overflow:hidden}
.card::before{content:"";position:absolute;inset:9px;border:1px solid rgba(158,66,50,.22);border-radius:9px;pointer-events:none}
.tape{position:absolute;top:-2px;left:50%;transform:translateX(-50%) rotate(-2.5deg);width:80px;height:16px;background:rgba(192,138,46,.45);border-radius:2px}
.c-top{display:flex;align-items:center;gap:6px;font-size:10px;color:#857660;font-weight:700;padding-top:8px;position:relative}
.chip{margin-left:auto;color:#fff;font-size:9.5px;border-radius:999px;padding:2px 8px;background:var(--red);font-weight:800}
.c-title{font:900 21px/1.4 "Songti SC","SimSun",serif;color:#8c2f22;margin-top:6px}
.c-hand{font:13px/1.5 "KaiTi","STKaiti",cursive;color:#c08a2e;margin-top:2px}
.hl{background:#fdf6e6;border:1px solid #ecdcb8;border-radius:9px;padding:9px 10px;margin-top:10px}
.hl small{display:block;font-size:10px;font-weight:800;color:var(--red);letter-spacing:.08em;margin-bottom:3px}
.hl p{margin:0;font:800 14px/1.7 "Songti SC","SimSun",serif}
.quote{font-size:12px;color:#6f6250;line-height:1.7;margin-top:9px;padding-left:8px;border-left:3px solid #d39a3c}
.c-foot{display:flex;align-items:center;margin-top:12px;padding-top:8px;border-top:1px dashed #e2d5ba;font-size:9.5px;color:#857660;font-weight:700}
.stamp{margin-left:auto;width:28px;height:28px;border:1.5px solid var(--red);border-radius:6px;color:var(--red);font:900 10px/1 "Songti SC","SimSun",serif;display:grid;place-items:center;transform:rotate(-8deg)}
.cover{background:var(--blue);border-radius:9px;padding:14px 12px;color:#fff;margin-top:10px}
.cover small{display:block;font-size:10px;font-weight:800;opacity:.85;margin-bottom:5px}
.cover b{display:block;font:900 23px/1.3 "Songti SC","SimSun",serif}.cover b.g{color:#ffe3a3}
.cover span{display:block;font:12.5px/1.6 "KaiTi","STKaiti",cursive;margin-top:7px;opacity:.92}
.stats{display:grid;grid-template-columns:repeat(3,1fr);gap:6px;margin-top:10px}.st{background:#f6eeda;border-radius:8px;padding:8px 4px;text-align:center}.st b{display:block;font:900 20px/1.2 "Songti SC","SimSun",serif;color:#8c2f22}.st span{font-size:9.5px;color:#857660;font-weight:700}
.week{display:flex;align-items:flex-end;justify-content:space-between;height:66px;margin-top:10px;padding:0 4px}.w{display:flex;flex-direction:column;align-items:center;justify-content:flex-end;gap:3px;height:100%;flex:1}.w i{width:14px;border-radius:3px;display:block;height:8px;background:#efe7d4}.w i.l1{height:17px;background:#f6d9c8}.w i.l2{height:26px;background:#efb39a}.w i.l3{height:38px;background:#e0815f}.w i.l4{height:48px;background:#a83a2a}.w span{font-size:9px;color:#857660;font-weight:700}
.feature{display:grid;grid-template-columns:repeat(3,1fr);gap:12px;margin-top:22px}
.f{background:rgba(255,253,244,.78);border:1px solid var(--line);border-radius:10px;padding:13px 15px}.f b{display:block;font-size:13.5px;margin-bottom:2px}.f span{font-size:12px;color:var(--soft);line-height:1.75}
.steps{display:grid;grid-template-columns:repeat(4,1fr);gap:10px;margin-top:22px}
.s{background:var(--paper);border:1px dashed #d8c9a7;border-radius:10px;padding:11px 12px}.s b{display:block;font-size:12.5px;color:var(--red)}.s span{font-size:11.5px;color:var(--soft);line-height:1.7}
.softbox{margin-top:22px;background:var(--card);border:1px dashed #dfcba4;border-radius:12px;padding:14px 18px;font-size:13px;color:#6b5a3e}
.foot{margin-top:26px;text-align:center;font-size:12px;color:#857660}.foot a{color:var(--red);text-decoration:none;margin:0 6px}
@media(max-width:700px){.wrap{padding:20px 12px 40px}.hero{padding:22px 18px}h1{font-size:25px}.feature{grid-template-columns:1fr}.steps{grid-template-columns:repeat(2,1fr)}.card{width:min(320px,100%)}}
</style>
</head>
<body>
<div class="wrap">
  <div class="top"><b>任务手账</b><span style="font-size:12px;color:#857660">反焦虑的轻手账</span><a href="/plans">场景模板与周复盘 →</a></div>
  <section class="hero">
    <div class="eyebrow">share journal · 分享手账</div>
    <h1>把普通日子，做成想发的卡片。</h1>
    <p class="lead">不用很厉害，也不用写得很完美。今天完成的一件小事、一句心情、一周的节奏或一个月的情绪，就能变成一张 1080×1440（或长图）的手账卡片。发不发都可以——它首先是写给你自己的。</p>
    <div class="cta"><a class="btn primary" href="/register">免费做一张自己的</a><a class="btn ghost" href="/login">已有账号，去登录</a></div>
  </section>

  <div class="cards">
    <div class="card">
      <div class="tape"></div>
      <div class="c-top"><span>12月24日 周四 · 今日</span><span class="chip">日常 Plog</span></div>
      <div class="c-title">今天完成了「背 50 个单词」，记一下</div>
      <div class="c-hand">今天完成了 1 件小事</div>
      <div class="hl"><small>今天完成的一件小事</small><p>今天完成了「背 50 个单词」，虽然中间刷了三次手机。</p></div>
      <div class="quote">算了，能坐下来就不错了。</div>
      <div class="c-foot"><span>普通的一天 · 任务手账</span><span class="stamp">手账</span></div>
    </div>
    <div class="card">
      <div class="tape"></div>
      <div class="c-top"><span>本周 · 12/22 – 12/28</span><span class="chip">本周周报</span></div>
      <div class="c-title">普通但开心的一周</div>
      <div class="c-hand">这周完成了 5 件小事</div>
      <div class="stats"><div class="st"><b>5</b><span>本周完成</span></div><div class="st"><b>3</b><span>连续打卡</span></div><div class="st"><b>4</b><span>本周复盘</span></div></div>
      <div class="week"><div class="w"><i class="l2"></i><span>一</span></div><div class="w"><i class="l1"></i><span>二</span></div><div class="w"><i></i><span>三</span></div><div class="w"><i class="l3"></i><span>四</span></div><div class="w"><i class="l1"></i><span>五</span></div><div class="w"><i></i><span>六</span></div><div class="w"><i></i><span>日</span></div></div>
      <div class="quote">慢慢来，比较快。</div>
      <div class="c-foot"><span>普通的一天 · 任务手账</span><span class="stamp">手账</span></div>
    </div>
  </div>

  <div class="feature">
    <div class="f"><b>5 种模板</b><span>亮点版 / 封面大字 / 数据版 / 备考版 / 私密版；今日 Plog、本周周报或本月小结，一键切换。</span></div>
    <div class="f"><b>隐私先行</b><span>公开版默认匿名署名、不展示账号与任务明细；发布前隐私扫描文字里的手机号/校名/门牌等，可一键打码成 ██（照片背景请自行检查）。</span></div>
    <div class="f"><b>不会写文案？</b><span>参考你的真实记录生成 2 批说法，标题/正文/话题都能改；还能检查“像不像真人随手发的”。</span></div>
  </div>

  <div class="steps">
    <div class="s"><b>1 选卡片</b><span>今日 Plog / 本周周报 / 本月小结，数据来自你的真实手账。</span></div>
    <div class="s"><b>2 改两句</b><span>标题、小事、金句都能改；匿名署名，不暴露账号。</span></div>
    <div class="s"><b>3 选模板与隐私</b><span>亮点 / 封面大字 / 数据 / 备考 / 私密；三档提示标签（不限制转发）。</span></div>
    <div class="s"><b>4 保存或发给搭子</b><span>1080×1440 PNG；也可以只发给搭子，不公开。</span></div>
  </div>

  <div class="softbox">🌿 发完别一直刷小眼睛啦。数字高低说明不了什么，先把手机放下一小时，去倒杯水、走两步。喜欢的一页，别急着删。</div>

  <div class="foot">
    任务手账 · 反焦虑的轻手账 · 新账号默认完全私密 · 无排行榜<br>
    <a href="/">打开手账</a><a href="/plans">场景模板</a><a href="/register">注册</a><a href="/login">登录</a><a href="/privacy">隐私说明</a>
  </div>
</div>
</body>
</html>)HTML";

const char kSitemapXml[] = R"XML(<?xml version="1.0" encoding="UTF-8"?>
<urlset xmlns="http://www.sitemaps.org/schemas/sitemap/0.9">
  <url><loc>https://ptptsz.top/</loc><changefreq>weekly</changefreq><priority>1.0</priority></url>
  <url><loc>https://ptptsz.top/plans</loc><changefreq>weekly</changefreq><priority>0.9</priority></url>
  <url><loc>https://ptptsz.top/share</loc><changefreq>weekly</changefreq><priority>0.8</priority></url>
  <url><loc>https://ptptsz.top/register</loc><changefreq>monthly</changefreq><priority>0.6</priority></url>
  <url><loc>https://ptptsz.top/login</loc><changefreq>monthly</changefreq><priority>0.5</priority></url>
  <url><loc>https://ptptsz.top/privacy</loc><changefreq>monthly</changefreq><priority>0.3</priority></url>
</urlset>
)XML";

const char kRobotsTxt[] = "User-agent: *\nAllow: /\nDisallow: /api/\nSitemap: https://ptptsz.top/sitemap.xml\n";
