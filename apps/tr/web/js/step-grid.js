export function initStepGrid({ container, store, api, drawer, onError }) {
  if (!container) return;
  const stepDrawer =
    drawer && typeof drawer.setSelection === "function" ? drawer : { setSelection: () => {} };
  const LEVEL_PANEL_COLLAPSE_KEY = "bazz.tr.levels.collapsed.v1";

  const VOWEL_KEYS = [
    { name: "A", key: "a", value: 0.17 },
    { name: "E", key: "e", value: 0.63 },
    { name: "I", key: "i", value: 1.52 },
    { name: "O", key: "o", value: 3.42 },
    { name: "U", key: "u", value: 3.93 },
  ];

  let selected = { trackName: null, step: 0 };
  let layoutKey = "";
  let lastStepIdx = -1;

  const refsByTrack = new Map();
  const enableIdToTrack = new Map();
  const gateIdToCell = new Map();
  const velIdToCell = new Map();
  const levelRefsByTrack = new Map();
  const levelIdToTrack = new Map();
  const levelFallbackIdToTrack = new Map();
  const levelDraggingTracks = new Set();
  let vocalRef = null;

  const onVocalKeyboard = async (event) => {
    if (event.repeat) return;
    if (!vocalRef || !vocalRef.id) return;

    const target = event.target;
    const tag = String(target?.tagName || "").toUpperCase();
    if (tag === "INPUT" || tag === "TEXTAREA" || tag === "SELECT" || target?.isContentEditable) {
      return;
    }

    const key = String(event.key || "").toLowerCase();
    const vowel = VOWEL_KEYS.find((item) => item.key === key);
    if (!vowel) return;
    if (!store.isWritable(vocalRef.id)) return;

    event.preventDefault();
    try {
      await api.setValue(vocalRef.id, vowel.value);
    } catch (err) {
      onError(err);
    }
  };
  window.addEventListener("keydown", onVocalKeyboard);

  const isSelected = (trackName, step) => selected.trackName === trackName && selected.step === step;

  const tracksSignature = (tracks) =>
    tracks
      .map((t) =>
        [t.name, t.enableId || "", ...t.gateIds, ...t.velIds, ...t.accIds, ...t.cvIds].join("|")
      )
      .join("||");

  const setButtonSelected = (trackName, step, on) => {
    const ref = refsByTrack.get(trackName);
    if (!ref) return;
    const btn = ref.stepBtns[step];
    if (!btn) return;
    btn.classList.toggle("selected", on);
  };

  const setSelected = (track, step) => {
    const prev = selected;
    selected = { trackName: track.name, step };

    if (prev.trackName !== null) {
      setButtonSelected(prev.trackName, prev.step, false);
    }
    setButtonSelected(selected.trackName, selected.step, true);

    stepDrawer.setSelection(track, step);
  };

  const updateTrackGateState = (ref) => {
    const trackOn = ref.track.enableId ? Boolean(store.getValue(ref.track.enableId, true)) : false;
    const writable = ref.track.enableId ? store.isWritable(ref.track.enableId) : false;
    if (ref.gateBtn) {
      ref.gateBtn.disabled = !writable;
      ref.gateBtn.textContent = writable ? (trackOn ? "Gate ON" : "Gate OFF") : "UNMAPPED";
      ref.gateBtn.classList.toggle("on", writable && trackOn);
    }
  };

  const updateGateStep = (trackName, step) => {
    const ref = refsByTrack.get(trackName);
    if (!ref) return;

    const btn = ref.stepBtns[step];
    const gateId = ref.track.gateIds[step];
    if (!btn) return;

    const writable = gateId ? store.isWritable(gateId) : false;
    if (gateId && writable) {
      btn.disabled = false;
      btn.classList.toggle("on", Boolean(store.getValue(gateId, false)));
    } else {
      btn.disabled = true;
      btn.classList.remove("on");
    }
    btn.classList.toggle("is-disabled", !writable);

    btn.classList.toggle("selected", isSelected(trackName, step));
  };

  const updateVelocityStep = (trackName, step) => {
    const ref = refsByTrack.get(trackName);
    if (!ref) return;

    const slider = ref.velSliders[step];
    const velId = ref.track.velIds[step];
    if (!slider) return;

    const writable = velId ? store.isWritable(velId) : false;
    if (velId && writable) {
      slider.disabled = false;
      const control = store.getControl(velId);
      const target = String(Number(store.getValue(velId, control?.init ?? 1)));
      if (document.activeElement !== slider && slider.value !== target) {
        slider.value = target;
      }
    } else {
      slider.disabled = true;
    }
    slider.classList.toggle("is-disabled", !writable);
  };

  const updatePlayingStep = () => {
    const stepIdx = Math.max(0, Math.min(15, Math.floor(Number(store.getStepIdx()))));
    if (stepIdx === lastStepIdx) return;

    if (lastStepIdx >= 0) {
      for (const ref of refsByTrack.values()) {
        const prev = ref.stepBtns[lastStepIdx];
        if (prev) prev.classList.remove("playing");
      }
    }

    for (const ref of refsByTrack.values()) {
      const next = ref.stepBtns[stepIdx];
      if (next) next.classList.add("playing");
    }

    lastStepIdx = stepIdx;
  };

  const refreshAllTrackControls = (tracks) => {
    for (const track of tracks) {
      const ref = refsByTrack.get(track.name);
      if (!ref) continue;
      updateTrackGateState(ref);
      for (let step = 0; step < 16; step += 1) {
        updateGateStep(track.name, step);
        updateVelocityStep(track.name, step);
      }
    }
  };

  const resolveLevelControl = (trackName) => {
    const byId = store.getControl(trackName);
    if (byId && byId.module === "Mixer" && byId.rw) {
      return byId;
    }
    const mixerControls = store.getControlsByModule("Mixer");
    return (
      mixerControls.find((c) => c.rw && c.track === trackName) ||
      mixerControls.find((c) => c.rw && String(c.address_json || "").includes(`/v:Mixer/${trackName}`)) ||
      null
    );
  };

  const resolveInstrumentGainFallback = (trackName) => {
    if (!trackName) return null;
    const instruments = store.getControlsByModule("Instruments");
    return (
      instruments.find((c) => {
        if (!c?.rw || c.track !== trackName) return false;
        const addr = String(c.address_json || "");
        return /\/(?:v:)?SYNTH\/(?:gain|level)$/i.test(addr) || /\/Synth\/(?:gain|level)$/i.test(addr);
      }) || null
    );
  };

  const updateLevelControl = (trackName) => {
    const ref = levelRefsByTrack.get(trackName);
    if (!ref) return;

    const mixerWritable = store.isWritable(ref.id);
    const fallbackWritable = Boolean(ref.fallbackGainId && store.isWritable(ref.fallbackGainId));
    const writable = mixerWritable || fallbackWritable;
    let value = Number(store.getValue(ref.id, ref.control.init ?? 0));

    if (!mixerWritable && fallbackWritable) {
      const gain = Number(store.getValue(ref.fallbackGainId, ref.fallbackGainInit ?? 0.0));
      if (gain <= 0.0) {
        value = Number(ref.control.min ?? -60.0);
      } else {
        value = 20.0 * Math.log10(gain);
      }
      const min = Number(ref.control.min ?? -60.0);
      const max = Number(ref.control.max ?? 12.0);
      value = Math.max(min, Math.min(max, value));
    }

    const isDragging = levelDraggingTracks.has(trackName);
    ref.input.disabled = !writable;
    ref.input.classList.toggle("is-disabled", !writable);
    if (!isDragging) {
      ref.value.textContent = writable ? value.toFixed(1) : "UNMAPPED";
    }

    if (isDragging) return;

    if (document.activeElement !== ref.input) {
      const target = String(value);
      if (ref.input.value !== target) {
        ref.input.value = target;
      }
    }
  };

  const resolveVocalVowelControl = () => {
    const instruments = store.getControlsByModule("Instruments");
    const byInstruments = instruments.find((control) => {
      if (!control?.rw) return false;
      const text = `${control.id || ""} ${control.address_json || ""} ${control.label || ""} ${
        control.shortname || ""
      }`;
      const isVocal = control.track === "Vocal" || text.includes("/Vocal/");
      return isVocal && /Vowel/i.test(text);
    });
    if (byInstruments) return byInstruments;

    const vocalTrack = store.getInstrumentTracks().find((row) => row.track === "Vocal");
    if (!vocalTrack) return null;
    return (
      vocalTrack.controls.find((control) => /Vowel/i.test(`${control.id || ""} ${control.address_json || ""}`)) ||
      null
    );
  };

  const nearestVowelIndex = (value) => {
    let best = -1;
    let bestDist = Infinity;
    for (let i = 0; i < VOWEL_KEYS.length; i += 1) {
      const dist = Math.abs(value - VOWEL_KEYS[i].value);
      if (dist < bestDist) {
        best = i;
        bestDist = dist;
      }
    }
    return bestDist <= 0.25 ? best : -1;
  };

  const updateVocalPanel = () => {
    if (!vocalRef) return;

    const writable = Boolean(vocalRef.id && store.isWritable(vocalRef.id));
    const current = Number(store.getValue(vocalRef.id, vocalRef.control?.init ?? VOWEL_KEYS[0].value));
    const activeIdx = Number.isFinite(current) ? nearestVowelIndex(current) : -1;

    if (vocalRef.valueNode) {
      vocalRef.valueNode.textContent = Number.isFinite(current) ? current.toFixed(3) : "---";
    }

    for (let i = 0; i < vocalRef.buttons.length; i += 1) {
      const btn = vocalRef.buttons[i];
      if (!btn) continue;
      btn.disabled = !writable;
      btn.classList.toggle("is-disabled", !writable);
      btn.classList.toggle("is-active", i === activeIdx);
    }
  };

  const buildLayout = (tracks) => {
    refsByTrack.clear();
    enableIdToTrack.clear();
    gateIdToCell.clear();
    velIdToCell.clear();
    levelRefsByTrack.clear();
    levelIdToTrack.clear();
    levelFallbackIdToTrack.clear();
    levelDraggingTracks.clear();

    const board = document.createElement("div");
    board.className = "pattern-board";

    const levelPanel = document.createElement("section");
    levelPanel.className = "level-panel level-panel-floating";
    const levelHeader = document.createElement("div");
    levelHeader.className = "level-header-row";
    const levelTitle = document.createElement("div");
    levelTitle.className = "level-header";
    levelTitle.textContent = "Instrument Levels";
    const levelToggle = document.createElement("button");
    levelToggle.type = "button";
    levelToggle.className = "level-toggle-btn";
    levelHeader.append(levelTitle, levelToggle);
    levelPanel.appendChild(levelHeader);

    const levelGrid = document.createElement("div");
    levelGrid.className = "level-grid";

    for (const track of tracks) {
      const control = resolveLevelControl(track.name);
      if (!control) continue;
      const fallbackGain = resolveInstrumentGainFallback(track.name);

      const item = document.createElement("div");
      item.className = "level-item";

      const name = document.createElement("div");
      name.className = "level-name";
      name.textContent = track.name;

      const input = document.createElement("input");
      input.type = "range";
      input.className = "level-slider";
      input.setAttribute("aria-label", `${track.name} level`);
      input.dataset.midiControlId = control.id;
      input.classList.add("midi-bindable");
      input.min = String(control.min ?? 0);
      input.max = String(control.max ?? 1);
      input.step = String(control.step && control.step > 0 ? control.step : 0.001);

      const value = document.createElement("div");
      value.className = "level-value";

      let timer = null;
      let pendingLevelValue = Number(control.init ?? 0);
      const canWriteLevel = () =>
        store.isWritable(control.id) || Boolean(fallbackGain && store.isWritable(fallbackGain.id));
      const clearDragging = () => {
        levelDraggingTracks.delete(track.name);
      };
      const sendLevelValue = async (value) => {
        let sentMixer = false;
        if (store.isWritable(control.id)) {
          try {
            await api.setValue(control.id, value);
            sentMixer = true;
          } catch (err) {
            onError(err);
          }
        }

        if (!sentMixer && fallbackGain && store.isWritable(fallbackGain.id)) {
          const db = Number(value);
          const fallbackMin = Number(fallbackGain.min ?? 0.0);
          const fallbackMax = Number(fallbackGain.max ?? 1.0);
          const linRaw = db <= -60 ? 0.0 : Math.pow(10.0, db / 20.0);
          const lin = Math.max(fallbackMin, Math.min(fallbackMax, linRaw));
          try {
            await api.setValue(fallbackGain.id, lin);
          } catch (err) {
            onError(err);
          }
        }
      };

      input.addEventListener("pointerdown", () => {
        levelDraggingTracks.add(track.name);
      });
      input.addEventListener("pointerup", clearDragging);
      input.addEventListener("pointercancel", clearDragging);
      input.addEventListener("blur", clearDragging);

      input.addEventListener("input", () => {
        if (!canWriteLevel()) return;
        pendingLevelValue = Number(input.value);
        value.textContent = pendingLevelValue.toFixed(1);
        if (timer) clearTimeout(timer);
        timer = setTimeout(async () => {
          timer = null;
          await sendLevelValue(pendingLevelValue);
        }, 40);
      });
      input.addEventListener("change", async () => {
        pendingLevelValue = Number(input.value);
        value.textContent = pendingLevelValue.toFixed(1);
        if (timer) {
          clearTimeout(timer);
          timer = null;
        }
        await sendLevelValue(pendingLevelValue);
      });

      item.append(name, input, value);
      levelGrid.appendChild(item);

      levelRefsByTrack.set(track.name, {
        id: control.id,
        control,
        input,
        value,
        fallbackGainId: fallbackGain?.id || "",
        fallbackGainInit: Number(fallbackGain?.init ?? 0.0),
        fallbackGainMin: Number(fallbackGain?.min ?? 0.0),
        fallbackGainMax: Number(fallbackGain?.max ?? 1.0),
      });
      levelIdToTrack.set(control.id, track.name);
      if (fallbackGain?.id) {
        levelFallbackIdToTrack.set(fallbackGain.id, track.name);
      }
      updateLevelControl(track.name);
    }

    levelPanel.appendChild(levelGrid);

    const setLevelsCollapsed = (collapsed) => {
      levelPanel.classList.toggle("is-collapsed", collapsed);
      levelToggle.textContent = collapsed ? "Mostrar" : "Ocultar";
      levelToggle.setAttribute("aria-expanded", collapsed ? "false" : "true");
      try {
        localStorage.setItem(LEVEL_PANEL_COLLAPSE_KEY, collapsed ? "1" : "0");
      } catch (_err) {
        // Ignore storage errors.
      }
    };
    levelToggle.addEventListener("click", () => {
      const nextCollapsed = !levelPanel.classList.contains("is-collapsed");
      setLevelsCollapsed(nextCollapsed);
    });
    let startCollapsed = false;
    try {
      startCollapsed = localStorage.getItem(LEVEL_PANEL_COLLAPSE_KEY) === "1";
    } catch (_err) {
      startCollapsed = false;
    }
    setLevelsCollapsed(startCollapsed);

    const wrap = document.createElement("div");
    wrap.className = "grid-wrap";

    for (const track of tracks) {
      const ref = {
        track,
        gateBtn: null,
        stepBtns: Array(16).fill(null),
        velSliders: Array(16).fill(null),
        velTimers: Array(16).fill(null),
      };

      const block = document.createElement("section");
      block.className = "track-block";

      const head = document.createElement("div");
      head.className = "track-head";

      const name = document.createElement("div");
      name.className = "track-name";
      name.textContent = track.name;

      const gateBtn = document.createElement("button");
      gateBtn.type = "button";
      gateBtn.className = "track-gate-btn";
      gateBtn.setAttribute("aria-label", `${track.name} gate`);
      gateBtn.textContent = "Gate OFF";
      if (track.enableId) {
        gateBtn.dataset.midiControlId = track.enableId;
        gateBtn.classList.add("midi-bindable");
      }
      if (track.enableId) {
        enableIdToTrack.set(track.enableId, track.name);
        gateBtn.addEventListener("click", async () => {
          if (!store.isWritable(track.enableId)) return;
          const next = !Boolean(store.getValue(track.enableId, true));
          try {
            await api.setValue(track.enableId, next ? 1 : 0);
          } catch (err) {
            onError(err);
          }
        });
      } else {
        gateBtn.disabled = true;
      }
      head.append(name, gateBtn);
      ref.gateBtn = gateBtn;

      const gateRow = document.createElement("div");
      gateRow.className = "step-row";

      for (let step = 0; step < 16; step += 1) {
        const gateId = track.gateIds[step];
        const btn = document.createElement("button");
        btn.className = "step-btn";
        btn.textContent = String(step + 1);
        ref.stepBtns[step] = btn;

        if (gateId) {
          btn.dataset.midiControlId = gateId;
          btn.classList.add("midi-bindable");
          gateIdToCell.set(gateId, { trackName: track.name, step });
          btn.addEventListener("click", async () => {
            if (!store.isWritable(gateId)) return;
            setSelected(track, step);
            const next = !Boolean(store.getValue(gateId, false));
            try {
              await api.setValue(gateId, next ? 1 : 0);
            } catch (err) {
              onError(err);
            }
          });
        } else {
          btn.disabled = true;
        }

        gateRow.appendChild(btn);
      }

      const velRow = document.createElement("div");
      velRow.className = "vel-row";

      for (let step = 0; step < 16; step += 1) {
        const velId = track.velIds[step];
        const slider = document.createElement("input");
        slider.type = "range";
        slider.className = "vel-slider";
        ref.velSliders[step] = slider;

        if (velId) {
          slider.dataset.midiControlId = velId;
          slider.classList.add("midi-bindable");
          velIdToCell.set(velId, { trackName: track.name, step });
          const control = store.getControl(velId);
          slider.min = String(control?.min ?? 0);
          slider.max = String(control?.max ?? 1);
          slider.step = String(control?.step && control.step > 0 ? control.step : 0.001);

          slider.addEventListener("input", () => {
            if (!store.isWritable(velId)) return;
            const value = Number(slider.value);
            const prev = ref.velTimers[step];
            if (prev) clearTimeout(prev);
            ref.velTimers[step] = setTimeout(async () => {
              try {
                await api.setValue(velId, value);
              } catch (err) {
                onError(err);
              }
            }, 40);
          });
        } else {
          slider.disabled = true;
        }

        velRow.appendChild(slider);
      }

      block.append(head, gateRow, velRow);
      wrap.appendChild(block);
      refsByTrack.set(track.name, ref);
    }

    const vocalPanel = document.createElement("section");
    vocalPanel.className = "vocal-panel";
    const vocalHeader = document.createElement("div");
    vocalHeader.className = "vocal-header";
    vocalHeader.textContent = "Vocal Keyboard (Vowel)";
    const vocalKeysRow = document.createElement("div");
    vocalKeysRow.className = "vocal-keys";
    const vocalValue = document.createElement("div");
    vocalValue.className = "vocal-value";
    vocalValue.textContent = "---";
    vocalPanel.append(vocalHeader, vocalKeysRow, vocalValue);

    const vowelControl = resolveVocalVowelControl();
    if (vowelControl) {
      const ref = {
        id: vowelControl.id,
        control: vowelControl,
        valueNode: vocalValue,
        buttons: [],
      };
      for (const key of VOWEL_KEYS) {
        const btn = document.createElement("button");
        btn.type = "button";
        btn.className = "vocal-key";
        btn.textContent = `${key.name} (${key.value.toFixed(3)})`;
        btn.setAttribute("aria-label", `Vocal ${key.name}`);
        btn.title = `Tecla ${key.name} (keyboard: ${key.key.toUpperCase()})`;
        btn.dataset.midiControlId = `vocal.key.${key.key}`;
        btn.classList.add("midi-bindable");
        btn.addEventListener("click", async () => {
          if (!store.isWritable(vowelControl.id)) return;
          try {
            await api.setValue(vowelControl.id, key.value);
          } catch (err) {
            onError(err);
          }
        });
        ref.buttons.push(btn);
        vocalKeysRow.appendChild(btn);
      }
      vocalRef = ref;
      updateVocalPanel();
    } else {
      vocalRef = null;
      const msg = document.createElement("div");
      msg.className = "vocal-unmapped";
      msg.textContent = "UNMAPPED: Vocal/Vowel";
      vocalKeysRow.appendChild(msg);
    }

    board.append(levelPanel, wrap, vocalPanel);
    container.replaceChildren(board);

    const hasSelectedTrack = tracks.some((t) => t.name === selected.trackName);
    if (!hasSelectedTrack && tracks.length) {
      selected = { trackName: null, step: 0 };
      setSelected(tracks[0], 0);
    } else if (hasSelectedTrack) {
      setButtonSelected(selected.trackName, selected.step, true);
      const currentTrack = tracks.find((t) => t.name === selected.trackName);
      if (currentTrack) {
        stepDrawer.setSelection(currentTrack, selected.step);
      }
    }

    refreshAllTrackControls(tracks);

    lastStepIdx = -1;
    updatePlayingStep();
  };

  const updateFromChanges = (change) => {
    const tracks = store.getSequencerTracks();
    const nextLayoutKey = tracksSignature(tracks);
    if (nextLayoutKey !== layoutKey) {
      layoutKey = nextLayoutKey;
      buildLayout(tracks);
      return;
    }

    if (!tracks.length) return;

    if (!tracks.some((t) => t.name === selected.trackName)) {
      selected = { trackName: null, step: 0 };
      setSelected(tracks[0], 0);
    }

    const source = typeof change?.source === "string" ? change.source : "";
    const syncChanged = Boolean(change?.syncChanged);
    const shouldRefreshAll =
      syncChanged ||
      source === "startup_reconcile" ||
      source === "ws_snapshot" ||
      source === "sse_state" ||
      source === "poll_state" ||
      source.startsWith("manual_resync");
    if (shouldRefreshAll) {
      refreshAllTrackControls(tracks);
      for (const trackName of levelRefsByTrack.keys()) {
        updateLevelControl(trackName);
      }
      updateVocalPanel();
      updatePlayingStep();
      return;
    }

    const changedStateIds = Array.isArray(change?.changedStateIds) ? change.changedStateIds : [];

    for (const id of changedStateIds) {
      const trackNameByEnable = enableIdToTrack.get(id);
      if (trackNameByEnable) {
        const ref = refsByTrack.get(trackNameByEnable);
        if (ref) updateTrackGateState(ref);
      }

      const gateCell = gateIdToCell.get(id);
      if (gateCell) {
        updateGateStep(gateCell.trackName, gateCell.step);
      }

      const velCell = velIdToCell.get(id);
      if (velCell) {
        updateVelocityStep(velCell.trackName, velCell.step);
      }

      const levelTrack = levelIdToTrack.get(id);
      if (levelTrack) {
        updateLevelControl(levelTrack);
      }
      const levelFallbackTrack = levelFallbackIdToTrack.get(id);
      if (levelFallbackTrack) {
        updateLevelControl(levelFallbackTrack);
      }
      if (vocalRef && id === vocalRef.id) {
        updateVocalPanel();
      }
    }

    updatePlayingStep();
  };

  store.subscribe((change) => {
    updateFromChanges(change);
  });

  updateFromChanges({ source: "init" });
}
