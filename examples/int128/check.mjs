import assert from "node:assert/strict";
import { readFile } from "node:fs/promises";
import { pathToFileURL } from "node:url";

const [report] = process.argv.slice(2);
if (!report) throw new Error("Usage: node int128/check.mjs <lito-outputs.json>");
const outputs = JSON.parse(await readFile(report, "utf8"));
const artifact = outputs.artifacts.find((value) => value.package === "wasmto-int128" && value.kind === "bin");
assert.ok(artifact, "wasmto-int128 output is missing");
const file = (role) => {
  const value = artifact.files.find((item) => item.role === role);
  assert.ok(value, `Missing ${role} output`);
  return value.path;
};
const api = await import(pathToFileURL(file("javascript-module")));
const bytes = await readFile(file("runtime"));
const module = await WebAssembly.compile(bytes);
assert.ok(!WebAssembly.Module.imports(module).some((item) => item.name.match(/^__(multi3|[u]?divti3|[u]?modti3|udivmodti4|ashlti3|ashrti3|lshrti3)$/)), "builtins must be linked, not imported");
await api.init(bytes);

let checks = 0;
const equal = (actual, expected) => { assert.equal(actual, String(expected)); ++checks; };
const umax = (1n << 128n) - 1n;
const imin = -(1n << 127n);
const imax = (1n << 127n) - 1n;
const unsigned = (a, b, op) => api.unsigned(String(a), String(b), op);
const signed = (a, b, op) => api.signed(String(a), String(b), op);
const values = [0n, 1n, 9999n, 10000n, 10n ** 16n - 1n, 10n ** 16n, 10n ** 16n + 1n,
  10n ** 32n - 1n, 10n ** 32n, 10n ** 32n + 1n, (1n << 64n) - 1n, 1n << 64n, imax, umax];
for (const a of values) {
  for (const b of values) {
    equal(unsigned(a, b, "add"), BigInt.asUintN(128, a + b));
    equal(unsigned(a, b, "multiply"), BigInt.asUintN(128, a * b));
    if (b !== 0n) {
      equal(unsigned(a, b, "divide"), a / b);
      equal(unsigned(a, b, "remainder"), a % b);
    }
  }
  for (const shift of [0n, 1n, 63n, 64n, 65n, 127n]) {
    equal(unsigned(a, shift, "shift-left"), BigInt.asUintN(128, a << shift));
    equal(unsigned(a, shift, "shift-right"), a >> shift);
  }
}
for (const a of [imin, -10001n, -1n, 0n, 1n, imax]) {
  for (const b of [imin, -3n, -1n, 1n, 3n, imax]) {
    if (a === imin && b === -1n) continue;
    equal(signed(a, b, "divide"), a / b);
    equal(signed(a, b, "remainder"), a % b);
  }
  const bits = BigInt.asUintN(128, a);
  equal(api.format(String(a)), `${a}|0x${bits.toString(16)}|0o${bits.toString(8)}`);
}
for (const run of [
  () => unsigned(umax + 1n, 1n, "add"),
  () => unsigned(-1n, 1n, "add"),
  () => unsigned(1n, 0n, "divide"),
  () => unsigned(1n, 128n, "shift-left"),
  () => unsigned(1n, 1n, "unknown"),
  () => signed(imin, -1n, "divide"),
  () => signed(imin, -1n, "remainder"),
  () => signed(1n, 0n, "remainder"),
  () => api.format(String(imin - 1n)),
  () => api.format("not an integer"),
]) { assert.ok(run() instanceof Error); ++checks; }
console.log(JSON.stringify({ checks, wasmBytes: bytes.length, imports: WebAssembly.Module.imports(module) }, null, 2));
