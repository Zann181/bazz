# BAZZ: Arquitectura Tecnica, Interaccion y Flujo de Escalado

Este documento describe el proyecto Bazz de extremo a extremo, con foco en:

- Como funciona internamente.
- Como interactuan DSP, servidor y UI.
- Como operarlo en modo manual y con `systemd`.
- Como observar estado real del sistema.
- Como escalarlo sin perder estabilidad de audio en tiempo real.

## 1. Vision General

Bazz es un sistema de sintesis/secuenciador en tres capas:

1. DSP (Faust): genera audio, expone parametros por OSC.
2. Bridge/Server (C++): conecta OSC <-> HTTP/WS/SSE, mantiene estado sincronizado.
3. Frontend (Web modular): interfaz tipo TR, envia comandos y visualiza estado real.

Flujo macro:

```text
UI (Browser)
  |  WS/SSE/HTTP
  v
TR Server (C++ / CivetWeb)
  |  OSC UDP
  v
DSP Faust (bazz-main)
  |  audio ALSA
  v
Salida de audio
```

## 2. Estructura del Proyecto

Rutas clave:

- `sintetizador/bazz/bazz-main.dsp`
- `sintetizador/bazz/bazz-main.dsp.json`
- `sintetizador/bazz/run_bazz.sh`
- `sintetizador/bazz/apps/tr/scripts/run_full.sh`
- `sintetizador/bazz/apps/tr/server/`
- `sintetizador/bazz/apps/tr/web/`
- `sintetizador/bazz/apps/tr/systemd/`

Componentes principales del server:

- `main.cpp`: arranque, hilos, bootstrap, refresh, resync.
- `faust_json_schema.*`: parser del JSON de Faust.
- `control_registry.*`: estado, coercion de valores, write/read de controles.
- `route_matcher.*`: mapeo de rutas OSC runtime.
- `http_api.*`: REST, WS, SSE, health, MIDI, peripheral config.
- `osc_client.*`, `osc_receiver.*`, `osc_codec.*`: transporte OSC UDP.

Componentes principales del frontend:

- `web/js/app.js`: bootstrap UI, topbar, MIDI map mode, timers de health.
- `web/js/realtime.js`: WS principal + SSE fallback + polling fallback.
- `web/js/store.js`: estado local, seq-aware, optimistic updates, rollback.
- `web/js/transport.js`: play/bpm/steps, presets de genero/estado.
- `web/js/step-grid.js`: secuenciador 16 pasos.
- `web/js/sound.js`: panel modular de controles por instrumento.

## 3. Capa DSP (Faust)

Archivo principal: `bazz-main.dsp`.

Contiene:

- Transporte global: `Play`, `BPM`, `StepIdx`.
- Secuenciador por tracks de 16 pasos (gate/velocity/accent/cv).
- Bloques de instrumentos: Kick, HatClosed, HatOpen, Bubble, Cricket, Bird, SubBass, CatSub, Vocal.
- Mixer y Master.
- `process = safeOut <: _, _;` (salida stereo duplicada desde mono procesado).

Namespaces OSC (via direcciones Faust):

- `v:[0]Transport`
- `v:[1]Sequencer`
- `v:[2]Instruments`
- `v:[3]Mixer`
- `v:[4]Master`

Detalles operativos:

- El DSP corre con OSC bidireccional (`-xmit 1` normalmente).
- El server fuerza momentos de `xmit=2` durante resync para recuperar estado completo.
- Sample rate por defecto de `run_full.sh`: `DSP_SR=92000`.

## 4. Capa Server (C++)

### 4.1 Responsabilidad central

El server es la fuente de verdad compartida entre UI y DSP:

- Carga schema Faust (`bazz-main.dsp.json`).
- Construye catalogo de controles.
- Descubre/mapea rutas runtime OSC reales.
- Publica estado en REST/WS/SSE.
- Acepta comandos de UI y los traduce a OSC.
- Mantiene salud de sincronizacion (`ready`/`degraded`).

### 4.2 Modelo de Control

Cada control (`ControlDef`) tiene:

