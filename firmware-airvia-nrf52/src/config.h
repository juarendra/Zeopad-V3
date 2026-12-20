// Copyright 2026 Positron Electronic
// SPDX-License-Identifier: GPL-2.0-or-later
//
// Hardware pin map & constants for Zeopad V3 Wireless (nice!nano v2 / nRF52840)
// Matches DOC/Handwire Diagram Zeopad V3 Wireless (nice!nano).pdf 1:1.

#pragma once
#include <stdint.h>
#include <nrf_gpio.h>

static constexpr char     DEVICE_NAME[]       = "Zeopad V3 AirVIA";
static constexpr uint32_t FW_VERSION          = 0x00010000;
static constexpr uint16_t VIA_PROTOCOL_VER    = 0x000D; // VIA v13

// Matrix 3x4 (COL2ROW: 1N4148 cathode -> ROW)
static constexpr uint8_t MATRIX_ROWS          = 3;
static constexpr uint8_t MATRIX_COLS          = 4;
static constexpr uint8_t NUM_KEYS             = MATRIX_ROWS * MATRIX_COLS; // 12
static constexpr uint8_t NUM_LAYERS           = 4;
static constexpr uint8_t NUM_ENCODERS         = 4;

// Macro storage (QMK 0x00-separated text format compatible with AirVIA MacroEditor)
static constexpr uint8_t  MACRO_COUNT         = 16;
static constexpr uint16_t MACRO_BUFFER_SIZE   = 512;

// Exact nRF52840 silicon GPIO pins (independent of Arduino board variant mapping!)
static constexpr uint32_t ROW_PINS[MATRIX_ROWS] = {
    NRF_GPIO_PIN_MAP(0, 20), // ROW 0: P0.20 (K1-K4)
    NRF_GPIO_PIN_MAP(0, 22), // ROW 1: P0.22 (K5-K8)
    NRF_GPIO_PIN_MAP(0, 24), // ROW 2: P0.24 (E1-E4 Push)
};

static constexpr uint32_t COL_PINS[MATRIX_COLS] = {
    NRF_GPIO_PIN_MAP(1, 0),  // COL 0: P1.00
    NRF_GPIO_PIN_MAP(0, 11), // COL 1: P0.11
    NRF_GPIO_PIN_MAP(1, 4),  // COL 2: P1.04
    NRF_GPIO_PIN_MAP(1, 6),  // COL 3: P1.06
};

// 4x EC11 Rotary Encoders (C -> GND)
static constexpr uint32_t ENC_A_PINS[NUM_ENCODERS] = {
    NRF_GPIO_PIN_MAP(0, 31), // E1 A: P0.31
    NRF_GPIO_PIN_MAP(0, 2),  // E2 A: P0.02
    NRF_GPIO_PIN_MAP(1, 13), // E3 A: P1.13
    NRF_GPIO_PIN_MAP(0, 10), // E4 A: P0.10
};

static constexpr uint32_t ENC_B_PINS[NUM_ENCODERS] = {
    NRF_GPIO_PIN_MAP(0, 29), // E1 B: P0.29
    NRF_GPIO_PIN_MAP(1, 15), // E2 B: P1.15
    NRF_GPIO_PIN_MAP(1, 11), // E3 B: P1.11
    NRF_GPIO_PIN_MAP(0, 9),  // E4 B: P0.09
};

// AirVIA BLE GATT UUIDs (matches AirVIA/src/ble/transport.ts)
static constexpr uint16_t VIA_SERVICE_UUID    = 0xFF60;
static constexpr uint16_t VIA_DATA_CHAR_UUID  = 0xFF61;
static constexpr uint16_t VIA_INFO_CHAR_UUID  = 0xFF62;
static constexpr uint8_t  VIA_PACKET_SIZE     = 32;

// Keycode ranges matching AirVIA/src/core/keycodes.ts
static constexpr uint16_t KC_NO               = 0x0000;
static constexpr uint16_t KC_TRNS             = 0x0001;
static constexpr uint16_t KC_MUTE             = 0x0082;
static constexpr uint16_t KC_VOLU             = 0x0083;
static constexpr uint16_t KC_VOLD             = 0x0084;
static constexpr uint16_t KC_MNXT             = 0x00B5;
static constexpr uint16_t KC_MPRV             = 0x00B6;
static constexpr uint16_t KC_MSTP             = 0x00B7;
static constexpr uint16_t KC_MPLY             = 0x00CD;
static constexpr uint16_t QK_BOOT             = 0x7C00;

// Layer keycodes: 0x5200 | (action << 5) | layer (action: 0=MO, 1=TG, 2=TO, 3=DF)
static constexpr uint16_t LAYER_MO(uint8_t l) { return 0x5200 | (0 << 5) | (l & 0x1F); }
static constexpr uint16_t LAYER_TG(uint8_t l) { return 0x5200 | (1 << 5) | (l & 0x1F); }
static constexpr uint16_t LAYER_TO(uint8_t l) { return 0x5200 | (2 << 5) | (l & 0x1F); }
static constexpr uint16_t LAYER_DF(uint8_t l) { return 0x5200 | (3 << 5) | (l & 0x1F); }

// Macro keycodes: M0..M15
static constexpr uint16_t QK_MACRO_0          = 0x7700;
static constexpr uint16_t QK_MACRO_MAX        = 0x770F;

// Custom BLE-MIDI keycodes (matches AirVIA custom category & Zeopad V3 QMK/Vial)
static constexpr uint16_t MIDI_CC1            = 0x7E00; // Bank 1..11 -> 0x7E00..0x7E0A
static constexpr uint16_t MIDI_CC11           = 0x7E0A;
static constexpr uint16_t MIDI_E1_CW          = 0x7E0B;
static constexpr uint16_t MIDI_E1_CCW         = 0x7E0C;
static constexpr uint16_t MIDI_E2_CW          = 0x7E0D;
static constexpr uint16_t MIDI_E2_CCW         = 0x7E0E;
static constexpr uint16_t MIDI_E3_CW          = 0x7E0F;
static constexpr uint16_t MIDI_E3_CCW         = 0x7E10;
static constexpr uint16_t MIDI_E4_CW          = 0x7E11;
static constexpr uint16_t MIDI_E4_CCW         = 0x7E12;
