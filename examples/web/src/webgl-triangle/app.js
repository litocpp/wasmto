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
  document.querySelector("#resolution").textContent = `${width} × ${height}`;
}
function paint() {
  if (!ready || disposed) return;
  try {
    resize();
    if (!api.draw(elapsed, canvas.width, canvas.height)) throw new Error(api.errorMessage() || "绘制没有完成");
    document.querySelector("#elapsed").textContent = `${(elapsed / 1000).toFixed(1)} s`;
  } catch (cause) { fail("绘制中断，请重置重试", cause.message); }
}
function tick(time) {
  frame = undefined;
  if (!ready || disposed || !playing || document.hidden) return;
  if (previous !== undefined) elapsed += Math.min(time - previous, 100);
  previous = time; paint();
  if (ready && playing) frame = requestAnimationFrame(tick);
}
function animate() {
  stop(); toggle.textContent = playing ? "暂停" : "继续";
  status.textContent = playing ? "正在旋转" : "已暂停";
  if (ready && playing && !document.hidden) frame = requestAnimationFrame(tick);
}
async function start() {
  if (loading) return;
  loading = true; reset.disabled = true; stop(); ready = false;
  status.textContent = "正在准备画面"; status.dataset.error = "false"; error.hidden = true;
  try {
    api = await load();
    if (disposed) return;
    gl ||= canvas.getContext("webgl2", { alpha: false, antialias: true, preserveDrawingBuffer: true });
    if (!gl) { fail("浏览器无法创建 WebGL2 画面"); return; }
    if (!api.initialize(gl, "")) throw new Error(api.errorMessage());
    elapsed = 0; ready = true;
    placeholder.hidden = true; toggle.disabled = false; download.disabled = false;
    paint(); if (ready) animate();
  } catch (cause) { fail("初始化失败，请重置重试", cause.message); }
  finally { loading = false; reset.disabled = false; }
}
toggle.addEventListener("click", () => { playing = !playing; animate(); });
reset.addEventListener("click", start);
download.addEventListener("click", async () => {
  try { await downloadPng(canvas, "triangle.png"); }
  catch (cause) { status.textContent = `下载失败：${cause.message}`; }
});
new ResizeObserver(() => { if (ready) paint(); }).observe(canvas);
document.addEventListener("visibilitychange", () => { if (document.hidden) stop(); else if (ready) animate(); });
canvas.addEventListener("webglcontextlost", event => {
  event.preventDefault(); stop(); ready = false;
  if (api) api.destroy(true);
  toggle.disabled = true; download.disabled = true;
  status.textContent = "画面已断开，等待恢复";
});
canvas.addEventListener("webglcontextrestored", start);
window.addEventListener("pagehide", () => { disposed = true; stop(); if (api) api.destroy(!ready); ready = false; });
window.addEventListener("pageshow", event => { if (event.persisted) { disposed = false; start(); } });
start();
