# NᵏGimbal (`nk-gimbal`)

> **面向三轴云台与跟焦电机的开源 BLE 无线控制协议与 C++ / Python 轻量级开发库**  
> 属于 **Nᵏ** 开源硬件生态（与 **NᵏFOCut** 剪辑控台同源）。

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

[English](README.md)

---

## 项目特点

目前社区的云台控制开源项目大多依赖 **1 Mbps 有线 CAN 总线**（需要焊接 CAN 收发器、非标 Type-C 线序与外部供电）。  
**NᵏGimbal** 提供了一套**纯无线 BLE 明文直控**方案，基于 978 帧真实蓝牙 HCI 抓包逆向解析，CRC-8 与 CRC-16 校验 100% 通过：

- **零额外硬件**：ESP32、macOS / Linux / Windows 电脑或手机直接蓝牙直连控制，无需 CAN 转接板。
- **云台 + 跟焦一体控制**：
  - 三轴虚拟摇杆速度控制（Pitch / Roll / Yaw）
  - 一键回中（Recenter）
  - **跟焦电机 `0–4095` 绝对位置直驱**（可直接对接 LiDAR 测距、AI 视觉追踪或无线手轮，无需开环积分）
  - 1 Hz 保活心跳帧
- **零依赖开箱即用**：
  - **C++ 单头文件**（`cpp/nk_gimbal_ble.h`），可直接嵌入 ESP32-S3 等嵌入式固件
  - **纯 Python 模块**（`python/nk_gimbal_ble.py`），内置逐字节校验单测

---

## 实测兼容硬件

| 设备型号 | 通信链路 | 跟焦电机 | 验证状态 |
| :--- | :--- | :--- | :--- |
| **RS 2** | BLE 无加密（GATT `0000fff5`） | 一代跟焦电机 | **已验证（978/978 帧全通过）** |
| **RS 3 / RS 3 Pro / RS 4** | BLE | 跟焦电机 | *欢迎社区提交实测反馈（Issue / PR）* |

---

## 协议速查

- **BLE 写入特征值 UUID**：`0000fff5-0000-1000-8000-00805f9b34fb`（`Write Without Response`）
- **BLE 状态回传 Handle**：`0x0010`（`Notify`）
- **帧结构（DUML v1）**：
  ```text
  [0x55] [LEN_L] [LEN_H_VER] [CRC8] [SRC] [DST] [SEQ_L] [SEQ_H] [CMD_TYPE] [CMD_SET] [CMD_ID] [PAYLOAD...] [CRC16_L] [CRC16_H]
  ```
- **校验算法**：
  - `CRC-8`：`init = 0x77`，反射多项式 `0x8C`（校验前 3 字节）
  - `CRC-16`：`init = 0x3692`，反射多项式 `0x8408`（校验末尾 CRC-16 之前全部字节，小端序）

| 指令类型 | 帧长 | 推荐频率 | `DST` | `CmdType / Set / ID` | 说明 |
| :--- | :---: | :---: | :---: | :---: | :--- |
| **跟焦绝对位置** | 18 B | ~20 Hz | `0xDF` | `0x00 / 0x04 / 0x2F` | `pos` uint16 小端（`0..4095`，实测 `20..4103`） |
| **三轴虚拟摇杆** | 22 B | ~5 Hz | `0x04` | `0x40 / 0x04 / 0x01` | `Pitch / Roll / Yaw` uint16 小端（静止中位 = `1024`） |
| **一键回中** | 15 B | 按需 | `0x04` | `0x40 / 0x04 / 0x4C` | 固定载荷 `FE 01` |
| **保活心跳** | 33 B | 1 Hz | `0xE5` | `0x00 / 0x04 / 0x12` | 维持控制连接在线 |

完整字节级协议解析与实测样例见 [docs/protocol.md](docs/protocol.md)。

---

## 快速上手

### Python

```python
from python.nk_gimbal_ble import (
    build_focus_pos_frame,
    build_gimbal_joystick_frame,
    build_recenter_frame,
)

# 控制跟焦电机移动到绝对位置 941（范围 0..4095）
frame_focus = build_focus_pos_frame(pos=941, seq=1)

# 控制云台向右平移（中位=1024）
frame_pan = build_gimbal_joystick_frame(pitch=1024, roll=1024, yaw=1300, seq=2)

# 一键回中
frame_recenter = build_recenter_frame(seq=3)
```

运行测试：

```bash
python3 tests/test_protocol.py
```

### C++（ESP32 / Arduino / PlatformIO）

直接引入单头文件 `cpp/nk_gimbal_ble.h`：

```cpp
#include "nk_gimbal_ble.h"

uint8_t buf[64];
uint16_t seq = 1;

// 构造 18 字节跟焦绝对位置指令
size_t len = nk_gimbal::build_focus_pos(buf, 2048, seq++);
// 通过 BLE Write Without Response 发送 buf（长度 len）至 UUID 0000fff5-...
```

---

## 开发路线图（Roadmap）

- [ ] Python `bleak` 跨平台直连控制 Demo
- [ ] ESP32 NimBLE 直连控制 Demo
- [ ] 解析 Notify (`0x0010`) 回传状态帧（电量、姿态角、跟焦位置反馈）
- [ ] 扩充更多三轴云台型号兼容性测试
- [ ] 对接 **NᵏFOCut** 硬件控台实现旋钮/飞轮直控跟焦

---

## 免责声明

本项目为个人独立开源逆向研究成果，仅供学习、技术研究与个人 DIY 硬件原型制作使用，与任何云台厂商均无官方关联、未获背书或赞助。文中涉及的设备型号名称仅用于说明实测兼容性，相关商标归各自权利人所有。

向跟焦电机发送自动化绝对位置指令前，请务必先在云台端完成镜头行程校准，避免超限位打齿。

## 开源协议

[MIT License](LICENSE)
