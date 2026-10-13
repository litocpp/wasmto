const form = document.querySelector("#controls");
const canvas = document.querySelector("#canvas");
const context = canvas.getContext("2d");
const status = document.querySelector("#status");
const download = document.querySelector("#download");
const placeholder = document.querySelector("#placeholder");
const fields = Object.fromEntries([...form.querySelectorAll("input, select")].map(field => [field.id, field]));
let worker;
let nextId = 0;
let revision = 0;
let pending;
let active;
let completed;
let timer;

function createWorker() {
  worker = new Worker("./worker.mjs", { type: "module" });
  worker.addEventListener("message", ({ data }) => {
    if (!active || data.id !== active.id) return;
    const request = active;
    active = undefined;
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
        status.textContent = `已生成 · ${data.elapsed.toFixed(1)} ms`;
        document.querySelector("#caption").textContent = `${settings.algorithm === 0 ? "Perlin" : "Simplex"}${settings.fractal ? " / fBm" : ""}`;
        document.querySelector("#space").textContent = settings.dimensions === 2 ? "二维" : `三维 · Z = ${settings.z.toFixed(2)}`;
        document.querySelector("#extent").textContent = `${settings.size} × ${settings.size} px`;
      }
    }
    dispatch();
  });
  worker.addEventListener("error", event => {
    event.preventDefault();
    worker.terminate();
    worker = undefined;
    active = pending = undefined;
    fail("噪音模块运行失败，请重新生成。");
  });
}

function fail(message) {
  completed = undefined;
  download.disabled = true;
  canvas.hidden = true;
  placeholder.hidden = false;
  placeholder.textContent = "调整参数后重新生成";
  status.dataset.error = "true";
  status.textContent = message;
  document.querySelector("#extent").textContent = "";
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
    fail("Seed 需要是 0 到 4294967295 之间的整数。");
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
  status.textContent = "正在采样…";
  dispatch();
}

function updateControls() {
  document.querySelector("#slice-control").hidden = fields.dimensions.value !== "3";
  document.querySelector("#fractal-controls").disabled = !fields.fractal.checked;
  for (const name of ["span", "z", "octaves", "gain", "lacunarity"]) {
    document.querySelector(`#${name}-value`).value = Number(fields[name].value).toFixed(name === "octaves" ? 0 : 2);
  }
}

form.addEventListener("input", () => {
  ++revision;
  completed = undefined;
  updateControls();
  // Keep one in-flight request and replace only the queued request.
  clearTimeout(timer);
  timer = setTimeout(render, 90);
  download.disabled = true;
  status.textContent = "正在采样…";
});
form.addEventListener("submit", event => { event.preventDefault(); render(); });
document.querySelector("#randomize").addEventListener("click", () => {
  const seed = new Uint32Array(1);
  crypto.getRandomValues(seed);
  fields.seed.value = seed[0];
  render();
});
download.addEventListener("click", () => {
  if (!completed) return;
  const settings = completed;
  canvas.toBlob(blob => {
    if (!blob) { status.textContent = "PNG 编码失败，请重试。"; return; }
    const url = URL.createObjectURL(blob);
    const link = document.createElement("a");
    link.href = url;
    link.download = `linoise-${settings.algorithm === 0 ? "perlin" : "simplex"}-${settings.seed}.png`;
    link.click();
    setTimeout(() => URL.revokeObjectURL(url), 1000);
  }, "image/png");
});

updateControls();
render();
