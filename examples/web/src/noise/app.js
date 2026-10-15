import { mountWorkbench } from "../shared/shell.js";
import { downloadPng } from "../shared/ui.js";

const form = document.querySelector("#controls");
const canvas = document.querySelector("#canvas");
const context = canvas.getContext("2d");
const status = document.querySelector("#status");
const download = document.querySelector("#download");
const placeholder = document.querySelector("#placeholder");
const fields = Object.fromEntries([...form.elements].filter(field => field.name).map(field => [field.name, field]));
const algorithms = ["Perlin", "Simplex", "Value", "Cellular"];
const modes = ["", "fBm", "Ridged", "Billow"];
const vectorFields = ["X", "Y", "Z", "Magnitude", "RGB"];
const kinds = ["Scalar", "Vector", "Curl"];
const cellFields = ["Cell value", "F1", "F2", "F2 - F1"];
const presets = {
  clouds: {},
  ridges: { algorithm: 0, mode: 2, span: 8, palette: 2 },
  billows: { algorithm: 1, mode: 3, span: 5 },
  value: { algorithm: 2, mode: 0, span: 8 },
  cells: { algorithm: 3, mode: 0, field: 0, span: 8, size: 256 },
  edges: { algorithm: 3, mode: 0, field: 3, span: 8, size: 256 },
  vector: { kind: 1, dimensions: 3, algorithm: 0, mode: 0, size: 256, output: 4 },
  curl: { kind: 2, dimensions: 3, algorithm: 1, mode: 0, size: 128, output: 4, range: 3 },
};
mountWorkbench("noise", [{ key: "r", label: "Render", button: "#render" }, { key: "s", label: "Save PNG", button: "#download" }]);
let worker, pending, active, completed, timer, drag;
let nextId = 0, revision = 0, lastKind = 0;

function readSettings() {
  return Object.fromEntries(Object.entries(fields).filter(([name]) => name !== "preset")
    .map(([name, field]) => [name, Number(field.value)]));
}
const defaults = readSettings();

function setField(name, value) {
  const control = fields[name].closest("ui-choice, ui-number, ui-range, ui-select");
  if (control) control.value = value;
  else fields[name].value = value;
}

function fieldName(settings) {
  if (settings.kind) return `${kinds[settings.kind]} / ${vectorFields[settings.output]}`;
  return settings.algorithm === 3 ? cellFields[settings.field] : modes[settings.mode];
}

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
        const suffix = fieldName(settings);
        document.querySelector("#caption").textContent = `${algorithms[settings.algorithm]}${suffix ? ` / ${suffix}` : ""}`;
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
    owner.terminate(); worker = undefined; active = pending = undefined;
    fail("Could not render noise. Try again.");
  });
}

function fail(message) {
  completed = undefined; download.disabled = true; canvas.hidden = true; placeholder.hidden = false;
  placeholder.textContent = "Render to preview";
  status.dataset.error = "true"; status.textContent = message;
  document.querySelector("#elapsed").textContent = "";
}

function dispatch() {
  if (active || !pending) return;
  if (!worker) createWorker();
  active = pending; pending = undefined;
  worker.postMessage(active);
}

function render() {
  clearTimeout(timer); ++revision;
  const invalid = [...form.elements].find(field => field.willValidate && !field.validity.valid);
  if (invalid) invalid.closest("details")?.setAttribute("open", "");
  if (!form.reportValidity()) {
    pending = undefined;
    if (active) { worker.terminate(); worker = undefined; active = undefined; }
    fail(invalid?.name === "seed" ? "Seed must be an integer from 0 to 4294967295."
      : invalid?.name === "step" ? "Step must be from 0.000001 to 1, in steps of 0.000001."
      : invalid?.name === "range" ? "Display range must be from 0.01 to 100, in steps of 0.01."
      : "Offsets must be numbers from -10000 to 10000, in steps of 0.001.");
    return;
  }
  const settings = readSettings();
  if (settings.algorithm === 3) settings.mode = 0;
  pending = { id: ++nextId, revision, settings };
  completed = undefined; download.disabled = true;
  status.dataset.error = "false"; status.textContent = "Rendering";
  dispatch();
}

function updateControls() {
  const kind = Number(fields.kind.value), vector = kind !== 0, curl = kind === 2;
  if (vector && fields.algorithm.value === "3") setField("algorithm", 0);
  if (vector && fields.dimensions.value === "2") setField("dimensions", 3);
  if (curl && lastKind !== 2) setField("size", 128);
  const maximum = curl ? 256 : vector ? 512 : 1024;
  if (Number(fields.size.value) > maximum) setField("size", maximum);
  if (!vector && fields.size.value === "128") setField("size", 256);
  fields.algorithm.querySelector('[value="3"]').disabled = vector;
  fields.dimensions.querySelector('[value="2"]').disabled = vector;
  for (const option of fields.size.options) option.disabled = Number(option.value) > maximum || (!vector && option.value === "128");
  const cellular = fields.algorithm.value === "3";
  document.querySelector("#slice-control").hidden = fields.dimensions.value !== "3";
  document.querySelector("#fractal-panel").hidden = cellular;
  fields.mode.disabled = cellular;
  document.querySelector("#fractal-controls").disabled = cellular || fields.mode.value === "0";
  document.querySelector("#cellular-panel").hidden = !cellular;
  document.querySelector("#cellular-controls").disabled = !cellular;
  document.querySelector("#vector-panel").hidden = !vector;
  document.querySelector("#vector-controls").disabled = !vector;
  document.querySelector("#curl-step").hidden = !curl;
  fields.step.disabled = !curl;
  fields.palette.disabled = vector && fields.output.value === "4";
  lastKind = kind;
  document.querySelector("#view-position").textContent = `X ${Number(fields.offsetX.value).toFixed(3)} / Y ${Number(fields.offsetY.value).toFixed(3)}`;
}

