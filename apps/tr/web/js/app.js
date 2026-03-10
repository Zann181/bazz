import { Store } from "./store.js";
import { initRouter } from "./router.js";
import { initTransport } from "./transport.js";
import { initStepGrid } from "./step-grid.js";
import { initSound } from "./sound.js";
import { createRealtime } from "./realtime.js";

const syncDot = document.getElementById("sync-dot");
const syncText = document.getElementById("sync-text");
const syncNowBtn = document.getElementById("sync-now-btn");
const peripheralSelect = document.getElementById("peripheral-select");
const peripheralRefreshBtn = document.getElementById("peripheral-refresh-btn");
const peripheralApplyBtn = document.getElementById("peripheral-apply-btn");
const exportCppBtn = document.getElementById("export-cpp-btn");
const incomingCommandText = document.getElementById("incoming-command-text");
const midiDeviceSelect = document.getElementById("midi-device-select");
const midiRefreshBtn = document.getElementById("midi-refresh-btn");
const midiConnectBtn = document.getElementById("midi-connect-btn");
const midiMapModeBtn = document.getElementById("midi-map-mode-btn");
const midiControlSelect = document.getElementById("midi-control-select");
const midiLearnBtn = document.getElementById("midi-learn-btn");
const midiLastEvent = document.getElementById("midi-last-event");
const midiMapSourceSelect = document.getElementById("midi-map-source-select");
const midiMapTargetSelect = document.getElementById("midi-map-target-select");
const midiMapSaveBtn = document.getElementById("midi-map-save-btn");
const midiMapDeleteBtn = document.getElementById("midi-map-delete-btn");
const midiCornerMonitor = document.getElementById("midi-corner-monitor");
const sysServiceChip = document.getElementById("sys-service");
const sysCpuChip = document.getElementById("sys-cpu");
const sysRamChip = document.getElementById("sys-ram");
const sysSwapChip = document.getElementById("sys-swap");
const sysTempChip = document.getElementById("sys-temp");
const sysThrottleChip = document.getElementById("sys-throttle");

function firstExistingElement(...ids) {
  for (const id of ids) {
    const el = document.getElementById(id);
    if (el) return el;
  }
  return null;
}

function setStatus(status, text) {
  if (!syncDot || !syncText) return;
  syncDot.classList.remove("sync-ready", "sync-degraded", "sync-pending");
  if (status === "ready") {
    syncDot.classList.add("sync-ready");
  } else if (status === "degraded") {
    syncDot.classList.add("sync-degraded");
  } else {
    syncDot.classList.add("sync-pending");
  }
  syncText.textContent = text;
}

function syncStatusText(sync) {
  if (!sync) return "Sin estado";
  const missing = Array.isArray(sync.missing_routes) ? sync.missing_routes.length : 0;
  if (sync.status === "ready") return "SYNC READY";
  if (sync.status === "degraded") return `SYNC DEGRADED (${missing} missing)`;
  return "Inicializando...";
}

function setSyncNowBusy(busy) {
  if (!syncNowBtn) return;
  syncNowBtn.disabled = busy;
  syncNowBtn.classList.toggle("is-busy", busy);
  syncNowBtn.textContent = busy ? "Syncing..." : "Sync DSP/UI";
}

function setIncomingCommand(text) {
  if (!incomingCommandText) return;
  const clean = typeof text === "string" ? text.trim() : "";
  incomingCommandText.textContent = clean || "esperando comandos...";
}

function setButtonBusy(button, busy, busyText = "Working...", idleText = "") {
  if (!button) return;
  button.disabled = busy;
  if (!idleText) return;
  button.textContent = busy ? busyText : idleText;
}

function setMidiLastEvent(text) {
  if (!midiLastEvent) return;
  const clean = typeof text === "string" ? text.trim() : "";
  midiLastEvent.textContent = clean || "sin eventos MIDI";
}

function setMidiCorner(text, active = false) {
  if (!midiCornerMonitor) return;
  const clean = typeof text === "string" ? text.trim() : "";
  midiCornerMonitor.textContent = clean || "MIDI idle";
  midiCornerMonitor.classList.toggle("is-active", Boolean(active));
}

