#!/bin/bash
# load.sh — compile, load, and attach exec_counter.bpf.c
set -euo pipefail
cd "$(dirname "$0")"

CLANG_FLAGS="-O2 -g -Wall -target bpf -D__TARGET_ARCH_x86"
OBJ=exec_counter.bpf.o
PROG_NAME=count_exec
TP=syscalls/sys_enter_execve
PIN_DIR=/sys/fs/bpf/exec_counter

clang $CLANG_FLAGS -I/usr/include/x86_64-linux-gnu -c exec_counter.bpf.c -o "$OBJ"
echo "[+] compiled $OBJ"

mkdir -p "$PIN_DIR"
bpftool prog loadall "$OBJ" "$PIN_DIR" || true
PROG_ID=$(bpftool prog show name "$PROG_NAME" -j | jq -r '.[0].id')
echo "[+] prog id $PROG_ID"

if ! bpftool prog show id "$PROG_ID" -j | jq -e '.attach_type == "tracepoint"' >/dev/null 2>&1; then
	bpftool prog attach id "$PROG_ID" tracepoint "$TP" || true
fi
bpftool prog tracelog
echo "[+] attached to $TP — watch with: sudo cat /sys/kernel/trace/trace_pipe"
echo "[+] counter: sudo bpftool map dump name exec_count"
