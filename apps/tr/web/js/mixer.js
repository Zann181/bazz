function prettyName(control) {
  return control.label
    .replace(/^bazz-\//, "")
    .replace(/^v:[^/]+\//, "")
    .replace(/\[.*?\]/g, "")
    .replace(/_/g, " ")
    .trim();
}

function formatValue(v) {
  if (typeof v !== "number") return String(v ?? "-");
  return Math.abs(v) > 9 ? v.toFixed(1) : v.toFixed(3);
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

function makeFader(control, store, api, onError) {
  const card = document.createElement("div");
  card.className = "fader";

  const name = document.createElement("div");
  name.className = "fader-name";
  name.textContent = prettyName(control);

  const slider = document.createElement("input");
  slider.type = "range";
  slider.min = String(control.min ?? 0);
  slider.max = String(control.max ?? 1);
  slider.step = String(control.step && control.step > 0 ? control.step : 0.001);
  slider.value = String(Number(store.getValue(control.id, control.init ?? 0)));
  slider.disabled = !store.isWritable(control.id);
  slider.classList.toggle("is-disabled", !store.isWritable(control.id));

  const val = document.createElement("div");
  val.className = "fader-value";
  val.textContent = store.isWritable(control.id) ? formatValue(Number(slider.value)) : "UNMAPPED";

  let timer = null;
  slider.addEventListener("input", () => {
    if (!store.isWritable(control.id)) return;
    const value = Number(slider.value);
    val.textContent = formatValue(value);
    if (timer) clearTimeout(timer);
    timer = setTimeout(async () => {
      try {
        await api.setValue(control.id, value);
      } catch (err) {
        onError(err);
      }
    }, 35);
  });

  val.title = "Click para editar valor";
  val.style.cursor = "text";
  val.addEventListener("click", async () => {
    if (!store.isWritable(control.id)) return;
    const current = Number(store.getValue(control.id, control.init ?? 0));
    const raw = window.prompt(
      `${prettyName(control)} (${Number(control.min ?? 0)} .. ${Number(control.max ?? 1)})`,
      String(current)
    );
    if (raw === null) return;

    const next = clampControlValue(control, raw);
    if (!Number.isFinite(next)) {
      onError(new Error("Valor invalido"));
      return;
    }

    if (timer) clearTimeout(timer);
    slider.value = String(next);
    val.textContent = formatValue(next);
    try {
      await api.setValue(control.id, next);
    } catch (err) {
      onError(err);
    }
  });

  card.append(name, slider, val);
  return card;
}

export function initMixer({ container, store, api, onError }) {
  if (!container) return;

  const render = () => {
    container.innerHTML = "";

    const { mixer, master } = store.getMixerControls();

    const mixerTitle = document.createElement("h2");
    mixerTitle.textContent = "Mixer";

    const mixerGrid = document.createElement("div");
    mixerGrid.className = "channel-grid";
    for (const c of mixer) {
      mixerGrid.appendChild(makeFader(c, store, api, onError));
    }

    const masterTitle = document.createElement("h2");
    masterTitle.textContent = "Master";

    const masterGrid = document.createElement("div");
    masterGrid.className = "channel-grid";
    for (const c of master) {
      masterGrid.appendChild(makeFader(c, store, api, onError));
    }

    container.append(mixerTitle, mixerGrid, masterTitle, masterGrid);
  };

  store.subscribe(render);
  render();
}
