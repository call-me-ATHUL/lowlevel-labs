# lowlevel-labs

Three self-contained low-level labs, each runnable on this machine.

## 1. eBPF — exec_counter

Kernel-tracepoint program that counts every `execve()` on the machine.

- `exec_counter.bpf.c` — eBPF C (syscall tracepoint `syscalls/sys_enter_execve`), prints comm/pid via `bpf_printk`, keeps a per-host count in a map.
- `load.sh` — clang `-target bpf` → bpftool load + attach tracepoint; `bpftool map` dumps the counter.
- `unload.sh` — detach + unload.
- Watch: `sudo cat /sys/kernel/trace/trace_pipe`

eBPF runs in a sandboxed VM inside the kernel (verifier, bounded loops), JIT-compiled to native x86 by the kernel itself — that is the "JIT in production" bridge to lab 2.

## 2. JIT — x86-64 codegen

`jit.c` allocates memory, writes raw x86-64 machine code into it, flips it executable, calls it as a function. W^X-correct: write in RW, execute in RX, never RWX. Two functions emitted:

- `f()` → `mov rax, 42; ret`
- `add2(a,b)` → `lea rax, [rdi+rsi]; ret` (no arithmetic opcode needed — the CPU address unit adds)

## 3. WebAssembly

- `add.c` — trivial C, compiled to wasm32 with clang (`--target=wasm32 -nostdlib`).
- `build.sh` — clang + wasm-ld.
- `run.mjs` — Node instantiates the module and calls the exported `add`.
- `add.wat` — the same module hand-written in text format (compile with wabt's `wat2wasm` when installed).
