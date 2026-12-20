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
//   0-7  = 8 keys
//   8-11 = 4 encoder push switches (ENC1-ENC4)
#define LAYOUT_zeopad_v3( \
    k0,  k1,  k2,  k3,  k4,  k5,  k6,  k7, \
    k8,  k9,  k10, k11 \
) \
{ \
    { k0, k1, k2, k3, k4, k5, k6, k7, k8, k9, k10, k11 } \
}

enum midi_keycodes {
    MIDI_CC1 = SAFE_RANGE,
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
//   group n = ENC(n) with CC n, group n+1 with CC n+15, etc.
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

/* FN3 - MIDI CC select: pick the CC number each encoder group controls,
 *       then turn an encoder (or press its push) to send MIDI CC values.
 */
[_FN3] = LAYOUT_zeopad_v3(
    MIDI_CC1, MIDI_CC2, MIDI_CC3, MIDI_CC4, MIDI_CC5, MIDI_CC6, MIDI_CC7, MIDI_CC8,
    MIDI_CC9, MIDI_CC10, MIDI_CC11, TO(_BASE)
)
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case MIDI_CC1:
            if (record->event.pressed) {
                current_MIDI_ccNumber  = 1;
                current_MIDI_ccNumber1 = 16;
                current_MIDI_ccNumber2 = 31;
                current_MIDI_ccNumber3 = 46;
            }
            return false;
        case MIDI_CC2:
            if (record->event.pressed) {
                current_MIDI_ccNumber  = 2;
                current_MIDI_ccNumber1 = 17;
                current_MIDI_ccNumber2 = 32;
                current_MIDI_ccNumber3 = 47;
            }
            return false;
        case MIDI_CC3:
            if (record->event.pressed) {
                current_MIDI_ccNumber  = 3;
                current_MIDI_ccNumber1 = 18;
                current_MIDI_ccNumber2 = 33;
                current_MIDI_ccNumber3 = 48;
            }
            return false;
        case MIDI_CC4:
            if (record->event.pressed) {
                current_MIDI_ccNumber  = 4;
                current_MIDI_ccNumber1 = 19;
                current_MIDI_ccNumber2 = 34;
                current_MIDI_ccNumber3 = 49;
            }
            return false;
        case MIDI_CC5:
            if (record->event.pressed) {
                current_MIDI_ccNumber  = 5;
                current_MIDI_ccNumber1 = 20;
                current_MIDI_ccNumber2 = 35;
                current_MIDI_ccNumber3 = 50;
            }
            return false;
        case MIDI_CC6:
            if (record->event.pressed) {
                current_MIDI_ccNumber  = 6;
                current_MIDI_ccNumber1 = 21;
                current_MIDI_ccNumber2 = 36;
                current_MIDI_ccNumber3 = 51;
            }
            return false;
        case MIDI_CC7:
            if (record->event.pressed) {
                current_MIDI_ccNumber  = 7;
                current_MIDI_ccNumber1 = 22;
                current_MIDI_ccNumber2 = 37;
                current_MIDI_ccNumber3 = 52;
            }
            return false;
        case MIDI_CC8:
            if (record->event.pressed) {
                current_MIDI_ccNumber  = 8;
                current_MIDI_ccNumber1 = 23;
                current_MIDI_ccNumber2 = 38;
                current_MIDI_ccNumber3 = 53;
            }
            return false;
        case MIDI_CC9:
            if (record->event.pressed) {
                current_MIDI_ccNumber  = 9;
                current_MIDI_ccNumber1 = 24;
                current_MIDI_ccNumber2 = 39;
                current_MIDI_ccNumber3 = 54;
            }
            return false;
        case MIDI_CC10:
            if (record->event.pressed) {
                current_MIDI_ccNumber  = 10;
                current_MIDI_ccNumber1 = 25;
                current_MIDI_ccNumber2 = 40;
                current_MIDI_ccNumber3 = 55;
            }
            return false;
        case MIDI_CC11:
            if (record->event.pressed) {
                current_MIDI_ccNumber  = 11;
                current_MIDI_ccNumber1 = 26;
                current_MIDI_ccNumber2 = 41;
                current_MIDI_ccNumber3 = 56;
            }
            return false;

        case MIDI_ENCH1_1:
            if (record->event.pressed) {
                midi_send_cc(&midi_device, 0, current_MIDI_ccNumber, 65);
            }
            return true;
        case MIDI_ENCH1_2:
            if (record->event.pressed) {
                midi_send_cc(&midi_device, 0, current_MIDI_ccNumber, 63);
            }
            return true;
        case MIDI_ENCH2_1:
            if (record->event.pressed) {
                midi_send_cc(&midi_device, 0, current_MIDI_ccNumber1, 65);
            }
            return true;
        case MIDI_ENCH2_2:
            if (record->event.pressed) {
                midi_send_cc(&midi_device, 0, current_MIDI_ccNumber1, 63);
            }
            return true;
        case MIDI_ENCH3_1:
            if (record->event.pressed) {
                midi_send_cc(&midi_device, 0, current_MIDI_ccNumber2, 65);
            }
            return true;
        case MIDI_ENCH3_2:
            if (record->event.pressed) {
                midi_send_cc(&midi_device, 0, current_MIDI_ccNumber2, 63);
            }
            return true;
        case MIDI_ENCH4_1:
            if (record->event.pressed) {
                midi_send_cc(&midi_device, 0, current_MIDI_ccNumber3, 65);
            }
            return true;
        case MIDI_ENCH4_2:
            if (record->event.pressed) {
                midi_send_cc(&midi_device, 0, current_MIDI_ccNumber3, 63);
            }
            return true;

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