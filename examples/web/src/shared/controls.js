function notify(control) {
  control.dispatchEvent(new Event("input", { bubbles: true }));
  control.dispatchEvent(new Event("change", { bubbles: true }));
}

class FormControl extends HTMLElement {
  connectedCallback() {
    if (!this.control) {
      this.control = this.querySelector("input, select");
      if (!this.control) throw new Error(`${this.localName} requires a native form control`);
      this.setup();
    }
    this.observer ??= new MutationObserver(() => this.sync?.());
    this.observer.observe(this.control, { attributes: true, subtree: true, attributeFilter: ["disabled", "selected", "value"] });
    for (let parent = this.parentElement; parent; parent = parent.parentElement)
      if (parent.localName === "fieldset") this.observer.observe(parent, { attributes: true, attributeFilter: ["disabled"] });
    this.form = this.control.form;
    this.reset ??= () => setTimeout(() => this.sync?.(true), 0);
    this.form?.addEventListener("reset", this.reset);
    this.sync?.();
  }

  disconnectedCallback() {
    this.observer?.disconnect();
    this.form?.removeEventListener("reset", this.reset);
  }

  get value() { return this.control.value; }
  set value(value) { this.control.value = value; this.sync?.(true); }
  get disabled() { return this.control.matches(":disabled"); }
  set disabled(value) { this.control.disabled = value; this.sync?.(); }
  focus(options) { this.control.focus(options); }
}

class SegmentedChoice extends FormControl {
  setup() {
    const select = this.control;
    select.hidden = true;
    this.setAttribute("role", "radiogroup");
    if (!this.hasAttribute("aria-labelledby") && select.labels.length)
      this.setAttribute("aria-labelledby", select.labels[0].id);
    this.buttons = [...select.options].map(option => {
      const button = document.createElement("button");
      button.type = "button";
      button.role = "radio";
      button.textContent = option.label;
      button.value = option.value;
      button.addEventListener("click", () => this.choose(button));
      this.append(button);
      return button;
    });
    this.addEventListener("keydown", event => {
      if (!["ArrowLeft", "ArrowRight", "ArrowUp", "ArrowDown", "Home", "End"].includes(event.key)) return;
      const options = this.buttons.filter(button => !button.disabled);
      if (!options.length) return;
      event.preventDefault();
      const current = options.indexOf(event.target);
      const next = event.key === "Home" ? 0 : event.key === "End" ? options.length - 1
        : (current + (event.key === "ArrowLeft" || event.key === "ArrowUp" ? -1 : 1) + options.length) % options.length;
      this.choose(options[next]);
      options[next].focus();
    });
    select.addEventListener("input", () => this.sync());
    select.addEventListener("change", () => this.sync());
    for (const label of select.labels) label.addEventListener("click", () => this.focus());
    this.sync();
  }

  choose(button) {
    if (this.disabled || button.disabled || this.control.value === button.value) return;
    this.control.value = button.value;
    this.sync();
    notify(this.control);
  }

  sync() {
    const focus = this.buttons.find((button, index) => button.value === this.control.value && !this.control.options[index].disabled)
      ?? this.buttons.find((button, index) => !this.control.options[index].disabled);
    for (const [index, button] of this.buttons.entries()) {
      const selected = button.value === this.control.value;
      button.disabled = this.disabled || this.control.options[index].disabled;
      button.setAttribute("aria-checked", String(selected));
      button.tabIndex = button === focus ? 0 : -1;
    }
  }

  focus(options) { this.buttons.find(button => button.tabIndex === 0)?.focus(options); }
}

class NumberControl extends FormControl {
  setup() {
    const input = this.control;
    const stepper = document.createElement("span");
    stepper.className = "number-stepper";
    for (const [direction, label] of [[1, "Increase"], [-1, "Decrease"]]) {
      const button = document.createElement("button");
      button.type = "button";
      button.tabIndex = -1;
      button.setAttribute("aria-label", `${label} ${input.labels[0]?.textContent.trim() || "value"}`);
      button.dataset.direction = String(direction);
      button.addEventListener("click", () => {
        if (this.disabled) return;
        direction === 1 ? input.stepUp() : input.stepDown();
        notify(input);
      });
      stepper.append(button);
    }
    this.append(stepper);
  }

  sync() { for (const button of this.querySelectorAll("button")) button.disabled = this.disabled; }
}

class RangeControl extends FormControl {
  setup() {
    const range = this.control;
    const number = document.createElement("input");
    number.type = "number";
    // The range owns form submission and validation.
    number.setAttribute("form", "");
    number.className = "range-value";
    number.min = range.min;
    number.max = range.max;
    number.step = range.step;
    number.setAttribute("aria-label", `${range.labels[0]?.textContent.trim() || "Parameter"} value`);
    this.append(number);
    this.number = number;
    range.addEventListener("input", () => this.sync());
    number.addEventListener("input", event => {
      event.stopPropagation();
      if (!Number.isFinite(number.valueAsNumber)) return;
      range.value = number.value;
      range.dispatchEvent(new Event("input", { bubbles: true }));
    });
    number.addEventListener("change", event => {
      event.stopPropagation();
      this.sync(true);
      range.dispatchEvent(new Event("change", { bubbles: true }));
    });
    number.addEventListener("keydown", event => { if (event.key === "Enter") this.sync(true); });
    this.sync();
  }

  sync(force = false) {
    const range = this.control;
    const precision = Number(this.getAttribute("precision") || 0);
    if (force || document.activeElement !== this.number) this.number.value = Number(range.value).toFixed(precision);
    this.number.disabled = range.disabled;
    const span = Number(range.max) - Number(range.min);
    this.style.setProperty("--range-fill", `${span ? (Number(range.value) - Number(range.min)) / span * 100 : 0}%`);
  }
}

class ToggleControl extends FormControl {
  setup() {
    this.control.setAttribute("role", "switch");
    const track = document.createElement("span");
    track.className = "toggle-track";
    track.setAttribute("aria-hidden", "true");
    this.append(track);
  }

  get checked() { return this.control.checked; }
  set checked(value) { this.control.checked = value; }
}

class SelectControl extends FormControl {
  setup() {
    const arrow = document.createElement("span");
    arrow.className = "select-arrow";
    arrow.setAttribute("aria-hidden", "true");
    this.append(arrow);
  }
}

for (const [name, constructor] of [["ui-choice", SegmentedChoice], ["ui-number", NumberControl],
  ["ui-range", RangeControl], ["ui-toggle", ToggleControl], ["ui-select", SelectControl]])
  customElements.define(name, constructor);
