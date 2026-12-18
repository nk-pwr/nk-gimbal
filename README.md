# NᵏGimbal (`nk-gimbal`)

> **Open-source BLE control protocol & lightweight C++/Python builders for 3-axis camera gimbals and focus motors.**  
> Part of the **Nᵏ** hardware ecosystem (alongside **NᵏFOCut**).

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

[简体中文](README.zh-CN.md)

---

## Why NᵏGimbal?

Most open-source gimbal control projects rely on a **wired 1 Mbps CAN bus** (requiring custom cables, CAN transceivers, and external power), or focus on browser-only dashboards.

**NᵏGimbal** provides a **pure wireless BLE** solution verified against 978 real-world HCI capture frames (100% CRC-8 & CRC-16 verified, unencrypted GATT link):

- **Zero extra hardware**: Connect directly from ESP32, macOS, Linux, Windows, or mobile over Bluetooth Low Energy.
- **Gimbal + Focus Motor in one protocol**:
  - 3-axis virtual joystick speed control (`Pitch / Roll / Yaw`)
  - One-key gimbal recenter
  - **Focus motor absolute position control (`0–4095`)** — ideal for LiDAR, AI vision tracking, or wireless follow-focus integration
  - Keep-alive heartbeat frame
- **Zero-dependency builders**:
  - Single-header **C++** (`cpp/nk_gimbal_ble.h`) for ESP32-S3 / embedded MCUs
  - Pure **Python** (`python/nk_gimbal_ble.py`) with byte-for-byte self-tests

---

## Tested Hardware Compatibility

| Device | Connection | Focus Motor | Status |
| :--- | :--- | :--- | :--- |
| **RS 2** | BLE (Unencrypted GATT `0000fff5`) | 1st-Gen Focus Motor | **Verified (978/978 frames)** |
| **RS 3 / RS 3 Pro / RS 4** | BLE | Focus Motor | *Community testing welcome (PRs / Issues)* |

---

## Protocol Quick Reference

- **BLE Write Characteristic UUID**: `0000fff5-0000-1000-8000-00805f9b34fb` (`Write Without Response`)
- **BLE Notify Handle**: `0x0010` (`0000fff4-0000-1000-8000-00805f9b34fb`)
- **Frame Format (DUML v1)**:
  ```text
  [0x55] [LEN_L] [LEN_H_VER] [CRC8] [SRC] [DST] [SEQ_L] [SEQ_H] [CMD_TYPE] [CMD_SET] [CMD_ID] [PAYLOAD...] [CRC16_L] [CRC16_H]
  ```
- **Checksums**:
  - `CRC-8`: `init = 0x77`, reflected poly `0x8C` (covers first 3 bytes)
  - `CRC-16`: `init = 0x3692`, reflected poly `0x8408` (covers all bytes before CRC-16, little-endian)

| Command | Length | Rate | `DST` | `CmdType / Set / ID` | Notes |
| :--- | :---: | :---: | :---: | :---: | :--- |
| **Focus Motor Position** | 18 B | ~20 Hz | `0xDF` | `0x00 / 0x04 / 0x2F` | `pos` uint16 LE (`0..4095`, observed `20..4103`) |
| **3-Axis Virtual Joystick** | 22 B | ~5 Hz | `0x04` | `0x40 / 0x04 / 0x01` | `Pitch / Roll / Yaw` uint16 LE (neutral = `1024`) |
| **Recenter Gimbal** | 15 B | On demand | `0x04` | `0x40 / 0x04 / 0x4C` | Payload `FE 01` |
| **Keep-Alive Heartbeat** | 33 B | 1 Hz | `0xE5` | `0x00 / 0x04 / 0x12` | Maintains active control session |

For full byte-level documentation and captured test vectors, see [docs/protocol.md](docs/protocol.md).

---

## Quick Start

### Python

```python
from python.nk_gimbal_ble import (
    build_focus_pos_frame,
    build_gimbal_joystick_frame,
    build_recenter_frame,
    build_heartbeat_frame,
)

# Move focus motor to position 941 (range: 0..4095)
frame_focus = build_focus_pos_frame(pos=941, seq=1)

# Pan right (neutral=1024)
frame_pan = build_gimbal_joystick_frame(pitch=1024, roll=1024, yaw=1300, seq=2)

# Recenter gimbal
frame_recenter = build_recenter_frame(seq=3)
```

Run built-in unit tests:

```bash
python3 tests/test_protocol.py
```

### C++ (ESP32 / Arduino / PlatformIO)

Copy `cpp/nk_gimbal_ble.h` into your project:

```cpp
#include "nk_gimbal_ble.h"

uint8_t buf[64];
uint16_t seq = 1;

// Build 18-byte focus motor absolute position frame
size_t len = nk_gimbal::build_focus_pos(buf, 2048, seq++);
// Send `buf` (len bytes) via BLE Write Without Response to UUID 0000fff5-...
```

---

## Roadmap

- [ ] Python `bleak` live control example
- [ ] ESP32 NimBLE live control example
- [ ] Decode Notify (`0x0010`) telemetry frames (battery, attitude angles, focus motor feedback)
- [ ] Compatibility matrix for newer 3-axis gimbals (RS 3 / RS 3 Mini / RS 4)
- [ ] Integration bridge for **NᵏFOCut** hardware controller

---

## Disclaimer

This project is an independent, unofficial open-source reverse-engineering effort created for educational, research, and personal hardware prototyping purposes. It is **not** affiliated with, endorsed by, or sponsored by any gimbal manufacturer. All product names and trademarks mentioned for compatibility reference belong to their respective owners.

Always calibrate your focus motor end-stops on the gimbal before sending automated position commands to avoid mechanical damage.

## License

[MIT License](LICENSE)
