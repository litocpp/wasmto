export const examples = [
  { id: "image-filter", package: "wasmto-image-filter", target: "image-filter",
    title: "图片灰度", description: "选择一张图片，对照原图与灰度结果，保留透明度并导出 PNG。",
    category: "图片处理" },
  { id: "noise", package: "wasmto-noise", target: "noise",
    title: "噪音实验台", description: "探索 Perlin、Simplex 与 fBm。调节 Seed 和频率，观察二维纹理与三维切片。",
    category: "程序化纹理" },
  { id: "webgl-triangle", package: "wasmto-webgl-triangle", target: "webgl-triangle", worker: false,
    title: "旋转三角形", description: "观察顶点颜色与旋转，暂停画面或重置视角。", category: "实时绘制" },
];
