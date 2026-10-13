local esbuild = lito.tool("esbuild")
local files = {}
local entries = {
  "home.js", "home.css", "shared/ui.js", "shared/worker.js", "shared/controls.js", "shared/shell.js", "shared/style.css",
  "image-filter/app.js", "image-filter/worker.js", "image-filter/style.css",
  "noise/app.js", "noise/worker.js", "noise/style.css",
  "webgl-triangle/app.js", "webgl-triangle/style.css",
  "webgpu-triangle/app.js", "webgpu-triangle/style.css",
}
for _, entry in ipairs(entries) do
  files[#files + 1] = '"' .. entry .. '"'
  local inputs = { "src/" .. entry }
  local outputs = { "site/" .. entry }
  local args = { "src/" .. entry, "--bundle", "--minify", "--format=esm", "--target=es2020",
                 "--external:../shared/*", "--external:./controls.js", "--outfile=@OUTPUT@" }
  if entry == "shared/shell.js" or entry == "home.js" then inputs[#inputs + 1] = "examples.mjs" end
  if entry == "home.css" or entry == "home.js" then args[#args + 1] = "--external:./shared/*" end
  if entry == "image-filter/app.js" then
    args[#args] = "--outfile=@OUTPUT:1@"
    args[#args + 1] = "--loader:.jpg=file"
    args[#args + 1] = "--asset-names=[name]"
    inputs[#inputs + 1] = "src/image-filter/lena.jpg"
    outputs[#outputs + 1] = "site/image-filter/lena.jpg"
    files[#files + 1] = '"image-filter/lena.jpg"'
  end
  if entry == "shared/style.css" then
    args[#args] = "--outfile=@OUTPUT:1@"
    args[#args + 1] = "--loader:.ttf=file"
    args[#args + 1] = "--asset-names=fonts/[name]"
    for _, font in ipairs({ "Barlow-Regular.ttf", "Barlow-SemiBold.ttf", "Michroma-Regular.ttf" }) do
      inputs[#inputs + 1] = "src/shared/fonts/" .. font
      outputs[#outputs + 1] = "site/shared/fonts/" .. font
      files[#files + 1] = '"shared/fonts/' .. font .. '"'
    end
  end
  lito.run({ tool = esbuild, cwd = ".", args = args, inputs = inputs, outputs = outputs })
end
for _, entry in ipairs({ "index.html", "image-filter/index.html", "noise/index.html", "webgl-triangle/index.html", "webgpu-triangle/index.html",
                         "image-filter/SOURCES.txt",
                         "shared/fonts/OFL-Barlow.txt", "shared/fonts/OFL-Michroma.txt", "shared/fonts/SOURCES.txt" }) do
  files[#files + 1] = '"' .. entry .. '"'
  lito.configure_file({ input = "src/" .. entry, output = "site/" .. entry, values = {} })
end
lito.configure_file({ input = "src/manifest.json.in", output = "site.json",
                      values = { files = table.concat(files, ",") } })
