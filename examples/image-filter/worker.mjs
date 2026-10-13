let ready;

async function initialize() {
  const api = await import("./image-filter.js");
  await api.init(new URL("./image-filter.wasm", import.meta.url));
  return api;
}

self.addEventListener("message", async ({ data }) => {
  const { id, buffer, width, height } = data;
  let api;
  try {
    ready ??= initialize().catch(error => { ready = undefined; throw error; });
    api = await ready;
    const start = performance.now();
    const output = api.grayscale(new Uint8Array(buffer), width, height);
    self.postMessage({ id, buffer: output.buffer, width, height,
      elapsed: performance.now() - start }, [output.buffer]);
  } catch (error) {
    self.postMessage({ id, restart: !api, error: api ? error?.message ?? String(error)
      : "图片处理模块加载失败，请检查服务文件后重试。" });
  }
});
