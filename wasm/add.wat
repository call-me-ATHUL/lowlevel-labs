;; add.wat — the same module as add.c, hand-written in WebAssembly text.
;; Compile when wabt is installed: wat2wasm add.wat -o add.wat.wasm
(module
  (func (export "add") (param $a i32) (param $b i32) (result i32)
    local.get $a
    local.get $b
    i32.add))
