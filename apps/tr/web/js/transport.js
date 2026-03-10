import {
  GENRE_PRESETS,
  STAGE_ORDER,
  loadGenrePresets,
  saveGenrePresets,
  stageNamesForGenre,
  normalizePattern16,
} from "./genre-presets.js";

function expandPattern(pattern) {
  const compact = String(pattern || "").replace(/\s+/g, "");
  const out = Array(16).fill(false);
  for (let i = 0; i < 16; i += 1) {
    const ch = compact[i] || "-";
    out[i] = ch !== "-";
  }
  return out;
}

function serializeSteps(steps) {
  const bits = [];
  for (let i = 0; i < 16; i += 1) {
    bits.push(steps[i] ? "x" : "-");
  }
  return normalizePattern16(bits.join(""));
}

function cloneValue(value) {
  return JSON.parse(JSON.stringify(value));
}

function captureCurrentStage(store) {
  const stage = {};
  const tracks = store.getSequencerTracks();
  for (const track of tracks) {
    if (!track || !Array.isArray(track.gateIds)) continue;
    const steps = Array(16).fill(false);
    for (let i = 0; i < 16; i += 1) {
      const gateId = track.gateIds[i];
      if (!gateId) continue;
      steps[i] = Number(store.getValue(gateId, 0)) >= 0.5;
    }
    stage[track.name] = serializeSteps(steps);
  }
  return stage;
}

function captureMixerLevels(store) {
  const snapshot = [];
  const mixerControls = store.getControlsByModule("Mixer");
  for (const control of mixerControls) {
    if (!control?.rw || typeof control.id !== "string") continue;
    if (!store.isWritable(control.id)) continue;
    const value = Number(store.getValue(control.id, control.init ?? 0));
    if (!Number.isFinite(value)) continue;
    snapshot.push({ id: control.id, value });
  }
  return snapshot;
}

function byNameCaseInsensitive(name) {
  return String(name || "").trim().toLowerCase();
}

function findGenre(presets, genreName) {
  return presets.find((g) => g.name === genreName) || null;
}

function suggestUniqueName(existingNames, base) {
  const taken = new Set(existingNames.map((name) => byNameCaseInsensitive(name)));
  if (!taken.has(byNameCaseInsensitive(base))) return base;
  for (let i = 2; i <= 999; i += 1) {
    const candidate = `${base} ${i}`;
    if (!taken.has(byNameCaseInsensitive(candidate))) return candidate;
  }
  return `${base} ${Date.now()}`;
}

function encodeActionToken(text) {
  return encodeURIComponent(String(text || "").trim());
}

const DOWNBEAT_STEPS = new Set([0, 4, 8, 12]);
const OFFBEAT_STEPS = new Set([2, 6, 10, 14]);

function clamp(value, min, max) {
  return Math.max(min, Math.min(max, value));
}

function grooveStepValues(trackName, step, hit) {
  if (!hit) {
    return { vel: 0.55, acc: 0.0, cv: 0.0 };
  }

  const isDownbeat = DOWNBEAT_STEPS.has(step);
  const isOffbeat = OFFBEAT_STEPS.has(step);

  switch (trackName) {
    case "Kick":
      return {
        vel: isDownbeat ? 1.0 : isOffbeat ? 0.92 : 0.86,
        acc: isDownbeat ? 0.42 : isOffbeat ? 0.24 : 0.12,
        cv: isDownbeat ? 0.05 : -0.03,
      };
    case "SubBass":
      return {
        vel: isOffbeat ? 0.93 : 0.80,
        acc: isOffbeat ? 0.34 : 0.18,
        cv: [0.06, -0.05, 0.13, -0.08][step % 4],
      };
    case "CatSub":
      return {
        vel: isOffbeat ? 0.84 : 0.72,
        acc: isOffbeat ? 0.30 : 0.16,
        cv: [0.12, -0.09, 0.07, -0.06][step % 4],
      };
    case "HatClosed":
      return {
        vel: isOffbeat ? 0.76 : 0.64,
        acc: isOffbeat ? 0.24 : 0.08,
        cv: isOffbeat ? 0.10 : -0.05,
      };
    case "HatOpen":
      return {
        vel: isOffbeat ? 0.80 : 0.66,
        acc: isOffbeat ? 0.18 : 0.10,
        cv: isOffbeat ? 0.14 : 0.02,
      };
    case "Bubble":
      return {
        vel: isOffbeat ? 0.78 : 0.66,
        acc: isOffbeat ? 0.22 : 0.12,
        cv: [0.08, 0.0, -0.06, 0.12][step % 4],
      };
    case "Cricket":
      return {
        vel: isOffbeat ? 0.72 : 0.62,
        acc: isOffbeat ? 0.20 : 0.09,
        cv: [0.10, -0.04, 0.06, -0.02][step % 4],
      };
    case "Bird":
      return {
        vel: isOffbeat ? 0.70 : 0.60,
        acc: isOffbeat ? 0.16 : 0.08,
        cv: [0.04, 0.10, -0.03, 0.08][step % 4],
      };
    default:
      return { vel: 0.78, acc: 0.12, cv: 0.0 };
  }
}

