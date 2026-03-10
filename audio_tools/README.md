# Audio Realtime Monitor (standalone)

This tool is separate from the main Bazz runtime.
It captures live audio input (including monitor/loopback sources), plots time + frequency in real time, estimates BPM, and can record WAV.

## Files
- `audio_realtime_monitor.py`
- `requirements.txt`

## Install
From project root:

```bash
python3 -m venv .venv-audio-tools
source .venv-audio-tools/bin/activate
pip install -r sintetizador/bazz/audio_tools/requirements.txt
```

## Find your monitor source (headphones output)
List devices seen by PortAudio:

```bash
python sintetizador/bazz/audio_tools/audio_realtime_monitor.py --list-devices
```

On Linux/PipeWire/PulseAudio, the output monitor often contains `monitor` in the name.
You can also inspect sources with:

```bash
pactl list short sources
```

## Run
Default device:

```bash
python sintetizador/bazz/audio_tools/audio_realtime_monitor.py
```

Choose device by index:

```bash
python sintetizador/bazz/audio_tools/audio_realtime_monitor.py --device 5
```

Choose device by substring:

```bash
python sintetizador/bazz/audio_tools/audio_realtime_monitor.py --device monitor
```

Enable recording from startup:

```bash
python sintetizador/bazz/audio_tools/audio_realtime_monitor.py --device monitor --record --record-path /tmp/capture.wav
```

## Runtime keys
- `r`: toggle recording on/off
- `q`: quit window

Recorded audio is mono 16-bit WAV.

## Channel troubleshooting
If the graph is flat at zero, your signal may be on a different input channel.

- Default behavior now auto-selects the loudest channel.
- To force one channel: `--channel N`
- To open/scan more channels: `--stream-channels 64 --scan-channels 64`

Example:

```bash
python sintetizador/bazz/audio_tools/audio_realtime_monitor.py --device monitor --stream-channels 64 --scan-channels 64
```

## Notes
- BPM is estimated from amplitude envelope autocorrelation and is approximate.
- For stable BPM, use clear rhythmic material and a monitor source with enough level.
