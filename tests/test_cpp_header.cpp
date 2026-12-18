#include "nk_gimbal_ble.h"

#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>

static void assert_frame_eq(const uint8_t* actual, size_t actual_len,
                            const uint8_t* expected, size_t expected_len) {
    assert(actual_len == expected_len);
    assert(std::memcmp(actual, expected, expected_len) == 0);
}

int main() {
    uint8_t buf[64] = {0};

    // 1. Focus motor pos=941, seq=0x0059
    {
        const uint8_t expected[] = {
            0x55, 0x12, 0x04, 0xc7, 0x02, 0xdf, 0x59, 0x00,
            0x00, 0x04, 0x2f, 0x01, 0x00, 0x02, 0xad, 0x03, 0xc9, 0x99
        };
        size_t len = nk_gimbal::build_focus_pos(buf, 941, 0x0059);
        assert_frame_eq(buf, len, expected, sizeof(expected));
    }

    // 2. Focus motor clamping (>4095 -> 4095)
    {
        uint8_t clamped[64] = {0};
        uint8_t max_pos[64] = {0};
        size_t l1 = nk_gimbal::build_focus_pos(clamped, 5000, 7);
        size_t l2 = nk_gimbal::build_focus_pos(max_pos, 4095, 7);
        assert_frame_eq(clamped, l1, max_pos, l2);
    }

    // 3. 3-axis joystick pitch=1024, roll=1024, yaw=1422, seq=0x02AB
    {
        const uint8_t expected[] = {
            0x55, 0x16, 0x04, 0xfc, 0x02, 0x04, 0xab, 0x02,
            0x40, 0x04, 0x01, 0x00, 0x04, 0x00, 0x04, 0x8e,
            0x05, 0x00, 0x00, 0x02, 0x8a, 0xe4
        };
        size_t len = nk_gimbal::build_gimbal_joystick(buf, 1024, 1024, 1422, 0x02AB);
        assert_frame_eq(buf, len, expected, sizeof(expected));
    }

    // 4. Recenter seq=0x014B
    {
        const uint8_t expected[] = {
            0x55, 0x0f, 0x04, 0xa2, 0x02, 0x04, 0x4b, 0x01,
            0x40, 0x04, 0x4c, 0xfe, 0x01, 0x38, 0xdb
        };
        size_t len = nk_gimbal::build_recenter(buf, 0x014B);
        assert_frame_eq(buf, len, expected, sizeof(expected));
    }

    // 5. Heartbeat seq=0x02A1
    {
        const uint8_t expected[] = {
            0x55, 0x21, 0x04, 0xbf, 0x02, 0xe5, 0xa1, 0x02,
            0x00, 0x04, 0x12, 0x66, 0x24, 0xc0, 0x1d, 0x00,
            0x00, 0x1c, 0x10, 0x51, 0x01, 0x00, 0x00, 0x00,
            0x0c, 0x00, 0x00, 0x50, 0x00, 0xf1, 0x03, 0x9e, 0xcf
        };
        size_t len = nk_gimbal::build_heartbeat(buf, 0x02A1);
        assert_frame_eq(buf, len, expected, sizeof(expected));
    }

    std::printf("ALL C++ NK_GIMBAL_BLE TESTS PASSED!\n");
    return 0;
}
