const TRACK_ORDER = ["Kick", "SubBass", "CatSub", "HatClosed", "HatOpen", "Bubble", "Cricket", "Bird", "Vocal", "Master"];
const INSTRUMENT_TRACK_ORDER = [...TRACK_ORDER];
const PENDING_TTL_MS = 450;

function stepFromAddress(address) {
  const match = address.match(/Step_+(\d+)$/);
  return match ? Number(match[1]) : null;
}

function sortByTrackName(a, b) {
  const ia = TRACK_ORDER.indexOf(a);
  const ib = TRACK_ORDER.indexOf(b);
  if (ia === -1 && ib === -1) return a.localeCompare(b);
  if (ia === -1) return 1;
  if (ib === -1) return -1;
  return ia - ib;
}

function valuesEqual(a, b) {
  if (typeof a === "number" && typeof b === "number") {
    return Math.abs(a - b) < 1e-6;
  }
  return a === b;
}

function shallowEqualObjects(a, b) {
  const aKeys = Object.keys(a || {});
  const bKeys = Object.keys(b || {});
  if (aKeys.length !== bKeys.length) return false;
  for (const key of aKeys) {
    if (!Object.prototype.hasOwnProperty.call(b, key)) return false;
    if (!valuesEqual(a[key], b[key])) return false;
  }
  return true;
}

function syncEqual(a, b) {
  const aa = a || {};
  const bb = b || {};
  if (aa.status !== bb.status) return false;
  if (aa.mapped_controls !== bb.mapped_controls) return false;
  if (aa.total_controls !== bb.total_controls) return false;
  if (aa.mapping_revision !== bb.mapping_revision) return false;
  const am = Array.isArray(aa.missing_routes) ? aa.missing_routes : [];
  const bm = Array.isArray(bb.missing_routes) ? bb.missing_routes : [];
  if (am.length !== bm.length) return false;
  for (let i = 0; i < am.length; i += 1) {
    if (am[i] !== bm[i]) return false;
  }
  const ab = aa.blocked_virtual && typeof aa.blocked_virtual === "object" ? aa.blocked_virtual : {};
  const bbv = bb.blocked_virtual && typeof bb.blocked_virtual === "object" ? bb.blocked_virtual : {};
  if (!shallowEqualObjects(ab, bbv)) return false;
  return true;
}

function normalizeSync(sync) {
  const source = sync && typeof sync === "object" ? sync : {};
  return {
    status: typeof source.status === "string" ? source.status : "degraded",
    missing_routes: Array.isArray(source.missing_routes) ? source.missing_routes : [],
    mapped_controls: Number.isFinite(source.mapped_controls) ? source.mapped_controls : 0,
    total_controls: Number.isFinite(source.total_controls) ? source.total_controls : 0,
    mapping_revision: Number.isFinite(source.mapping_revision) ? source.mapping_revision : 0,
    blocked_virtual:
      source.blocked_virtual && typeof source.blocked_virtual === "object" ? source.blocked_virtual : {},
  };
}

function ensureTrack(map, trackName) {
  if (!map.has(trackName)) {
    map.set(trackName, {
      name: trackName,
      enableId: null,
      gateIds: Array(16).fill(null),
      velIds: Array(16).fill(null),
      accIds: Array(16).fill(null),
      cvIds: Array(16).fill(null),
    });
  }
  return map.get(trackName);
}

function buildSequencerTracks(controls) {
  const seqControls = controls.filter((c) => c.module === "Sequencer");
  const map = new Map();

  for (const c of seqControls) {
    const track = c.track || "Track";
    const row = ensureTrack(map, track);
    const addr = c.address_json || "";

    if (addr.includes("/Track/Enable")) {
      row.enableId = c.id;
      continue;
    }

    const step = stepFromAddress(addr);
    if (step === null || step < 0 || step > 15) continue;

    if (addr.includes("/Track/Gate/")) {
      row.gateIds[step] = c.id;
    } else if (addr.includes("/Track/Velocity/")) {
      row.velIds[step] = c.id;
    } else if (addr.includes("/Track/Accent/")) {
      row.accIds[step] = c.id;
    } else if (addr.includes("/Track/CV/")) {
      row.cvIds[step] = c.id;
    }
  }

  const list = Array.from(map.values());
  list.sort((a, b) => sortByTrackName(a.name, b.name));
  return list;
}

