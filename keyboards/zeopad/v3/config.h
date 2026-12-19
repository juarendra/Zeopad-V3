// Copyright 2026 Positron Electronic
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

// ── Expanded macro memory ─────────────────────────────────────────────
// 32 macro slots (VIA), stored in wear-levelled emulated EEPROM:
// 4 KB logical / 8 KB backing.
#define WEAR_LEVELING_LOGICAL_SIZE 4096
#define WEAR_LEVELING_BACKING_SIZE 8192
#define DYNAMIC_KEYMAP_MACRO_COUNT 32

// ── MIDI controller ───────────────────────────────────────────────────
#define MIDI_ADVANCED

#define TAP_CODE_DELAY 10

#ifdef RGBLIGHT_ENABLE
#    define RGBLIGHT_DEFAULT_MODE (RGBLIGHT_MODE_RAINBOW_SWIRL + 2)
#endif