# Bazz
cd /home/motaz/faust_projects
./sintetizador/bazz/apps/tr/scripts/run_full.sh

## Archivos
- `bazz-main.dsp`: patch principal de Bazz.
- `run_bazz.sh`: compila y ejecuta Bazz en ALSA.

## Como correrlo
Desde la raiz del proyecto (`/home/motaz/faust_projects`):

```bash
./sintetizador/bazz/run_bazz.sh
```

El script compila `bazz-main.dsp` y ejecuta automaticamente el binario generado (`bazz-main` o `bazz` segun el wrapper de Faust).
Por defecto ahora arranca con OSC bidireccional (`xmit=1`, `desthost=127.0.0.1`, `outport=7001`) para facilitar sync con la interfaz TR.

Opciones utiles:

```bash
# Cambiar herramienta Faust (sin GUI, por ejemplo)
FAUST_TOOL=faust2alsa ./sintetizador/bazz/run_bazz.sh

# Cambiar dispositivo ALSA
ALSA_DEVICE=hw:1 ./sintetizador/bazz/run_bazz.sh

# Cambiar puerto OSC
OSC_PORT=5511 ./sintetizador/bazz/run_bazz.sh

# Subir buffer ALSA para evitar cortes
DSP_BUFFER=1024 DSP_PERIODS=3 ./sintetizador/bazz/run_bazz.sh

# Forzar modo standalone sin telemetria OSC saliente
XMIT_MODE=0 ./sintetizador/bazz/run_bazz.sh
```

## App TR modular (OSC bidireccional)

Nueva app en:

- `sintetizador/bazz/apps/tr`

Build del servidor:

```bash
./sintetizador/bazz/apps/tr/scripts/build_server.sh
```

Correr solo servidor TR (espera DSP OSC en `OSC_PORT`):

```bash
./sintetizador/bazz/apps/tr/scripts/run_server.sh
```

Correr stack completo (DSP + servidor TR) recomendado para sincronizacion estable DSP/UI:

```bash
./sintetizador/bazz/apps/tr/scripts/run_full.sh
```