function setMidiLearnArmed(armed) {
  if (!midiLearnBtn) return;
  midiLearnBtn.textContent = armed ? "Stop Learn" : "Learn";
  midiLearnBtn.classList.toggle("is-busy", armed);
}

function toFiniteNumber(value, fallback = 0) {
  const n = Number(value);
  return Number.isFinite(n) ? n : fallback;
}

function setMetricChip(chip, text, level = "neutral") {
  if (!chip) return;
  chip.textContent = text;
  chip.classList.remove("metric-chip-ok", "metric-chip-warn", "metric-chip-danger", "metric-chip-neutral");
  if (level === "ok") {
    chip.classList.add("metric-chip-ok");
  } else if (level === "warn") {
    chip.classList.add("metric-chip-warn");
  } else if (level === "danger") {
    chip.classList.add("metric-chip-danger");
  } else {
    chip.classList.add("metric-chip-neutral");
  }
}

function severityByThreshold(value, warnFrom, dangerFrom) {
  if (!Number.isFinite(value)) return "neutral";
  if (value >= dangerFrom) return "danger";
  if (value >= warnFrom) return "warn";
  return "ok";
}

function applySystemHealth(system, syncStatus = "") {
  if (!system || typeof system !== "object") {
    setMetricChip(sysServiceChip, "SYNC --", "neutral");
    setMetricChip(sysCpuChip, "CPU --", "neutral");
    setMetricChip(sysRamChip, "RAM --", "neutral");
    setMetricChip(sysSwapChip, "SWAP --", "neutral");
    setMetricChip(sysTempChip, "TEMP --", "neutral");
    setMetricChip(sysThrottleChip, "THROTTLE --", "neutral");
    return;
  }

  const sync = String(syncStatus || "").toLowerCase();
  const syncLevel = sync === "ready" ? "ok" : (sync === "degraded" ? "warn" : "neutral");
  const syncLabel = sync ? `SYNC ${sync.toUpperCase()}` : "SYNC --";
  setMetricChip(sysServiceChip, syncLabel, syncLevel);

  const cpuOk = Boolean(system.cpu_ok);
  const cpuPct = toFiniteNumber(system.cpu_pct, 0);
  setMetricChip(
    sysCpuChip,
    cpuOk ? `CPU ${cpuPct.toFixed(1)}%` : "CPU n/a",
    cpuOk ? severityByThreshold(cpuPct, 65, 85) : "neutral"
  );

  const memOk = Boolean(system.mem_ok);
  const ramPct = toFiniteNumber(system.mem_used_pct, 0);
  const ramUsed = toFiniteNumber(system.mem_used_mb, 0);
  const ramTotal = toFiniteNumber(system.mem_total_mb, 0);
  setMetricChip(
    sysRamChip,
    memOk ? `RAM ${ramPct.toFixed(0)}% (${ramUsed.toFixed(0)}/${ramTotal.toFixed(0)}MB)` : "RAM n/a",
    memOk ? severityByThreshold(ramPct, 70, 85) : "neutral"
  );

  const swapTotal = toFiniteNumber(system.swap_total_mb, 0);
  const swapUsed = toFiniteNumber(system.swap_used_mb, 0);
  const swapPct = toFiniteNumber(system.swap_used_pct, 0);
  const swapLevel = swapTotal <= 0
    ? "ok"
    : (swapPct >= 20 || swapUsed >= 512 ? "danger" : (swapPct > 0 ? "warn" : "ok"));
  const swapText = swapTotal <= 0
    ? "SWAP off"
    : `SWAP ${swapUsed.toFixed(0)}MB (${swapPct.toFixed(0)}%)`;
  setMetricChip(sysSwapChip, swapText, swapLevel);

  const tempOk = Boolean(system.temp_ok);
  const tempC = toFiniteNumber(system.temp_c, 0);
  setMetricChip(
    sysTempChip,
    tempOk ? `TEMP ${tempC.toFixed(1)}C` : "TEMP n/a",
    tempOk ? severityByThreshold(tempC, 70, 80) : "neutral"
  );

  const throttledOk = Boolean(system.throttled_ok);
  const throttledNow = Boolean(system.throttled_now);
  const throttledPast = Boolean(system.throttled_past);
  const throttledLevel = !throttledOk ? "neutral" : (throttledNow ? "danger" : (throttledPast ? "warn" : "ok"));
  const throttledText = !throttledOk
    ? "THROTTLE n/a"
    : (throttledNow ? "THROTTLE NOW" : (throttledPast ? "THROTTLE HIST" : "THROTTLE OK"));
  setMetricChip(sysThrottleChip, throttledText, throttledLevel);
}

