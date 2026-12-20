// Copyright 2026 Positron Electronic
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once
#include <stdint.h>
#include "config.h"

struct ZeopadConfig {
    uint32_t magic;
    uint16_t version;
    uint32_t layoutOptions;
    uint16_t keymap[NUM_LAYERS][MATRIX_ROWS][MATRIX_COLS];
    uint16_t encoderMap[NUM_LAYERS][NUM_ENCODERS][2]; // [layer][enc][0=CCW, 1=CW]
    uint8_t  macroBuffer[MACRO_BUFFER_SIZE];
};

extern ZeopadConfig g_cfg;

void storageInit();
void storageLoadDefaults();
void storageResetKeymap();
void storageResetMacros();
void storageMarkDirty();
void storageTick(); // flushes dirty config to LittleFS after debounce delay
