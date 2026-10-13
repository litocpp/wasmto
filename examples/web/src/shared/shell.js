import "./controls.js";
import { examples } from "../../examples.mjs";

const root = new URL("../", import.meta.url);

export function mountWorkbench(active, commands) {
  const header = document.createElement("header");
  header.className = "app-header";
  const brand = document.createElement("a");
  brand.className = "wordmark";
  brand.href = root.href;
  brand.textContent = "wasmto";
  const nav = document.createElement("nav");
  nav.className = "example-tabs";
  nav.setAttribute("aria-label", "Examples");
  for (const example of examples) {
    const link = document.createElement("a");
    link.href = new URL(`${example.id}/`, root).href;
    link.textContent = example.title;
    if (example.id === active) link.setAttribute("aria-current", "page");
    nav.append(link);
  }
  header.append(brand, nav);
  document.body.prepend(header);

  const footer = document.createElement("footer");
  footer.className = "command-strip";
  const shortcuts = commands.map(command => {
    const button = document.querySelector(command.button);
    const hint = document.createElement("span");
    hint.className = "command-hint";
    const key = document.createElement("kbd");
    key.textContent = command.key === " " ? "Space" : command.key.toUpperCase();
    hint.append(key, document.createTextNode(command.label));
    footer.append(hint);
    return { ...command, button, hint };
  });
  document.body.append(footer);

  function keydown(event) {
    if (event.defaultPrevented || event.isComposing || event.repeat || event.ctrlKey || event.altKey || event.metaKey) return;
    if (event.target instanceof Element) {
      if (event.target.isContentEditable || event.target.closest("input, select, textarea")) return;
      if (event.key === " " && event.target.closest("button, a")) return;
    }
    const command = shortcuts.find(item => item.key === event.key.toLowerCase());
    if (!command || command.button.matches(":disabled")) return;
    event.preventDefault();
    command.button.click();
  }
  function syncHints() {
    for (const command of shortcuts) command.hint.dataset.disabled = String(command.button.matches(":disabled"));
  }
  const observer = new MutationObserver(syncHints);
  let keyboard;
  function attach() {
    keyboard?.abort();
    keyboard = new AbortController();
    document.addEventListener("keydown", keydown, { signal: keyboard.signal });
    for (const command of shortcuts) observer.observe(command.button, { attributes: true, attributeFilter: ["disabled"] });
    syncHints();
  }
  function detach() { keyboard.abort(); observer.disconnect(); }
  window.addEventListener("pagehide", detach);
  window.addEventListener("pageshow", attach);
  attach();
}