function applyHealthToTopbar(health) {
  if (!health || typeof health !== "object") return;
  const incoming = typeof health.last_incoming_command === "string" ? health.last_incoming_command : "";
  const outgoing = typeof health.last_outgoing_command === "string" ? health.last_outgoing_command : "";
  setIncomingCommand(incoming || (outgoing ? `TX ${outgoing}` : ""));
  applySystemHealth(health.system, health.status);
}

function fillSelect(selectNode, options, selectedValue = "", emptyLabel = "(vacio)") {
  if (!selectNode) return;
  selectNode.innerHTML = "";

  if (!Array.isArray(options) || !options.length) {
    const option = document.createElement("option");
    option.value = "";
    option.textContent = emptyLabel;
    selectNode.appendChild(option);
    return;
  }

  for (const row of options) {
    const option = document.createElement("option");
    option.value = row.value;
    option.textContent = row.label;
    selectNode.appendChild(option);
  }

  if (selectedValue) {
    selectNode.value = selectedValue;
  }
  if (!selectNode.value && selectNode.options.length) {
    selectNode.selectedIndex = 0;
  }
}

function buildMidiTargetOptions(store) {
  const controls = Array.isArray(store?.schema?.controls) ? store.schema.controls : [];
  const writable = controls
    .filter((c) => c && c.rw && typeof c.id === "string")
    .sort((a, b) => {
      const ak = `${a.module || ""}/${a.track || ""}/${a.shortname || a.label || a.id}`;
      const bk = `${b.module || ""}/${b.track || ""}/${b.shortname || b.label || b.id}`;
      return ak.localeCompare(bk);
    })
    .map((control) => {
      const title = control.shortname || control.label || control.id;
      return {
        value: control.id,
        label: `${control.module || "-"} / ${control.track || "-"} / ${title}`,
      };
    });

  writable.push({ value: "transport.play", label: "Transport / - / Play" });
  writable.push({ value: "transport.bpm", label: "Transport / - / BPM" });
  writable.push({ value: "vocal.key.a", label: "Vocal / Keyboard / A (0.170)" });
  writable.push({ value: "vocal.key.e", label: "Vocal / Keyboard / E (0.630)" });
  writable.push({ value: "vocal.key.i", label: "Vocal / Keyboard / I (1.520)" });
  writable.push({ value: "vocal.key.o", label: "Vocal / Keyboard / O (3.420)" });
  writable.push({ value: "vocal.key.u", label: "Vocal / Keyboard / U (3.930)" });
  return writable;
}

function collectUiActionTargetsFromDom() {
  const out = [];
  const seen = new Set();
  const nodes = document.querySelectorAll("[data-midi-control-id]");
  for (const node of nodes) {
    const id = String(node?.dataset?.midiControlId || "");
    if (!id.startsWith("ui.")) continue;
    if (seen.has(id)) continue;
    seen.add(id);
    const text = String(node.textContent || "").trim().replace(/\s+/g, " ");
    out.push({ value: id, label: `UI / ${text || id}` });
  }
  out.sort((a, b) => a.value.localeCompare(b.value));
  return out;
}

function mergeTargetOptions(baseOptions, extraOptions) {
  const merged = [];
  const seen = new Set();
  for (const row of [...(baseOptions || []), ...(extraOptions || [])]) {
    if (!row || typeof row.value !== "string" || !row.value) continue;
    if (seen.has(row.value)) continue;
    seen.add(row.value);
    merged.push(row);
  }
  return merged;
}

function sourceShortName(source) {
  const text = String(source || "");
  const parts = text.split(":");
  if (parts.length !== 3) return text;
  if (parts[0] === "cc") {
    return `CC${parts[1]}:${parts[2]}`;
  }
  if (parts[0] === "note") {
    return `N${parts[1]}:${parts[2]}`;
  }
  return text;
}

