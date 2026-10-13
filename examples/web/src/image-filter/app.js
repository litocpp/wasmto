import { mountWorkbench } from "../shared/shell.js";
import { downloadPng } from "../shared/ui.js";
import sampleUrl from "./lena.jpg";

const element = id => document.getElementById(id);
const original = element("original"), output = element("output");
const originalContext = original.getContext("2d", { willReadFrequently: true });
const file = element("file"), sample = element("sample");
const process = element("process"), download = element("download");
let worker, pending, request = 0, imageRevision = 0, filename = "sample", hasImage = false, busy = false;
mountWorkbench("image-filter", [{ key: "r", label: "Convert", button: "#process" }, { key: "s", label: "Save PNG", button: "#download" }]);

function status(message, error = false) {
  element("status").textContent = message;
  element("status").classList.toggle("error", error);
}

function controls(value) {
  busy = value;
  file.disabled = sample.disabled = value;
  process.disabled = value || !hasImage;
  download.disabled = value || output.hidden;
}

function resetOutput() {
  output.hidden = true;
  element("placeholder").hidden = false;
  element("elapsed").textContent = "";
  download.disabled = true;
}

function loaded(name) {
  hasImage = true;
  filename = name.replace(/\.[^.]+$/, "") || "image";
  element("filename").textContent = name;
  element("dimensions").textContent = `${original.width} × ${original.height}`;
  resetOutput();
  status("Ready");
}

async function loadImage(source, name) {
  resetOutput(); controls(true); status("Loading image");
  const revision = ++imageRevision;
  const isSample = source instanceof URL;
  let bitmap;
  try {
    if (isSample) {
      const response = await fetch(source);
      if (!response.ok) throw new Error("Could not load sample");
      source = await response.blob();
    }
    if (revision !== imageRevision) return;
    bitmap = await createImageBitmap(source);
    if (revision !== imageRevision) return;
    if (bitmap.width * bitmap.height > 16000000) throw new Error("Image exceeds 16 million pixels. Choose a smaller image.");
    original.width = bitmap.width; original.height = bitmap.height;
    originalContext.drawImage(bitmap, 0, 0);
    loaded(name);
  } catch (error) {
    if (revision !== imageRevision) return;
    hasImage = false;
    originalContext.clearRect(0, 0, original.width, original.height);
    element("dimensions").textContent = "";
    element("filename").textContent = "";
    status(error.message.includes("16 million") ? error.message : isSample ? "Could not load sample. Try again." : "Could not read this image. Choose a supported image.", true);
  } finally {
    bitmap?.close(); if (revision === imageRevision) { file.value = ""; controls(false); }
  }
}

function sampleImage() {
  return loadImage(new URL(sampleUrl, import.meta.url), "lena.jpg");
}

file.addEventListener("change", () => {
  const selected = file.files[0];
  if (selected) loadImage(selected, selected.name);
});

function getWorker() {
  if (worker) return worker;
  const owner = new Worker(new URL("./worker.js", import.meta.url), { type: "module" });
  worker = owner;
  owner.addEventListener("message", ({ data }) => {
    if (owner !== worker || pending?.id !== data.id) return;
    const current = pending; pending = undefined;
    if (data.error) {
      if (data.restart) { worker.terminate(); worker = undefined; }
      current.reject(new Error(data.error));
    }
    else current.resolve(data);
  });
  owner.addEventListener("error", () => {
    if (owner !== worker) return;
    pending?.reject(new Error("Could not load image processing. Try again."));
    pending = undefined; worker.terminate(); worker = undefined;
  });
  return worker;
}

process.addEventListener("click", async () => {
  if (busy || !hasImage) return;
  resetOutput(); controls(true); status("Converting");
  try {
    const { width, height } = original;
    const pixels = originalContext.getImageData(0, 0, width, height);
    const response = await new Promise((resolve, reject) => {
      const owner = getWorker();
      const id = ++request; pending = { id, resolve, reject };
      try { owner.postMessage({ id, width, height, buffer: pixels.data.buffer }, [pixels.data.buffer]); }
      catch (error) { pending = undefined; reject(error); }
    });
    output.width = response.width; output.height = response.height;
    output.getContext("2d").putImageData(new ImageData(new Uint8ClampedArray(response.buffer), width, height), 0, 0);
    output.hidden = false; element("placeholder").hidden = true;
    element("elapsed").textContent = `${response.elapsed.toFixed(1)} ms`;
    status("Ready");
  } catch (error) {
    status(`Conversion failed: ${error.message}`, true);
  } finally {
    controls(false);
  }
});

download.addEventListener("click", async () => {
  if (busy || output.hidden) return;
  try { await downloadPng(output, `${filename}-grayscale.png`); }
  catch (error) { status(error.message, true); }
});

window.addEventListener("pagehide", () => {
  ++imageRevision;
  pending?.reject(new Error("Conversion interrupted. Convert again.")); pending = undefined;
  worker?.terminate(); worker = undefined;
  controls(false);
});
sample.addEventListener("click", sampleImage);
sampleImage();
