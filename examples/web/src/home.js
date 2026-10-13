import { examples } from "../examples.mjs";

const container = document.querySelector("#examples");
for (const example of examples) {
  const link = document.createElement("a");
  link.href = `./${example.id}/`;
  const category = document.createElement("span");
  category.className = "category";
  category.textContent = example.category;
  const title = document.createElement("h2");
  title.textContent = example.title;
  const description = document.createElement("p");
  description.textContent = example.description;
  const action = document.createElement("span");
  action.className = "action";
  action.textContent = "打开示例";
  link.append(category, title, description, action);
  container.append(link);
}
