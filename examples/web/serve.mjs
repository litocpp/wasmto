import fs from "node:fs";
import path from "node:path";
import http from "node:http";

const [directory, port = "8000", base = "/"] = process.argv.slice(2);
if (!directory || !base.startsWith("/") || !base.endsWith("/"))
  throw new Error("usage: node web/serve.mjs SITE [port] [/base/]");
const root = fs.realpathSync(directory);
const types = new Map([[".html", "text/html; charset=utf-8"], [".css", "text/css"],
  [".js", "text/javascript"], [".mjs", "text/javascript"], [".json", "application/json"],
  [".wasm", "application/wasm"], [".ttf", "font/ttf"], [".txt", "text/plain; charset=utf-8"]]);
http.createServer((request, response) => {
  if (!["GET", "HEAD"].includes(request.method)) { response.writeHead(405); response.end(); return; }
  try {
    const url = new URL(request.url, "http://localhost");
    const pathname = decodeURIComponent(url.pathname);
    if (!pathname.startsWith(base)) { response.writeHead(404); response.end(); return; }
    let file = path.resolve(root, pathname.slice(base.length));
    if (file !== root && !file.startsWith(root + path.sep)) { response.writeHead(404); response.end(); return; }
    const stat = fs.statSync(file);
    if (stat.isDirectory()) {
      if (!pathname.endsWith("/")) {
        response.writeHead(308, { Location: url.pathname + "/" + url.search }); response.end(); return;
      }
      file = path.join(file, "index.html");
    }
    if (!fs.statSync(file).isFile() || !fs.realpathSync(file).startsWith(root + path.sep)) {
      response.writeHead(404); response.end(); return;
    }
    response.writeHead(200, { "Content-Type": types.get(path.extname(file)) || "application/octet-stream",
      "Content-Length": fs.statSync(file).size });
    if (request.method === "HEAD") response.end();
    else fs.createReadStream(file).pipe(response);
  } catch (error) {
    response.writeHead(error instanceof URIError ? 400 : error.code === "ENOENT" || error.code === "ENOTDIR" ? 404 : 500);
    response.end();
  }
}).listen(Number(port), "127.0.0.1", () => console.log(`Examples: http://127.0.0.1:${port}${base}`));
