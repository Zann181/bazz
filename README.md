# BAZZ
Modular Real-Time DSP Sequencer and Audio Control System

BAZZ is a Linux-focused audio engineering project for building and testing real-time DSP workflows.
It combines a Faust synthesis engine, a C++ control server, and a web UI into a single modular system.

The project is designed for:

- Real-time synthesis and sequencing
- OSC-based control and synchronization
- Robust DSP/UI integration
- Runtime monitoring in Linux audio environments

## System Architecture

BAZZ is structured as three cooperating layers:

1. DSP Engine (Faust)
Implements synthesis modules, sequencer logic, and audio routing.

2. Control Server (C++)
Handles OSC I/O, route mapping, state synchronization, and HTTP/WebSocket/SSE APIs.

3. Web Interface (Vanilla JS + CSS)
Provides transport controls, step sequencing, mixer access, and live system status.

```text
Web UI
(WebSocket / SSE / HTTP)
        |
        v
TR Control Server (C++)
State Sync + OSC Routing + Health API
        |
        v
DSP Engine (Faust)
Synthesis + Sequencer + Mixer
        |
        v
ALSA Audio Output
```

## Core Capabilities

### Modular Sequencing

- 16-step pattern sequencing
- Per-step gate, velocity, accent, and CV lanes
- Global transport with BPM and play/stop control
- Multi-track routing into instrument modules

### Real-Time DSP

The Faust engine includes per-voice synthesis and shared mixing/master controls.
Current voices include:

- Kick
- HatClosed
- HatOpen
- Bubble
- Cricket
- Bird
- Vocal
- SubBass
- CatSub

### OSC Control and Synchronization

- Bidirectional OSC communication between server and DSP
- Runtime route discovery and dynamic mapping
- Continuous refresh plus periodic full resync to correct drift
- Single source of truth for UI and DSP state

### Runtime Reliability

- Health endpoints for sync and system telemetry
- Multi-transport UI layer (`WebSocket`, `SSE`, HTTP fallback)
- Startup bootstrap + forced snapshot for deterministic UI state
- Optional real-time scheduling and performance governor helpers

## Quick Start

From this project directory:

```bash
cd /home/motaz/faust_projects/sintetizador/bazz
```

Run DSP standalone:

```bash
./run_bazz.sh
```

Run full stack (DSP + TR server + UI):

```bash
./apps/tr/scripts/run_full.sh
```

Run server only:

```bash
./apps/tr/scripts/build_server.sh
./apps/tr/scripts/run_server.sh
```

## Useful Runtime Options

```bash
# Switch Faust backend
FAUST_TOOL=faust2alsa ./run_bazz.sh

# Select ALSA device
ALSA_DEVICE=hw:1 ./run_bazz.sh

# Change OSC input port
OSC_PORT=5511 ./run_bazz.sh

# Increase audio buffer stability
DSP_BUFFER=1024 DSP_PERIODS=3 ./run_bazz.sh

# Disable outgoing OSC telemetry
XMIT_MODE=0 ./run_bazz.sh
```

## Repository Structure

```text
bazz/
├─ bazz-main.dsp
├─ bazz-main.cpp
├─ bazz-main.dsp.json
├─ run_bazz.sh
├─ BAZZ_TECNICO_ARQUITECTURA_Y_FLUJO.md
├─ apps/
│  └─ tr/
│     ├─ server/
│     ├─ web/
│     ├─ scripts/
│     └─ systemd/
└─ audio_tools/
```

## Technology Stack

DSP:

- Faust

Backend:

- C++
- OSC
- HTTP/WebSocket/SSE

Frontend:

- JavaScript (modular vanilla)
- CSS (layered component/theme approach)

System:

- Linux
- ALSA
- Optional RT scheduling workflows

## Project Scope

BAZZ is used as a practical platform to study and iterate on:

- Real-time audio software architecture
- Sequencer and synthesis design
- DSP-to-UI control consistency
- Operational behavior under Linux runtime constraints
