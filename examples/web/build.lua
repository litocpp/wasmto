local esbuild = lito.tool("esbuild")
local files = {}
local entries = {
  "home.js", "home.css", "shared/ui.js", "shared/worker.js", "shared/style.css",
  "image-filter/app.js", "image-filter/worker.js", "image-filter/style.css",
  "noise/app.js", "noise/worker.js", "noise/style.css",
  "webgl-triangle/app.js", "webgl-triangle/style.css",
}
for _, entry in ipairs(entries) do
  files[#files + 1] = '"' .. entry .. '"'
  local inputs = { "src/" .. entry }
  if entry == "home.js" then inputs[#inputs + 1] = "examples.mjs" end
  lito.run({
    tool = esbuild,
    cwd = ".",
    args = { "src/" .. entry, "--bundle", "--minify", "--format=esm", "--target=es2020",
             "--external:../shared/*", "--outfile=@OUTPUT@" },
    inputs = inputs,
    outputs = { "site/" .. entry },
  })
end
for _, entry in ipairs({ "index.html", "image-filter/index.html", "noise/index.html", "webgl-triangle/index.html" }) do
  files[#files + 1] = '"' .. entry .. '"'
  lito.configure_file({ input = "src/" .. entry, output = "site/" .. entry, values = {} })
end
lito.configure_file({ input = "src/manifest.json.in", output = "site.json",
                      values = { files = table.concat(files, ",") } })
