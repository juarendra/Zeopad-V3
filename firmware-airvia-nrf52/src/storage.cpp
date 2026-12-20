// Copyright 2026 Positron Electronic
// SPDX-License-Identifier: GPL-2.0-or-later

#include "storage.h"
#include <Arduino.h>
#include <Adafruit_LittleFS.h>
#include <InternalFileSystem.h>
#include <string.h>

using namespace Adafruit_LittleFS_Namespace;

static constexpr uint32_t CFG_MAGIC   = 0x5A505633; // "ZPV3"
static constexpr uint16_t CFG_VERSION = 1;
static constexpr char     CFG_PATH[]  = "/zeopad.cfg";
static constexpr uint32_t SAVE_DEBOUNCE_MS = 800;

ZeopadConfig g_cfg;

static bool     s_dirty      = false;
static uint32_t s_dirtySince = 0;

void storageResetKeymap() {
    memset(g_cfg.keymap, 0, sizeof(g_cfg.keymap));
    memset(g_cfg.encoderMap, 0, sizeof(g_cfg.encoderMap));

    // Layer 0 (_BASE): 1-3, TG(1), 5-8; E1-E4 Push = Mute, Play/Pause, Copy, Paste
    g_cfg.keymap[0][0][0] = 0x001E;       // KC_1
    g_cfg.keymap[0][0][1] = 0x001F;       // KC_2
    g_cfg.keymap[0][0][2] = 0x0020;       // KC_3
    g_cfg.keymap[0][0][3] = LAYER_TG(1);  // TG(1)
    g_cfg.keymap[0][1][0] = 0x0022;       // KC_5
    g_cfg.keymap[0][1][1] = 0x0023;       // KC_6
    g_cfg.keymap[0][1][2] = 0x0024;       // KC_7
    g_cfg.keymap[0][1][3] = 0x0025;       // KC_8
    g_cfg.keymap[0][2][0] = KC_MUTE;      // E1 Push
    g_cfg.keymap[0][2][1] = KC_MPLY;      // E2 Push
    g_cfg.keymap[0][2][2] = 0x0106;       // LCTL(KC_C)
    g_cfg.keymap[0][2][3] = 0x0119;       // LCTL(KC_V)

    for (uint8_t e = 0; e < NUM_ENCODERS; e++) {
        g_cfg.encoderMap[0][e][0] = KC_VOLD; // CCW
        g_cfg.encoderMap[0][e][1] = KC_VOLU; // CW
    }

    // Layer 1 (_FN1): transparent + TG(2) at K4
    for (uint8_t r = 0; r < MATRIX_ROWS; r++)
        for (uint8_t c = 0; c < MATRIX_COLS; c++)
            g_cfg.keymap[1][r][c] = KC_TRNS;
    g_cfg.keymap[1][0][3] = LAYER_TG(2);
    for (uint8_t e = 0; e < NUM_ENCODERS; e++) {
        g_cfg.encoderMap[1][e][0] = KC_TRNS;
        g_cfg.encoderMap[1][e][1] = KC_TRNS;
    }

    // Layer 2 (_FN2): transparent + TG(3) at K4
    for (uint8_t r = 0; r < MATRIX_ROWS; r++)
        for (uint8_t c = 0; c < MATRIX_COLS; c++)
            g_cfg.keymap[2][r][c] = KC_TRNS;
    g_cfg.keymap[2][0][3] = LAYER_TG(3);
    for (uint8_t e = 0; e < NUM_ENCODERS; e++) {
        g_cfg.encoderMap[2][e][0] = KC_TRNS;
        g_cfg.encoderMap[2][e][1] = KC_TRNS;
    }

    // Layer 3 (_FN3 — BLE-MIDI Controller): MIDI_CC1..CC11 + TO(0) on E4 Push
    g_cfg.keymap[3][0][0] = MIDI_CC1 + 0;
    g_cfg.keymap[3][0][1] = MIDI_CC1 + 1;
    g_cfg.keymap[3][0][2] = MIDI_CC1 + 2;
    g_cfg.keymap[3][0][3] = MIDI_CC1 + 3;
    g_cfg.keymap[3][1][0] = MIDI_CC1 + 4;
    g_cfg.keymap[3][1][1] = MIDI_CC1 + 5;
    g_cfg.keymap[3][1][2] = MIDI_CC1 + 6;
    g_cfg.keymap[3][1][3] = MIDI_CC1 + 7;
    g_cfg.keymap[3][2][0] = MIDI_CC1 + 8;  // MIDI_CC9
    g_cfg.keymap[3][2][1] = MIDI_CC1 + 9;  // MIDI_CC10
    g_cfg.keymap[3][2][2] = MIDI_CC1 + 10; // MIDI_CC11
    g_cfg.keymap[3][2][3] = LAYER_TO(0);   // Back to Base

    g_cfg.encoderMap[3][0][0] = MIDI_E1_CCW;
    g_cfg.encoderMap[3][0][1] = MIDI_E1_CW;
    g_cfg.encoderMap[3][1][0] = MIDI_E2_CCW;
    g_cfg.encoderMap[3][1][1] = MIDI_E2_CW;
    g_cfg.encoderMap[3][2][0] = MIDI_E3_CCW;
    g_cfg.encoderMap[3][2][1] = MIDI_E3_CW;
    g_cfg.encoderMap[3][3][0] = MIDI_E4_CCW;
    g_cfg.encoderMap[3][3][1] = MIDI_E4_CW;
}

void storageResetMacros() {
    // QMK text macro format expected by AirVIA MacroEditor:
    // leading 0x00, followed by MACRO_COUNT null-terminated strings, zero-padded.
    memset(g_cfg.macroBuffer, 0, sizeof(g_cfg.macroBuffer));
}

void storageLoadDefaults() {
    g_cfg.magic         = CFG_MAGIC;
    g_cfg.version       = CFG_VERSION;
    g_cfg.layoutOptions = 0;
    storageResetKeymap();
    storageResetMacros();
}

static void saveNow() {
    File f = InternalFS.open(CFG_PATH, FILE_O_WRITE);
    if (!f) return;
    f.seek(0);
    f.write(reinterpret_cast<const uint8_t*>(&g_cfg), sizeof(g_cfg));
    f.close();
    s_dirty = false;
}

void storageInit() {
    InternalFS.begin();
    storageLoadDefaults();

    File f = InternalFS.open(CFG_PATH, FILE_O_READ);
    if (f) {
        if (f.size() == sizeof(ZeopadConfig)) {
            ZeopadConfig tmp;
            if (f.read(&tmp, sizeof(tmp)) == sizeof(tmp) &&
                tmp.magic == CFG_MAGIC &&
                tmp.version == CFG_VERSION) {
                g_cfg = tmp;
            }
        }
        f.close();
    }
}

void storageMarkDirty() {
    s_dirty      = true;
    s_dirtySince = millis();
}

void storageTick() {
    if (s_dirty && (millis() - s_dirtySince >= SAVE_DEBOUNCE_MS)) {
        saveNow();
    }
}
