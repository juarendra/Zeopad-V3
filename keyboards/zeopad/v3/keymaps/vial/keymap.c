// Copyright 2026 Positron Electronic
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "midi.h"

extern MidiDevice midi_device;

enum layer_names {
    _BASE,
    _FN1,
    _FN2,
    _FN3
};

// Zeopad V3: 12 direct-pin matrix positions.
//   0-7  = 8 keys (K1-K8)
//   8-11 = 4 encoder push switches (E1-E4)
#define LAYOUT_zeopad_v3( \
    k0,  k1,  k2,  k3,  k4,  k5,  k6,  k7, \
    k8,  k9,  k10, k11 \
) \
{ \
    { k0, k1, k2, k3, k4, k5, k6, k7, k8, k9, k10, k11 } \
}

// Anchored at QK_KB_0 (0x7E00) so indices 0..18 match customKeycodes[] in vial.json 1:1.
enum midi_keycodes {
    MIDI_CC1 = QK_KB_0,
    MIDI_CC2,
    MIDI_CC3,
    MIDI_CC4,
    MIDI_CC5,
    MIDI_CC6,
    MIDI_CC7,
    MIDI_CC8,
    MIDI_CC9,
    MIDI_CC10,
    MIDI_CC11,
    MIDI_ENCH1_1,
    MIDI_ENCH1_2,
    MIDI_ENCH2_1,
    MIDI_ENCH2_2,
    MIDI_ENCH3_1,
    MIDI_ENCH3_2,
    MIDI_ENCH4_1,
    MIDI_ENCH4_2
};

// Each CC-select key assigns one CC number per encoder group:
//   group n = ENC1: n, ENC2: n+15, ENC3: n+30, ENC4: n+45
static uint8_t current_MIDI_ccNumber  = 1;
static uint8_t current_MIDI_ccNumber1 = 16;
static uint8_t current_MIDI_ccNumber2 = 31;
static uint8_t current_MIDI_ccNumber3 = 46;

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

/* Base
 * ┌────┐      ┌────┐
 * │ E1 │      │ E2 │      ┌────┐
 * └────┘      └────┘      │ E3 │
 * ┌──┬──┬──┬──┐           └────┘
 * │ 1│ 2│ 3│FN│           ┌────┐
 * ├──┼──┼──┼──┤           │ E4 │
 * │ 5│ 6│ 7│ 8│           └────┘
 * └──┴──┴──┴──┘
 */
[_BASE] = LAYOUT_zeopad_v3(
    KC_1,    KC_2,    KC_3,    TG(_FN1), KC_5,    KC_6,    KC_7,    KC_8,
    KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
),

/* FN1 */
[_FN1] = LAYOUT_zeopad_v3(
    KC_TRNS, KC_TRNS, KC_TRNS, TG(_FN2), KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
    KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
),

/* FN2 */
[_FN2] = LAYOUT_zeopad_v3(
    KC_TRNS, KC_TRNS, KC_TRNS, TG(_FN3), KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
    KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
),

/* FN3 - MIDI CC select: pick the CC bank each encoder controls,
 *       then turn an encoder to send relative MIDI CC values (65 CW / 63 CCW).
 */
[_FN3] = LAYOUT_zeopad_v3(
    MIDI_CC1, MIDI_CC2, MIDI_CC3,  MIDI_CC4, MIDI_CC5, MIDI_CC6, MIDI_CC7, MIDI_CC8,
    MIDI_CC9, MIDI_CC10, MIDI_CC11, TO(_BASE)
)
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode >= MIDI_CC1 && keycode <= MIDI_CC11) {
        if (record->event.pressed) {
            uint8_t bank = (uint8_t)(keycode - MIDI_CC1 + 1);
            current_MIDI_ccNumber  = bank;
            current_MIDI_ccNumber1 = bank + 15;
            current_MIDI_ccNumber2 = bank + 30;
            current_MIDI_ccNumber3 = bank + 45;
        }
        return false;
    }

    switch (keycode) {
        case MIDI_ENCH1_1:
            if (record->event.pressed) {
                midi_send_cc(&midi_device, 0, current_MIDI_ccNumber, 65);
            }
            return false;
        case MIDI_ENCH1_2:
            if (record->event.pressed) {
                midi_send_cc(&midi_device, 0, current_MIDI_ccNumber, 63);
            }
            return false;
        case MIDI_ENCH2_1:
            if (record->event.pressed) {
                midi_send_cc(&midi_device, 0, current_MIDI_ccNumber1, 65);
            }
            return false;
        case MIDI_ENCH2_2:
            if (record->event.pressed) {
                midi_send_cc(&midi_device, 0, current_MIDI_ccNumber1, 63);
            }
            return false;
        case MIDI_ENCH3_1:
            if (record->event.pressed) {
                midi_send_cc(&midi_device, 0, current_MIDI_ccNumber2, 65);
            }
            return false;
        case MIDI_ENCH3_2:
            if (record->event.pressed) {
                midi_send_cc(&midi_device, 0, current_MIDI_ccNumber2, 63);
            }
            return false;
        case MIDI_ENCH4_1:
            if (record->event.pressed) {
                midi_send_cc(&midi_device, 0, current_MIDI_ccNumber3, 65);
            }
            return false;
        case MIDI_ENCH4_2:
            if (record->event.pressed) {
                midi_send_cc(&midi_device, 0, current_MIDI_ccNumber3, 63);
            }
            return false;
        default:
            break;
    }
    return true;
}

#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_BASE] = {
        ENCODER_CCW_CW(KC_VOLD, KC_VOLU),
        ENCODER_CCW_CW(KC_VOLD, KC_VOLU),
        ENCODER_CCW_CW(KC_VOLD, KC_VOLU),
        ENCODER_CCW_CW(KC_VOLD, KC_VOLU)
    },
    [_FN1] = {
        ENCODER_CCW_CW(KC_TRNS, KC_TRNS),
        ENCODER_CCW_CW(KC_TRNS, KC_TRNS),
        ENCODER_CCW_CW(KC_TRNS, KC_TRNS),
        ENCODER_CCW_CW(KC_TRNS, KC_TRNS)
    },
    [_FN2] = {
        ENCODER_CCW_CW(KC_TRNS, KC_TRNS),
        ENCODER_CCW_CW(KC_TRNS, KC_TRNS),
        ENCODER_CCW_CW(KC_TRNS, KC_TRNS),
        ENCODER_CCW_CW(KC_TRNS, KC_TRNS)
    },
    [_FN3] = {
        ENCODER_CCW_CW(MIDI_ENCH1_2, MIDI_ENCH1_1),
        ENCODER_CCW_CW(MIDI_ENCH2_2, MIDI_ENCH2_1),
        ENCODER_CCW_CW(MIDI_ENCH3_2, MIDI_ENCH3_1),
        ENCODER_CCW_CW(MIDI_ENCH4_2, MIDI_ENCH4_1)
    },
};
#endif
