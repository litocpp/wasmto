import fs from "node:fs";
import http from "node:http";

const [javascriptPath, wasmPath, port = "8000"] = process.argv.slice(2);
if (!javascriptPath || !wasmPath) throw new Error("usage: node serve.mjs generated.js generated.wasm [port]");
const files = new Map();
for (const [route, name, type] of [["/", "index.html", "text/html; charset=utf-8"],
  ["/style.css", "style.css", "text/css"], ["/app.mjs", "app.mjs", "text/javascript"],
  ["/worker.mjs", "worker.mjs", "text/javascript"]]) {
  files.set(route, [fs.readFileSync(new URL(name, import.meta.url)), type]);
}
files.set("/image-filter.js", [fs.readFileSync(javascriptPath), "text/javascript"]);
files.set("/image-filter.wasm", [fs.readFileSync(wasmPath), "application/wasm"]);
http.createServer((request, response) => {
  if (!["GET", "HEAD"].includes(request.method)) { response.writeHead(405); response.end(); return; }
  const file = files.get(new URL(request.url, "http://localhost").pathname);
  if (!file) { response.writeHead(404); response.end("Not found"); return; }
  response.writeHead(200, { "Content-Type": file[1], "Content-Length": file[0].length });
  response.end(request.method === "HEAD" ? undefined : file[0]);
}).listen(Number(port), "127.0.0.1", () => {
  console.log(`image-filter: http://127.0.0.1:${port}`);
});