function buildInstrumentTracks(controls) {
  const instruments = controls.filter((c) => c.module === "Instruments" && c.rw);
  const mixers = controls.filter((c) => c.module === "Mixer" && c.rw);
  const masters = controls.filter((c) => c.module === "Master" && c.rw);
  const grouped = new Map();
  const seenByTrack = new Map();

  const trackFromAddress = (address) => {
    const text = String(address || "");
    const match = text.match(/\/v:(Kick|SubBass|CatSub|HatClosed|HatOpen|Bubble|Cricket|Bird|Vocal)(?:\/|$)/);
    return match ? match[1] : "";
  };

  const inferTrack = (control) => {
    const candidates = [control.track, control.shortname, control.id, trackFromAddress(control.address_json)];
    for (const candidate of candidates) {
      if (typeof candidate === "string" && INSTRUMENT_TRACK_ORDER.includes(candidate)) {
        return candidate;
      }
    }
    return "";
  };

  const addControl = (track, control) => {
    if (!track) return;
    if (!grouped.has(track)) grouped.set(track, []);
    if (!seenByTrack.has(track)) seenByTrack.set(track, new Set());
    const seen = seenByTrack.get(track);
    if (seen.has(control.id)) return;
    grouped.get(track).push(control);
    seen.add(control.id);
  };

  for (const control of instruments) {
    const track = control.track || inferTrack(control) || "Global";
    addControl(track, control);
  }

  for (const control of mixers) {
    const track = inferTrack(control);
    addControl(track, control);
  }

  for (const control of masters) {
    addControl("Master", control);
  }

  const moduleRank = (control) => {
    if (control.module === "Instruments") return 0;
    if (control.module === "Mixer") return 1;
    return 2;
  };

  const controlName = (control) =>
    String(control.shortname || control.label || control.id || "").toLowerCase();

  const out = Array.from(grouped.entries()).map(([track, list]) => {
    const sorted = [...list].sort((a, b) => {
      const ar = moduleRank(a);
      const br = moduleRank(b);
      if (ar !== br) return ar - br;
      return controlName(a).localeCompare(controlName(b));
    });
    return { track, controls: sorted };
  });
  out.sort((a, b) => sortByTrackName(a.track, b.track));
  return out;
}

function nowMs() {
  return Date.now();
}

export class Store {
  constructor() {
    this.schema = null;
    this.controlsById = new Map();
    this.controlsByModule = new Map();
    this.sequencerTracks = [];
    this.instrumentTracks = [];
    this.stepIdxControlId = null;

    this.state = {};
    this.virtual = {};
    this.sync = normalizeSync({});
    this.lastSeq = -1;

    this.pendingState = new Map();
    this.pendingVirtual = new Map();
    this.pendingNonce = 0;
    this.clockStepIdx = null;
    this.clockStepAtMs = 0;

    this.listeners = new Set();
  }

  init(schemaPayload, statePayload) {
    this.schema = schemaPayload;
    this.controlsById.clear();
    this.controlsByModule.clear();

    const controls = schemaPayload?.controls || [];
    for (const control of controls) {
      this.controlsById.set(control.id, control);
      const module = control.module || "";
      if (!this.controlsByModule.has(module)) {
        this.controlsByModule.set(module, []);
      }
      this.controlsByModule.get(module).push(control);
    }

    this.sequencerTracks = buildSequencerTracks(controls);
    this.instrumentTracks = buildInstrumentTracks(controls);

    const stepCtrl = controls.find(
      (c) => c.module === "Transport" && (c.address_json || "").includes("StepIdx")
    );
    this.stepIdxControlId = stepCtrl ? stepCtrl.id : null;

    this.state = {};
    this.virtual = {};
    this.sync = normalizeSync({});
    this.lastSeq = -1;
    this.pendingState.clear();
    this.pendingVirtual.clear();
    this.clockStepIdx = null;
    this.clockStepAtMs = 0;

    this.applyState(statePayload, "init");
  }

