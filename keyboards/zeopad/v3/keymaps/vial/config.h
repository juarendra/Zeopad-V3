// Copyright 2026 Positron Electronic
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

// Unique 8-byte Vial Keyboard UID for Zeopad V3
#define VIAL_KEYBOARD_UID {0x7A, 0x3E, 0x91, 0xC4, 0x2B, 0x58, 0xD6, 0x0F}

// Unlock combo: hold Key 1 (0,0) + Key 4 (0,3) when prompted in Vial / vial.rocks
#define VIAL_UNLOCK_COMBO_ROWS { 0, 0 }
#define VIAL_UNLOCK_COMBO_COLS { 0, 3 }

// Dynamic keymap & Vial slots (backed by 4 KB wear-levelled EEPROM)
#define DYNAMIC_KEYMAP_LAYER_COUNT 4
#define VIAL_TAP_DANCE_ENTRIES 8
#define VIAL_COMBO_ENTRIES 8
#define VIAL_KEY_OVERRIDE_ENTRIES 8
