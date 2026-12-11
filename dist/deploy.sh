#!/usr/bin/env bash
# 一键部署任务手账到服务器
# 用法：bash dist/deploy.sh [ssh-key路径]
set -euo pipefail

HOST="${TJ_HOST:-114.132.234.163}"
KEY="${1:-C:/Users/is/Desktop/1.pem}"
REMOTE_DIR="/opt/taskjournal"
SRC_DIR="$(cd "$(dirname "$0")/../poject" && pwd)"

echo "==> 上传源码到 ${HOST}:${REMOTE_DIR}/src"
scp -i "$KEY" -o StrictHostKeyChecking=no -o UserKnownHostsFile=NUL \
    "$SRC_DIR/server.cpp" "$SRC_DIR/http.cpp" "$SRC_DIR/http.h" "$SRC_DIR/files.cpp" "$SRC_DIR/files.h" "$SRC_DIR/auth.cpp" "$SRC_DIR/auth.h" "$SRC_DIR/platform.h" "$SRC_DIR/page_html.h" "$SRC_DIR/task.cpp" "$SRC_DIR/task.h" "$SRC_DIR/compat_posix.h" \
    "root@${HOST}:${REMOTE_DIR}/src/"

echo "==> 上传音效（若有变化）"
scp -i "$KEY" -o StrictHostKeyChecking=no -o UserKnownHostsFile=NUL \
    "$SRC_DIR"/sounds/*.mp3 "root@${HOST}:${REMOTE_DIR}/sounds/" 2>/dev/null || true

echo "==> 远端编译并重启"
ssh -i "$KEY" -o StrictHostKeyChecking=no -o UserKnownHostsFile=NUL "root@${HOST}" bash -s <<'REMOTE'
set -e
cd /opt/taskjournal/src
g++ -std=c++17 -O2 -pthread server.cpp http.cpp files.cpp auth.cpp task.cpp -o /opt/taskjournal/taskjournal.new
mv /opt/taskjournal/taskjournal.new /opt/taskjournal/taskjournal
chown -R tj:tj /opt/taskjournal 2>/dev/null || true
systemctl restart taskjournal
sleep 1
systemctl is-active taskjournal
REMOTE

echo "==> 完成，检查 https://ptptsz.top"
