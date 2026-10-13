import { examples } from "../examples.mjs";
import { mountWorkbench } from "./shared/shell.js";

mountWorkbench("", []);
const list = document.querySelector("#examples");
for (const [index, example] of examples.entries()) {
  const link = document.createElement("a");
  link.className = "example-entry";
  link.href = new URL(`./${example.id}/`, import.meta.url);
  const number = document.createElement("span");
  number.className = "example-number";
  number.textContent = String(index + 1).padStart(2, "0");
  const title = document.createElement("span");
  title.textContent = example.title;
  const arrow = document.createElement("span");
  arrow.textContent = "↗";
  arrow.setAttribute("aria-hidden", "true");
  link.append(number, title, arrow);
  list.append(link);
}
