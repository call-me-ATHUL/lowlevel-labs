# AGENTS.md — lowlevel-labs

Hands-on low-level labs: eBPF, dynamic JIT, WebAssembly. Not a git repo. Each lab is self-contained and verified on this machine (clang 23, bpftool 7.8, node 26).

- `ebpf/` — tracepoint eBPF program + bpftool load/unload scripts. Needs kernel headers (/usr/lib/modules/$(uname -r)/build) and CAP_BPF.
- `jit/` — x86-64 runtime codegen: mmap RW → write machine code → mprotect RX → call. W^X-safe.
- `wasm/` — C compiled to wasm32 (clang) and run in Node; hand-written WAT for reading.

Verify: `gcc -O2 -o jit/jit jit/jit.c && jit/jit`; `./wasm/build.sh && node wasm/run.mjs`; `sudo ./ebpf/load.sh` (eBPF attach needs privileges).
