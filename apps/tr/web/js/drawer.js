function fmt(v) {
  if (typeof v !== "number") return String(v ?? "-");
  return Math.abs(v) >= 10 ? v.toFixed(1) : v.toFixed(3);
}

function clampControlValue(control, rawValue) {
  const parsed = Number(rawValue);
  if (!Number.isFinite(parsed)) return null;

  const min = Number(control?.min ?? 0);
  const max = Number(control?.max ?? 1);
  const lo = Number.isFinite(min) ? min : 0;
  const hi = Number.isFinite(max) ? max : lo + 1;
  const step = Number(control?.step ?? 0);

  let value = Math.max(lo, Math.min(hi, parsed));
  if (Number.isFinite(step) && step > 0) {
    value = lo + Math.round((value - lo) / step) * step;
    value = Math.max(lo, Math.min(hi, value));
  }

  return value;
}

export function initDrawer({ container, store, api, onError }) {
  if (!container) {
    return {
      setSelection: () => {},
    };
  }

  let selectedTrack = null;
  let selectedStep = 0;
  const controlRefs = new Map();

  const clearView = (message) => {
    controlRefs.clear();
    const empty = document.createElement("div");
    empty.className = "drawer-empty";
    empty.textContent = message;
    container.replaceChildren(empty);
  };

  const updateBoolControl = (ref) => {
    const on = Boolean(store.getValue(ref.id, false));
    const writable = store.isWritable(ref.id);
    ref.input.disabled = !writable;
    ref.input.classList.toggle("is-disabled", !writable);
    ref.input.classList.toggle("on", on);
    ref.input.textContent = on ? "ON" : "OFF";
    ref.valueLabel.textContent = writable ? (on ? "ON" : "OFF") : "UNMAPPED";
  };

  const updateRangeControl = (ref) => {
    const control = store.getControl(ref.id);
    const value = Number(store.getValue(ref.id, control?.init ?? 0));
    const writable = store.isWritable(ref.id);
    const text = fmt(value);
    ref.input.disabled = !writable;
    ref.input.classList.toggle("is-disabled", !writable);
    if (document.activeElement !== ref.input) {
      const target = String(value);
      if (ref.input.value !== target) {
        ref.input.value = target;
      }
    }
    ref.valueLabel.textContent = writable ? text : "UNMAPPED";
  };

  const updateControlById = (id) => {
    const ref = controlRefs.get(id);
    if (!ref) return;

    if (ref.kind === "bool") {
      updateBoolControl(ref);
    } else {
      updateRangeControl(ref);
    }
  };

  const buildControl = (label, id) => {
    const control = store.getControl(id);
    if (!control) return null;

    const wrap = document.createElement("div");
    wrap.className = "ctrl-block";

    const lab = document.createElement("div");
    lab.className = "ctrl-label";
    lab.textContent = label;

    const valueLabel = document.createElement("div");
    valueLabel.className = "ctrl-value";

    let input;
    if (control.kind === "bool") {
      input = document.createElement("button");
      input.type = "button";
      input.className = "step-btn bool-btn";

      input.addEventListener("click", async () => {
        if (!store.isWritable(id)) return;
        const next = !Boolean(store.getValue(id, false));
        try {
          await api.setValue(id, next ? 1 : 0);
        } catch (err) {
          onError(err);
        }
      });
    } else {
      input = document.createElement("input");
      input.type = "range";
      input.className = "range-input";
      input.min = String(control.min ?? 0);
      input.max = String(control.max ?? 1);
      input.step = String(control.step && control.step > 0 ? control.step : 0.001);

      let timer = null;
      input.addEventListener("input", () => {
        if (!store.isWritable(id)) return;
        const v = Number(input.value);

        if (timer) clearTimeout(timer);
        timer = setTimeout(async () => {
          try {
            await api.setValue(id, v);
          } catch (err) {
            onError(err);
          }
        }, 40);
      });

      valueLabel.title = "Click para editar valor";
      valueLabel.style.cursor = "text";
      valueLabel.addEventListener("click", async () => {
        if (!store.isWritable(id)) return;

        const current = Number(store.getValue(id, control.init ?? 0));
        const raw = window.prompt(
          `${label} (${Number(control.min ?? 0)} .. ${Number(control.max ?? 1)})`,
          String(current)
        );
        if (raw === null) return;

        const next = clampControlValue(control, raw);
        if (!Number.isFinite(next)) {
          onError(new Error("Valor invalido"));
          return;
        }

        if (timer) clearTimeout(timer);
        input.value = String(next);
        valueLabel.textContent = fmt(next);
        try {
          await api.setValue(id, next);
        } catch (err) {
          onError(err);
        }
      });
    }

    wrap.append(lab, valueLabel, input);

    controlRefs.set(id, {
      id,
      kind: control.kind,
      input,
      valueLabel,
    });

    updateControlById(id);
    return wrap;
  };

  const renderSelection = () => {
    controlRefs.clear();

    if (!selectedTrack) {
      clearView("Selecciona un paso en la matriz para editar Velocity/Accent/CV.");
      return;
    }

    const velId = selectedTrack.velIds[selectedStep];
    const accId = selectedTrack.accIds[selectedStep];
    const cvId = selectedTrack.cvIds[selectedStep];

    const title = document.createElement("h3");
    title.className = "drawer-title";
    title.textContent = `${selectedTrack.name} / Step ${selectedStep + 1}`;

    const grid = document.createElement("div");
    grid.className = "drawer-grid";

    const blocks = [
      ["Velocity", velId],
      ["Accent", accId],
      ["CV", cvId],
    ];

    for (const [label, id] of blocks) {
      if (!id) continue;
      const node = buildControl(label, id);
      if (node) grid.appendChild(node);
    }

    if (!grid.children.length) {
      const empty = document.createElement("div");
      empty.className = "drawer-empty";
      empty.textContent = "No hay parámetros editables para este paso.";
      grid.appendChild(empty);
    }

    container.replaceChildren(title, grid);
  };

  const setSelection = (track, step) => {
    const changed = !selectedTrack || selectedTrack.name !== track.name || selectedStep !== step;
    selectedTrack = track;
    selectedStep = step;
    if (changed) {
      renderSelection();
    }
  };

  store.subscribe((change) => {
    if (!selectedTrack) return;
    if (change?.syncChanged) {
      renderSelection();
      return;
    }
    const changedIds = Array.isArray(change?.changedStateIds) ? change.changedStateIds : [];
    for (const id of changedIds) {
      if (controlRefs.has(id)) {
        updateControlById(id);
      }
    }
  });

  renderSelection();

  return {
    setSelection,
  };
}