function findControlByAddress(store, moduleName, addressFragment) {
  const controls = store.getControlsByModule(moduleName);
  return (
    controls.find(
      (control) => control?.rw && String(control.address_json || "").includes(addressFragment)
    ) || null
  );
}

function pushControlValue(commands, store, control, value) {
  if (!control || typeof control.id !== "string") return;
  if (!store.isWritable(control.id)) return;
  commands.push({ id: control.id, value });
}

function isGainOrOnOffControl(store, controlId) {
  if (!store || typeof controlId !== "string" || !controlId) return false;
  const control = store.getControl(controlId);
  if (!control) return false;

  const address = String(control.address_json || "");
  if (address.includes("/Track/Enable")) return true;
  if (/\/gain(?:\/|$)/i.test(address)) return true;
  if (/\/(?:on|off)(?:\/|$)/i.test(address)) return true;

  const label = String(control.label || "").trim().toLowerCase();
  const shortname = String(control.shortname || "").trim().toLowerCase();
  return label === "gain" || label === "on" || label === "off" || shortname.endsWith("_gain");
}

function buildGrooveToneCommands(store) {
  const commands = [];

  const mixerTargets = [
    ["/v:Mixer/Kick", -7.0],
    ["/v:Mixer/SubBass", -7.0],
    ["/v:Mixer/CatSub", -11.5],
    ["/v:Mixer/HatClosed", -11.0],
    ["/v:Mixer/HatOpen", -13.0],
    ["/v:Mixer/Bubble", -13.0],
    ["/v:Mixer/Cricket", -10.0],
    ["/v:Mixer/Bird", -13.0],
  ];
  for (const [fragment, value] of mixerTargets) {
    pushControlValue(commands, store, findControlByAddress(store, "Mixer", fragment), value);
  }

  const masterTargets = [
    ["/v:Master/Headroom", -12.0],
    ["/v:Master/Drive", 1.05],
    ["/v:Master/Output", 0.90],
    ["/v:Master/AudibleFilter", 1],
  ];
  for (const [fragment, value] of masterTargets) {
    pushControlValue(commands, store, findControlByAddress(store, "Master", fragment), value);
  }

  const subTargets = [
    ["/v:SubBass/v:SYNTH/gain", 0.56],
    ["/v:SubBass/v:SYNTH/drive", 1.85],
    ["/v:SubBass/v:SYNTH/LP", 220.0],
    ["/v:SubBass/v:SYNTH/HP", 26.0],
    ["/v:SubBass/v:SYNTH/decayMs", 520.0],
    ["/v:SubBass/v:SYNTH/punch", 0.34],
  ];
  for (const [fragment, value] of subTargets) {
    pushControlValue(commands, store, findControlByAddress(store, "Instruments", fragment), value);
  }

  const catTargets = [
    ["/v:CatSub/v:SYNTH/gain", 0.58],
    ["/v:CatSub/v:SYNTH/drive", 1.95],
    ["/v:CatSub/v:SYNTH/LP", 165.0],
    ["/v:CatSub/v:SYNTH/HP", 20.0],
    ["/v:CatSub/v:SYNTH/bounceAmt", 0.22],
    ["/v:CatSub/v:SYNTH/growlAmt", 0.24],
    ["/v:CatSub/v:SYNTH/flutterAmt", 0.07],
  ];
  for (const [fragment, value] of catTargets) {
    pushControlValue(commands, store, findControlByAddress(store, "Instruments", fragment), value);
  }

  return commands;
}

