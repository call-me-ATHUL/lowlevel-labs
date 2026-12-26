// run.mjs — instantiate add.wasm in Node and call the exported function.
import { readFileSync } from "node:fs";

const bytes = readFileSync(new URL("./add.wasm", import.meta.url));
const { instance } = await WebAssembly.instantiate(bytes);

console.log("add(7, 35) ->", instance.exports.add(7, 35));
