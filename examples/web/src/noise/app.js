import { mountWorkbench } from "../shared/shell.js";
import { downloadPng } from "../shared/ui.js";

const form = document.querySelector("#controls");
const canvas = document.querySelector("#canvas");
const context = canvas.getContext("2d");
const status = document.querySelector("#status");
const download = document.querySelector("#download");
const placeholder = document.querySelector("#placeholder");
const fields = Object.fromEntries([...form.elements].filter(field => field.name).map(field => [field.name, field]));
mountWorkbench("noise", [{ key: "r", label: "Render", button: "#render" }, { key: "s", label: "Save PNG", button: "#download" }]);
let worker;
let nextId = 0;
let revision = 0;
let pending;
let active;
let completed;
let timer;

function createWorker() {
  const owner = new Worker(new URL("./worker.js", import.meta.url), { type: "module" });
  worker = owner;
  owner.addEventListener("message", ({ data }) => {
    if (owner !== worker || !active || data.id !== active.id) return;
    const request = active;
    active = undefined;
    if (data.restart) { owner.terminate(); worker = undefined; }
    if (!pending && request.revision === revision) {
      if (data.error) fail(data.error);
      else {
        const { settings } = request;
        canvas.width = canvas.height = settings.size;
        context.putImageData(new ImageData(new Uint8ClampedArray(data.buffer), settings.size, settings.size), 0, 0);
        canvas.hidden = false;
        placeholder.hidden = true;
        completed = settings;
        download.disabled = false;
        status.dataset.error = "false";
        status.textContent = "Ready";
        document.querySelector("#elapsed").textContent = `${data.elapsed.toFixed(1)} ms`;
        document.querySelector("#caption").textContent = `${settings.algorithm === 0 ? "Perlin" : "Simplex"}${settings.fractal ? " / fBm" : ""}`;
        document.querySelector("#space").hidden = settings.dimensions === 2;
        document.querySelector("#space").textContent = `3D slice / Z ${settings.z.toFixed(2)}`;
        document.querySelector("#extent").textContent = `${settings.size} × ${settings.size}`;
      }
    }
    dispatch();
  });
  owner.addEventListener("error", event => {
    if (owner !== worker) return;
    event.preventDefault();
    owner.terminate();
    worker = undefined;
    active = pending = undefined;
    fail("Could not render noise. Try again.");
  });
}

function fail(message) {
  completed = undefined;
  download.disabled = true;
  canvas.hidden = true;
  placeholder.hidden = false;
  placeholder.textContent = "Render to preview";
  status.dataset.error = "true";
  status.textContent = message;
  document.querySelector("#elapsed").textContent = "";
}

function dispatch() {
  if (active || !pending) return;
  if (!worker) createWorker();
  active = pending;
  pending = undefined;
  worker.postMessage(active);
}

function render() {
  clearTimeout(timer);
  ++revision;
  if (!form.reportValidity()) {
    pending = undefined;
    if (active) { worker.terminate(); worker = undefined; active = undefined; }
    fail("Seed must be an integer from 0 to 4294967295.");
    return;
  }
  const settings = Object.fromEntries(Object.entries(fields).filter(([,field]) => field.type !== "checkbox")
    .map(([name, field]) => [name, Number(field.value)]));
  settings.fractal = fields.fractal.checked;
  if (!settings.fractal) settings.octaves = 1;
  pending = { id: ++nextId, revision, settings };
  completed = undefined;
  download.disabled = true;
  status.dataset.error = "false";
  status.textContent = "Rendering";
  dispatch();
}

function updateControls() {
  document.querySelector("#slice-control").hidden = fields.dimensions.value !== "3";
  document.querySelector("#fractal-controls").disabled = !fields.fractal.checked;
}

form.addEventListener("input", () => {
  ++revision;
  completed = undefined;
  updateControls();
  // Keep one in-flight request and replace only the queued request.
  clearTimeout(timer);
  timer = setTimeout(render, 90);
  download.disabled = true;
  status.textContent = "Rendering";
});
form.addEventListener("submit", event => { event.preventDefault(); render(); });
document.querySelector("#randomize").addEventListener("click", () => {
  const seed = new Uint32Array(1);
  crypto.getRandomValues(seed);
  fields.seed.value = seed[0];
  render();
});
download.addEventListener("click", async () => {
  if (!completed) return;
  const settings = completed;
  try { await downloadPng(canvas, `linoise-${settings.algorithm === 0 ? "perlin" : "simplex"}-${settings.seed}.png`); }
  catch (error) { status.textContent = error.message; }
});

window.addEventListener("pagehide", () => {
  clearTimeout(timer);
  worker?.terminate(); worker = undefined; active = pending = undefined;
});
window.addEventListener("pageshow", event => { if (event.persisted && !completed) render(); });
updateControls();
render();
