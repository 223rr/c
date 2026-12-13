#!/usr/bin/env bash
# 最小冒烟：注册 → 登录 → 新建任务 → 退出
# 用法: BASE=https://ptptsz.top bash dist/smoke.sh
set -u
BASE="${BASE:-http://127.0.0.1:8080}"
USER="smoke$(date +%s)"
PASS="smokePass123"
JAR="$(mktemp)"
FAIL=0

step() { echo "== $1"; }
expect() { # expect <name> <expected-code> <actual-code> [body]
  if [ "$2" = "$3" ]; then
    echo "   ok  $1 ($3)"
  else
    echo "   FAIL $1 期望 $2 实际 $3 ${4:-}"
    FAIL=1
  fi
}

code() { curl -sk -o /tmp/smoke.body -w '%{http_code}' "$@"; }

step "注册 $USER"
expect "register" 200 "$(code -c "$JAR" -H 'Host: ptptsz.top' -d "user=$USER&pass=$PASS" "$BASE/api/register")" "$(cat /tmp/smoke.body)"

step "登录"
expect "login" 200 "$(code -b "$JAR" -c "$JAR" -H 'Host: ptptsz.top' -d "user=$USER&pass=$PASS" "$BASE/api/login")" "$(cat /tmp/smoke.body)"
CSRF="$(grep tj_csrf "$JAR" | awk '{print $7}')"

step "新建任务"
expect "add" 200 "$(code -b "$JAR" -H 'Host: ptptsz.top' -H "X-CSRF: $CSRF" -X POST "$BASE/api/add?title=smoke&priority=2")" "$(cat /tmp/smoke.body)"

step "读任务列表"
expect "tasks" 200 "$(code -b "$JAR" -H 'Host: ptptsz.top' -H "X-CSRF: $CSRF" -X POST "$BASE/api/tasks")"
grep -q '"count":1' /tmp/smoke.body || { echo "   FAIL 列表里没有刚建的任务"; FAIL=1; }

step "退出"
expect "logout" 200 "$(code -b "$JAR" -c "$JAR" -H 'Host: ptptsz.top' -H "X-CSRF: $CSRF" -X POST "$BASE/api/logout")"
expect "logout 后任务接口应 401" 401 "$(code -b "$JAR" -H 'Host: ptptsz.top' -X POST "$BASE/api/tasks")"

rm -f "$JAR" /tmp/smoke.body
if [ "$FAIL" = "0" ]; then echo "冒烟通过"; else echo "冒烟失败"; exit 1; fi
