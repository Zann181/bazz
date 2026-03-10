import * as httpApi from "./api.js";

const POLL_INTERVAL_MS = 3000;
const RECONCILE_IDLE_MS = 5000;
const RECONCILE_ACTIVE_MS = 12000;
const WS_REQUEST_TIMEOUT_MS = 900;
const CONTROL_BUFFER_FLUSH_MS = 24;
const RESYNC_FIRST_RECONCILE_DELAY_MS = 120;
const RESYNC_RECONCILE_INTERVAL_MS = 260;
const RESYNC_RECONCILE_ATTEMPTS = 6;

function delay(ms) {
  return new Promise((resolve) => {
    setTimeout(resolve, ms);
  });
}

function toError(value, fallback = "request failed") {
  if (value instanceof Error) return value;
  return new Error(typeof value === "string" && value ? value : fallback);
}

export function createRealtime({ store, onError, onMidi }) {
  let ws = null;
  let wsReady = false;
  let wsReconnectTimer = null;

  let sse = null;
  let sseReady = false;
  let sseReconnectTimer = null;

  let pollTimer = null;
  let pollInFlight = false;

  let reconcileTimer = null;
  let reconcileInFlight = false;
  let resyncInFlight = false;

  const pendingRequests = new Map();
  const controlBufferById = new Map();
  let controlBufferTimer = null;
  let controlBufferFlushInFlight = false;
  let controlBufferFlushAgain = false;
  let controlBufferFlushPromise = null;

  const notifyError = (err) => {
    if (!onError) return;
    onError(err);
  };

  const closeSse = () => {
    if (sse) {
      sse.close();
      sse = null;
    }
    sseReady = false;
  };

  const scheduleWsReconnect = () => {
    if (wsReconnectTimer) return;
    wsReconnectTimer = setTimeout(() => {
      wsReconnectTimer = null;
      connectWs();
    }, 900);
  };

  const scheduleSseReconnect = () => {
    if (sseReconnectTimer) return;
    sseReconnectTimer = setTimeout(() => {
      sseReconnectTimer = null;
      connectSse();
    }, 900);
  };

  const confirmChanges = (changes) => {
    const refs = (changes || [])
      .filter((change) => change && typeof change.id === "string")
      .map((change) => ({ id: change.id, nonce: change.nonce }));
    store.confirmLocalIds(refs);
  };

  const rollbackChanges = (changes, source = "rollback") => {
    if (!Array.isArray(changes) || !changes.length) return;
    store.rollbackValues(changes, source);
  };

  const collectOptimisticChanges = (commands) => {
    const changes = [];
    for (const command of commands) {
      if (!command || typeof command.id !== "string") continue;
      if (!Object.prototype.hasOwnProperty.call(command, "value")) continue;
      const id = command.id;
      const value = command.value;
      const previous = store.getValue(id);
      const nonce = store.setLocalValue(id, value);
      changes.push({ id, value: previous, nonce });
    }
    return changes;
  };

  const settleWaiters = (waiters, method, value) => {
    for (const waiter of waiters || []) {
      const fn = waiter?.[method];
      if (typeof fn === "function") {
        fn(value);
      }
    }
  };

  const scheduleControlBufferFlush = () => {
    if (controlBufferTimer) return;
    controlBufferTimer = setTimeout(() => {
      controlBufferTimer = null;
      flushControlBuffer();
    }, CONTROL_BUFFER_FLUSH_MS);
  };

  const sendPreparedBatch = async (safeCommands, changes) => {
    if (!Array.isArray(safeCommands) || !safeCommands.length) {
      return { mode: "noop", byId: new Map() };
    }

    if (sendWsCommand({ type: "batch", commands: safeCommands }, changes)) {
      return { mode: "ws", byId: new Map() };
    }

    try {
      const out = await httpApi.batchSet(safeCommands);
      const byId = new Map();
      for (const row of out?.results || []) {
        if (row && typeof row.id === "string") {
          byId.set(row.id, row);
        }
      }

      const confirmed = [];
      const rolledBack = [];
      for (const change of changes) {
        const row = byId.get(change.id);
        if (row?.ok) {
          confirmed.push(change);
        } else {
          rolledBack.push(change);
          if (row?.error) {
            notifyError(new Error(row.error));
          }
        }
      }

      confirmChanges(confirmed);
      rollbackChanges(rolledBack, "http_batch_partial_rollback");
      if (rolledBack.length) {
        await reconcileState("http_batch_partial_reconcile");
      }

      return { mode: "http", byId, out };
    } catch (err) {
      rollbackChanges(changes, "http_batch_rollback");
      await reconcileState("http_batch_reconcile");
      throw err;
    }
  };

  const flushControlBuffer = async () => {
    if (controlBufferTimer) {
      clearTimeout(controlBufferTimer);
      controlBufferTimer = null;
    }

    if (controlBufferFlushInFlight) {
      controlBufferFlushAgain = true;
      return controlBufferFlushPromise || Promise.resolve();
    }

    controlBufferFlushInFlight = true;
    controlBufferFlushPromise = (async () => {
      try {
        do {
          controlBufferFlushAgain = false;

          const bufferedEntries = Array.from(controlBufferById.values());
          controlBufferById.clear();
          if (!bufferedEntries.length) {
            continue;
          }

          const safeCommands = bufferedEntries.map((entry) => ({ id: entry.id, value: entry.value }));
          const changes = bufferedEntries.map((entry) => ({
            id: entry.id,
            value: entry.baseValue,
            nonce: entry.nonce,
          }));

          try {
            const outcome = await sendPreparedBatch(safeCommands, changes);
            if (outcome.mode === "ws") {
              for (const entry of bufferedEntries) {
                settleWaiters(entry.waiters, "resolve");
              }
              continue;
            }

            const byId = outcome.byId || new Map();
            for (const entry of bufferedEntries) {
              const row = byId.get(entry.id);
              if (row?.ok) {
                settleWaiters(entry.waiters, "resolve");
              } else {
                const err = toError(row?.error || `Failed to set ${entry.id}`);
                settleWaiters(entry.waiters, "reject", err);
              }
            }
          } catch (err) {
            for (const entry of bufferedEntries) {
              settleWaiters(entry.waiters, "reject", err);
            }
          }
        } while (controlBufferFlushAgain || controlBufferById.size > 0);
      } finally {
        controlBufferFlushInFlight = false;
        controlBufferFlushPromise = null;
      }
    })();

    return controlBufferFlushPromise;
  };

  const reconcileState = async (source) => {
    if (reconcileInFlight) return;
    reconcileInFlight = true;
    try {
      const snapshot = await httpApi.getState();
      store.applyState(snapshot, source, true);
    } catch (err) {
      notifyError(err);
    } finally {
      reconcileInFlight = false;
    }
  };

  const scheduleReconcileLoop = () => {
    if (reconcileTimer) {
      clearTimeout(reconcileTimer);
      reconcileTimer = null;
    }

    const interval = wsReady || sseReady ? RECONCILE_ACTIVE_MS : RECONCILE_IDLE_MS;
    reconcileTimer = setTimeout(async () => {
      reconcileTimer = null;
      await reconcileState("periodic_reconcile");
      scheduleReconcileLoop();
    }, interval);
  };

  const clearPendingRequest = (requestId) => {
    const pending = pendingRequests.get(requestId);
    if (!pending) return null;
    if (pending.timer) {
      clearTimeout(pending.timer);
    }
    pendingRequests.delete(requestId);
    return pending;
  };

  const rollbackPendingRequest = async (requestId, reason, errorText) => {
    const pending = clearPendingRequest(requestId);
    if (!pending) return;
    rollbackChanges(pending.changes, reason);
    await reconcileState(`${reason}_reconcile`);
    if (errorText) {
      notifyError(toError(errorText));
    }
  };

  const flushPendingRequests = async (reason, notify = false) => {
    if (!pendingRequests.size) return;

    const all = Array.from(pendingRequests.values());
    for (const pending of all) {
      if (pending.timer) {
        clearTimeout(pending.timer);
      }
      rollbackChanges(pending.changes, reason);
      if (notify) {
        notifyError(new Error("WebSocket disconnected before command ack"));
      }
    }
    pendingRequests.clear();
    await reconcileState(`${reason}_reconcile`);
  };

  const registerPendingRequest = (requestId, changes) => {
    const timer = setTimeout(async () => {
      await rollbackPendingRequest(
        requestId,
        "ws_timeout_rollback",
        "WebSocket command timeout (900ms)"
      );
    }, WS_REQUEST_TIMEOUT_MS);

    pendingRequests.set(requestId, { changes, timer });
  };

  const handleWsAck = async (payload) => {
    const requestId = typeof payload?.request_id === "string" ? payload.request_id : "";
    if (!requestId) return;

    const pending = clearPendingRequest(requestId);
    if (!pending) return;

    if (payload.ok) {
      confirmChanges(pending.changes);
      return;
    }

    rollbackChanges(pending.changes, "ws_ack_rollback");
    await reconcileState("ws_ack_reconcile");
    notifyError(toError(payload.error || "WS command failed"));
  };

  const sendWsCommand = (payload, changes) => {
    if (!wsReady || !ws || ws.readyState !== WebSocket.OPEN) {
      return false;
    }

    try {
      const requestId = httpApi.makeRequestId();
      payload.request_id = requestId;
      ws.send(JSON.stringify(payload));
      registerPendingRequest(requestId, changes);
      return true;
    } catch (err) {
      notifyError(err);
      return false;
    }
  };

  const connectWs = () => {
    if (ws && (ws.readyState === WebSocket.OPEN || ws.readyState === WebSocket.CONNECTING)) {
      return;
    }

    const proto = window.location.protocol === "https:" ? "wss" : "ws";
    ws = new WebSocket(`${proto}://${window.location.host}/api/ws`);

    ws.onopen = () => {
      wsReady = true;
      closeSse();
      scheduleReconcileLoop();
    };

    ws.onmessage = (ev) => {
      if (!ev.data) return;

      try {
        const payload = JSON.parse(ev.data);
        if (!payload || typeof payload !== "object") return;

        if (payload.type === "snapshot") {
          store.applyState(payload, "ws_snapshot", true);
        } else if (payload.type === "delta") {
          const delta = payload.delta && typeof payload.delta === "object" ? payload.delta : {};
          store.applyDelta({ ...delta, seq: payload.seq }, "ws_delta", true);
        } else if (payload.type === "ack") {
          handleWsAck(payload);
        } else if (payload.type === "midi") {
          if (typeof onMidi === "function") {
            onMidi(payload);
          }
        }
      } catch (err) {
        notifyError(err);
      }
    };

    ws.onerror = () => {
      wsReady = false;
      scheduleReconcileLoop();
    };

    ws.onclose = async () => {
      wsReady = false;
      ws = null;
      await flushPendingRequests("ws_close_rollback", true);
      connectSse();
      scheduleWsReconnect();
      scheduleReconcileLoop();
    };
  };

  const connectSse = () => {
    if (wsReady) return;
    if (sse) return;

    if (sseReconnectTimer) {
      clearTimeout(sseReconnectTimer);
      sseReconnectTimer = null;
    }

    sse = new EventSource("/api/events");

    sse.onopen = () => {
      sseReady = true;
      scheduleReconcileLoop();
    };

    sse.onmessage = (ev) => {
      if (!ev.data) return;
      try {
        const payload = JSON.parse(ev.data);
        store.applyState(payload, "sse_state", true);
      } catch (err) {
        notifyError(err);
      }
    };

    sse.onerror = () => {
      sseReady = false;
      closeSse();
      scheduleSseReconnect();
      scheduleReconcileLoop();
    };
  };

  const startPolling = () => {
    if (pollTimer) return;

    pollTimer = setInterval(async () => {
      if (wsReady || sseReady) return;
      if (pollInFlight) return;

      pollInFlight = true;
      try {
        const state = await httpApi.getState();
        store.applyState(state, "poll_state", true);
      } catch (err) {
        notifyError(err);
      } finally {
        pollInFlight = false;
      }
    }, POLL_INTERVAL_MS);
  };

  const assertWritable = (id) => {
    if (id === "transport.play" || id === "transport.bpm") {
      return;
    }
    if (!store.isWritable(id)) {
      throw new Error(`Control is not writable while sync is degraded: ${id}`);
    }
  };

  const shouldBufferSet = (id, value) => {
    if (typeof value !== "number" || !Number.isFinite(value)) return false;
    if (id === "transport.play" || id === "transport.step_idx") return false;
    if (id === "transport.bpm") return true;

    const control = store.getControl(id);
    if (!control) return false;
    return control.kind !== "bool";
  };

  const queueBufferedSet = (id, value) =>
    new Promise((resolve, reject) => {
      const previous = store.getValue(id);
      const nonce = store.setLocalValue(id, value);

      let entry = controlBufferById.get(id);
      if (!entry) {
        entry = {
          id,
          value,
          baseValue: previous,
          nonce,
          waiters: [],
        };
        controlBufferById.set(id, entry);
      } else {
        entry.value = value;
        entry.nonce = nonce;
      }

      entry.waiters.push({ resolve, reject });
      scheduleControlBufferFlush();
    });

  const setValue = async (id, value) => {
    assertWritable(id);

    if (shouldBufferSet(id, value)) {
      return queueBufferedSet(id, value);
    }

    const changes = collectOptimisticChanges([{ id, value }]);
    if (!changes.length) return;

    if (sendWsCommand({ type: "set", id, value }, changes)) {
      return;
    }

    try {
      await httpApi.setValue(id, value);
      confirmChanges(changes);
    } catch (err) {
      rollbackChanges(changes, "http_set_rollback");
      await reconcileState("http_set_reconcile");
      throw err;
    }
  };

  const batchSet = async (commands) => {
    await flushControlBuffer();

    const safeCommands = Array.isArray(commands)
      ? commands.filter(
          (cmd) => cmd && typeof cmd.id === "string" && Object.prototype.hasOwnProperty.call(cmd, "value")
        )
      : [];
    if (!safeCommands.length) return { ok: true, results: [] };

    for (const cmd of safeCommands) {
      assertWritable(cmd.id);
    }

    const changes = collectOptimisticChanges(safeCommands);
    if (!changes.length) return { ok: true, results: [] };

    const outcome = await sendPreparedBatch(safeCommands, changes);
    if (outcome.mode === "ws") {
      return { ok: true, queued: true };
    }
    return outcome.out || { ok: true, results: [] };
  };

  const start = () => {
    connectWs();
    connectSse();
    startPolling();
    reconcileState("startup_reconcile");
    scheduleReconcileLoop();
  };

  const resync = async () => {
    await flushControlBuffer();

    if (resyncInFlight) return;
    resyncInFlight = true;

    try {
      await httpApi.resync();
      for (let attempt = 0; attempt < RESYNC_RECONCILE_ATTEMPTS; attempt += 1) {
        if (attempt === 0) {
          await delay(RESYNC_FIRST_RECONCILE_DELAY_MS);
        } else {
          await delay(RESYNC_RECONCILE_INTERVAL_MS);
        }
        await reconcileState(`manual_resync_${attempt + 1}`);
      }
    } finally {
      resyncInFlight = false;
      scheduleReconcileLoop();
    }
  };

  return {
    start,
    setValue,
    batchSet,
    resync,
    getHealth: httpApi.getHealth,
    getClock: httpApi.getClock,
    getPeripherals: httpApi.getPeripherals,
    selectPeripheral: httpApi.selectPeripheral,
    getMidiDevices: httpApi.getMidiDevices,
    getMidiState: httpApi.getMidiState,
    selectMidiDevice: httpApi.selectMidiDevice,
    midiLearnStart: httpApi.midiLearnStart,
    midiLearnStop: httpApi.midiLearnStop,
    midiMappingSet: httpApi.midiMappingSet,
    midiMappingDelete: httpApi.midiMappingDelete,
    exportCpp: httpApi.exportCpp,
    getSchema: httpApi.getSchema,
    getState: httpApi.getState,
  };
}