- `id`, `label`, `shortname`, `ui_type`.
- `kind` (`bool|int|float`) y limites (`min/max/step/init`).
- `rw` (escribible o no).
- `module`, `track`.
- `address_json` (schema) y `address_runtime` (ruta real detectada).

Tambien existen virtuales:

- `transport.play` (rw)
- `transport.bpm` (rw)
- `transport.step_idx` (ro)

Estas virtuales abstraen diferencias de rutas reales entre versiones del DSP.

### 4.3 Mapeo de Rutas Runtime

Problema: rutas OSC runtime pueden variar respecto al JSON.

Solucion:

1. `RouteMatcher` usa matching exacto y por firma de tokens.
2. Se generan variantes de ruta (`/v:` y `_v:`, con y sin primer segmento).
3. Si llega OSC nuevo no mapeado, se intenta auto-bind incremental.

Esto evita romper UI cuando cambia formato de path en Faust.

### 4.4 Estado de Sync

`SyncState` incluye:

- `status`: `ready` o `degraded`.
- `mapped_controls` / `total_controls`.
- `missing_routes`: controles sin ruta runtime.
- `mapping_revision`.
- `blocked_virtual`: virtuales temporalmente no disponibles.

Criterio:

- `ready` cuando no hay faltantes relevantes.
- `degraded` cuando faltan rutas o bindings virtuales.

### 4.5 Hilos y Ciclos Internos

Hilos importantes en `main.cpp`:

1. Hilo OSC receiver:
   - recibe UDP OSC desde DSP.
   - actualiza estado.
   - intenta auto-bind de rutas nuevas.
   - emite `delta` por WS si hubo cambios.

2. Hilo bootstrap:
   - espera `bootstrap_ms`.
   - aplica mapping inicial.
   - replay de mensajes OSC acumulados en arranque.
   - hace `full state sync` con `/get` por chunks.
   - emite snapshot forzado al final.

3. Hilo refresh:
   - refresco periodico (`refresh_ms`).
   - prioridad a Gate/Step para interfaz responsiva.
   - full resync por:
     - flag manual (`/api/resync`)
     - intervalo (`full_resync_interval_ms`)
     - estado degradado + cooldown.

### 4.6 Contrato API

GET:

- `/api/schema`
- `/api/state`
- `/api/routes`
- `/api/health`
- `/api/clock`
- `/api/peripherals`
- `/api/midi/devices`
- `/api/midi/state`
- `/api/events` (SSE)

POST:

- `/api/set`
- `/api/batch`
- `/api/resync`
- `/api/peripherals/select`
- `/api/midi/select`
- `/api/midi/learn/start`
- `/api/midi/learn/stop`
- `/api/midi/mapping/set`
- `/api/midi/mapping/delete`
- `/api/dsp/export-cpp`

WS:

- Endpoint: `/api/ws`
- Inbound:
  - `{type:"set", id, value, request_id}`
  - `{type:"batch", commands:[...], request_id}`
- Outbound:
  - `snapshot`
  - `delta`
  - `ack`
  - `midi`

SSE:

- `/api/events` emite snapshot completo al cambiar `seq`.
- Si no hay cambios, manda ping keepalive.

### 4.7 Health y Estado Real de Sistema

`/api/health` incluye:

- Sync del servicio (`status`, `mapped`, `missing`, `mapping_revision`).
- Ultimo comando entrante/saliente OSC.
- `system`:
  - CPU (`cpu_pct`, load averages)
  - Memoria (`mem_*`)
  - Swap (`swap_*`)
  - Temperatura y throttling (`vcgencmd`, cuando existe).

Esto alimenta el panel superior `SYS` del frontend.

## 5. Capa Frontend (Web)

### 5.1 Patrón de sincronizacion

`realtime.js` implementa estrategia robusta:

1. WebSocket primario.
2. Si falla WS, cae a SSE.
3. Si no hay WS/SSE, polling HTTP.

Adicionalmente:

- optimistic updates (UI responde instantaneo).
- timeout de ack WS (rollback si no confirma).
- reconcile periodico para corregir drift.
- buffer de controles numericos para no saturar red/OSC.