  expirePending() {
    const now = nowMs();

    for (const [id, pending] of this.pendingState.entries()) {
      if (!pending || pending.until <= now) {
        this.pendingState.delete(id);
      }
    }

    for (const [id, pending] of this.pendingVirtual.entries()) {
      if (!pending || pending.until <= now) {
        this.pendingVirtual.delete(id);
      }
    }
  }

  mergeSnapshotWithPending(incoming, pendingMap, currentObj) {
    const out = { ...(incoming || {}) };
    const now = nowMs();

    for (const [id, pending] of pendingMap.entries()) {
      if (!pending || pending.until <= now) {
        pendingMap.delete(id);
        continue;
      }

      if (Object.prototype.hasOwnProperty.call(out, id) && valuesEqual(out[id], pending.value)) {
        pendingMap.delete(id);
        continue;
      }

      out[id] = pending.value;
    }

    for (const key of Object.keys(currentObj || {})) {
      if (!Object.prototype.hasOwnProperty.call(out, key)) {
        out[key] = currentObj[key];
      }
    }

    return out;
  }

  buildChangePayload(changedStateIds, changedVirtualIds, syncChanged, source) {
    return {
      changedStateIds: Array.from(changedStateIds),
      changedVirtualIds: Array.from(changedVirtualIds),
      syncChanged,
      source,
    };
  }

  extractSeq(payload) {
    const seq = Number(payload?.seq);
    return Number.isFinite(seq) ? seq : null;
  }

  shouldAcceptSeq(payload, seqAware = true) {
    if (!seqAware) return true;
    const seq = this.extractSeq(payload);
    if (seq === null) return true;
    return seq >= this.lastSeq;
  }

  updateSeq(payload, seqAware = true) {
    if (!seqAware) return;
    const seq = this.extractSeq(payload);
    if (seq === null) return;
    if (seq > this.lastSeq) {
      this.lastSeq = seq;
    }
  }

  pendingMapForId(id) {
    return id.startsWith("transport.") ? this.pendingVirtual : this.pendingState;
  }

  applyState(payload, source = "remote_state", seqAware = true) {
    const seq = this.extractSeq(payload);
    if (!this.shouldAcceptSeq(payload, seqAware)) return;
    this.updateSeq(payload, seqAware);
    this.expirePending();

    const incomingState = payload?.state || {};
    const incomingVirtual = payload?.virtual || {};
    const incomingSync = normalizeSync(payload?.sync || this.sync);

    const nextState = this.mergeSnapshotWithPending(incomingState, this.pendingState, this.state);
    const nextVirtual = this.mergeSnapshotWithPending(incomingVirtual, this.pendingVirtual, this.virtual);

    const changedStateIds = new Set();
    const changedVirtualIds = new Set();

    for (const key of Object.keys(nextState)) {
      if (!valuesEqual(this.state[key], nextState[key])) {
        changedStateIds.add(key);
      }
    }
    for (const key of Object.keys(this.state)) {
      if (!Object.prototype.hasOwnProperty.call(nextState, key)) {
        changedStateIds.add(key);
      }
    }

    for (const key of Object.keys(nextVirtual)) {
      if (!valuesEqual(this.virtual[key], nextVirtual[key])) {
        changedVirtualIds.add(key);
      }
    }
    for (const key of Object.keys(this.virtual)) {
      if (!Object.prototype.hasOwnProperty.call(nextVirtual, key)) {
        changedVirtualIds.add(key);
      }
    }

    const syncChanged = !syncEqual(this.sync, incomingSync);
    const changed = changedStateIds.size > 0 || changedVirtualIds.size > 0 || syncChanged;
    if (!changed) return;

    this.state = nextState;
    this.virtual = nextVirtual;
    this.sync = incomingSync;

    this.notify(this.buildChangePayload(changedStateIds, changedVirtualIds, syncChanged, source));
  }

