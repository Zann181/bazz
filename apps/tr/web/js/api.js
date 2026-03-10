const JSON_HEADERS = { "Content-Type": "application/json" };

async function request(url, options = {}) {
  const res = await fetch(url, options);
  const data = await res.json().catch(() => ({ ok: false, error: "invalid json response" }));
  if (!res.ok || data.ok === false) {
    const message = data?.error || `HTTP ${res.status}`;
    throw new Error(message);
  }
  return data;
}

export async function getSchema() {
  return request("/api/schema");
}

export async function getState() {
  return request("/api/state");
}

export async function getHealth() {
  return request("/api/health");
}

export async function getClock() {
  return request("/api/clock");
}

export async function getPeripherals() {
  return request("/api/peripherals");
}

export async function getMidiDevices() {
  return request("/api/midi/devices");
}

export async function getMidiState() {
  return request("/api/midi/state");
}

export async function getGenrePresets() {
  return request("/api/genre-presets");
}

export async function saveGenrePresets(presets) {
  return request("/api/genre-presets/save", {
    method: "POST",
    headers: JSON_HEADERS,
    body: JSON.stringify({ presets }),
  });
}

export async function setValue(id, value) {
  return request("/api/set", {
    method: "POST",
    headers: JSON_HEADERS,
    body: JSON.stringify({ id, value }),
  });
}

export async function batchSet(commands) {
  return request("/api/batch", {
    method: "POST",
    headers: JSON_HEADERS,
    body: JSON.stringify({ commands }),
  });
}

export async function resync() {
  return request("/api/resync", {
    method: "POST",
  });
}

export async function selectPeripheral(device, applyNow = false) {
  return request("/api/peripherals/select", {
    method: "POST",
    headers: JSON_HEADERS,
    body: JSON.stringify({ device, apply_now: Boolean(applyNow) }),
  });
}

export async function exportCpp(dspPath = "", outCppPath = "") {
  const body = {};
  if (dspPath) body.dsp_path = dspPath;
  if (outCppPath) body.out_cpp_path = outCppPath;
  return request("/api/dsp/export-cpp", {
    method: "POST",
    headers: JSON_HEADERS,
    body: JSON.stringify(body),
  });
}

export async function selectMidiDevice(port) {
  return request("/api/midi/select", {
    method: "POST",
    headers: JSON_HEADERS,
    body: JSON.stringify({ port }),
  });
}

export async function midiLearnStart(controlId) {
  return request("/api/midi/learn/start", {
    method: "POST",
    headers: JSON_HEADERS,
    body: JSON.stringify({ control_id: controlId }),
  });
}

export async function midiLearnStop() {
  return request("/api/midi/learn/stop", {
    method: "POST",
  });
}

export async function midiMappingSet(source, controlId) {
  return request("/api/midi/mapping/set", {
    method: "POST",
    headers: JSON_HEADERS,
    body: JSON.stringify({ source, control_id: controlId }),
  });
}

export async function midiMappingDelete(source) {
  return request("/api/midi/mapping/delete", {
    method: "POST",
    headers: JSON_HEADERS,
    body: JSON.stringify({ source }),
  });
}

export function makeRequestId() {
  const rand = Math.random().toString(36).slice(2, 10);
  return `req_${Date.now()}_${rand}`;
}
