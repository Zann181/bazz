import {
  getGenrePresets as fetchGenrePresetsRemote,
  saveGenrePresets as saveGenrePresetsRemote,
} from "./api.js";

export const STAGE_ORDER = ["Inicio", "Desarrollo", "Climax", "Desarrollo2", "Cierre"];

export const GENRE_PRESETS = [
  {
    name: "MINIMAL",
    stages: {
      Inicio: {
        Kick: "x--- x--- x--- x---",
        SubBass: "--x- --x- --x- --x-",
        CatSub: "---- x--- ---- x---",
        HatClosed: "-x-- -x-- -x-- -x--",
        HatOpen: "---- ---- --x- ----",
        Bubble: "---- x--- ---- -x--",
        Cricket: "---- ---- x--- ----",
        Bird: "---- ---- ---- ----",
      },
      Desarrollo: {
        Kick: "x--- x--- x--- x--x",
        SubBass: "--x- -x-- --x- -x--",
        CatSub: "---- x--- --x- x---",
        HatClosed: "-x-x -x-x -x-x -x-x",
        HatOpen: "---- --x- ---- --x-",
        Bubble: "--x- x--- --x- -x--",
        Cricket: "---- x--- ---- x---",
        Bird: "---- ---- x--- ----",
      },
      Climax: {
        Kick: "x--- x--- x--x x--x",
        SubBass: "--x- x-x- --x- x-x-",
        CatSub: "x--- --x- x--- --x-",
        HatClosed: "xxxx -xxx xxxx -xxx",
        HatOpen: "--x- --x- --x- --x-",
        Bubble: "x-x- --x- x-x- --x-",
        Cricket: "x--- ---- x--- ----",
        Bird: "---- x--- ---- x---",
      },
      Desarrollo2: {
        Kick: "x--- x--- x--- x--x",
        SubBass: "--x- -x-- --x- -x--",
        CatSub: "---- x--- --x- ----",
        HatClosed: "-x-x -x-x -x-x -x-x",
        HatOpen: "---- --x- ---- -x--",
        Bubble: "--x- x--- ---- -x--",
        Cricket: "---- x--- ---- ----",
        Bird: "---- ---- x--- ----",
      },
      Cierre: {
        Kick: "x--- x--- x--- x---",
        SubBass: "---- --x- ---- --x-",
        CatSub: "---- ---- ---- ----",
        HatClosed: "--x- ---- --x- ----",
        HatOpen: "---- ---- ---- ----",
        Bubble: "---- ---- ---- ----",
        Cricket: "---- ---- x--- ----",
        Bird: "---- ---- ---- ----",
      },
    },
  },
  {
    name: "HARD / HARDGROOVE",
    stages: {
      Inicio: {
        Kick: "x--x x--- x-x- x---",
        SubBass: "--x- x--- --x- x---",
        CatSub: "x--- --x- x--- --x-",
        HatClosed: "-xxx -xxx -xxx -xxx",
        HatOpen: "---- --x- ---- --x-",
        Bubble: "x--- --x- x--- -x--",
        Cricket: "---- x--- ---- x---",
        Bird: "---- ---- x--- ----",
      },
      Desarrollo: {
        Kick: "x-xx x--x x-xx x--x",
        SubBass: "--x- x-x- --x- x-x-",
        CatSub: "x--- x--- --x- x---",
        HatClosed: "xxxx -xxx xxxx -xxx",
        HatOpen: "--x- --x- --x- --x-",
        Bubble: "x-x- --x- x-x- --x-",
        Cricket: "--x- x--- --x- x---",
        Bird: "---- x--- ---- x---",
      },
      Climax: {
        Kick: "x-xx x-xx x-xx xx-x",
        SubBass: "x-x- x-x- x-x- x-x-",
        CatSub: "--x- --x- --x- --x-",
        HatClosed: "xxxx xxxx xxxx xxxx",
        HatOpen: "--x- x-x- --x- x-x-",
        Bubble: "x-x- x-x- x-x- x-x-",
        Cricket: "x--- x--- x--- x---",
        Bird: "--x- --x- --x- --x-",
      },
      Desarrollo2: {
        Kick: "x-xx x--x x-xx x---",
        SubBass: "--x- x-x- --x- x---",
        CatSub: "x--- x--- --x- ----",
        HatClosed: "xxxx -xxx xxxx -xxx",
        HatOpen: "---- --x- ---- --x-",
        Bubble: "x--- --x- x--- -x--",
        Cricket: "--x- ---- --x- ----",
        Bird: "---- x--- ---- ----",
      },
      Cierre: {
        Kick: "x--- x--- x--- x---",
        SubBass: "--x- ---- --x- ----",
        CatSub: "---- ---- ---- ----",
        HatClosed: "-x-x ---- -x-x ----",
        HatOpen: "---- ---- ---- ----",
        Bubble: "---- x--- ---- ----",
        Cricket: "---- ---- ---- ----",
        Bird: "---- ---- ---- ----",
      },
    },
  },
  {
    name: "PROGRESSIVE",
    stages: {
      Inicio: {
        Kick: "x--- x--- x--- x---",
        SubBass: "--x- ---- --x- ----",
        CatSub: "---- --x- ---- --x-",
        HatClosed: "--x- --x- --x- --x-",
        HatOpen: "---- ---- x--- ----",
        Bubble: "---- -x-- ---- -x--",
        Cricket: "---- ---- x--- ----",
        Bird: "---- ---- ---- x---",
      },
      Desarrollo: {
        Kick: "x--- x--- x--- x---",
        SubBass: "--x- --x- --x- --x-",
        CatSub: "---- x--- ---- x---",
        HatClosed: "-x-x --x- -x-x --x-",
        HatOpen: "---- --x- x--- ----",
        Bubble: "--x- -x-- ---- -x-x",
        Cricket: "---- x--- ---- x---",
        Bird: "---- ---- x--- ----",
      },
      Climax: {
        Kick: "x--- x--- x--- x--x",
        SubBass: "--x- x-x- --x- x-x-",
        CatSub: "x--- --x- x--- --x-",
        HatClosed: "xxxx -xxx xxxx -xxx",
        HatOpen: "--x- --x- x--- --x-",
        Bubble: "--x- -x-x --x- -x--",
        Cricket: "x--- ---- x--- ----",
        Bird: "---- x--- ---- x---",
      },
      Desarrollo2: {
        Kick: "x--- x--- x--- x---",
        SubBass: "--x- --x- --x- --x-",
        CatSub: "---- x--- ---- ----",
        HatClosed: "--x- --x- -x-x --x-",
        HatOpen: "---- ---- x--- ----",
        Bubble: "---- -x-- --x- ----",
        Cricket: "---- ---- x--- ----",
        Bird: "---- ---- ---- x---",
      },
      Cierre: {
        Kick: "x--- x--- x--- x---",
        SubBass: "---- --x- ---- --x-",
        CatSub: "---- ---- ---- ----",
        HatClosed: "--x- ---- --x- ----",
        HatOpen: "---- ---- ---- ----",
        Bubble: "---- ---- ---- ----",
        Cricket: "---- ---- ---- ----",
        Bird: "---- ---- ---- ----",
      },
    },
  },
  {
    name: "HOUSE",
    stages: {
      Inicio: {
        Kick: "x--- x--- x--- x---",
        SubBass: "--x- --x- --x- --x-",
        CatSub: "---- ---- ---- ----",
        HatClosed: "--x- --x- --x- --x-",
        HatOpen: "---- ---- ---- ----",
        Bubble: "---- ---- -x-- ----",
        Cricket: "---- ---- ---- ----",
        Bird: "---- ---- ---- ----",
      },
      Desarrollo: {
        Kick: "x--- x--- x--- x---",
        SubBass: "--x- -x-- --x- -x--",
        CatSub: "---- x--- ---- x---",
        HatClosed: "-x-x -x-x -x-x -x-x",
        HatOpen: "---- --x- ---- --x-",
        Bubble: "--x- ---- -x-- ----",
        Cricket: "---- ---- x--- ----",
        Bird: "---- ---- ---- x---",
      },
      Climax: {
        Kick: "x--- x--- x--- x--x",
        SubBass: "--x- x-x- --x- x-x-",
        CatSub: "x--- --x- x--- --x-",
        HatClosed: "xxxx xxxx xxxx xxxx",
        HatOpen: "--x- --x- --x- --x-",
        Bubble: "--x- -x-- x--- -x--",
        Cricket: "x--- ---- x--- ----",
        Bird: "---- x--- ---- x---",
      },
      Desarrollo2: {
        Kick: "x--- x--- x--- x---",
        SubBass: "--x- -x-- --x- -x--",
        CatSub: "---- x--- ---- ----",
        HatClosed: "-x-x -x-x -x-x -x-x",
        HatOpen: "---- --x- ---- --x-",
        Bubble: "---- ---- -x-- ----",
        Cricket: "---- ---- x--- ----",
        Bird: "---- ---- ---- x---",
      },
      Cierre: {
        Kick: "x--- x--- x--- x---",
        SubBass: "---- --x- ---- --x-",
        CatSub: "---- ---- ---- ----",
        HatClosed: "--x- ---- --x- ----",
        HatOpen: "---- ---- ---- ----",
        Bubble: "---- ---- ---- ----",
        Cricket: "---- ---- ---- ----",
        Bird: "---- ---- ---- ----",
      },
    },
  },
  {
    name: "TRANCE",
    stages: {
      Inicio: {
        Kick: "x--- x--- x--- x---",
        SubBass: "--x- --x- --x- --x-",
        CatSub: "---- ---- ---- ----",
        HatClosed: "--x- --x- --x- --x-",
        HatOpen: "---- ---- x--- ----",
        Bubble: "---- -x-- ---- -x--",
        Cricket: "---- ---- ---- x---",
        Bird: "---- ---- x--- ----",
      },
      Desarrollo: {
        Kick: "x--- x--- x--- x---",
        SubBass: "--x- x-x- --x- x-x-",
        CatSub: "---- --x- ---- --x-",
        HatClosed: "-x-x -x-x -x-x -x-x",
        HatOpen: "---- --x- x--- --x-",
        Bubble: "--x- -x-- --x- -x--",
        Cricket: "---- x--- ---- x---",
        Bird: "---- ---- x--- ----",
      },
      Climax: {
        Kick: "x--- x--- x--- x--x",
        SubBass: "x-x- x-x- x-x- x-x-",
        CatSub: "--x- --x- --x- --x-",
        HatClosed: "xxxx xxxx xxxx xxxx",
        HatOpen: "--x- --x- x--- --x-",
        Bubble: "x-x- -x-x x-x- -x-x",
        Cricket: "x--- ---- x--- ----",
        Bird: "--x- --x- --x- --x-",
      },
      Desarrollo2: {
        Kick: "x--- x--- x--- x---",
        SubBass: "--x- x-x- --x- x-x-",
        CatSub: "---- ---- ---- --x-",
        HatClosed: "-x-x -x-x -x-x --x-",
        HatOpen: "---- --x- x--- ----",
        Bubble: "--x- -x-- --x- ----",
        Cricket: "---- ---- ---- x---",
        Bird: "---- ---- x--- ----",
      },
      Cierre: {
        Kick: "x--- x--- x--- x---",
        SubBass: "---- --x- ---- --x-",
        CatSub: "---- ---- ---- ----",
        HatClosed: "--x- ---- --x- ----",
        HatOpen: "---- ---- ---- ----",
        Bubble: "---- ---- ---- ----",
        Cricket: "---- ---- ---- ----",
        Bird: "---- ---- ---- ----",
      },
    },
  },
  {
    name: "DRUM AND BASS",
    stages: {
      Inicio: {
        Kick: "x--- ---- --x- ----",
        SubBass: "--x- x--- --x- x---",
        CatSub: "---- --x- ---- --x-",
        HatClosed: "x-x- x-x- x-x- x-x-",
        HatOpen: "---- ---- --x- ----",
        Bubble: "---- x--- ---- x---",
        Cricket: "--x- ---- --x- ----",
        Bird: "---- ---- x--- ----",
      },
      Desarrollo: {
        Kick: "x--- --x- --x- ----",
        SubBass: "--x- x-x- --x- x-x-",
        CatSub: "x--- ---- x--- ----",
        HatClosed: "xxxx x-x- xxxx x-x-",
        HatOpen: "---- --x- --x- --x-",
        Bubble: "--x- x--- --x- x---",
        Cricket: "x--- ---- x--- ----",
        Bird: "---- x--- ---- x---",
      },
      Climax: {
        Kick: "x--x --x- --x- -x--",
        SubBass: "x-x- x-x- x-x- x-x-",
        CatSub: "--x- --x- --x- --x-",
        HatClosed: "xxxx xxxx xxxx xxxx",
        HatOpen: "--x- --x- --x- --x-",
        Bubble: "x-x- x-x- x-x- x-x-",
        Cricket: "x--- --x- x--- --x-",
        Bird: "--x- ---- --x- ----",
      },
      Desarrollo2: {
        Kick: "x--- --x- --x- ----",
        SubBass: "--x- x-x- --x- x---",
        CatSub: "x--- ---- ---- ----",
        HatClosed: "xxxx x-x- xxxx x-x-",
        HatOpen: "---- --x- --x- ----",
        Bubble: "--x- x--- --x- ----",
        Cricket: "x--- ---- ---- ----",
        Bird: "---- x--- ---- ----",
      },
      Cierre: {
        Kick: "x--- ---- --x- ----",
        SubBass: "--x- ---- --x- ----",
        CatSub: "---- ---- ---- ----",
        HatClosed: "x-x- ---- x-x- ----",
        HatOpen: "---- ---- ---- ----",
        Bubble: "---- ---- ---- ----",
        Cricket: "---- ---- ---- ----",
        Bird: "---- ---- ---- ----",
      },
    },
  },
  {
    name: "DEMBOW",
    stages: {
      Inicio: {
        Kick: "x--- ---- -x-- ----",
        SubBass: "--x- ---- --x- ----",
        CatSub: "---- x--- ---- x---",
        HatClosed: "x-x- x-x- x-x- x-x-",
        HatOpen: "---- --x- ---- ----",
        Bubble: "--x- ---- x--- ----",
        Cricket: "---- x--- ---- x---",
        Bird: "---- ---- ---- ----",
      },
      Desarrollo: {
        Kick: "x--- -x-- -x-- ----",
        SubBass: "--x- x--- --x- x---",
        CatSub: "---- --x- ---- --x-",
        HatClosed: "x-x- xxxx x-x- xxxx",
        HatOpen: "---- --x- ---- -x--",
        Bubble: "--x- x--- x--- ----",
        Cricket: "--x- ---- --x- ----",
        Bird: "---- x--- ---- ----",
      },
      Climax: {
        Kick: "x--- -x-- -x-- -x--",
        SubBass: "--x- x-x- --x- x-x-",
        CatSub: "x--- ---- x--- ----",
        HatClosed: "xxxx x-x- xxxx x-x-",
        HatOpen: "---- -x-- ---- --x-",
        Bubble: "--x- x-x- x--- -x--",
        Cricket: "--x- x--- --x- ----",
        Bird: "---- --x- ---- --x-",
      },
      Desarrollo2: {
        Kick: "x--- -x-- -x-- ----",
        SubBass: "--x- x--- --x- ----",
        CatSub: "---- --x- ---- ----",
        HatClosed: "x-x- x-x- x-x- xxxx",
        HatOpen: "---- --x- ---- ----",
        Bubble: "--x- ---- x--- ----",
        Cricket: "---- x--- ---- ----",
        Bird: "---- ---- ---- ----",
      },
      Cierre: {
        Kick: "x--- ---- -x-- ----",
        SubBass: "--x- ---- --x- ----",
        CatSub: "---- ---- ---- ----",
        HatClosed: "x-x- ---- x-x- ----",
        HatOpen: "---- ---- ---- ----",
        Bubble: "---- ---- ---- ----",
        Cricket: "---- ---- ---- ----",
        Bird: "---- ---- ---- ----",
      },
    },
  },
];