export async function initTransport({ container, floatingContainer, store, api, onError }) {
  if (!container) return;

  const transportControlsHtml = `
    <div class="transport-grid transport-grid-float">
      <button id="play-btn" class="play-btn">PLAY</button>
      <div class="bpm-wrap">
        <div class="bpm-head">
          <span>BPM</span>
          <span id="bpm-value" class="bpm-value">0</span>
        </div>
        <input id="bpm-slider" class="range-input" type="range" min="20" max="260" step="1" />
      </div>
      <div id="step-leds" class="step-leds"></div>
    </div>
  `;
  if (floatingContainer) {
    floatingContainer.innerHTML = transportControlsHtml;
  } else {
    container.innerHTML = transportControlsHtml;
  }

  const genrePanelHtml = `
    <div class="transport-stack">
      <section class="transport-genre-panel">
        <div id="transport-genre-header" class="preset-header">Genero > Estado</div>
        <div id="transport-genre-row" class="preset-row"></div>
        <div id="transport-stage-row" class="preset-row"></div>
        <div class="preset-row preset-row-tools">
          <button id="genre-add-btn" class="preset-chip preset-chip-tool" type="button">+ Genero</button>
          <button id="genre-rename-btn" class="preset-chip preset-chip-tool" type="button">Renombrar Genero</button>
          <button id="genre-delete-btn" class="preset-chip preset-chip-tool preset-chip-danger" type="button">Eliminar Genero</button>
          <button id="stage-add-btn" class="preset-chip preset-chip-tool" type="button">+ Estado</button>
          <button id="stage-rename-btn" class="preset-chip preset-chip-tool" type="button">Renombrar Estado</button>
          <button id="stage-delete-btn" class="preset-chip preset-chip-tool preset-chip-danger" type="button">Eliminar Estado</button>
          <button id="stage-save-btn" class="preset-chip preset-chip-tool" type="button">Guardar Estado Actual</button>
        </div>
        <div id="transport-genre-note" class="preset-note"></div>
      </section>
    </div>
  `;
  container.innerHTML = genrePanelHtml;

  const controlsRoot = floatingContainer || container;
  const playBtn = controlsRoot.querySelector("#play-btn");
  const bpmSlider = controlsRoot.querySelector("#bpm-slider");
  const bpmValue = controlsRoot.querySelector("#bpm-value");
  const ledsWrap = controlsRoot.querySelector("#step-leds");
  const genreHeader = container.querySelector("#transport-genre-header");
  const genreRow = container.querySelector("#transport-genre-row");
  const stageRow = container.querySelector("#transport-stage-row");
  const noteNode = container.querySelector("#transport-genre-note");

  const genreAddBtn = container.querySelector("#genre-add-btn");
  const genreRenameBtn = container.querySelector("#genre-rename-btn");
  const genreDeleteBtn = container.querySelector("#genre-delete-btn");
  const stageAddBtn = container.querySelector("#stage-add-btn");
  const stageRenameBtn = container.querySelector("#stage-rename-btn");
  const stageDeleteBtn = container.querySelector("#stage-delete-btn");
  const stageSaveBtn = container.querySelector("#stage-save-btn");

  if (!playBtn || !bpmSlider || !bpmValue || !ledsWrap) return;

  playBtn.dataset.midiControlId = "transport.play";
  playBtn.classList.add("midi-bindable");
  bpmSlider.dataset.midiControlId = "transport.bpm";
  bpmSlider.classList.add("midi-bindable");

  const leds = Array.from({ length: 16 }, (_, i) => {
    const led = document.createElement("span");
    led.className = "step-led";
    led.dataset.step = String(i);
    ledsWrap.appendChild(led);
    return led;
  });

  let genrePresets = [];
  try {
    genrePresets = await loadGenrePresets();
  } catch (err) {
    onError(err);
  }
  if (!Array.isArray(genrePresets) || !genrePresets.length) {
    genrePresets = cloneValue(GENRE_PRESETS);
    try {
      genrePresets = await saveGenrePresets(genrePresets);
    } catch (err) {
      onError(err);
    }
  }

  let lastPlay = null;
  let lastBpm = null;
  let lastStep = -1;
  let selectedGenre = genrePresets[0]?.name || "";
  let selectedStage = stageNamesForGenre(genrePresets[0])[0] || STAGE_ORDER[0] || "Inicio";
  let noteTimer = null;

  const genreButtons = new Map();
  const stageButtons = new Map();

  const setChipActive = (button, active) => {
    if (!button) return;
    button.classList.toggle("is-active", Boolean(active));
    button.setAttribute("aria-pressed", active ? "true" : "false");
  };

  const setNote = (text, tone = "info") => {
    if (!noteNode) return;
    noteNode.textContent = text || "";
    noteNode.classList.remove("is-ok", "is-warn");
    if (tone === "ok") noteNode.classList.add("is-ok");
    if (tone === "warn") noteNode.classList.add("is-warn");
    if (noteTimer) clearTimeout(noteTimer);
    if (text) {
      noteTimer = setTimeout(() => {
        noteNode.textContent = "";
        noteNode.classList.remove("is-ok", "is-warn");
      }, 2400);
    }
  };

  const persistGenrePresets = async () => {
    genrePresets = await saveGenrePresets(genrePresets);
  };

  const currentGenre = () => findGenre(genrePresets, selectedGenre);

  const ensureSelection = () => {
    if (!genrePresets.length) {
      const firstStage = STAGE_ORDER[0] || "Inicio";
      genrePresets = [
        {
          name: "Nuevo Genero",
          stages: { [firstStage]: captureCurrentStage(store) },
        },
      ];
    }

    let genre = currentGenre();
    if (!genre) {
      selectedGenre = genrePresets[0]?.name || "";
      genre = currentGenre();
    }
    if (!genre) return;

    const stageNames = stageNamesForGenre(genre);
    if (!stageNames.includes(selectedStage)) {
      selectedStage = stageNames[0] || STAGE_ORDER[0] || "Inicio";
    }
  };

  const renderPlay = () => {
    const play = Boolean(store.getValue("transport.play", false));
    const writable = store.isWritable("transport.play");
    playBtn.disabled = false;
    playBtn.classList.toggle("is-disabled", !writable);
    if (play === lastPlay) return;
    lastPlay = play;
    playBtn.classList.toggle("active", play);
    playBtn.textContent = play ? "STOP" : "PLAY";
  };

  const renderBpm = () => {
    const bpm = Number(store.getValue("transport.bpm", 138));
    const writable = store.isWritable("transport.bpm");
    bpmSlider.disabled = false;
    bpmSlider.classList.toggle("is-disabled", !writable);
    if (Number.isFinite(lastBpm) && Number.isFinite(bpm) && Math.abs(bpm - lastBpm) < 1e-6) {
      return;
    }

    lastBpm = bpm;
    if (document.activeElement !== bpmSlider) {
      bpmSlider.value = String(Math.round(bpm));
    }
    bpmValue.textContent = Number.isFinite(bpm) ? bpm.toFixed(1) : "0.0";
  };

  const renderStep = () => {
    const step = Math.max(0, Math.min(15, Math.floor(Number(store.getStepIdx()))));
    if (step === lastStep) return;

    if (lastStep >= 0) {
      leds[lastStep].classList.remove("active");
    }
    leds[step].classList.add("active");
    lastStep = step;
  };

  const updateGenreUi = () => {
    genreHeader.textContent = `Genero: ${selectedGenre} > Estado: ${selectedStage}`;
    genreRow.querySelectorAll(".preset-chip").forEach((button) => setChipActive(button, false));
    stageRow.querySelectorAll(".preset-chip").forEach((button) => setChipActive(button, false));

    for (const [name, button] of genreButtons.entries()) {
      setChipActive(button, name === selectedGenre);
    }
    for (const [name, button] of stageButtons.entries()) {
      setChipActive(button, name === selectedStage);
    }
  };

  const applyPreset = async (genreName, stageName, options = {}) => {
    const includeToneCommands = options?.includeToneCommands === true;
    const preserveGainOnOff = options?.preserveGainOnOff !== false;
    const genre = findGenre(genrePresets, genreName);
    if (!genre) return;
    const stage = genre.stages?.[stageName];
    if (!stage) return;

    const tracks = store.getSequencerTracks();

    const stageWithFallback = { ...stage };
    if (!Object.prototype.hasOwnProperty.call(stageWithFallback, "SubBass") && stageWithFallback.Kick) {
      stageWithFallback.SubBass = stageWithFallback.Kick;
    }
    if (!Object.prototype.hasOwnProperty.call(stageWithFallback, "CatSub")) {
      if (stageWithFallback.SubBass) {
        stageWithFallback.CatSub = stageWithFallback.SubBass;
      } else if (stageWithFallback.Kick) {
        stageWithFallback.CatSub = stageWithFallback.Kick;
      }
    }

    const commands = [];
    for (const track of tracks) {
      if (!track || !track.name) continue;
      const pattern = stageWithFallback[track.name] || "---- ---- ---- ----";
      const steps = expandPattern(pattern);
      let activeSteps = 0;

      for (let i = 0; i < 16; i += 1) {
        const hit = Boolean(steps[i]);
        if (hit) activeSteps += 1;

        const gateId = track.gateIds?.[i];
        if (gateId && store.isWritable(gateId)) {
          commands.push({ id: gateId, value: hit ? 1 : 0 });
        }

        const groove = grooveStepValues(track.name, i, hit);
        const velValue = clamp(groove.vel, 0.0, 1.0);
        const accValue = clamp(groove.acc, 0.0, 1.0);
        const cvValue = clamp(groove.cv, -1.0, 1.0);

        const velId = track.velIds?.[i];
        if (velId && store.isWritable(velId)) {
          commands.push({ id: velId, value: velValue });
        }

        const accId = track.accIds?.[i];
        if (accId && store.isWritable(accId)) {
          commands.push({ id: accId, value: accValue });
        }

        const cvId = track.cvIds?.[i];
        if (cvId && store.isWritable(cvId)) {
          commands.push({ id: cvId, value: cvValue });
        }
      }

      if (!preserveGainOnOff && track.enableId && store.isWritable(track.enableId)) {
        commands.push({ id: track.enableId, value: activeSteps > 0 ? 1 : 0 });
      }
    }

    if (includeToneCommands) {
      commands.push(...buildGrooveToneCommands(store));
    }

    const filteredCommands = preserveGainOnOff
      ? commands.filter((command) => !isGainOrOnOffControl(store, command?.id))
      : commands;

    const deduped = new Map();
    for (const command of filteredCommands) {
      if (!command || typeof command.id !== "string") continue;
      deduped.set(command.id, command.value);
    }
    const finalCommands = Array.from(deduped.entries()).map(([id, value]) => ({ id, value }));

    if (!finalCommands.length) return;
    try {
      await api.batchSet(finalCommands);
      setNote(`Aplicado ${genreName} / ${stageName} (groove)`, "ok");
    } catch (err) {
      onError(err);
    }
  };

  const applyPresetPreservingMixer = async (genreName, stageName, options = {}) => {
    const includeToneCommands = options?.includeToneCommands === true;
    if (!includeToneCommands) {
      await applyPreset(genreName, stageName, { ...options, includeToneCommands: false });
      return;
    }

    const mixerSnapshot = captureMixerLevels(store);
    await applyPreset(genreName, stageName, { ...options, includeToneCommands: true });
    if (!mixerSnapshot.length) return;
    try {
      await api.batchSet(mixerSnapshot);
    } catch (err) {
      onError(err);
    }
  };

  const buildStageControls = () => {
    stageButtons.clear();
    stageRow.replaceChildren();

    const genre = currentGenre();
    const stageNames = stageNamesForGenre(genre);

    for (const stage of stageNames) {
      const button = document.createElement("button");
      button.type = "button";
      button.className = "preset-chip preset-chip-stage";
      button.textContent = stage;
      button.dataset.stageName = stage;
      // Stage mapping is genre-agnostic on purpose, so one MIDI mapping works
      // across genres for common stage names (Inicio, Desarrollo, etc).
      button.dataset.midiControlId = `ui.stage.${encodeActionToken(stage)}`;
      button.classList.add("midi-bindable");
      button.setAttribute("aria-pressed", "false");
      button.addEventListener("click", async () => {
        selectedStage = stage;
        updateGenreUi();
        await applyPresetPreservingMixer(selectedGenre, selectedStage, {
          includeToneCommands: false,
          preserveGainOnOff: true,
        });
      });
      stageButtons.set(stage, button);
      stageRow.appendChild(button);
    }
  };

  const buildGenreControls = () => {
    ensureSelection();

    genreButtons.clear();
    genreRow.replaceChildren();

    for (let i = 0; i < genrePresets.length; i += 1) {
      const genre = genrePresets[i];
      const button = document.createElement("button");
      button.type = "button";
      button.className = "preset-chip";
      button.textContent = genre.name;
      button.dataset.genreName = genre.name;
      button.dataset.genreEncoded = encodeActionToken(genre.name);
      // Stable per-row mapping: survives genre renames and keeps a single MIDI map model.
      button.dataset.midiControlId = `ui.genre.slot.${i}`;
      button.classList.add("midi-bindable");
      button.setAttribute("aria-pressed", "false");
      button.addEventListener("click", async () => {
        selectedGenre = genre.name;
        const names = stageNamesForGenre(genre);
        if (!names.includes(selectedStage)) {
          selectedStage = names[0] || STAGE_ORDER[0] || "Inicio";
        }
        buildStageControls();
        updateGenreUi();
        await applyPresetPreservingMixer(selectedGenre, selectedStage, {
          includeToneCommands: false,
          preserveGainOnOff: true,
        });
      });
      genreButtons.set(genre.name, button);
      genreRow.appendChild(button);
    }

    buildStageControls();
    updateGenreUi();
  };

  const promptName = (title, initialValue = "") => {
    const raw = window.prompt(title, initialValue);
    if (typeof raw !== "string") return "";
    return raw.trim();
  };

  const hasGenreNameConflict = (name, ignoreName = "") => {
    const key = byNameCaseInsensitive(name);
    const ignoreKey = byNameCaseInsensitive(ignoreName);
    return genrePresets.some((row) => {
      const rowKey = byNameCaseInsensitive(row.name);
      return rowKey === key && rowKey !== ignoreKey;
    });
  };

  genreAddBtn.addEventListener("click", async () => {
    const existing = genrePresets.map((row) => row.name);
    const suggested = suggestUniqueName(existing, "Nuevo Genero");
    const name = promptName("Nombre del nuevo genero", suggested);
    if (!name) return;
    if (hasGenreNameConflict(name)) {
      setNote("Ese genero ya existe", "warn");
      return;
    }

    const stageName = selectedStage || STAGE_ORDER[0] || "Inicio";
    genrePresets.push({ name, stages: { [stageName]: captureCurrentStage(store) } });
    selectedGenre = name;
    selectedStage = stageName;
    try {
      await persistGenrePresets();
      buildGenreControls();
      setNote(`Genero creado: ${name}`, "ok");
    } catch (err) {
      onError(err);
      setNote("No se pudo guardar el genero en el PC", "warn");
    }
  });

  genreRenameBtn.addEventListener("click", async () => {
    const genre = currentGenre();
    if (!genre) return;
    const nextName = promptName("Nuevo nombre del genero", genre.name);
    if (!nextName || nextName === genre.name) return;
    if (hasGenreNameConflict(nextName, genre.name)) {
      setNote("Ya existe un genero con ese nombre", "warn");
      return;
    }

    genre.name = nextName;
    selectedGenre = nextName;
    try {
      await persistGenrePresets();
      buildGenreControls();
      setNote(`Genero renombrado a ${nextName}`, "ok");
    } catch (err) {
      onError(err);
      setNote("No se pudo guardar el renombre en el PC", "warn");
    }
  });

  genreDeleteBtn.addEventListener("click", async () => {
    const genre = currentGenre();
    if (!genre) return;
    const ok = window.confirm(`Eliminar genero \"${genre.name}\"?`);
    if (!ok) return;

    genrePresets = genrePresets.filter((row) => row.name !== genre.name);
    ensureSelection();
    try {
      await persistGenrePresets();
      buildGenreControls();
      setNote(`Genero eliminado: ${genre.name}`, "ok");
    } catch (err) {
      onError(err);
      setNote("No se pudo guardar la eliminacion en el PC", "warn");
    }
  });

  stageAddBtn.addEventListener("click", async () => {
    const genre = currentGenre();
    if (!genre) return;

    const existingStages = stageNamesForGenre(genre);
    const suggested = suggestUniqueName(existingStages, "Estado");
    const stageName = promptName("Nombre del nuevo estado", suggested);
    if (!stageName) return;

    const stageKey = byNameCaseInsensitive(stageName);
    if (existingStages.some((name) => byNameCaseInsensitive(name) === stageKey)) {
      setNote("Ese estado ya existe", "warn");
      return;
    }

    genre.stages[stageName] = captureCurrentStage(store);
    selectedStage = stageName;
    try {
      await persistGenrePresets();
      buildGenreControls();
      setNote(`Estado creado: ${stageName}`, "ok");
    } catch (err) {
      onError(err);
      setNote("No se pudo guardar el estado en el PC", "warn");
    }
  });

  stageRenameBtn.addEventListener("click", async () => {
    const genre = currentGenre();
    if (!genre) return;
    if (!genre.stages?.[selectedStage]) return;

    const nextName = promptName("Nuevo nombre del estado", selectedStage);
    if (!nextName || nextName === selectedStage) return;

    const existingStages = stageNamesForGenre(genre);
    const nextKey = byNameCaseInsensitive(nextName);
    if (existingStages.some((name) => byNameCaseInsensitive(name) === nextKey && name !== selectedStage)) {
      setNote("Ya existe un estado con ese nombre", "warn");
      return;
    }

    const snapshot = genre.stages[selectedStage];
    delete genre.stages[selectedStage];
    genre.stages[nextName] = snapshot;
    selectedStage = nextName;
    try {
      await persistGenrePresets();
      buildGenreControls();
      setNote(`Estado renombrado a ${nextName}`, "ok");
    } catch (err) {
      onError(err);
      setNote("No se pudo guardar el renombre del estado en el PC", "warn");
    }
  });

  stageDeleteBtn.addEventListener("click", async () => {
    const genre = currentGenre();
    if (!genre) return;
    const names = stageNamesForGenre(genre);
    if (!names.includes(selectedStage)) return;

    if (names.length <= 1) {
      setNote("Un genero debe tener al menos un estado", "warn");
      return;
    }

    const ok = window.confirm(`Eliminar estado \"${selectedStage}\"?`);
    if (!ok) return;

    delete genre.stages[selectedStage];
    selectedStage = stageNamesForGenre(genre)[0] || STAGE_ORDER[0] || "Inicio";
    try {
      await persistGenrePresets();
      buildGenreControls();
      setNote("Estado eliminado", "ok");
    } catch (err) {
      onError(err);
      setNote("No se pudo guardar la eliminacion del estado en el PC", "warn");
    }
  });

  stageSaveBtn.addEventListener("click", async () => {
    const genre = currentGenre();
    if (!genre) return;

    if (!selectedStage) {
      selectedStage = STAGE_ORDER[0] || "Inicio";
    }

    genre.stages[selectedStage] = captureCurrentStage(store);
    try {
      await persistGenrePresets();
      buildGenreControls();
      setNote(`Estado guardado: ${selectedStage}`, "ok");
    } catch (err) {
      onError(err);
      setNote("No se pudo guardar el estado en el PC", "warn");
    }
  });

  playBtn.addEventListener("click", async () => {
    try {
      const current = Boolean(store.getValue("transport.play", false));
      const next = !current;
      await api.setValue("transport.play", next ? 1 : 0);
    } catch (err) {
      onError(err);
    }
  });

  let bpmTimer = null;
  bpmSlider.addEventListener("input", () => {
    const value = Number(bpmSlider.value);
    bpmValue.textContent = Number.isFinite(value) ? value.toFixed(1) : "0.0";

    if (bpmTimer) clearTimeout(bpmTimer);
    bpmTimer = setTimeout(async () => {
      try {
        await api.setValue("transport.bpm", value);
      } catch (err) {
        onError(err);
      }
    }, 70);
  });

  store.subscribe((change) => {
    const changedVirtualIds = Array.isArray(change?.changedVirtualIds) ? change.changedVirtualIds : [];
    const changedStateIds = Array.isArray(change?.changedStateIds) ? change.changedStateIds : [];
    const syncChanged = Boolean(change?.syncChanged);

    if (
      !change ||
      syncChanged ||
      changedVirtualIds.includes("transport.play") ||
      changedVirtualIds.includes("transport.bpm") ||
      changedStateIds.length > 0
    ) {
      renderPlay();
      renderBpm();
      renderStep();
      return;
    }

    if (changedVirtualIds.includes("transport.step_idx")) {
      renderStep();
    }
  });

  renderPlay();
  renderBpm();
  renderStep();
  buildGenreControls();
}
