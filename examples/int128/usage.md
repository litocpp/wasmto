# 128-bit integers

The example passes decimal strings through generated bindings and performs arithmetic with
`rstd::u128` / `rstd::i128` in WebAssembly. JavaScript `BigInt` is only the test oracle; calculations
are not delegated to the host. Unsigned add and multiply wrap at 128 bits. Signed division rejects
the minimum-value / -1 overflow case. Formatting preserves Rust-style two's-complement hex/octal.
Exports return a JavaScript string on success or an `Error` value for invalid input. This uses the
existing `JsValue` binding; it does not require exception or exported `Result` lowering support.

Use the bare Wasm target in the examples workspace's local `.lito/config.toml`:

```toml
[toolchain.wasm]
entry = "none"
export-memory = true
processor = "wasmto-bindgen"
```

`rstd-runtime` includes the required compiler-rt integer builtins as a conditional C source group
for `wasm32-unknown-unknown`. No separately installed Wasm compiler-rt archive is required, and the
operations do not become host imports or introduce a libc dependency.

From `examples/`, with the bare Wasm target and local dependency patches configured:

```sh
lito build -p wasmto-int128 --profile release --outputs-json /tmp/wasmto-int128.json
node int128/check.mjs /tmp/wasmto-int128.json
```