function deepClone(value) {
  return JSON.parse(JSON.stringify(value));
}

export function normalizePattern16(pattern) {
  const compact = String(pattern || "")
    .replace(/\s+/g, "")
    .slice(0, 16);
  const bits = [];
  for (let i = 0; i < 16; i += 1) {
    const ch = compact[i] || "-";
    bits.push(ch === "-" ? "-" : "x");
  }
  return bits.join("").replace(/(.{4})/g, "$1 ").trim();
}

function normalizeStage(stage) {
  if (!stage || typeof stage !== "object") return {};
  const out = {};
  for (const [trackName, pattern] of Object.entries(stage)) {
    const cleanTrack = String(trackName || "").trim();
    if (!cleanTrack) continue;
    out[cleanTrack] = normalizePattern16(pattern);
  }
  return out;
}

function normalizeGenre(genre, index) {
  const nameRaw = String(genre?.name || "").trim();
  const name = nameRaw || `Genero ${index + 1}`;
  const stagesIn = genre?.stages && typeof genre.stages === "object" ? genre.stages : {};
  const stagesOut = {};
  for (const [stageNameRaw, stage] of Object.entries(stagesIn)) {
    const stageName = String(stageNameRaw || "").trim();
    if (!stageName) continue;
    stagesOut[stageName] = normalizeStage(stage);
  }
  if (!Object.keys(stagesOut).length) {
    const fallback = STAGE_ORDER[0] || "Inicio";
    stagesOut[fallback] = {};
  }
  return { name, stages: stagesOut };
}