function decodeActionToken(raw) {
  const value = String(raw || "");
  if (!value) return "";
  try {
    return decodeURIComponent(value);
  } catch (_err) {
    return value;
  }
}

function normalizeActionTokenText(raw) {
  return decodeActionToken(raw).trim().replace(/\s+/g, " ").toLowerCase();
}

function resolveGenreControlId(id) {
  const text = String(id || "");
  if (!text.startsWith("ui.genre.")) return text;
  if (text.startsWith("ui.genre.slot.")) return text;

  const encoded = text.slice("ui.genre.".length);
  const want = normalizeActionTokenText(encoded);
  if (!want) return text;

  const nodes = document.querySelectorAll("[data-midi-control-id^='ui.genre.slot.'][data-genre-encoded]");
  for (const node of nodes) {
    const byEncoded = normalizeActionTokenText(node?.dataset?.genreEncoded || "");
    const byName = normalizeActionTokenText(node?.dataset?.genreName || "");
    if (want === byEncoded || want === byName) {
      return String(node?.dataset?.midiControlId || text);
    }
  }

  return text;
}

function resolveStageControlId(id) {
  const text = String(id || "");
  if (!text.startsWith("ui.stage.")) return text;

  const parts = text.split(".");
  if (parts.length < 3) return text;

  const stageLegacy = parts.length >= 4 ? parts.slice(3).join(".") : parts.slice(2).join(".");
  const want = normalizeActionTokenText(stageLegacy);
  if (!want) return text;

  const nodes = document.querySelectorAll("[data-midi-control-id^='ui.stage.']");
  for (const node of nodes) {
    const controlId = String(node?.dataset?.midiControlId || "");
    if (!controlId.startsWith("ui.stage.")) continue;
    const currentToken = controlId.slice("ui.stage.".length);
    const have = normalizeActionTokenText(currentToken);
    if (want === have) {
      return controlId;
    }
  }

  return text;
}

function normalizeUiControlId(controlId) {
  const id = String(controlId || "");
  if (id.startsWith("ui.genre.")) {
    return resolveGenreControlId(id);
  }
  if (id.startsWith("ui.stage.")) {
    return resolveStageControlId(id);
  }
  return id;
}

function applyMappedBadges(mappings, learningControlId = "") {
  const nodes = document.querySelectorAll("[data-midi-control-id]");
  const byControl = new Map();
  for (const mapping of mappings || []) {
    if (!mapping || typeof mapping.control_id !== "string" || typeof mapping.source !== "string") continue;
    const resolvedControlId = normalizeUiControlId(mapping.control_id);
    if (!byControl.has(resolvedControlId)) {
      byControl.set(resolvedControlId, []);
    }
    byControl.get(resolvedControlId).push(mapping.source);
  }

  for (const node of nodes) {
    node.classList.remove("midi-mapped", "midi-map-target");
    node.removeAttribute("data-midi-source-short");
    const controlId = node.dataset.midiControlId || "";

    const sources = byControl.get(controlId) || [];
    if (sources.length) {
      node.classList.add("midi-mapped");
      node.dataset.midiSourceShort = sources.slice(0, 2).map((source) => sourceShortName(source)).join("+");
      node.title = `MIDI: ${sources.join(", ")}`;
    }

    if (learningControlId && controlId === learningControlId) {
      node.classList.add("midi-map-target");
    }
  }
}

async function refreshPeripherals(realtime) {
  if (!peripheralSelect) return;
  setButtonBusy(peripheralRefreshBtn, true, "Scanning...", "Refresh");
  try {
    const data = await realtime.getPeripherals();
    const devices = Array.isArray(data?.devices) ? data.devices : [];
    const selected = typeof data?.selected === "string" ? data.selected : "";

    const options = devices
      .map((device) => {
        const id = typeof device?.id === "string" ? device.id : "";
        if (!id) return null;
        const name = typeof device?.name === "string" ? device.name : id;
        return { value: id, label: `${id} - ${name}` };
      })
      .filter(Boolean);

    fillSelect(peripheralSelect, options, selected, "Sin dispositivos ALSA detectados");
  } finally {
    setButtonBusy(peripheralRefreshBtn, false, "Scanning...", "Refresh");
  }
}

