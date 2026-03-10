function normalizeLabel(control) {
  if (control?.module === "Mixer") {
    return "Mix Level";
  }

  if (control?.module === "Master") {
    const key = String(control?.shortname || "").toLowerCase();
    if (key === "audiblefilter") return "EQ Enable";
    if (key === "audiblehp") return "EQ High-Pass (Hz)";
    if (key === "audiblelp") return "EQ Low-Pass (Hz)";
    if (key === "audiblegain") return "EQ Gain (dB)";
  }

  if (control?.module === "Instruments") {
    const key = String(control?.shortname || control?.label || "").toLowerCase();
    const address = String(control?.address_json || control?.address || "").toLowerCase();
    if (key.includes("reverbon")) return "Reverb On";
    if (key.includes("reverbmix")) return "Reverb Mix";
    if (key.includes("reverbroom")) return "Reverb Room";
    if (key.includes("reverbdamp")) return "Reverb Damp";
    if (key.includes("comp") || address.includes("/comp/")) {
      if (key.includes("comp_on") || key.endsWith("compon") || address.endsWith("/comp/on")) return "Comp On";
      if (key.includes("comp_strength") || key.endsWith("compstrength") || address.endsWith("/comp/strength")) {
        return "Comp Strength";
      }
      if (key.includes("comp_threshold") || key.endsWith("compthreshold") || address.endsWith("/comp/threshold")) {
        return "Comp Threshold (dB)";
      }
      if (key.includes("comp_attack") || key.endsWith("compattack") || address.endsWith("/comp/attack")) {
        return "Comp Attack (ms)";
      }
      if (key.includes("comp_release") || key.endsWith("comprelease") || address.endsWith("/comp/release")) {
        return "Comp Release (ms)";
      }
      if (key.includes("comp_knee") || key.endsWith("compknee") || address.endsWith("/comp/knee")) {
        return "Comp Knee (dB)";
      }
      if (key.includes("comp_makeup") || key.endsWith("compmakeup") || address.endsWith("/comp/makeup")) {
        return "Comp Makeup (dB)";
      }
      return "Comp";
    }
  }

  const fallbackFromAddress = String(control?.address_json || "").split("/").filter(Boolean).pop() || "";
  const seed = control?.shortname || control?.label || fallbackFromAddress || control?.id || "";

  let text = String(seed)
    .replace(/^bazz-\//, "")
    .replace(/\[.*?\]/g, "")
    .replace(/_/g, " ")
    .replace(/^(v:|h:)/, "")
    .replace(/\s+/g, " ")
    .trim();

  if (text.includes("/")) {
    const token = text.split("/").filter(Boolean).pop() || text;
    text = token.replace(/^(v:|h:)/, "");
  }
  return text;
}

function formatValue(value) {
  if (typeof value !== "number") return String(value ?? "-");
  if (Math.abs(value) >= 10) return value.toFixed(1);
  return value.toFixed(3);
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

function extractSectionToken(control, trackName) {
  if (!control) return "";
  if (control.module === "Mixer") return "MIXER";
  if (control.module === "Master") {
    const text = `${control.shortname || ""} ${control.address_json || ""}`.toLowerCase();
    return text.includes("audible") ? "EQ" : "MASTER";
  }
  if (control.module !== "Instruments") return "MAIN";

  const address = String(control.address_json || "");
  const marker = `/v:${trackName}/`;
  const idx = address.indexOf(marker);
  if (idx < 0) return "MAIN";

  const tail = address.slice(idx + marker.length);
  const token = tail.split("/").filter(Boolean)[0] || "";
  const cleaned = token.replace(/^(v:|h:)/, "");
  return cleaned ? cleaned.toUpperCase() : "MAIN";
}

function groupTrackControls(track) {
  const buckets = new Map();
  for (const control of track.controls || []) {
    const section = extractSectionToken(control, track.track);
    if (!buckets.has(section)) buckets.set(section, []);
    buckets.get(section).push(control);
  }

  const preferred = ["SYNTH", "LFO", "FX", "COMP", "PERFORMANCE", "MAIN", "MIXER"];
  const sortedNames = Array.from(buckets.keys()).sort((a, b) => {
    const ia = preferred.indexOf(a);
    const ib = preferred.indexOf(b);
    if (ia !== -1 && ib !== -1) return ia - ib;
    if (ia !== -1) return -1;
    if (ib !== -1) return 1;
    return a.localeCompare(b);
  });

  return sortedNames.map((name) => ({ name, controls: buckets.get(name) || [] }));
}

const PRESET_STORAGE_KEY = "bazz.tr.instrument.knob.presets.v1";
const PRESET_SLOT_COUNT = 6;
const VISIBILITY_STORAGE_KEY = "bazz.tr.instrument.controls.visibility.v1";
const MODULE_VIEW_STORAGE_KEY = "bazz.tr.instrument.controls.view.v1";
const VISIBILITY_PRESET_STORAGE_KEY = "bazz.tr.instrument.visibility.presets.v1";
const VISIBILITY_PRESET_SLOT_COUNT = 6;

function presetDefaultName(index) {
  return `Preset ${index + 1}`;
}

function normalizePresetSlot(slot, index) {
  const source = slot && typeof slot === "object" ? slot : {};
  const rawValues = source.values && typeof source.values === "object" ? source.values : null;
  const values = rawValues
    ? Object.fromEntries(
        Object.entries(rawValues)
          .map(([id, value]) => [id, Number(value)])
          .filter(([id, value]) => typeof id === "string" && id && Number.isFinite(value))
      )
    : null;
  const savedAt = Number(source.savedAt);
  const name = typeof source.name === "string" && source.name.trim() ? source.name.trim() : presetDefaultName(index);

  return {
    name,
    savedAt: Number.isFinite(savedAt) && savedAt > 0 ? savedAt : null,
    values: values && Object.keys(values).length ? values : null,
  };
}

function loadPresetStore() {
  const fallback = {
    selectedSlot: 0,
    slots: Array.from({ length: PRESET_SLOT_COUNT }, (_, index) => normalizePresetSlot(null, index)),
  };

  try {
    const raw = localStorage.getItem(PRESET_STORAGE_KEY);
    if (!raw) return fallback;

    const parsed = JSON.parse(raw);
    const selected = Number(parsed?.selectedSlot);
    const selectedSlot =
      Number.isFinite(selected) && selected >= 0 && selected < PRESET_SLOT_COUNT ? selected : 0;

    const slots = Array.from({ length: PRESET_SLOT_COUNT }, (_, index) =>
      normalizePresetSlot(Array.isArray(parsed?.slots) ? parsed.slots[index] : null, index)
    );

    return { selectedSlot, slots };
  } catch (_err) {
    return fallback;
  }
}

function persistPresetStore(presetStore) {
  try {
    localStorage.setItem(PRESET_STORAGE_KEY, JSON.stringify(presetStore));
  } catch (_err) {
    // Ignore storage errors, UI still works without persistence.
  }
}

function formatSavedAt(timestamp) {
  if (!Number.isFinite(timestamp) || timestamp <= 0) return "-";
  const date = new Date(timestamp);
  return date.toLocaleString("es-ES", {
    hour12: false,
    year: "2-digit",
    month: "2-digit",
    day: "2-digit",
    hour: "2-digit",
    minute: "2-digit",
  });
}

function loadVisibilityStore() {
  const fallback = { hiddenById: {} };
  try {
    const raw = localStorage.getItem(VISIBILITY_STORAGE_KEY);
    if (!raw) return fallback;
    const parsed = JSON.parse(raw);
    const hiddenRaw = parsed?.hiddenById && typeof parsed.hiddenById === "object" ? parsed.hiddenById : {};
    const hiddenById = {};
    for (const [id, hidden] of Object.entries(hiddenRaw)) {
      if (typeof id !== "string" || !id) continue;
      if (!hidden) continue;
      hiddenById[id] = 1;
    }
    return { hiddenById };
  } catch (_err) {
    return fallback;
  }
}

function persistVisibilityStore(visibilityStore) {
  try {
    localStorage.setItem(VISIBILITY_STORAGE_KEY, JSON.stringify(visibilityStore));
  } catch (_err) {
    // Ignore storage errors, UI still works without persistence.
  }
}

function loadModuleViewMode() {
  try {
    const raw = localStorage.getItem(MODULE_VIEW_STORAGE_KEY);
    return raw === "visibility" ? "visibility" : "controls";
  } catch (_err) {
    return "controls";
  }
}

function persistModuleViewMode(mode) {
  try {
    localStorage.setItem(MODULE_VIEW_STORAGE_KEY, mode === "visibility" ? "visibility" : "controls");
  } catch (_err) {
    // Ignore storage errors, UI still works without persistence.
  }
}

function visibilityPresetDefaultName(index) {
  return `Vista ${index + 1}`;
}

function normalizeVisibilityPresetSlot(slot, index) {
  const source = slot && typeof slot === "object" ? slot : {};
  const hiddenRaw = source.hiddenById && typeof source.hiddenById === "object" ? source.hiddenById : null;
  const hiddenById = {};
  if (hiddenRaw) {
    for (const [id, hidden] of Object.entries(hiddenRaw)) {
      if (typeof id !== "string" || !id) continue;
      if (!hidden) continue;
      hiddenById[id] = 1;
    }
  }

  const savedAt = Number(source.savedAt);
  const name =
    typeof source.name === "string" && source.name.trim() ? source.name.trim() : visibilityPresetDefaultName(index);

  return {
    name,
    savedAt: Number.isFinite(savedAt) && savedAt > 0 ? savedAt : null,
    hiddenById,
  };
}

function loadVisibilityPresetStore() {
  const fallback = {
    selectedSlot: 0,
    slots: Array.from({ length: VISIBILITY_PRESET_SLOT_COUNT }, (_, index) =>
      normalizeVisibilityPresetSlot(null, index)
    ),
  };

  try {
    const raw = localStorage.getItem(VISIBILITY_PRESET_STORAGE_KEY);
    if (!raw) return fallback;
    const parsed = JSON.parse(raw);
    const selected = Number(parsed?.selectedSlot);
    const selectedSlot =
      Number.isFinite(selected) && selected >= 0 && selected < VISIBILITY_PRESET_SLOT_COUNT ? selected : 0;
    const slots = Array.from({ length: VISIBILITY_PRESET_SLOT_COUNT }, (_, index) =>
      normalizeVisibilityPresetSlot(Array.isArray(parsed?.slots) ? parsed.slots[index] : null, index)
    );
    return { selectedSlot, slots };
  } catch (_err) {
    return fallback;
  }
}

function persistVisibilityPresetStore(visibilityPresetStore) {
  try {
    localStorage.setItem(VISIBILITY_PRESET_STORAGE_KEY, JSON.stringify(visibilityPresetStore));
  } catch (_err) {
    // Ignore storage errors, UI still works without persistence.
  }
}

export function initSound({ container, store, api, onError }) {
  if (!container) {
    return;
  }

  const controlRefs = new Map();
  const presetStore = loadPresetStore();
  const visibilityStore = loadVisibilityStore();
  const visibilityPresetStore = loadVisibilityPresetStore();
  let activeSlot = presetStore.selectedSlot;
  let activeVisibilitySlot = visibilityPresetStore.selectedSlot;
  let activeView = loadModuleViewMode();
  let visibilityQuery = "";
  let presetStatusNode = null;
  let presetMetaNode = null;
  let slotSelectNode = null;
  let nameInputNode = null;
  let viewStatusNode = null;
  let controlsTabNode = null;
  let visibilityTabNode = null;
  let controlsViewNode = null;
  let visibilityViewNode = null;
  let controlsGridNode = null;
  let visibilityListNode = null;
  let visibilityMetaNode = null;
  let visibilitySearchNode = null;
  let visibilitySlotSelectNode = null;
  let visibilityNameInputNode = null;
  let visibilityPresetMetaNode = null;
  let visibilityPresetStatusNode = null;

  const getKnobControls = () =>
    store
      .getInstrumentTracks()
      .flatMap((track) => track.controls)
      .filter((control) => control && control.kind !== "bool" && control.rw);

  const getAllRwControls = () =>
    store
      .getInstrumentTracks()
      .flatMap((track) => track.controls)
      .filter((control) => control && control.rw);

  const getActiveSlot = () => presetStore.slots[activeSlot] || null;
  const getActiveVisibilitySlot = () => visibilityPresetStore.slots[activeVisibilitySlot] || null;

  const isControlVisible = (controlId) => !visibilityStore.hiddenById[controlId];

  const setControlVisible = (controlId, visible) => {
    if (!controlId) return false;
    const currentlyVisible = isControlVisible(controlId);
    const nextVisible = Boolean(visible);
    if (currentlyVisible === nextVisible) return false;
    if (nextVisible) {
      delete visibilityStore.hiddenById[controlId];
    } else {
      visibilityStore.hiddenById[controlId] = 1;
    }
    return true;
  };

  const setControlsVisible = (controls, visible) => {
    let changed = false;
    const seen = new Set();
    for (const control of controls || []) {
      const id = control?.id;
      if (typeof id !== "string" || !id || seen.has(id)) continue;
      seen.add(id);
      if (setControlVisible(id, visible)) changed = true;
    }
    if (!changed) return;
    persistVisibilityStore(visibilityStore);
    renderControlsGrid();
    renderVisibilityList(true);
  };

  const setVisibilityPresetStatus = (text, tone = "normal") => {
    if (!visibilityPresetStatusNode) return;
    visibilityPresetStatusNode.textContent = text;
    visibilityPresetStatusNode.classList.remove("is-ok", "is-warn");
    if (tone === "ok") visibilityPresetStatusNode.classList.add("is-ok");
    if (tone === "warn") visibilityPresetStatusNode.classList.add("is-warn");
  };

  const refreshVisibilityPresetMeta = () => {
    if (!visibilitySlotSelectNode || !visibilityNameInputNode || !visibilityPresetMetaNode) return;
    const slot = getActiveVisibilitySlot();
    if (!slot) return;

    for (let index = 0; index < visibilityPresetStore.slots.length; index += 1) {
      const option = visibilitySlotSelectNode.options[index];
      const row = visibilityPresetStore.slots[index];
      if (!option || !row) continue;
      const hasMap = Object.keys(row.hiddenById || {}).length > 0;
      const stateLabel = hasMap ? "" : " (vacio)";
      option.textContent = `${index + 1}. ${row.name}${stateLabel}`;
    }

    const hasMap = Object.keys(slot.hiddenById || {}).length > 0;
    const stamp = hasMap ? formatSavedAt(slot.savedAt) : "vacio";
    visibilityPresetMetaNode.textContent = `Vista ${activeVisibilitySlot + 1}: ${stamp}`;
    visibilityNameInputNode.value = slot.name;
    visibilitySlotSelectNode.value = String(activeVisibilitySlot);
  };

  const captureCurrentHiddenById = () => {
    const hiddenById = {};
    for (const control of getAllRwControls()) {
      if (isControlVisible(control.id)) continue;
      hiddenById[control.id] = 1;
    }
    return hiddenById;
  };

  const saveVisibilityPreset = () => {
    const slot = getActiveVisibilitySlot();
    if (!slot) return;
    const name = visibilityNameInputNode ? visibilityNameInputNode.value.trim() : "";
    slot.name = name || visibilityPresetDefaultName(activeVisibilitySlot);
    slot.hiddenById = captureCurrentHiddenById();
    slot.savedAt = Date.now();
    visibilityPresetStore.selectedSlot = activeVisibilitySlot;
    persistVisibilityPresetStore(visibilityPresetStore);
    refreshVisibilityPresetMeta();
    setVisibilityPresetStatus("Vista guardada", "ok");
  };

  const loadVisibilityPreset = () => {
    const slot = getActiveVisibilitySlot();
    if (!slot) return;
    visibilityStore.hiddenById = { ...(slot.hiddenById || {}) };
    persistVisibilityStore(visibilityStore);
    renderControlsGrid();
    renderVisibilityList(true);
    refreshVisibilityPresetMeta();
    setVisibilityPresetStatus("Vista cargada", "ok");
  };

  const clearVisibilityPreset = () => {
    const slot = getActiveVisibilitySlot();
    if (!slot) return;
    slot.name = visibilityPresetDefaultName(activeVisibilitySlot);
    slot.hiddenById = {};
    slot.savedAt = null;
    visibilityPresetStore.selectedSlot = activeVisibilitySlot;
    persistVisibilityPresetStore(visibilityPresetStore);
    refreshVisibilityPresetMeta();
    setVisibilityPresetStatus("Vista borrada", "warn");
  };

  const controlMatchesQuery = (trackName, sectionName, control) => {
    const query = visibilityQuery.trim().toLowerCase();
    if (!query) return true;
    const blob = `${trackName} ${sectionName} ${normalizeLabel(control)} ${control?.shortname || ""} ${
      control?.id || ""
    }`.toLowerCase();
    return blob.includes(query);
  };

  const collectFilteredControls = () => {
    const rows = [];
    for (const track of store.getInstrumentTracks()) {
      for (const section of groupTrackControls(track)) {
        for (const control of section.controls) {
          if (!control?.rw) continue;
          if (!controlMatchesQuery(track.track, section.name, control)) continue;
          rows.push({ trackName: track.track, sectionName: section.name, control });
        }
      }
    }
    return rows;
  };

  const updateViewStatus = () => {
    if (!viewStatusNode) return;
    const all = getAllRwControls();
    const visible = all.filter((control) => isControlVisible(control.id)).length;
    viewStatusNode.textContent = `${visible}/${all.length} visibles`;
  };

  const setPresetStatus = (text, tone = "normal") => {
    if (!presetStatusNode) return;
    presetStatusNode.textContent = text;
    presetStatusNode.classList.remove("is-ok", "is-warn");
    if (tone === "ok") presetStatusNode.classList.add("is-ok");
    if (tone === "warn") presetStatusNode.classList.add("is-warn");
  };

  const refreshPresetMeta = () => {
    const slot = getActiveSlot();
    if (!slot || !presetMetaNode || !nameInputNode || !slotSelectNode) return;

    for (let index = 0; index < presetStore.slots.length; index += 1) {
      const option = slotSelectNode.options[index];
      const row = presetStore.slots[index];
      if (!option || !row) continue;
      const hasValues = Boolean(row.values && Object.keys(row.values).length);
      const stateLabel = hasValues ? "" : " (vacio)";
      option.textContent = `${index + 1}. ${row.name}${stateLabel}`;
    }

    const hasValues = Boolean(slot.values && Object.keys(slot.values).length);
    const stamp = hasValues ? formatSavedAt(slot.savedAt) : "vacio";
    presetMetaNode.textContent = `Slot ${activeSlot + 1}: ${stamp}`;
    nameInputNode.value = slot.name;
    slotSelectNode.value = String(activeSlot);
  };

  const collectKnobValues = () => {
    const values = {};
    for (const control of getKnobControls()) {
      values[control.id] = Number(store.getValue(control.id, control.init ?? 0));
    }
    return values;
  };

  const saveActivePreset = () => {
    const slot = getActiveSlot();
    if (!slot) return;

    const values = collectKnobValues();
    const name = nameInputNode ? nameInputNode.value.trim() : "";

    slot.name = name || presetDefaultName(activeSlot);
    slot.values = values;
    slot.savedAt = Date.now();
    presetStore.selectedSlot = activeSlot;
    persistPresetStore(presetStore);

    refreshPresetMeta();
    setPresetStatus(`Guardado: ${Object.keys(values).length} controles`, "ok");
  };

  const loadActivePreset = async () => {
    const slot = getActiveSlot();
    if (!slot || !slot.values) {
      setPresetStatus("Slot vacio", "warn");
      return;
    }

    const commands = [];
    let skipped = 0;
    for (const [id, value] of Object.entries(slot.values)) {
      const control = store.getControl(id);
      if (!control || control.kind === "bool") continue;
      if (!store.isWritable(id)) {
        skipped += 1;
        continue;
      }
      commands.push({ id, value: Number(value) });
    }

    if (!commands.length) {
      setPresetStatus(skipped ? "Sin rutas activas para cargar" : "No hay datos cargables", "warn");
      return;
    }

    try {
      await api.batchSet(commands);
      const suffix = skipped ? ` (${skipped} no mapeadas)` : "";
      setPresetStatus(`Cargado: ${commands.length}${suffix}`, "ok");
    } catch (err) {
      onError(err);
      setPresetStatus("Error al cargar preset", "warn");
    }
  };

  const clearActivePreset = () => {
    const slot = getActiveSlot();
    if (!slot) return;
    slot.name = presetDefaultName(activeSlot);
    slot.values = null;
    slot.savedAt = null;
    presetStore.selectedSlot = activeSlot;
    persistPresetStore(presetStore);
    refreshPresetMeta();
    setPresetStatus("Slot borrado", "warn");
  };

  const updateControl = (id) => {
    const ref = controlRefs.get(id);
    if (!ref) return;

    const value = store.getValue(id, ref.control.init ?? 0);
    const writable = store.isWritable(id);
    ref.input.disabled = !writable;
    ref.input.classList.toggle("is-disabled", !writable);

    if (ref.control.kind === "bool") {
      const on = Boolean(value);
      ref.input.classList.toggle("is-on", on);
      ref.input.textContent = on ? "ON" : "OFF";
      ref.valueLabel.textContent = writable ? (on ? "ON" : "OFF") : "UNMAPPED";
      return;
    }

    const num = Number(value);
    ref.valueLabel.textContent = writable ? formatValue(num) : "UNMAPPED";
    if (document.activeElement !== ref.input) {
      const target = String(num);
      if (ref.input.value !== target) {
        ref.input.value = target;
      }
    }
  };

  const makeControl = (control) => {
    const row = document.createElement("div");
    row.className = "sound-control";
    row.classList.add("midi-bindable");
    row.dataset.midiControlId = control.id;

    const label = document.createElement("div");
    label.className = "sound-control-name";
    label.textContent = normalizeLabel(control);

    const valueLabel = document.createElement("div");
    valueLabel.className = "sound-control-value";

    let input;
    let timer = null;

    if (control.kind === "bool") {
      input = document.createElement("button");
      input.type = "button";
      input.className = "sound-toggle-btn";
      input.dataset.midiControlId = control.id;
      input.classList.add("midi-bindable");

      input.addEventListener("click", async () => {
        if (!store.isWritable(control.id)) return;
        const next = !Boolean(store.getValue(control.id, control.init ?? false));
        try {
          await api.setValue(control.id, next ? 1 : 0);
        } catch (err) {
          onError(err);
        }
      });
    } else {
      row.classList.add("sound-control-slider");

      input = document.createElement("input");
      input.type = "range";
      input.className = "sound-mini-slider";
      input.dataset.midiControlId = control.id;
      input.classList.add("midi-bindable");
      input.setAttribute("aria-label", normalizeLabel(control));
      input.min = String(control.min ?? 0);
      input.max = String(control.max ?? 1);
      input.step = String(control.step && control.step > 0 ? control.step : 0.001);

      input.addEventListener("input", () => {
        if (!store.isWritable(control.id)) return;
        const value = Number(input.value);

        if (timer) clearTimeout(timer);
        timer = setTimeout(async () => {
          try {
            await api.setValue(control.id, value);
          } catch (err) {
            onError(err);
          }
        }, 60);
      });

      row.append(label, input, valueLabel);

      valueLabel.title = "Click para editar valor";
      valueLabel.style.cursor = "text";
      valueLabel.addEventListener("click", async () => {
        if (!store.isWritable(control.id)) return;

        const current = Number(store.getValue(control.id, control.init ?? 0));
        const raw = window.prompt(
          `${normalizeLabel(control)} (${Number(control.min ?? 0)} .. ${Number(control.max ?? 1)})`,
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
        valueLabel.textContent = formatValue(next);
        try {
          await api.setValue(control.id, next);
        } catch (err) {
          onError(err);
        }
      });
    }

    if (control.kind === "bool") {
      row.classList.add("sound-control-bool");
      row.append(label, input, valueLabel);
    }

    controlRefs.set(control.id, {
      control,
      input,
      valueLabel,
    });

    updateControl(control.id);
    return row;
  };

  const renderControlsGrid = () => {
    if (!controlsGridNode) return;
    controlRefs.clear();
    controlsGridNode.replaceChildren();

    for (const track of store.getInstrumentTracks()) {
      const card = document.createElement("article");
      card.className = "sound-card";

      const head = document.createElement("h3");
      head.textContent = track.track;
      card.appendChild(head);

      const controlsGrid = document.createElement("div");
      controlsGrid.className = "sound-controls-grid";

      for (const section of groupTrackControls(track)) {
        const visibleControls = section.controls.filter((control) => isControlVisible(control.id));
        if (!visibleControls.length) continue;

        const sectionTitle = document.createElement("div");
        sectionTitle.className = "sound-section-title";
        sectionTitle.textContent = section.name;
        controlsGrid.appendChild(sectionTitle);

        for (const control of visibleControls) {
          controlsGrid.appendChild(makeControl(control));
        }
      }

      if (!controlsGrid.children.length) continue;

      card.appendChild(controlsGrid);
      controlsGridNode.appendChild(card);
    }

    if (!controlsGridNode.children.length) {
      const empty = document.createElement("div");
      empty.className = "sound-empty";
      empty.textContent = "No hay controles disponibles.";
      controlsGridNode.appendChild(empty);
    }

    updateViewStatus();
  };

  const renderVisibilityList = (preservePosition = false) => {
    if (!visibilityListNode) return;
    const scrollRoot = document.scrollingElement || document.documentElement;
    const prevScrollTop = preservePosition && scrollRoot ? scrollRoot.scrollTop : 0;
    let prevFocusedControlId = "";
    if (
      preservePosition &&
      document.activeElement &&
      document.activeElement instanceof HTMLInputElement &&
      document.activeElement.dataset?.visControlId
    ) {
      prevFocusedControlId = document.activeElement.dataset.visControlId;
    }
    visibilityListNode.replaceChildren();

    const filtered = collectFilteredControls();
    const all = getAllRwControls();
    const visible = all.filter((control) => isControlVisible(control.id)).length;
    const suffix = visibilityQuery.trim() ? ` | filtro: ${filtered.length}` : "";
    if (visibilityMetaNode) {
      visibilityMetaNode.textContent = `${visible}/${all.length} visibles${suffix}`;
    }

    for (const track of store.getInstrumentTracks()) {
      const trackAllControls = (track.controls || []).filter((control) => control?.rw);
      const trackVisibleCount = trackAllControls.filter((control) => isControlVisible(control.id)).length;
      const card = document.createElement("article");
      card.className = "sound-vis-card";

      const head = document.createElement("div");
      head.className = "sound-vis-head";

      const title = document.createElement("h3");
      title.textContent = track.track;

      const trackMeta = document.createElement("div");
      trackMeta.className = "sound-vis-track-meta";
      trackMeta.textContent = `${trackVisibleCount}/${trackAllControls.length}`;

      const cardTools = document.createElement("div");
      cardTools.className = "sound-vis-card-tools";

      const showTrackBtn = document.createElement("button");
      showTrackBtn.type = "button";
      showTrackBtn.className = "sound-toolbar-btn sound-vis-card-btn";
      showTrackBtn.textContent = "Mostrar Inst";
      showTrackBtn.addEventListener("click", () => {
        setControlsVisible(trackAllControls, true);
      });

      const hideTrackBtn = document.createElement("button");
      hideTrackBtn.type = "button";
      hideTrackBtn.className = "sound-toolbar-btn sound-toolbar-btn-danger sound-vis-card-btn";
      hideTrackBtn.textContent = "Ocultar Inst";
      hideTrackBtn.addEventListener("click", () => {
        setControlsVisible(trackAllControls, false);
      });

      cardTools.append(showTrackBtn, hideTrackBtn);
      head.append(title, trackMeta, cardTools);
      card.appendChild(head);

      const sectionWrap = document.createElement("div");
      sectionWrap.className = "sound-vis-sections";

      for (const section of groupTrackControls(track)) {
        const controls = section.controls.filter((control) => controlMatchesQuery(track.track, section.name, control));
        if (!controls.length) continue;

        const sectionTitle = document.createElement("div");
        sectionTitle.className = "sound-vis-section-title";
        sectionTitle.textContent = section.name;
        sectionWrap.appendChild(sectionTitle);

        for (const control of controls) {
          const row = document.createElement("label");
          row.className = "sound-vis-item";

          const check = document.createElement("input");
          check.type = "checkbox";
          check.dataset.visControlId = control.id;
          check.checked = isControlVisible(control.id);
          check.addEventListener("change", () => {
            if (setControlVisible(control.id, check.checked)) {
              persistVisibilityStore(visibilityStore);
              renderControlsGrid();
              renderVisibilityList(true);
            }
          });

          const name = document.createElement("span");
          name.className = "sound-vis-name";
          name.textContent = normalizeLabel(control);

          const id = document.createElement("span");
          id.className = "sound-vis-id";
          id.textContent = control.id;

          row.append(check, name, id);
          sectionWrap.appendChild(row);
        }
      }

      if (!sectionWrap.children.length) continue;
      card.appendChild(sectionWrap);
      visibilityListNode.appendChild(card);
    }

    if (!visibilityListNode.children.length) {
      const empty = document.createElement("div");
      empty.className = "sound-empty";
      empty.textContent = "No hay resultados para ese filtro.";
      visibilityListNode.appendChild(empty);
    }

    if (preservePosition) {
      requestAnimationFrame(() => {
        const nextScrollRoot = document.scrollingElement || document.documentElement;
        if (nextScrollRoot) {
          nextScrollRoot.scrollTop = prevScrollTop;
        }
        if (!prevFocusedControlId || !visibilityListNode) return;
        const inputs = visibilityListNode.querySelectorAll("input[data-vis-control-id]");
        for (const input of inputs) {
          if (input.dataset?.visControlId !== prevFocusedControlId) continue;
          input.focus({ preventScroll: true });
          break;
        }
      });
    }
  };

  const setActiveView = (view) => {
    activeView = view === "visibility" ? "visibility" : "controls";
    persistModuleViewMode(activeView);
    if (controlsTabNode) {
      controlsTabNode.classList.toggle("is-active", activeView === "controls");
      controlsTabNode.setAttribute("aria-pressed", activeView === "controls" ? "true" : "false");
    }
    if (visibilityTabNode) {
      visibilityTabNode.classList.toggle("is-active", activeView === "visibility");
      visibilityTabNode.setAttribute("aria-pressed", activeView === "visibility" ? "true" : "false");
    }
    if (controlsViewNode) controlsViewNode.classList.toggle("is-active", activeView === "controls");
    if (visibilityViewNode) visibilityViewNode.classList.toggle("is-active", activeView === "visibility");
    if (activeView === "visibility" && visibilitySearchNode) {
      visibilitySearchNode.focus();
    }
  };

  const build = () => {
    controlRefs.clear();

    const toolbar = document.createElement("div");
    toolbar.className = "sound-toolbar";

    const slotSelect = document.createElement("select");
    slotSelect.className = "sound-slot-select";
    slotSelect.setAttribute("aria-label", "Seleccionar slot de perillas");
    for (let index = 0; index < PRESET_SLOT_COUNT; index += 1) {
      const option = document.createElement("option");
      option.value = String(index);
      option.textContent = `Slot ${index + 1}`;
      slotSelect.appendChild(option);
    }
    slotSelect.addEventListener("change", () => {
      activeSlot = Number(slotSelect.value) || 0;
      presetStore.selectedSlot = activeSlot;
      persistPresetStore(presetStore);
      refreshPresetMeta();
      setPresetStatus("Slot seleccionado");
    });

    const nameInput = document.createElement("input");
    nameInput.type = "text";
    nameInput.className = "sound-preset-name";
    nameInput.maxLength = 32;
    nameInput.placeholder = "Nombre preset";
    nameInput.setAttribute("aria-label", "Nombre de preset");

    const saveBtn = document.createElement("button");
    saveBtn.type = "button";
    saveBtn.className = "sound-toolbar-btn";
    saveBtn.textContent = "Guardar";
    saveBtn.addEventListener("click", saveActivePreset);

    const loadBtn = document.createElement("button");
    loadBtn.type = "button";
    loadBtn.className = "sound-toolbar-btn";
    loadBtn.textContent = "Cargar";
    loadBtn.addEventListener("click", () => {
      loadActivePreset();
    });

    const deleteBtn = document.createElement("button");
    deleteBtn.type = "button";
    deleteBtn.className = "sound-toolbar-btn sound-toolbar-btn-danger";
    deleteBtn.textContent = "Borrar";
    deleteBtn.addEventListener("click", clearActivePreset);

    const toolbarMeta = document.createElement("div");
    toolbarMeta.className = "sound-toolbar-meta";

    const toolbarStatus = document.createElement("div");
    toolbarStatus.className = "sound-toolbar-status";
    toolbarStatus.textContent = "Listo";

    toolbar.append(slotSelect, nameInput, saveBtn, loadBtn, deleteBtn, toolbarMeta, toolbarStatus);

    slotSelectNode = slotSelect;
    nameInputNode = nameInput;
    presetMetaNode = toolbarMeta;
    presetStatusNode = toolbarStatus;

    const title = document.createElement("h2");
    title.textContent = "Instrument Modules";

    const info = document.createElement("p");
    info.textContent = "Variables por instrumento en modulos compactos con deslizadores.";

    const viewTabs = document.createElement("div");
    viewTabs.className = "sound-view-tabs";

    const controlsTab = document.createElement("button");
    controlsTab.type = "button";
    controlsTab.className = "sound-view-tab";
    controlsTab.textContent = "Controles";
    controlsTab.addEventListener("click", () => setActiveView("controls"));

    const visibilityTab = document.createElement("button");
    visibilityTab.type = "button";
    visibilityTab.className = "sound-view-tab";
    visibilityTab.textContent = "Vista";
    visibilityTab.addEventListener("click", () => setActiveView("visibility"));

    const viewStatus = document.createElement("div");
    viewStatus.className = "sound-view-status";

    viewTabs.append(controlsTab, visibilityTab, viewStatus);
    controlsTabNode = controlsTab;
    visibilityTabNode = visibilityTab;
    viewStatusNode = viewStatus;

    const viewsWrap = document.createElement("div");
    viewsWrap.className = "sound-views-wrap";

    const controlsView = document.createElement("div");
    controlsView.className = "sound-view sound-view-controls";
    const grid = document.createElement("div");
    grid.className = "sound-grid";
    controlsView.append(toolbar, grid);
    controlsViewNode = controlsView;
    controlsGridNode = grid;

    const visibilityView = document.createElement("div");
    visibilityView.className = "sound-view sound-view-visibility";

    const visibilityPanel = document.createElement("section");
    visibilityPanel.className = "sound-visibility-panel";

    const visibilityTools = document.createElement("div");
    visibilityTools.className = "sound-visibility-tools";

    const visibilitySearch = document.createElement("input");
    visibilitySearch.type = "search";
    visibilitySearch.className = "sound-visibility-search";
    visibilitySearch.placeholder = "Buscar parametro, modulo o instrumento";
    visibilitySearch.value = visibilityQuery;
    visibilitySearch.addEventListener("input", () => {
      visibilityQuery = visibilitySearch.value;
      renderVisibilityList();
    });

    const showAllBtn = document.createElement("button");
    showAllBtn.type = "button";
    showAllBtn.className = "sound-toolbar-btn";
    showAllBtn.textContent = "Mostrar Todo";
    showAllBtn.addEventListener("click", () => {
      setControlsVisible(getAllRwControls(), true);
    });

    const hideAllBtn = document.createElement("button");
    hideAllBtn.type = "button";
    hideAllBtn.className = "sound-toolbar-btn sound-toolbar-btn-danger";
    hideAllBtn.textContent = "Ocultar Todo";
    hideAllBtn.addEventListener("click", () => {
      setControlsVisible(getAllRwControls(), false);
    });

    const showFilteredBtn = document.createElement("button");
    showFilteredBtn.type = "button";
    showFilteredBtn.className = "sound-toolbar-btn";
    showFilteredBtn.textContent = "Mostrar Filtro";
    showFilteredBtn.addEventListener("click", () => {
      const controls = collectFilteredControls().map((row) => row.control);
      setControlsVisible(controls, true);
    });

    const hideFilteredBtn = document.createElement("button");
    hideFilteredBtn.type = "button";
    hideFilteredBtn.className = "sound-toolbar-btn sound-toolbar-btn-danger";
    hideFilteredBtn.textContent = "Ocultar Filtro";
    hideFilteredBtn.addEventListener("click", () => {
      const controls = collectFilteredControls().map((row) => row.control);
      setControlsVisible(controls, false);
    });

    visibilityTools.append(visibilitySearch, showAllBtn, hideAllBtn, showFilteredBtn, hideFilteredBtn);

    const visibilityPresetBar = document.createElement("div");
    visibilityPresetBar.className = "sound-visibility-presets";

    const visibilitySlotSelect = document.createElement("select");
    visibilitySlotSelect.className = "sound-slot-select";
    visibilitySlotSelect.setAttribute("aria-label", "Seleccionar slot de vista");
    for (let index = 0; index < VISIBILITY_PRESET_SLOT_COUNT; index += 1) {
      const option = document.createElement("option");
      option.value = String(index);
      option.textContent = `Vista ${index + 1}`;
      visibilitySlotSelect.appendChild(option);
    }
    visibilitySlotSelect.addEventListener("change", () => {
      activeVisibilitySlot = Number(visibilitySlotSelect.value) || 0;
      visibilityPresetStore.selectedSlot = activeVisibilitySlot;
      persistVisibilityPresetStore(visibilityPresetStore);
      refreshVisibilityPresetMeta();
      setVisibilityPresetStatus("Vista seleccionada");
    });

    const visibilityNameInput = document.createElement("input");
    visibilityNameInput.type = "text";
    visibilityNameInput.className = "sound-preset-name";
    visibilityNameInput.maxLength = 32;
    visibilityNameInput.placeholder = "Nombre vista";
    visibilityNameInput.setAttribute("aria-label", "Nombre de vista");

    const visibilitySaveBtn = document.createElement("button");
    visibilitySaveBtn.type = "button";
    visibilitySaveBtn.className = "sound-toolbar-btn";
    visibilitySaveBtn.textContent = "Guardar Vista";
    visibilitySaveBtn.addEventListener("click", saveVisibilityPreset);

    const visibilityLoadBtn = document.createElement("button");
    visibilityLoadBtn.type = "button";
    visibilityLoadBtn.className = "sound-toolbar-btn";
    visibilityLoadBtn.textContent = "Cargar Vista";
    visibilityLoadBtn.addEventListener("click", loadVisibilityPreset);

    const visibilityDeleteBtn = document.createElement("button");
    visibilityDeleteBtn.type = "button";
    visibilityDeleteBtn.className = "sound-toolbar-btn sound-toolbar-btn-danger";
    visibilityDeleteBtn.textContent = "Borrar Vista";
    visibilityDeleteBtn.addEventListener("click", clearVisibilityPreset);

    const visibilityPresetMeta = document.createElement("div");
    visibilityPresetMeta.className = "sound-visibility-preset-meta";

    const visibilityPresetStatus = document.createElement("div");
    visibilityPresetStatus.className = "sound-visibility-status";
    visibilityPresetStatus.textContent = "Listo";

    visibilityPresetBar.append(
      visibilitySlotSelect,
      visibilityNameInput,
      visibilitySaveBtn,
      visibilityLoadBtn,
      visibilityDeleteBtn,
      visibilityPresetMeta,
      visibilityPresetStatus
    );

    const visibilityMeta = document.createElement("div");
    visibilityMeta.className = "sound-visibility-meta";

    const visibilityList = document.createElement("div");
    visibilityList.className = "sound-visibility-grid";

    visibilityPanel.append(visibilityPresetBar, visibilityTools, visibilityMeta, visibilityList);
    visibilityView.appendChild(visibilityPanel);

    visibilityViewNode = visibilityView;
    visibilityListNode = visibilityList;
    visibilityMetaNode = visibilityMeta;
    visibilitySearchNode = visibilitySearch;
    visibilitySlotSelectNode = visibilitySlotSelect;
    visibilityNameInputNode = visibilityNameInput;
    visibilityPresetMetaNode = visibilityPresetMeta;
    visibilityPresetStatusNode = visibilityPresetStatus;

    viewsWrap.append(controlsView, visibilityView);

    container.replaceChildren(title, info, viewTabs, viewsWrap);
    renderControlsGrid();
    renderVisibilityList();
    setActiveView(activeView);
    refreshPresetMeta();
    refreshVisibilityPresetMeta();
  };

  store.subscribe((change) => {
    if (change?.syncChanged) {
      renderControlsGrid();
      renderVisibilityList(true);
      return;
    }

    const changedIds = Array.isArray(change?.changedStateIds) ? change.changedStateIds : [];
    if (!changedIds.length) return;

    for (const id of changedIds) {
      if (controlRefs.has(id)) {
        updateControl(id);
      }
    }
  });

  build();
}
