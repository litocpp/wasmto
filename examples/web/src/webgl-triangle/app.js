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
const load = wasmModule(new URL("./webgl-triangle.js", import.meta.url), new URL("./webgl-triangle.wasm", import.meta.url));
let api, gl, frame, previous, elapsed = 0, ready = false, disposed = false, loading = false;
let contextLost = false;
mountWorkbench("webgl-triangle", [{ key: " ", label: "Pause / Resume", button: "#toggle" }, { key: "r", label: "Reset", button: "#reset" }, { key: "s", label: "Save PNG", button: "#download" }]);
let playing = !matchMedia("(prefers-reduced-motion: reduce)").matches;

function stop() { cancelAnimationFrame(frame); frame = undefined; previous = undefined; }
function fail(message, detail = "") {
  stop(); ready = false; toggle.disabled = true; download.disabled = true;
  status.textContent = message; status.dataset.error = "true";
  error.textContent = detail; error.hidden = !detail;
  placeholder.textContent = message; placeholder.hidden = false;
}
function resize() {
  const bounds = canvas.getBoundingClientRect();
  const ratio = Math.min(devicePixelRatio || 1, 2);
  const width = Math.min(4096, Math.max(1, Math.round(bounds.width * ratio)));
  const height = Math.min(4096, Math.max(1, Math.round(bounds.height * ratio)));
  if (canvas.width !== width || canvas.height !== height) { canvas.width = width; canvas.height = height; }
  const resolution = document.querySelector("#resolution");
  const text = `${width} × ${height}`;
  if (resolution.textContent !== text) resolution.textContent = text;
}
function paint() {
  if (!ready || disposed) return;
  try {
    resize();
    if (!api.draw(elapsed, canvas.width, canvas.height)) throw new Error(api.errorMessage() || "Could not draw the triangle.");
    const output = document.querySelector("#elapsed");
    const text = `${(elapsed / 1000).toFixed(1)} s`;
    if (output.textContent !== text) output.textContent = text;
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
  status.textContent = playing ? "Running" : "Paused";
  if (ready && playing && !document.hidden) frame = requestAnimationFrame(tick);
}
async function start() {
  if (loading) return;
  loading = true; reset.disabled = true; stop(); ready = false;
  status.textContent = "Loading"; status.dataset.error = "false"; error.hidden = true;
  try {
    api = await load();
    if (disposed) return;
    gl ||= canvas.getContext("webgl2", { alpha: false, antialias: true, preserveDrawingBuffer: true });
    if (!gl) { fail("WebGL2 is unavailable in this browser."); return; }
    if (!api.initialize(gl, "")) throw new Error(api.errorMessage());
    elapsed = 0; ready = true;
    placeholder.hidden = true; toggle.disabled = false; download.disabled = false;
    paint(); if (ready) animate();
  } catch (cause) { fail("Initialization failed. Reset to retry.", cause.message); }
  finally { loading = false; reset.disabled = false; }
}
toggle.addEventListener("click", () => { playing = !playing; animate(); });
reset.addEventListener("click", start);
download.addEventListener("click", async () => {
  try { await downloadPng(canvas, "triangle.png"); }
  catch (cause) { status.textContent = `Could not save PNG: ${cause.message}`; }
});
new ResizeObserver(() => { if (ready) paint(); }).observe(canvas);
document.addEventListener("visibilitychange", () => { if (document.hidden) stop(); else if (ready) animate(); });
canvas.addEventListener("webglcontextlost", event => {
  event.preventDefault(); contextLost = true; stop(); ready = false;
  if (api) api.destroy(true);
  toggle.disabled = true; download.disabled = true;
  reset.disabled = true; status.dataset.error = "true";
  status.textContent = "Context lost. Waiting for recovery.";
});
canvas.addEventListener("webglcontextrestored", () => { contextLost = false; start(); });
window.addEventListener("pagehide", () => { disposed = true; stop(); if (api) api.destroy(contextLost); ready = false; });
window.addEventListener("pageshow", event => { if (event.persisted) { disposed = false; if (!contextLost) start(); } });
start();