### 5.2 Store y Consistencia

`store.js`:

- Mantiene `state`, `virtual`, `sync`, `seq`.
- Solo acepta snapshots/deltas validos por `seq`.
- Bloquea escritura de controles no mapeados en degradado.
- Maneja `pending` con TTL para cambios optimistas.

Regla importante:

- Si `sync` esta degradado y un control no tiene ruta, la UI no debe escribirlo.

### 5.3 Interaccion de Usuario

Topbar:

- Estado sync (`ready/degraded`).
- RX de ultimo comando.
- Panel `SYS` con CPU/RAM/SWAP/TEMP/THROTTLE.
- Controles de periféricos.
- Controles MIDI + mapping.

Pantallas:

- `Pattern`: transporte + secuenciador por pasos.
- `Modules`: controles detallados por instrumento/mixer/master.

MIDI:

- Learn mode.
- Mapeo fuente (`cc:ch:ctrl` o `note:ch:note`) -> `control_id`.
- Eventos MIDI tambien se difunden por WS para feedback visual.

## 6. Flujo End-to-End de Arranque

### 6.1 `run_full.sh` (stack completo)

Orden real:

1. Lock de instancia unica.
2. Limpieza de procesos previos (`tr_server`, `bazz-main`, `bazz`).
3. Tuning RT (si hay permisos):
   - governor `performance`
   - `sched_rt_runtime_us=-1`
   - `SCHED_FIFO` para DSP/server.
4. Build incremental DSP (si hace falta).
5. Build incremental server (si hace falta).
6. Arranque server.
7. Arranque DSP.
8. Espera al PID del server.

Consecuencia operativa:

- Si el server muere (`Killed`), el script termina y ejecuta cleanup.
- Cleanup mata DSP y restaura estado (pipewire/tuning/lock).

### 6.2 Bootstrap de sincronizacion (dentro del server)

Secuencia:

1. `desthost/destport` hacia el receiver del server.
2. `xmit=2` y `/hello`.
3. Buffer de mensajes OSC durante ventana bootstrap.
4. Mapping inicial de rutas.
5. Replay del buffer.
6. Full sync por `/get` chunked.
7. Snapshot WS forzado.

Objetivo:

- Que la UI quede alineada al estado real del DSP, no solo al init del JSON.

## 7. Operacion: Manual vs systemd

## 7.1 Manual (sesion actual)

```bash
cd /home/motaz/faust_projects
./sintetizador/bazz/apps/tr/scripts/run_full.sh
```

Se queda en foreground y vive mientras viva el server.

## 7.2 systemd user service (recomendado para continuidad)

Unidades:

- `bazz-tr.service`: stack completo.
- `bazz-analysis.service`: snapshot de analisis.
- `bazz-analysis.timer`: cada 15s.

Activar:

```bash
systemctl --user enable --now bazz-tr.service
systemctl --user enable --now bazz-analysis.timer
```

Desactivar:

```bash
systemctl --user disable --now bazz-tr.service
systemctl --user disable --now bazz-analysis.timer
```

Monitoreo:

```bash
systemctl --user status bazz-tr.service
journalctl --user -u bazz-tr.service -f
cat /home/motaz/faust_projects/sintetizador/bazz/apps/tr/runtime/analysis/latest.txt
```

Nota:

- No ejecutar `run_full.sh` manual si `bazz-tr.service` ya esta activo.

## 8. Analisis de Rendimiento en Tiempo Real

El sistema ya integra dos niveles:

1. Online en UI (topbar `SYS`): lectura continua de `/api/health`.
2. Offline por timer (`bazz-analysis.timer`): snapshots para diagnostico historico.

Script de snapshot:

- `capture_analysis_snapshot.sh`
- recoge: `systemctl`, `vmstat`, `free`, `ps -eLo`, `systemd-cgtop`, `vcgencmd`.

Esto cubre los indicadores criticos de audio RT:

- picos CPU/hilos
- memoria y swap
- I/O indirecto
- temperatura/throttling
- competencia por cgroups/servicios

