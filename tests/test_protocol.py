"""Unit tests for NᵏGimbal BLE DUML v1 protocol builders."""

import os
import sys
import unittest

sys.path.insert(0, os.path.abspath(os.path.join(os.path.dirname(__file__), "..")))

from python.nk_gimbal_ble import (  # noqa: E402
    build_focus_pos_frame,
    build_gimbal_joystick_frame,
    build_heartbeat_frame,
    build_recenter_frame,
    crc16_duml,
    crc8_duml,
)


class TestNkGimbalBleProtocol(unittest.TestCase):
    def test_focus_motor_captured_vectors(self):
        self.assertEqual(
            build_focus_pos_frame(941, seq=0x0059).hex(" "),
            "55 12 04 c7 02 df 59 00 00 04 2f 01 00 02 ad 03 c9 99",
        )
        self.assertEqual(
            build_focus_pos_frame(20, seq=0x0144).hex(" "),
            "55 12 04 c7 02 df 44 01 00 04 2f 01 00 02 14 00 19 2c",
        )

    def test_focus_motor_clamping(self):
        self.assertEqual(build_focus_pos_frame(-10, seq=1), build_focus_pos_frame(0, seq=1))
        self.assertEqual(build_focus_pos_frame(9999, seq=1), build_focus_pos_frame(4095, seq=1))

    def test_gimbal_joystick_captured_vector(self):
        self.assertEqual(
            build_gimbal_joystick_frame(1024, 1024, 1422, seq=0x02AB).hex(" "),
            "55 16 04 fc 02 04 ab 02 40 04 01 00 04 00 04 8e 05 00 00 02 8a e4",
        )

    def test_gimbal_joystick_clamping(self):
        self.assertEqual(
            build_gimbal_joystick_frame(0, 5000, 1024, seq=5),
            build_gimbal_joystick_frame(364, 1684, 1024, seq=5),
        )

    def test_recenter_captured_vector(self):
        self.assertEqual(
            build_recenter_frame(seq=0x014B).hex(" "),
            "55 0f 04 a2 02 04 4b 01 40 04 4c fe 01 38 db",
        )

    def test_heartbeat_captured_vector(self):
        self.assertEqual(
            build_heartbeat_frame(seq=0x02A1).hex(" "),
            "55 21 04 bf 02 e5 a1 02 00 04 12 66 24 c0 1d 00 00 1c 10 51 01 00 00 00 0c 00 00 50 00 f1 03 9e cf",
        )

    def test_crc_helpers_directly(self):
        raw = bytes.fromhex("55 0f 04 a2 02 04 4b 01 40 04 4c fe 01 38 db")
        self.assertEqual(crc8_duml(raw[:3]), raw[3])
        expected_crc16 = int.from_bytes(raw[-2:], "little")
        self.assertEqual(crc16_duml(raw[:-2]), expected_crc16)


if __name__ == "__main__":
    unittest.main()
