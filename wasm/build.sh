#!/bin/bash
# build.sh — C -> wasm32 module with clang + wasm-ld
set -euo pipefail
cd "$(dirname "$0")"
clang --target=wasm32 -O2 -nostdlib \
      -Wl,--no-entry \
      -Wl,--export=add \
      -Wl,--allow-undefined \
      add.c -o add.wasm
echo "[+] add.wasm built: $(stat -c%s add.wasm) bytes"
