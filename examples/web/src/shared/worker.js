export function wasmModule(javascript, wasm) {
  let ready;
  return () => ready ??= (async () => {
    const api = await import(javascript.href);
    await api.init(wasm);
    return api;
  })().catch(error => { ready = undefined; throw error; });
}
