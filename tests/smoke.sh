#!/usr/bin/env bash
# 冒烟测试 用法 bash tests/smoke.sh <可执行文件>
set -u

exe="${1:?用法: bash tests/smoke.sh <可执行文件>}"

fail() {
    echo "FAIL: $1" >&2
    exit 1
}

# 加法用例 输入 5 应得到 114519
out=$(printf '1\n1\n5\n\n3\n' | timeout 10 "$exe" 2>&1)
rc=$?
[ "$rc" -eq 0 ] || fail "加法用例退出码 $rc"
echo "$out" | tr -d '\r' | grep -q '114519' || fail "加法用例输出缺少 114519"

# 复读机用例 输入 hello 应原样回显
# 回显紧跟在提示符 "> " 之后 输出同一行是 "> hello" 所以断言带提示符前缀
out=$(printf '1\n2\nhello\nq\n3\n' | timeout 10 "$exe" 2>&1)
rc=$?
[ "$rc" -eq 0 ] || fail "复读机用例退出码 $rc"
echo "$out" | tr -d '\r' | grep -q '> hello' || fail "复读机用例没有回显 hello"

echo "OK"
