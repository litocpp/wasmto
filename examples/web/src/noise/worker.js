import { wasmModule } from "../shared/worker.js";

const initialize = wasmModule(new URL("./noise.js", import.meta.url),
  new URL("./noise.wasm", import.meta.url));

self.addEventListener("message", async ({ data }) => {
  const { id, settings } = data;
  let api;
  try {
    api = await initialize();
    const start = performance.now();
    const output = settings.kind ? api.renderVectorField(settings.kind, settings.algorithm, settings.seed,
      settings.mode, settings.octaves, settings.lacunarity, settings.gain, settings.step,
      settings.output, settings.range, settings.span, settings.offsetX, settings.offsetY, settings.z,
      settings.size, settings.palette) : api.renderField(settings.algorithm, settings.seed, settings.dimensions,
      settings.mode, settings.octaves, settings.lacunarity, settings.gain,
      settings.metric, settings.field, settings.jitter, settings.span, settings.offsetX, settings.offsetY, settings.z,
      settings.size, settings.palette);
    if (output.length !== settings.size * settings.size * 4) {
      throw new Error("Could not render these parameters. Adjust them and try again.");
    }
    self.postMessage({ id, buffer: output.buffer, elapsed: performance.now() - start }, [output.buffer]);
  } catch (error) {
    self.postMessage({ id, restart: !api, error: api ? error?.message ?? String(error)
      : "Could not load noise rendering. Try again." });
  }
});
