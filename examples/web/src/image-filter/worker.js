import { wasmModule } from "../shared/worker.js";

const initialize = wasmModule(new URL("./image-filter.js", import.meta.url),
  new URL("./image-filter.wasm", import.meta.url));

self.addEventListener("message", async ({ data }) => {
  const { id, buffer, width, height } = data;
  let api;
  try {
    api = await initialize();
    const start = performance.now();
    const output = api.grayscale(new Uint8Array(buffer), width, height);
    self.postMessage({ id, buffer: output.buffer, width, height,
      elapsed: performance.now() - start }, [output.buffer]);
  } catch (error) {
    self.postMessage({ id, restart: !api, error: api ? error?.message ?? String(error)
      : "Could not load image processing. Try again." });
  }
});