async function refreshMidiDevices(realtime) {
  if (!midiDeviceSelect) return;
  setButtonBusy(midiRefreshBtn, true, "Scanning...", "Scan MIDI");
  try {
    const data = await realtime.getMidiDevices();
    const devices = Array.isArray(data?.devices) ? data.devices : [];
    const options = devices
      .map((device) => {
        const port = typeof device?.port === "string" ? device.port : "";
        if (!port) return null;
        const label = typeof device?.label === "string" ? device.label : port;
        return { value: port, label: `${port} - ${label}` };
      })
      .filter(Boolean);
    fillSelect(midiDeviceSelect, options, midiDeviceSelect.value, "Sin entradas MIDI detectadas");
  } finally {
    setButtonBusy(midiRefreshBtn, false, "Scanning...", "Scan MIDI");
  }
}

function setMidiMapMode(enabled) {
  const on = Boolean(enabled);
  document.body.classList.toggle("midi-map-mode", on);
  if (midiMapModeBtn) {
    midiMapModeBtn.textContent = on ? "Map Mode ON" : "Map Mode OFF";
    midiMapModeBtn.classList.toggle("is-busy", on);
  }
}

function syncMidiMappingEditor(mappings, targetOptions) {
  if (!midiMapSourceSelect || !midiMapTargetSelect) return;

  const prevSource = midiMapSourceSelect.value;
  const sourceOptions = (mappings || [])
    .map((row) => ({ value: row.source, label: `${sourceShortName(row.source)} -> ${row.control_id}` }))
    .sort((a, b) => a.value.localeCompare(b.value));

  fillSelect(midiMapSourceSelect, sourceOptions, prevSource, "No mappings yet");
  fillSelect(midiMapTargetSelect, targetOptions, midiMapTargetSelect.value, "No targets");

  const source = midiMapSourceSelect.value;
  const found = (mappings || []).find((row) => row && row.source === source);
  if (found && midiMapTargetSelect) {
    const resolved = normalizeUiControlId(found.control_id);
    midiMapTargetSelect.value = resolved;
    if (midiMapTargetSelect.value !== resolved) {
      midiMapTargetSelect.value = found.control_id;
    }
  }
}

function clickElementByMidiControlId(controlId) {
  if (!controlId) return false;
  const normalized = normalizeUiControlId(controlId);
  const candidates = normalized && normalized !== controlId ? [controlId, normalized] : [controlId];
  const nodes = document.querySelectorAll("[data-midi-control-id]");
  for (const candidate of candidates) {
    for (const node of nodes) {
      if (String(node?.dataset?.midiControlId || "") === candidate) {
        node.click();
        return true;
      }
    }
  }
  return false;
}

