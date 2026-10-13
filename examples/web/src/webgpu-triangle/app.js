import { mountWorkbench } from "../shared/shell.js";
import { wasmModule } from "../shared/worker.js";
import { downloadPng } from "../shared/ui.js";

const canvas = document.querySelector("#canvas");
const status = document.querySelector("#status");
const placeholder = document.querySelector("#placeholder");
const error = document.querySelector("#error");
const toggle = document.querySelector("#toggle");
const reset = document.querySelector("#reset");
const download = document.querySelector("#download");
const load = wasmModule(new URL("./webgpu-triangle.js", import.meta.url), new URL("./webgpu-triangle.wasm", import.meta.url));
let api, frame, previous, device, unhandled, generation = 0, elapsed = 0, ready = false, disposed = false;
let playing = !matchMedia("(prefers-reduced-motion: reduce)").matches;
mountWorkbench("webgpu-triangle", [{ key: " ", label: "Pause / Resume", button: "#toggle" }, { key: "r", label: "Reset", button: "#reset" }, { key: "s", label: "Save PNG", button: "#download" }]);

function stop() { cancelAnimationFrame(frame); frame = undefined; previous = undefined; }
function fail(message, detail = "") {
  stop(); ready = false; toggle.disabled = true; download.disabled = true;
  status.textContent = message; status.dataset.error = "true";
  error.textContent = detail; error.hidden = !detail;
  placeholder.textContent = message; placeholder.hidden = false;
}
function release(lost = false) {
  stop(); ready = false;
  if (device && unhandled) device.removeEventListener("uncapturederror", unhandled);
  unhandled = undefined; device = undefined;
  if (api) api.destroy(lost);
}
function resize() {
  const bounds = canvas.getBoundingClientRect();
  const ratio = Math.min(devicePixelRatio || 1, 2);
  const maximum = Math.min(api?.maximumDimension() || 8192, 4096);
  const width = Math.min(maximum, Math.max(1, Math.round(bounds.width * ratio)));
  const height = Math.min(maximum, Math.max(1, Math.round(bounds.height * ratio)));
  if (canvas.width !== width || canvas.height !== height) { canvas.width = width; canvas.height = height; }
  document.querySelector("#resolution").textContent = `${width} × ${height}`;
}
function paint() {
  if (!ready || disposed) return;
  try {
    resize();
    if (!api.draw(elapsed, canvas.width, canvas.height)) throw new Error(api.errorMessage() || "Could not draw the triangle.");
    document.querySelector("#elapsed").textContent = `${(elapsed / 1000).toFixed(1)} s`;
  } catch (cause) { fail("Drawing stopped. Reset to retry.", cause.message); }
}
function tick(time) {
  frame = undefined;
  if (!ready || disposed || !playing || document.hidden) return;
  if (previous !== undefined) elapsed += Math.min(time - previous, 100);
  previous = time; paint();
  if (ready && playing) frame = requestAnimationFrame(tick);
}
function animate() {
  stop(); toggle.textContent = playing ? "Pause" : "Resume";
  if (!ready) return;
  status.textContent = playing ? "Running" : "Paused";
  if (playing && !document.hidden) frame = requestAnimationFrame(tick);
}
async function start() {
  const current = ++generation;
  release(); reset.disabled = true; toggle.disabled = true; download.disabled = true;
  status.textContent = "Initializing"; status.dataset.error = "false"; error.hidden = true;
  let requested, scoped = false;
  try {
    if (!navigator.gpu) { fail("WebGPU is unavailable in this browser."); return; }
    api = await load();
    if (current !== generation || disposed) return;
    const adapter = await api.requestAdapter(navigator.gpu);
    if (current !== generation || disposed) return;
    if (!adapter) { fail("No WebGPU adapter is available."); return; }
    requested = await api.requestDevice(adapter);
    if (current !== generation || disposed) { api.destroyDevice(requested); return; }
    const context = canvas.getContext("webgpu");
    if (!context) throw new Error("Could not create a WebGPU canvas context.");
    device = requested;
    unhandled = event => {
      if (current !== generation || disposed) return;
      ++generation; release();
      fail("GPU validation failed.", event.error.message); reset.disabled = false;
    };
    device.addEventListener("uncapturederror", unhandled);
    api.deviceLost(device).then(info => {
      if (current !== generation || disposed) return;
      ++generation; release(true);
      fail("Device lost. Reset to retry.", info.message || info.reason);
      reset.disabled = false;
    });
    if (!api.openScope(device)) throw new Error("Could not start validation.");
    scoped = true;
    const initialized = api.initialize(device, context);
    scoped = false;
    const validation = await api.closeScope(device);
    if (current !== generation || disposed) return;
    if (!initialized) throw new Error(api.errorMessage() || "Could not initialize WebGPU.");
    if (validation) throw new Error(validation.message);
    elapsed = 0; ready = true;
    placeholder.hidden = true; toggle.disabled = false; download.disabled = false;
    paint(); if (ready) animate();
  } catch (cause) {
    if (scoped && requested) { try { await api.closeScope(requested); } catch {} }
    if (current === generation && !disposed) {
      ++generation; release();
      if (requested) api.destroyDevice(requested);
      fail("Initialization failed. Reset to retry.", cause.message); reset.disabled = false;
    }
  } finally { if (!disposed && current === generation) reset.disabled = false; }
}
toggle.addEventListener("click", () => { playing = !playing; animate(); });
reset.addEventListener("click", start);
download.addEventListener("click", async () => {
  try { await downloadPng(canvas, "webgpu-triangle.png"); }
  catch (cause) { status.textContent = `Could not save PNG: ${cause.message}`; }
});
new ResizeObserver(() => { if (ready) paint(); }).observe(canvas);
document.addEventListener("visibilitychange", () => { if (document.hidden) stop(); else if (ready) animate(); });
window.addEventListener("pagehide", () => { disposed = true; ++generation; release(); });
window.addEventListener("pageshow", event => { if (event.persisted) { disposed = false; start(); } });
start();