function normalizePresetList(list) {
  if (!Array.isArray(list)) return [];
  const out = [];
  const seen = new Set();
  for (let i = 0; i < list.length; i += 1) {
    const row = normalizeGenre(list[i], i);
    const key = row.name.toLowerCase();
    if (seen.has(key)) continue;
    seen.add(key);
    out.push(row);
  }
  return out;
}

export async function loadGenrePresets() {
  try {
    const response = await fetchGenrePresetsRemote();
    const parsed = response?.presets;
    const normalized = normalizePresetList(parsed);
    if (normalized.length) return normalized;
  } catch (_) {
    // Fallback to built-in defaults if backend is unavailable.
  }
  return deepClone(GENRE_PRESETS);
}

export async function saveGenrePresets(presets) {
  const normalized = normalizePresetList(presets);
  const finalList = normalized.length ? normalized : deepClone(GENRE_PRESETS);
  const response = await saveGenrePresetsRemote(finalList);
  const persisted = normalizePresetList(response?.presets);
  return persisted.length ? persisted : finalList;
}

export function stageNamesForGenre(genre) {
  const names = Object.keys(genre?.stages || {});
  if (!names.length) return [STAGE_ORDER[0] || "Inicio"];

  const ordered = [];
  const seen = new Set();
  for (const stage of STAGE_ORDER) {
    if (names.includes(stage)) {
      ordered.push(stage);
      seen.add(stage);
    }
  }
  const extra = names
    .filter((name) => !seen.has(name))
    .sort((a, b) => a.localeCompare(b, "es", { sensitivity: "base" }));
  return ordered.concat(extra);
}