async function main() {
  setStatus("pending", "Cargando schema...");
  setIncomingCommand("");
  setMidiLastEvent("");
  setMidiCorner("MIDI idle", false);

  const store = new Store();
  const onError = (err) => {
    const text = err instanceof Error ? err.message : String(err);
    setStatus("degraded", `Error: ${text}`);
  };
  let midiStateRefreshTimer = null;
  let refreshMidiStateFn = null;
  const midiUiActionEdgeMap = new Map();
  const UI_ACTION_PRESS_THRESHOLD = 1;
  const UI_ACTION_RETRIGGER_MS = 180;
  const scheduleMidiStateRefresh = (delayMs = 80) => {
    if (midiStateRefreshTimer) {
      clearTimeout(midiStateRefreshTimer);
    }
    midiStateRefreshTimer = setTimeout(async () => {
      midiStateRefreshTimer = null;
      if (typeof refreshMidiStateFn === "function") {
        await refreshMidiStateFn();
      }
    }, delayMs);
  };

  const realtime = createRealtime({
    store,
    onError,
    onMidi: (payload) => {
      const text = typeof payload?.text === "string" ? payload.text : "";
      const source = typeof payload?.source_key === "string" ? payload.source_key : "";
      const mappedControl = typeof payload?.mapped_control_id === "string" ? payload.mapped_control_id : "";
      const appliedValue = typeof payload?.applied_value === "string" ? payload.applied_value : "";
      const summary = mappedControl ? `${text} -> ${mappedControl}${appliedValue ? `=${appliedValue}` : ""}` : text;
      setMidiLastEvent(summary || text || "MIDI event");
      setMidiCorner(summary || text || "MIDI event", Boolean(source));

      if (mappedControl.startsWith("ui.")) {
        const now = Date.now();
        const value = Number(payload?.value);
        const sourceKey = source || mappedControl;
        const prevRaw = midiUiActionEdgeMap.get(sourceKey);
        const prevValue =
          typeof prevRaw === "number"
            ? prevRaw
            : Number.isFinite(Number(prevRaw?.value))
              ? Number(prevRaw.value)
              : 0;
        const lastTriggerAt =
          typeof prevRaw === "object" && Number.isFinite(Number(prevRaw?.lastTriggerAt))
            ? Number(prevRaw.lastTriggerAt)
            : 0;
        const nextValue = Number.isFinite(value) ? value : 0;
        const isPressed = nextValue >= UI_ACTION_PRESS_THRESHOLD;
        const wasPressed = prevValue >= UI_ACTION_PRESS_THRESHOLD;
        const canRetrigger = now - lastTriggerAt >= UI_ACTION_RETRIGGER_MS;

        if (isPressed && (!wasPressed || canRetrigger)) {
          clickElementByMidiControlId(mappedControl);
          midiUiActionEdgeMap.set(sourceKey, { value: nextValue, lastTriggerAt: now });
        } else {
          midiUiActionEdgeMap.set(sourceKey, { value: nextValue, lastTriggerAt });
        }
      }
      scheduleMidiStateRefresh(60);
    },
  });

  const [schema, initialState] = await Promise.all([realtime.getSchema(), realtime.getState()]);
  store.init(schema, initialState);

  const baseMidiTargetOptions = buildMidiTargetOptions(store);
  const initialUiTargets = collectUiActionTargetsFromDom();
  let midiTargetOptions = mergeTargetOptions(baseMidiTargetOptions, initialUiTargets);
  fillSelect(midiControlSelect, midiTargetOptions, "", "Sin controles mapeables");
  fillSelect(midiMapTargetSelect, midiTargetOptions, "", "Sin controles mapeables");
  setMidiMapMode(false);

  initRouter();

  const transportPanel = firstExistingElement("transport-panel");
  const transportFloatPanel = firstExistingElement("transport-float-panel");
  const stepGridPanel = firstExistingElement("step-grid-panel");
  const modulesPanel = firstExistingElement("modules-panel", "sound-panel", "mixer-panel");

  if (!transportPanel || !transportFloatPanel || !stepGridPanel || !modulesPanel) {
    throw new Error("Layout desactualizado en cache. Haz recarga forzada (Ctrl+F5).");
  }

  await initTransport({
    container: transportPanel,
    floatingContainer: transportFloatPanel,
    store,
    api: realtime,
    onError,
  });
  initStepGrid({ container: stepGridPanel, store, api: realtime, onError });
  initSound({ container: modulesPanel, store, api: realtime, onError });

  let midiMappings = [];
  let currentLearningControl = "";
  const refreshMidiState = async () => {
    try {
      const state = await realtime.getMidiState();

      if (state?.selected_port && midiDeviceSelect) {
        midiDeviceSelect.value = state.selected_port;
      }
      if (state?.learning_control_id && midiControlSelect) {
        midiControlSelect.value = state.learning_control_id;
      }

      currentLearningControl = typeof state?.learning_control_id === "string" ? state.learning_control_id : "";
      setMidiLearnArmed(Boolean(currentLearningControl));

      const lastEvent = typeof state?.last_event === "string" ? state.last_event : "";
      const lastSource = typeof state?.last_source === "string" ? state.last_source : "";
      const mappingCount = Number.isFinite(state?.mapping_count) ? state.mapping_count : 0;
      setMidiLastEvent(`${lastEvent || "sin eventos MIDI"} | maps=${mappingCount}`);
      setMidiCorner(lastEvent || "MIDI idle", Boolean(lastSource));

      midiMappings = Array.isArray(state?.mappings) ? state.mappings : [];
      midiTargetOptions = mergeTargetOptions(baseMidiTargetOptions, collectUiActionTargetsFromDom());
      fillSelect(midiControlSelect, midiTargetOptions, midiControlSelect?.value || "", "Sin controles mapeables");
      syncMidiMappingEditor(midiMappings, midiTargetOptions);
      applyMappedBadges(midiMappings, currentLearningControl);
    } catch (err) {
      const text = err instanceof Error ? err.message : String(err);
      setMidiLastEvent(`MIDI error: ${text}`);
      setMidiCorner(`MIDI error: ${text}`, false);
    }
  };
  refreshMidiStateFn = refreshMidiState;

  store.subscribe(() => {
    const sync = store.sync;
    setStatus(sync?.status || "pending", syncStatusText(sync));
    applyMappedBadges(midiMappings, currentLearningControl);
  });

  setStatus(store.sync?.status || "pending", syncStatusText(store.sync));

  if (syncNowBtn) {
    syncNowBtn.addEventListener("click", async () => {
      try {
        setSyncNowBusy(true);
        setStatus("pending", "Sincronizando DSP/UI...");
        await realtime.resync();
      } catch (err) {
        onError(err);
      } finally {
        setSyncNowBusy(false);
        setStatus(store.sync?.status || "pending", syncStatusText(store.sync));
      }
    });
  }

  if (peripheralRefreshBtn) {
    peripheralRefreshBtn.addEventListener("click", async () => {
      try {
        await refreshPeripherals(realtime);
      } catch (err) {
        onError(err);
      }
    });
  }

  if (peripheralApplyBtn) {
    peripheralApplyBtn.addEventListener("click", async () => {
      const device = peripheralSelect?.value || "";
      if (!device) return;
      try {
        setButtonBusy(peripheralApplyBtn, true, "Applying...", "Apply");
        const out = await realtime.selectPeripheral(device, true);
        if (out?.restart_scheduled === false) {
          setStatus("pending", `Audio guardado: ${device} (reinicio manual requerido)`);
        } else {
          setStatus("pending", `Audio cambiando a ${device} (reiniciando audio...)`);
        }
      } catch (err) {
        onError(err);
      } finally {
        setButtonBusy(peripheralApplyBtn, false, "Applying...", "Apply");
      }
    });
  }

  if (midiRefreshBtn) {
    midiRefreshBtn.addEventListener("click", async () => {
      try {
        await refreshMidiDevices(realtime);
      } catch (err) {
        onError(err);
      }
    });
  }

  if (midiConnectBtn) {
    midiConnectBtn.addEventListener("click", async () => {
      const port = midiDeviceSelect?.value || "";
      if (!port) return;
      try {
        setButtonBusy(midiConnectBtn, true, "Connecting...", "Connect MIDI");
        await realtime.selectMidiDevice(port);
        setMidiLastEvent(`MIDI conectado en ${port}`);
        setMidiCorner(`MIDI conectado en ${port}`, true);
      } catch (err) {
        onError(err);
      } finally {
        setButtonBusy(midiConnectBtn, false, "Connecting...", "Connect MIDI");
      }
    });
  }

  if (midiMapModeBtn) {
    midiMapModeBtn.addEventListener("click", () => {
      const next = !document.body.classList.contains("midi-map-mode");
      setMidiMapMode(next);
    });
  }

  if (midiLearnBtn) {
    midiLearnBtn.addEventListener("click", async () => {
      const controlId = midiControlSelect?.value || "";
      if (!controlId) return;
      const armed = midiLearnBtn.textContent === "Stop Learn";
      try {
        setButtonBusy(midiLearnBtn, true, armed ? "Stopping..." : "Arming...", midiLearnBtn.textContent);
        if (armed) {
          await realtime.midiLearnStop();
          setMidiLearnArmed(false);
          currentLearningControl = "";
        } else {
          await realtime.midiLearnStart(controlId);
          setMidiLearnArmed(true);
          currentLearningControl = controlId;
          setMidiLastEvent(`Learn activo para ${controlId}. Mueve una perilla MIDI.`);
          setMidiCorner(`Learn activo: ${controlId}`, true);
        }
        applyMappedBadges(midiMappings, currentLearningControl);
      } catch (err) {
        onError(err);
      } finally {
        if (!armed) {
          setButtonBusy(midiLearnBtn, false, "Arming...", "Stop Learn");
        } else {
          setButtonBusy(midiLearnBtn, false, "Stopping...", "Learn");
        }
      }
    });
  }

  if (midiMapSourceSelect) {
    midiMapSourceSelect.addEventListener("change", () => {
      const src = midiMapSourceSelect.value;
      const mapping = midiMappings.find((row) => row && row.source === src);
      if (mapping && midiMapTargetSelect) {
        midiMapTargetSelect.value = mapping.control_id;
      }
    });
  }

  if (midiMapSaveBtn) {
    midiMapSaveBtn.addEventListener("click", async () => {
      const source = midiMapSourceSelect?.value || "";
      const controlId = midiMapTargetSelect?.value || "";
      if (!source || !controlId) return;
      try {
        setButtonBusy(midiMapSaveBtn, true, "Saving...", "Save Mapping");
        await realtime.midiMappingSet(source, controlId);
        await refreshMidiState();
      } catch (err) {
        onError(err);
      } finally {
        setButtonBusy(midiMapSaveBtn, false, "Saving...", "Save Mapping");
      }
    });
  }

  if (midiMapDeleteBtn) {
    midiMapDeleteBtn.addEventListener("click", async () => {
      const source = midiMapSourceSelect?.value || "";
      if (!source) return;
      try {
        setButtonBusy(midiMapDeleteBtn, true, "Deleting...", "Delete Mapping");
        await realtime.midiMappingDelete(source);
        await refreshMidiState();
      } catch (err) {
        onError(err);
      } finally {
        setButtonBusy(midiMapDeleteBtn, false, "Deleting...", "Delete Mapping");
      }
    });
  }

  document.addEventListener(
    "pointerdown",
    async (event) => {
      if (!document.body.classList.contains("midi-map-mode")) return;
      const target = event.target.closest("[data-midi-control-id]");
      if (!target) return;

      const controlId = target.dataset.midiControlId || "";
      if (!controlId) return;

      event.preventDefault();
      event.stopPropagation();

      if (midiControlSelect) {
        midiControlSelect.value = controlId;
      }

      try {
        await realtime.midiLearnStart(controlId);
        currentLearningControl = controlId;
        setMidiLearnArmed(true);
        setMidiLastEvent(`Learn por click: ${controlId}. Mueve una perilla MIDI.`);
        setMidiCorner(`Map target: ${controlId}`, true);
        applyMappedBadges(midiMappings, currentLearningControl);
      } catch (err) {
        onError(err);
      }
    },
    true
  );

  if (exportCppBtn) {
    exportCppBtn.addEventListener("click", async () => {
      try {
        setButtonBusy(exportCppBtn, true, "Exporting...", "Export C++");
        const out = await realtime.exportCpp();
        const outPath = typeof out?.out_cpp_path === "string" ? out.out_cpp_path : "/tmp";
        setStatus(store.sync?.status || "pending", `C++ exportado: ${outPath}`);
      } catch (err) {
        onError(err);
      } finally {
        setButtonBusy(exportCppBtn, false, "Exporting...", "Export C++");
      }
    });
  }

  try {
    await refreshPeripherals(realtime);
    await refreshMidiDevices(realtime);
    await refreshMidiState();
    applyHealthToTopbar(await realtime.getHealth());
  } catch (err) {
    onError(err);
  }

  realtime.start();

  setInterval(async () => {
    try {
      const clock = await realtime.getClock();
      const isPlaying = Boolean(clock?.play);
      const step = Number(clock?.step16_index);
      if (isPlaying && Number.isFinite(step)) {
        store.setClockStepIdx(step, "clock_poll");
      } else {
        store.clearClockStepIdx("clock_poll");
      }
    } catch (_err) {
      // Keep UI running even if clock endpoint is temporarily unavailable.
    }
  }, 180);

  setInterval(async () => {
    try {
      applyHealthToTopbar(await realtime.getHealth());
    } catch (err) {
      onError(err);
    }
  }, 2000);

  setInterval(async () => {
    await refreshMidiState();
  }, 1200);
}

main().catch((err) => {
  const text = err instanceof Error ? err.message : String(err);
  setStatus("degraded", `Init error: ${text}`);
});
