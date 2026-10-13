const element = id => document.getElementById(id);
const original = element("original"), output = element("output");
const originalContext = original.getContext("2d", { willReadFrequently: true });
const file = element("file"), sample = element("sample");
const process = element("process"), download = element("download");
let worker, pending, request = 0, filename = "sample", hasImage = false, busy = false;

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
  status("图片已准备好，点击“转为灰度”。");
}

function sampleImage() {
  original.width = 640; original.height = 400;
  const context = originalContext;
  const gradient = context.createLinearGradient(0, 0, 640, 400);
  gradient.addColorStop(0, "#2768bb"); gradient.addColorStop(.5, "#56baae"); gradient.addColorStop(1, "#efb14b");
  context.fillStyle = gradient; context.fillRect(0, 0, 640, 400);
  context.fillStyle = "#e77d91"; context.beginPath(); context.arc(455, 130, 95, 0, Math.PI * 2); context.fill();
  context.fillStyle = "#f5f8fb"; context.font = "bold 78px sans-serif"; context.fillText("wasmto", 48, 315);
  loaded("示例图"); filename = "sample";
  file.value = "";
  controls(false);
}

file.addEventListener("change", async () => {
  const selected = file.files[0];
  if (!selected) return;
  resetOutput(); controls(true);
  let bitmap;
  try {
    bitmap = await createImageBitmap(selected);
    if (bitmap.width * bitmap.height > 16000000) throw new Error("图片超过 1600 万像素，请选择较小的图片。");
    original.width = bitmap.width; original.height = bitmap.height;
    originalContext.drawImage(bitmap, 0, 0);
    loaded(selected.name);
  } catch (error) {
    hasImage = false;
    originalContext.clearRect(0, 0, original.width, original.height);
    element("dimensions").textContent = "";
    element("filename").textContent = "";
    status(error.message.includes("1600") ? error.message : "无法读取这张图片，请选择有效的图片文件。", true);
  } finally {
    bitmap?.close(); file.value = ""; controls(false);
  }
});

function getWorker() {
  if (worker) return worker;
  worker = new Worker(new URL("./worker.mjs", import.meta.url), { type: "module" });
  worker.addEventListener("message", ({ data }) => {
    if (pending?.id !== data.id) return;
    const current = pending; pending = undefined;
    if (data.error) {
      if (data.restart) { worker.terminate(); worker = undefined; }
      current.reject(new Error(data.error));
    }
    else current.resolve(data);
  });
  worker.addEventListener("error", () => {
    pending?.reject(new Error("图片处理模块加载失败，请检查服务文件后重试。"));
    pending = undefined; worker.terminate(); worker = undefined;
  });
  return worker;
}

process.addEventListener("click", async () => {
  if (busy || !hasImage) return;
  resetOutput(); controls(true); status("正在转为灰度…");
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
    status("灰度图片已完成，可以下载 PNG。");
  } catch (error) {
    status(`处理失败：${error.message}`, true);
  } finally {
    controls(false);
  }
});

download.addEventListener("click", () => {
  if (busy || output.hidden) return;
  const name = filename;
  output.toBlob(blob => {
    if (!blob) { status("无法生成 PNG，请重新处理图片。", true); return; }
    const url = URL.createObjectURL(blob), link = document.createElement("a");
    link.href = url; link.download = `${name}-grayscale.png`; link.click();
    setTimeout(() => URL.revokeObjectURL(url), 1000);
  }, "image/png");
});

sample.addEventListener("click", sampleImage);
sampleImage();
