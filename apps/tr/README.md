# Bazz TR App

Aplicacion modular estilo TR-8S para `bazz-main.dsp`.

## Estructura

- `server/`: servidor C++ modular (OSC bidireccional + API HTTP).
- `web/`: frontend TR (vanilla JS modular + CSS por capas).
- `scripts/`: build y run.

## API

- `GET /api/schema`
- `GET /api/state`
- `GET /api/events` (SSE tiempo real)
- `GET /api/ws` (WebSocket realtime bidireccional)
- `POST /api/set`
- `POST /api/batch`
- `POST /api/resync` (fuerza resync completo de rutas/estado OSC)
- `GET /api/routes`
- `GET /api/health`
- `GET /api/clock` (reloj monotonic RAW + divisiones musicales)

`/api/health` ahora incluye `system` con:
- `cpu_pct`, `load1/load5/load15`
- `mem_*` y `swap_*`
- `temp_c` + `throttled_*` (si existe `vcgencmd`)

## Ejecutar (solo servidor)

Desde `/home/motaz/faust_projects`:

```bash
./sintetizador/bazz/apps/tr/scripts/run_server.sh
```

Nota: para que el mapeo inicial llegue a `ready`, el DSP debe estar ejecutandose con telemetria OSC saliente (`-xmit 1` o `-xmit 2`) y `desthost/outport` apuntando al `OSC_RECV_PORT` del server.

Variables utiles:

```bash
HTTP_PORT=8080
OSC_HOST=127.0.0.1
OSC_PORT=5510
OSC_RECV_PORT=7001
SCHEMA_FILE=/home/motaz/faust_projects/sintetizador/bazz/bazz-main.dsp.json
BOOTSTRAP_MS=4000
REFRESH_MS=500
REFRESH_CHUNK=24
FULL_RESYNC_COOLDOWN_MS=2500
FULL_RESYNC_INTERVAL_MS=16000
STARTUP_SETTLE_MS=350
```

## Ejecutar completo (DSP + servidor)

```bash
./sintetizador/bazz/apps/tr/scripts/run_full.sh
```

Variables utiles:

```bash
FAUST_TOOL=faust2alqt
ALSA_DEVICE=hw:0
OSC_PORT=5510
OSC_RECV_PORT=7001
PIPEWIRE_TAKEOVER=1
RT_MODE=1
DSP_RTPRIO=70
SERVER_RTPRIO=50
RT_SET_GOVERNOR=1
RT_GOVERNOR_TARGET=performance
RT_SET_SCHED_RUNTIME=1
RT_RESTORE_ON_EXIT=1
DSP_SR=92000
DSP_BUFFER=1024
DSP_PERIODS=3
```

`run_full.sh` ahora intenta preparar perfil RT automaticamente:
- governor CPU a `performance`
- `kernel.sched_rt_runtime_us=-1`
- `SCHED_FIFO` para DSP/server (si el usuario tiene permisos)

## Frontend

UI tablet-first, modular y performance-only (2 pestañas):

- `Pattern`: Play/BPM + pad 6x16 + `Gate` por instrumento en columna izquierda + drawer Accent/CV.
- `Modules`: variables separadas por instrumento en modulos.

La topbar incluye panel `SYS` en tiempo real con:
- estado de sync (`SYNC`)
- CPU
- RAM
- SWAP
- temperatura
- throttling termico/energia

## Systemd (servicio + analisis)

Plantillas listas en `systemd/`:
- `bazz-tr.service`: arranque continuo del stack completo (`run_full.sh`).
- `bazz-analysis.service`: snapshot de analisis del sistema.
- `bazz-analysis.timer`: ejecuta snapshot cada 15s.

Instalacion recomendada como **user service**:

```bash
mkdir -p ~/.config/systemd/user
cp /home/motaz/faust_projects/sintetizador/bazz/apps/tr/systemd/bazz-tr.service ~/.config/systemd/user/
cp /home/motaz/faust_projects/sintetizador/bazz/apps/tr/systemd/bazz-analysis.service ~/.config/systemd/user/
cp /home/motaz/faust_projects/sintetizador/bazz/apps/tr/systemd/bazz-analysis.timer ~/.config/systemd/user/

systemctl --user daemon-reload
systemctl --user enable --now bazz-tr.service
systemctl --user enable --now bazz-analysis.timer
```

Verificacion:

```bash
systemctl --user status bazz-tr.service
systemctl --user status bazz-analysis.timer
journalctl --user -u bazz-tr.service -f
cat /home/motaz/faust_projects/sintetizador/bazz/apps/tr/runtime/analysis/latest.txt
```

Importante:
- `run_full.sh` ahora usa lock de instancia unica.
- Si `bazz-tr.service` esta corriendo, una ejecucion manual de `run_full.sh` aborta con mensaje de lock.
- Para operar con service: `systemctl --user restart bazz-tr.service`.

## Notas tecnicas

- El servidor parsea `bazz-main.dsp.json` y mapea rutas runtime OSC por firma de tokens.
- Se usa OSC bidireccional (`/desthost`, `/destport`, `/xmit`, `/hello`) para sincronizar `StepIdx` y estado (bootstrap con `xmit=2`, luego modo eficiente `xmit=1`).
- El servidor HTTP arranca inmediatamente y el bootstrap OSC corre en segundo plano para reducir latencia de inicio de la UI.
- Al inicio, el servidor construye mapa de rutas y ejecuta `full resync` consultando rutas mapeadas + rutas OSC observadas para alinear UI con el estado real del DSP.
- Al finalizar el primer `full resync`, se emite un `snapshot` WS forzado para refrescar botones/perillas de la interfaz con el estado real recibido por OSC.
- El servidor refresca estado real con `/get` en bloques (`REFRESH_MS` + `REFRESH_CHUNK`) y ejecuta `full resync` periódico en intervalo configurable para corregir derivas sin alto consumo.
- `scripts/build_server.sh` compila de forma incremental (solo recompila/relinca cuando hay cambios en fuentes o headers).
- La UI prioriza `WebSocket` (`/api/ws`) para estado/comandos, mantiene `SSE` (`/api/events`) como compatibilidad y usa polling como fallback.
- `transport.play` es virtual con fuente única en ruta global `Transport/Play`.
- `transport.bpm` usa ruta global si existe; fallback a rutas BPM por pista.