## 9. Riesgos Actuales y Cuellos de Botella

1. Fragilidad de rutas OSC entre versiones del DSP.
2. Dependencia de sincronizacion en `xmit/outport` correctos.
3. Si muere el server, cae todo el stack (por diseño actual de `run_full.sh`).
4. Falta de suite formal de tests de contrato API/WS.
5. Concurrencia sensible (mutex global en server) al crecer features.

## 10. Plan de Escalado Tecnico

### Fase 1: Estabilidad y Observabilidad (inmediata)

1. Congelar contrato JSON de `schema/state/delta/ack`.
2. Agregar tests de integracion WS/REST.
3. Agregar alertas simples en UI para:
   - `sync degraded` sostenido
   - `cpu/temp/throttle` sobre umbral N segundos.
4. Registrar metricas de latencia de comando:
   - tiempo UI -> ack
   - tiempo OSC in -> delta out.

### Fase 2: Modularidad y Mantenibilidad

1. Separar `http_api.cpp` en modulos:
   - core state
   - peripherals
   - MIDI
   - observability.
2. Centralizar config en archivo versionado (`.env` o `config.json`).
3. Versionar schema de controles (hash/version) para compatibilidad UI.

### Fase 3: Performance y RT avanzado

1. Prioridad RT afinada por hilo critico (DSP callback primero).
2. Afinidad CPU para aislar hilos de audio/control.
3. Reducir lock contention en server (snapshot immutable + colas).
4. Opcional: canal binario para telemetria de alta frecuencia.

### Fase 4: Escala funcional

1. Multiples engines DSP o presets dinamicos.
2. Persistencia de sesiones/proyectos.
3. Control remoto multi-cliente con arbitraje.
4. Export/import de mappings MIDI y escenas.

## 11. Guia de Desarrollo para Nuevas Features

Checklist antes de merge:

1. Definir si el control es real (DSP) o virtual (server).
2. Confirmar ruta OSC estable y variantes.
3. Exponer en `schema` con metadata correcta.
4. Validar write path:
   - REST
   - WS
   - MIDI mapping (si aplica).
5. Verificar `sync`:
   - que no quede bloqueado en degraded por ese cambio.
6. Medir impacto en refresh/resync.
7. Probar con `run_full.sh` y con `bazz-tr.service`.

## 12. Troubleshooting Rapido

### Caso: `SYNC DEGRADED` permanente

Verificar:

1. DSP arrancado con `-xmit 1` o `-xmit 2`.
2. `desthost/outport` apuntan al `OSC_RECV_PORT` del server.
3. Puertos:
   - DSP OSC in = `OSC_PORT` (default 5510)
   - Server OSC recv = `OSC_RECV_PORT` (default 7001)

### Caso: proceso server termina en `Killed`

Efecto esperado:

- `run_full.sh` sale y apaga DSP en cleanup.

Acciones:

1. Revisar `journalctl --user -u bazz-tr.service -n 200`.
2. Revisar memoria/OOM y limites del sistema.
3. Lanzar en manual y observar logs vivos del server.

### Caso: audio no inicia (`ALSA busy`)

Acciones:

1. `run_full.sh` ya intenta takeover de PipeWire y fallback de device.
2. Revisar dispositivo guardado en `~/.bazz-tr-device`.
3. Probar `ALSA_DEVICE=hw:0`.

### Caso: UI y DSP desalineados tras cambios grandes

Acciones:

1. Boton `Sync DSP/UI`.
2. `POST /api/resync`.
3. Reinicio controlado del servicio:
   - `systemctl --user restart bazz-tr.service`

## 13. Conclusiones Tecnicas

La arquitectura actual de Bazz es solida para evolucionar porque ya tiene:

- separacion clara DSP / bridge / UI
- sync basado en eventos con fallback
- observabilidad integrada de sistema
- operacion reproducible con `systemd`

Para escalar sin regressions, el eje clave es formalizar contratos (API/WS/schema), cubrir con tests de integracion y seguir priorizando estabilidad RT (CPU pico, latencia, throttling, swap).
