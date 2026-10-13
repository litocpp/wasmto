import fs from "node:fs";
import path from "node:path";
import { spawnSync } from "node:child_process";
import { fileURLToPath } from "node:url";
import { parseArgs } from "node:util";
import { examples } from "./examples.mjs";

const root = fileURLToPath(new URL("../", import.meta.url));
const { values } = parseArgs({ options: {
  out: { type: "string", default: "build/site" },
  "build-dir": { type: "string", default: "build" },
  profile: { type: "string", default: "release" },
  lito: { type: "string", default: process.env.LITO || "lito" },
  jobs: { type: "string", default: "4" },
  help: { type: "boolean" },
}});
if (values.help) {
  console.log("usage: node web/build.mjs [--out DIR] [--build-dir DIR] [--profile release] [--lito COMMAND] [--jobs N]");
  process.exit(0);
}
const out = path.resolve(values.out);
const build = path.resolve(values["build-dir"]);
const reportPath = path.join(build, "outputs.json");
const marker = ".wasmto-examples.json";

function requireValue(condition, message) { if (!condition) throw new Error(message); }
function readJson(file) { return JSON.parse(fs.readFileSync(file, "utf8")); }
function safeRelative(file) {
  return typeof file === "string" && file.length > 0 && !file.includes("\\") &&
    !path.isAbsolute(file) && file.split("/").every(part => part && part !== "." && part !== "..");
}

const registered = new Set();
for (const example of examples) {
  requireValue(/^[a-z][a-z0-9-]*$/.test(example.id), "Invalid example id");
  const key = `${example.package}:${example.target}`;
  requireValue(!registered.has(key), `Duplicate example target ${key}`);
  registered.add(key);
}
requireValue(new Set(examples.map(example => example.id)).size === examples.length, "Duplicate example route");
requireValue(out !== root && !root.startsWith(out + path.sep), "Output cannot contain the source workspace");
requireValue(out !== build && !build.startsWith(out + path.sep), "Output cannot contain the build directory");
if (fs.existsSync(out) && fs.readdirSync(out).length) {
  requireValue(fs.existsSync(path.join(out, marker)), "Output is not a wasmto examples site");
  requireValue(readJson(path.join(out, marker)).format === "wasmto-examples-site", "Invalid output marker");
}

fs.mkdirSync(build, { recursive: true });
const args = ["build", "-p", "wasmto-examples-web"];
for (const example of examples) args.push("-p", example.package);
args.push("--profile", values.profile, "--build-dir", build,
  "--outputs-json", reportPath, "-j", values.jobs);
const result = spawnSync(values.lito, args, { cwd: root, stdio: "inherit" });
if (result.error) throw result.error;
if (result.status !== 0) process.exit(result.status || 1);

const report = readJson(reportPath);
requireValue(report.format === "lito-build-outputs" && report.version === 1, "Unsupported Lito outputs report");
requireValue(Array.isArray(report.artifacts) && Array.isArray(report["generated-packages"]) &&
  typeof report.target === "string", "Invalid Lito outputs report");
requireValue(report.profile === values.profile && report.target.startsWith("wasm32-unknown-unknown"),
  "Expected a Wasm build with the requested profile");
const frontends = report["generated-packages"].filter(item => item.package === "wasmto-examples-web");
requireValue(frontends.length === 1, "Missing or duplicate frontend package output");
const frontend = frontends[0].directory;
const resources = readJson(path.join(frontend, "site.json"));
requireValue(resources.format === "wasmto-examples-web" && resources.version === 1, "Unsupported frontend output");
requireValue(Array.isArray(resources.files) && resources.files.length > 0, "Missing frontend files");
const artifacts = report.artifacts.filter(item => item.kind === "bin");
requireValue(artifacts.length === registered.size && artifacts.every(item => registered.has(`${item.package}:${item.name}`)),
  "Built examples do not match the frontend registration");

fs.mkdirSync(path.dirname(out), { recursive: true });
const staging = fs.mkdtempSync(path.join(path.dirname(out), `.${path.basename(out)}-`));
let backup;
try {
  const destinations = new Set();
  function copy(source, relative) {
    requireValue(safeRelative(relative) && !destinations.has(relative), `Invalid or duplicate output ${relative}`);
    requireValue(fs.lstatSync(source).isFile(), `Expected a regular file: ${source}`);
    const destination = path.join(staging, relative);
    fs.mkdirSync(path.dirname(destination), { recursive: true });
    fs.copyFileSync(source, destination);
    destinations.add(relative);
  }
  for (const file of resources.files) {
    requireValue(safeRelative(file), `Invalid frontend path ${file}`);
    copy(path.join(frontend, "site", file), file);
  }
  for (const example of examples) {
    const matching = artifacts.filter(item => item.package === example.package && item.name === example.target);
    requireValue(matching.length === 1, `Missing or duplicate artifact ${example.id}`);
    for (const [role, extension] of [["runtime", "wasm"], ["javascript-module", "js"], ["typescript-declaration", "d.ts"]]) {
      const files = matching[0].files.filter(file => file.role === role && file.publish);
      requireValue(files.length === 1, `Missing or duplicate ${role} for ${example.id}`);
      copy(files[0].path, `${example.id}/${example.target}.${extension}`);
    }
    for (const file of ["index.html", "app.js", "style.css", ...(example.worker === false ? [] : ["worker.js"])])
      requireValue(destinations.has(`${example.id}/${file}`), `Missing frontend entry ${example.id}/${file}`);
  }
  fs.writeFileSync(path.join(staging, ".nojekyll"), "");
  fs.writeFileSync(path.join(staging, marker), JSON.stringify({ format: "wasmto-examples-site", version: 1,
    examples: examples.map(example => example.id) }, null, 2) + "\n");
  if (fs.existsSync(out)) {
    backup = `${staging}-previous`;
    fs.renameSync(out, backup);
  }
  fs.renameSync(staging, out);
  if (backup) fs.rmSync(backup, { recursive: true });
} catch (error) {
  if (backup && !fs.existsSync(out)) fs.renameSync(backup, out);
  fs.rmSync(staging, { recursive: true, force: true });
  throw error;
}
console.log(`Examples site: ${out}`);