function queueRender(custom = true) {
  if (custom) setField("preset", "custom");
  ++revision; completed = undefined; updateControls();
  // Keep one in-flight request and replace only the queued request.
  clearTimeout(timer); timer = setTimeout(render, 90);
  download.disabled = true; status.textContent = "Rendering";
}

form.addEventListener("input", event => { if (event.target.name !== "preset") queueRender(); });
form.addEventListener("submit", event => { event.preventDefault(); render(); });
fields.preset.addEventListener("change", () => {
  const recipe = presets[fields.preset.value];
  if (!recipe) return;
  for (const [name, value] of Object.entries({ ...defaults, ...recipe })) setField(name, value);
  updateControls(); render();
});
document.querySelector("#randomize").addEventListener("click", () => {
  const seed = new Uint32Array(1); crypto.getRandomValues(seed); setField("seed", seed[0]);
  queueRender(); render();
});
document.querySelector("#reset-view").addEventListener("click", () => {
  for (const name of ["offsetX", "offsetY", "span", "z"]) setField(name, defaults[name]);
  queueRender(); render();
});

function moveView(x, y) {
  setField("offsetX", Math.max(-10000, Math.min(10000, x)).toFixed(3));
  setField("offsetY", Math.max(-10000, Math.min(10000, y)).toFixed(3));
  queueRender();
}

canvas.addEventListener("pointerdown", event => {
  if (event.button !== 0 || !event.isPrimary) return;
  canvas.focus(); canvas.setPointerCapture(event.pointerId);
  drag = { id: event.pointerId, x: event.clientX, y: event.clientY,
    offsetX: Number(fields.offsetX.value), offsetY: Number(fields.offsetY.value), span: Number(fields.span.value),
    rect: canvas.getBoundingClientRect(), moved: false };
  canvas.dataset.dragging = "true";
});
canvas.addEventListener("pointermove", event => {
  if (!drag || event.pointerId !== drag.id) return;
  const dx = event.clientX - drag.x, dy = event.clientY - drag.y;
  if (!drag.moved && Math.hypot(dx, dy) < 2) return;
  drag.moved = true;
  moveView(drag.offsetX - dx / drag.rect.width * drag.span, drag.offsetY - dy / drag.rect.height * drag.span);
});
function endDrag(event) {
  if (!drag || event.pointerId !== drag.id) return;
  const moved = drag.moved; drag = undefined;
  canvas.dataset.dragging = "false";
  if (canvas.hasPointerCapture(event.pointerId)) canvas.releasePointerCapture(event.pointerId);
  if (moved) render();
}
canvas.addEventListener("pointerup", endDrag);
canvas.addEventListener("pointercancel", endDrag);
canvas.addEventListener("lostpointercapture", endDrag);
canvas.addEventListener("wheel", event => {
  event.preventDefault();
  if (!event.deltaY) return;
  const previous = Number(fields.span.value);
  const delta = event.deltaY * (event.deltaMode === 1 ? 16 : event.deltaMode === 2 ? canvas.clientHeight : 1);
  const span = Number(Math.max(1, Math.min(32, previous * Math.exp(Math.max(-1, Math.min(1, delta * 0.001))))).toFixed(1));
  if (span === previous) return;
  const rect = canvas.getBoundingClientRect();
  setField("span", span);
  moveView(Number(fields.offsetX.value) + (event.clientX - rect.left - rect.width / 2) / rect.width * (previous - span),
    Number(fields.offsetY.value) + (event.clientY - rect.top - rect.height / 2) / rect.height * (previous - span));
}, { passive: false });
canvas.addEventListener("keydown", event => {
  const directions = { ArrowLeft: [-1, 0], ArrowRight: [1, 0], ArrowUp: [0, -1], ArrowDown: [0, 1] };
  if (!directions[event.key] || event.ctrlKey || event.altKey || event.metaKey) return;
  event.preventDefault();
  const [x, y] = directions[event.key], step = Number(fields.span.value) * (event.shiftKey ? 0.25 : 0.05);
  moveView(Number(fields.offsetX.value) + x * step, Number(fields.offsetY.value) + y * step);
});

download.addEventListener("click", async () => {
  if (!completed) return;
  const settings = completed;
  const suffix = fieldName(settings).toLowerCase().replace(/[^a-z0-9-]+/g, "-");
  try { await downloadPng(canvas, `linoise-${algorithms[settings.algorithm].toLowerCase()}${suffix ? `-${suffix}` : ""}-${settings.seed}.png`); }
  catch (error) { status.textContent = error.message; }
});
window.addEventListener("pagehide", () => {
  clearTimeout(timer); drag = undefined;
  worker?.terminate(); worker = undefined; active = pending = undefined;
});
window.addEventListener("pageshow", event => { if (event.persisted && !completed) render(); });
updateControls(); render();
