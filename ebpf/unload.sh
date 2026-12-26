#!/bin/bash
# unload.sh — detach and unload exec_counter
set -uo pipefail
cd "$(dirname "$0")"

PIN_DIR=/sys/fs/bpf/exec_counter
if [ -d "$PIN_DIR" ]; then
	bpftool prog detach pinned "$PIN_DIR/count_exec" tracepoint syscalls/sys_enter_execve 2>/dev/null || true
	rm -rf "$PIN_DIR"
	echo "[+] detached and unpinned"
fi
# Fall back to a pinned/dangling program by name if any remains:
PID=$(bpftool prog show name count_exec -j 2>/dev/null | jq -r '.[0].id // empty')
[ -n "$PID" ] && bpftool prog detach id "$PID" tracepoint syscalls/sys_enter_execve 2>/dev/null || true
echo "[+] done"
