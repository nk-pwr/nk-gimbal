# NᵏGimbal · 无线云台与跟焦 BLE 控制协议

> **开源协议**：全项目采用 **MIT** 协议开源（见 [`LICENSE`](./LICENSE)），与 **NᵏFOCut** 同属 **Nᵏ** 开源硬件生态。
> **使用原则**：纯无线 BLE 明文直控（写入特征值 `0000fff5-0000-1000-8000-00805f9b34fb`），无需 CAN 转接硬件与额外供电；C++ 单头文件与 Python 模块均零依赖、开箱即用。

基于 **978 帧真实蓝牙 HCI 抓包** 逆向解析并 100% 通过 CRC-8 / CRC-16 校验的轻量级云台与跟焦协议库（已在 RS 2 + 一代跟焦电机实测验证），支持：

- **跟焦电机 `0–4095` 绝对位置直驱（`0x04 / 0x2F`，~20 Hz）**：
  - 实测有效行程 `20`（`0x0014`）~ `4103`（`0x1007`），可直接对接 LiDAR 测距、AI 视觉追踪或 **NᵏFOCut** 旋钮/飞轮插值直驱，无需开环积分。
- **三轴云台虚拟摇杆速度控制（`0x04 / 0x01`，~5 Hz）**：
  - 支持 Pitch / Roll / Yaw 三轴独立速度控制（静止中位 `1024`，实测范围 `625 ~ 1422`），松手回中即停。
- **一键回中与保活心跳**：
  - **一键回中（`0x04 / 0x4C`）**：15 字节短帧快速触发云台回中。
  - **保活心跳（`0x04 / 0x12`，1 Hz）**：维持 BLE 控制会话长期在线。
- **双语言零依赖实现（C++17 + Python 3）**：
  - 提供嵌入式单头文件（`cpp/nk_gimbal_ble.h`，`namespace nk_gimbal`）与纯 Python 构造器（`python/nk_gimbal_ble.py`），内置与抓包逐字节一致的单元测试。

## 目录地图

| 目录 | 放什么 | 是否进 Git |
|---|---|---|
| `cpp/` | `nk_gimbal_ble.h`（ESP32 / 嵌入式 C++ 单头文件协议库，零外部依赖） | 是 |
| `python/` | `nk_gimbal_ble.py`（纯 Python 协议帧构造与 CRC-8 / CRC-16 校验模块） | 是 |
| `docs/` | `protocol.md`（DUML v1 帧结构、校验多项式与实测 HEX 测试向量） | 是 |
| `tests/` | `test_protocol.py`（Python 单元测试）与 `test_cpp_header.cpp`（C++ 字节级断言测试） | 是 |
| `.github/workflows/` | `test.yml`（GitHub Actions 自动跑 Python 与 C++ 协议测试） | 是 |
| 原始抓包与压缩包 | 本地 `*.cfa`、`*.log`、`*.zip` | **否**（`.gitignore` 屏蔽） |

## 常用入口

- **C++ 单头文件库**：`cpp/nk_gimbal_ble.h`
- **Python 协议库**：`python/nk_gimbal_ble.py`
- **完整协议文档**：`docs/protocol.md`
- **Python 单元测试**：`tests/test_protocol.py`
- **C++ 编译测试**：`tests/test_cpp_header.cpp`

## 常用命令

```bash
# 1. 运行 Python 协议单元测试（7 项用例）
python3 -m unittest discover -s tests -v

# 2. 编译并运行 C++ 单头文件字节级断言测试
g++ -std=c++17 -Wall -Wextra -Werror -Icpp tests/test_cpp_header.cpp -o /tmp/test_cpp_header && /tmp/test_cpp_header
```

> **兼容性与免责声明**：本仓库为个人独立逆向研究成果，仅供学习、研究与个人 DIY 硬件开发使用，与任何云台厂商均无官方关联；文中提及的设备型号仅用于说明实测兼容性（RS 2 + 一代跟焦电机），相关商标归各自权利人所有。向跟焦电机发送绝对位置指令前请先在云台端完成行程校准。