  applyDelta(deltaPayload, source = "remote_delta", seqAware = true) {
    if (!deltaPayload || typeof deltaPayload !== "object") return;
    if (!this.shouldAcceptSeq(deltaPayload, seqAware)) return;
    this.updateSeq(deltaPayload, seqAware);

    this.expirePending();

    const changedStateIds = new Set();
    const changedVirtualIds = new Set();
    let syncChanged = false;

    const stateDelta = deltaPayload.state && typeof deltaPayload.state === "object" ? deltaPayload.state : {};
    for (const [id, remoteValue] of Object.entries(stateDelta)) {
      const pending = this.pendingState.get(id);
      if (pending) {
        if (valuesEqual(remoteValue, pending.value)) {
          this.pendingState.delete(id);
        } else {
          continue;
        }
      }

      if (!valuesEqual(this.state[id], remoteValue)) {
        this.state[id] = remoteValue;
        changedStateIds.add(id);
      }
    }

    const virtualDelta =
      deltaPayload.virtual && typeof deltaPayload.virtual === "object" ? deltaPayload.virtual : {};
    for (const [id, remoteValue] of Object.entries(virtualDelta)) {
      const pending = this.pendingVirtual.get(id);
      if (pending) {
        if (valuesEqual(remoteValue, pending.value)) {
          this.pendingVirtual.delete(id);
        } else {
          continue;
        }
      }

      if (!valuesEqual(this.virtual[id], remoteValue)) {
        this.virtual[id] = remoteValue;
        changedVirtualIds.add(id);
      }
    }

    if (deltaPayload.sync && typeof deltaPayload.sync === "object") {
      const nextSync = normalizeSync(deltaPayload.sync);
      if (!syncEqual(this.sync, nextSync)) {
        this.sync = nextSync;
        syncChanged = true;
      }
    }

    if (!changedStateIds.size && !changedVirtualIds.size && !syncChanged) {
      return;
    }

    this.notify(this.buildChangePayload(changedStateIds, changedVirtualIds, syncChanged, source));
  }

  rollbackValues(changes, source = "rollback") {
    if (!Array.isArray(changes) || !changes.length) return;

    const changedStateIds = new Set();
    const changedVirtualIds = new Set();

    for (const change of changes) {
      if (!change || typeof change.id !== "string") continue;
      if (!Object.prototype.hasOwnProperty.call(change, "value")) continue;

      const id = change.id;
      const pendingMap = this.pendingMapForId(id);
      const pending = pendingMap.get(id);
      const expectedNonce = Number(change.nonce);

      if (Number.isFinite(expectedNonce)) {
        if (!pending || pending.nonce !== expectedNonce) {
          continue;
        }
      }

      pendingMap.delete(id);
      if (id.startsWith("transport.")) {
        if (!valuesEqual(this.virtual[id], change.value)) {
          this.virtual[id] = change.value;
          changedVirtualIds.add(id);
        }
      } else if (!valuesEqual(this.state[id], change.value)) {
        this.state[id] = change.value;
        changedStateIds.add(id);
      }
    }

    if (!changedStateIds.size && !changedVirtualIds.size) {
      return;
    }

    this.notify(this.buildChangePayload(changedStateIds, changedVirtualIds, false, source));
  }

  setLocalValue(id, value) {
    this.expirePending();

    const until = nowMs() + PENDING_TTL_MS;
    const nonce = ++this.pendingNonce;

    const changedStateIds = new Set();
    const changedVirtualIds = new Set();

    if (id.startsWith("transport.")) {
      this.pendingVirtual.set(id, { value, nonce, until });
      if (!valuesEqual(this.virtual[id], value)) {
        this.virtual[id] = value;
        changedVirtualIds.add(id);
      }
    } else {
      this.pendingState.set(id, { value, nonce, until });
      if (!valuesEqual(this.state[id], value)) {
        this.state[id] = value;
        changedStateIds.add(id);
      }
    }

    if (!changedStateIds.size && !changedVirtualIds.size) {
      return nonce;
    }

    this.notify(this.buildChangePayload(changedStateIds, changedVirtualIds, false, "local"));
    return nonce;
  }

