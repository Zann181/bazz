#!/usr/bin/env python3
"""
Generic HID raw bridge.

Reads /dev/hidrawN and prints MIDI-like CC events in the same text format used by midi_led.py:
  "<cc> <val>    TX: <status_bin8> <cc_bin7> <val_bin7>"
or with source prefix:
  "hid:/dev/hidrawN <cc> <val>    TX: ..."

This allows the TR server to parse and map controls from HID devices that do not expose ALSA MIDI ports.
"""

import argparse
import os
import sys
import time

try:
    import hid  # type: ignore
except Exception:
    hid = None


def clamp(v, lo, hi):
    return lo if v < lo else hi if v > hi else v


def b7(v):
    return format(v & 0x7F, "07b")


def b8(v):
    return format(v & 0xFF, "08b")


def open_hidraw(path):
    while True:
        try:
            return os.open(path, os.O_RDONLY | os.O_NONBLOCK)
        except OSError as ex:
            print(f"waiting hid {path}: {ex}", file=sys.stderr, flush=True)
            time.sleep(0.5)

def parse_int_id(text):
    raw = str(text).strip().lower()
    if raw.startswith("0x"):
        return int(raw, 16)
    if any(ch in "abcdef" for ch in raw):
        return int(raw, 16)
    return int(raw, 10)

def open_hidapi_by_vidpid(vid, pid):
    if hid is None:
        raise RuntimeError("python hid module is required for --vid/--pid mode")

    while True:
        try:
            found = hid.enumerate(vid, pid)
        except Exception as ex:
            print(f"hid enumerate error vidpid {vid:04x}:{pid:04x}: {ex}", file=sys.stderr, flush=True)
            time.sleep(0.5)
            continue

        if not found:
            print(f"waiting hid vidpid {vid:04x}:{pid:04x}", file=sys.stderr, flush=True)
            time.sleep(0.5)
            continue

        for row in found:
            path = row.get("path")
            if not path:
                continue
            try:
                dev = hid.device()
                dev.open_path(path)
                dev.set_nonblocking(False)
                return dev
            except Exception as ex:
                print(f"hid open_path failed {vid:04x}:{pid:04x}: {ex}", file=sys.stderr, flush=True)
                time.sleep(0.2)

        time.sleep(0.5)


def emit_event(source, cc, value):
    cc7 = clamp(int(cc), 0, 127)
    val7 = clamp(int(value), 0, 127)
    status = 0xB0
    print(f"{source} {cc7} {val7}    TX: {b8(status)} {b7(cc7)} {b7(val7)}", flush=True)


def main():
    ap = argparse.ArgumentParser(description="Generic HID raw bridge")
    ap.add_argument("--device", help="hidraw device path, e.g. /dev/hidraw3")
    ap.add_argument("--vid", help="USB vendor id, hex or decimal, e.g. 17cc")
    ap.add_argument("--pid", help="USB product id, hex or decimal, e.g. 2305")
    ap.add_argument("--source", help="custom source label for emitted events")
    ap.add_argument("--report-size", type=int, default=64, help="max bytes per read")
    args = ap.parse_args()

    device = str(args.device or "").strip()
    has_device = bool(device)
    has_vidpid = bool(args.vid and args.pid)
    if has_device == has_vidpid:
        print("use either --device /dev/hidrawN OR --vid + --pid", file=sys.stderr)
        return 2

    report_size = clamp(int(args.report_size), 8, 1024)
    if has_device:
        if not device.startswith("/dev/hidraw"):
            print("invalid --device, expected /dev/hidrawN", file=sys.stderr)
            return 2
        source = str(args.source).strip() if args.source else f"hid:{device}"
        mode = "hidraw"
        print(f"listening on {source}", file=sys.stderr, flush=True)
    else:
        try:
            vid = clamp(parse_int_id(args.vid), 0, 0xFFFF)
            pid = clamp(parse_int_id(args.pid), 0, 0xFFFF)
        except Exception as ex:
            print(f"invalid --vid/--pid: {ex}", file=sys.stderr)
            return 2
        source = str(args.source).strip() if args.source else f"hid:vidpid:{vid:04x}:{pid:04x}"
        mode = "hidapi"
        print(f"listening on {source} (hidapi {vid:04x}:{pid:04x})", file=sys.stderr, flush=True)

    prev = bytearray()

    while True:
        if mode == "hidraw":
            fd = open_hidraw(device)
            try:
                while True:
                    try:
                        data = os.read(fd, report_size)
                    except BlockingIOError:
                        time.sleep(0.004)
                        continue
                    except OSError as ex:
                        print(f"hid read error {source}: {ex}", file=sys.stderr, flush=True)
                        break

                    if not data:
                        time.sleep(0.004)
                        continue

                    cur = bytearray(data)
                    size = max(len(cur), len(prev))
                    for i in range(size):
                        now = cur[i] if i < len(cur) else 0
                        old = prev[i] if i < len(prev) else 0
                        if now == old:
                            continue
                        emit_event(source, i, now)
                    prev = cur
            finally:
                try:
                    os.close(fd)
                except OSError:
                    pass
                time.sleep(0.2)
        else:
            dev = None
            try:
                dev = open_hidapi_by_vidpid(vid, pid)
                while True:
                    try:
                        data = dev.read(report_size, timeout_ms=50)
                    except Exception as ex:
                        print(f"hidapi read error {source}: {ex}", file=sys.stderr, flush=True)
                        break

                    if not data:
                        continue

                    cur = bytearray(data)
                    size = max(len(cur), len(prev))
                    for i in range(size):
                        now = cur[i] if i < len(cur) else 0
                        old = prev[i] if i < len(prev) else 0
                        if now == old:
                            continue
                        emit_event(source, i, now)
                    prev = cur
            finally:
                if dev is not None:
                    try:
                        dev.close()
                    except Exception:
                        pass
                time.sleep(0.2)


if __name__ == "__main__":
    sys.exit(main())
