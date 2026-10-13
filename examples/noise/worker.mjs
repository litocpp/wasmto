let ready;

async function initialize() {
  const api = await import("./noise.js");
  await api.init(new URL("./noise.wasm", import.meta.url));
  return api;
}

self.addEventListener("message", async ({ data }) => {
  const { id, settings } = data;
  let api;
  try {
    ready ??= initialize().catch(error => { ready = undefined; throw error; });
    api = await ready;
    const start = performance.now();
    const output = api.renderNoise(settings.algorithm, settings.seed, settings.dimensions,
      settings.octaves, settings.lacunarity, settings.gain, settings.span, settings.z,
      settings.size, settings.palette);
    if (output.length !== settings.size * settings.size * 4) {
      throw new Error("这些参数无法采样，请调整参数后重新生成。");
    }
    self.postMessage({ id, buffer: output.buffer, elapsed: performance.now() - start }, [output.buffer]);
  } catch (error) {
    self.postMessage({ id, error: api ? error?.message ?? String(error)
      : "噪音模块加载失败，请检查服务文件后重新生成。" });
  }
});