  confirmLocalIds(idsOrChanges) {
    if (!Array.isArray(idsOrChanges) || !idsOrChanges.length) return;
    for (const item of idsOrChanges) {
      if (typeof item === "string") {
        this.pendingState.delete(item);
        this.pendingVirtual.delete(item);
        continue;
      }
      if (!item || typeof item.id !== "string") continue;
      const id = item.id;
      const expectedNonce = Number(item.nonce);
      const pendingMap = this.pendingMapForId(id);
      if (!Number.isFinite(expectedNonce)) {
        pendingMap.delete(id);
        continue;
      }
      const pending = pendingMap.get(id);
      if (pending && pending.nonce === expectedNonce) {
        pendingMap.delete(id);
      }
    }
  }

  isWritable(id) {
    if (typeof id !== "string" || !id) return false;

    if (id.startsWith("transport.")) {
      if (id !== "transport.play" && id !== "transport.bpm" && id !== "transport.step_idx") {
        return false;
      }
      if (id === "transport.step_idx") return false;
      const blockedVirtual = this.sync?.blocked_virtual || {};
      if (Object.prototype.hasOwnProperty.call(blockedVirtual, id)) {
        return !Boolean(blockedVirtual[id]);
      }
      return id !== "transport.step_idx";
    }

    const control = this.getControl(id);
    if (!control || !control.rw) return false;
    const missing = Array.isArray(this.sync?.missing_routes) ? this.sync.missing_routes : [];
    return !missing.includes(id);
  }

  subscribe(listener) {
    this.listeners.add(listener);
    return () => this.listeners.delete(listener);
  }

  notify(payload) {
    for (const listener of this.listeners) {
      listener(payload);
    }
  }

  getControl(id) {
    return this.controlsById.get(id) || null;
  }

  getValue(id, fallback = 0) {
    if (id.startsWith("transport.")) {
      return this.virtual[id] ?? fallback;
    }
    return this.state[id] ?? fallback;
  }

  setClockStepIdx(stepIdx, source = "clock") {
    const step = Number(stepIdx);
    if (!Number.isFinite(step)) return;

    const normalized = Math.max(0, Math.min(15, Math.floor(step)));
    if (valuesEqual(this.clockStepIdx, normalized)) {
      this.clockStepAtMs = nowMs();
      return;
    }

    this.clockStepIdx = normalized;
    this.clockStepAtMs = nowMs();
    const changedVirtualIds = new Set(["transport.step_idx"]);
    this.notify(this.buildChangePayload(new Set(), changedVirtualIds, false, source));
  }

  clearClockStepIdx(source = "clock") {
    if (this.clockStepIdx === null) return;
    this.clockStepIdx = null;
    this.clockStepAtMs = 0;
    const changedVirtualIds = new Set(["transport.step_idx"]);
    this.notify(this.buildChangePayload(new Set(), changedVirtualIds, false, source));
  }

  getControlsByModule(module) {
    return this.controlsByModule.get(module) || [];
  }

  getStepIdx() {
    if (Number.isFinite(this.clockStepIdx) && nowMs() - this.clockStepAtMs <= 2000) {
      return this.clockStepIdx;
    }

    const virtual = Number(this.virtual["transport.step_idx"]);
    if (Number.isFinite(virtual)) {
      return virtual;
    }

    if (!this.stepIdxControlId) return 0;
    return Number(this.state[this.stepIdxControlId] ?? 0);
  }

  getSequencerTracks() {
    return this.sequencerTracks;
  }

  getMixerControls() {
    const mixer = this.getControlsByModule("Mixer").filter((c) => c.rw);
    const master = this.getControlsByModule("Master").filter((c) => c.rw);
    return { mixer, master };
  }

  getInstrumentTracks() {
    return this.instrumentTracks;
  }
}
