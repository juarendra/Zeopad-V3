// Copyright 2026 Positron Electronic
// SPDX-License-Identifier: GPL-2.0-or-later
//
// AirVIA VIA v13 over BLE GATT service (0xFF60 / 0xFF61 / 0xFF62)
// Matches AirVIA/src/ble/transport.ts, protocol.ts, and synchronizer.ts 1:1.

#include "via_ble.h"
#include "config.h"
#include "storage.h"
#include <string.h>

BLEService        viaService(VIA_SERVICE_UUID);
BLECharacteristic viaDataChar(VIA_DATA_CHAR_UUID);
BLECharacteristic viaInfoChar(VIA_INFO_CHAR_UUID);

static void writeU32BE(uint8_t* dst, uint32_t v) {
    dst[0] = (v >> 24) & 0xFF;
    dst[1] = (v >> 16) & 0xFF;
    dst[2] = (v >> 8)  & 0xFF;
    dst[3] = v & 0xFF;
}

static uint32_t readU32BE(const uint8_t* src) {
    return (uint32_t(src[0]) << 24) |
           (uint32_t(src[1]) << 16) |
           (uint32_t(src[2]) << 8)  |
           uint32_t(src[3]);
}

static void handleViaPacket(uint16_t conn_hdl, const uint8_t* req, uint16_t len) {
    uint8_t resp[VIA_PACKET_SIZE];
    memset(resp, 0, sizeof(resp));

    if (len == 0) {
        resp[0] = 0xFF;
        viaDataChar.notify(conn_hdl, resp, VIA_PACKET_SIZE);
        return;
    }

    const uint8_t cmd = req[0];
    switch (cmd) {
        case 0x01: // Get Protocol Version -> v13 (0x000D)
            resp[0] = 0x01;
            resp[1] = (VIA_PROTOCOL_VER >> 8) & 0xFF;
            resp[2] = VIA_PROTOCOL_VER & 0xFF;
            break;

        case 0x02: { // Get Keyboard Value
            const uint8_t sub = (len > 1) ? req[1] : 0;
            resp[0] = 0x02;
            resp[1] = sub;
            if (sub == 0x01) {
                writeU32BE(&resp[2], millis());
            } else if (sub == 0x02) {
                writeU32BE(&resp[2], g_cfg.layoutOptions);
            } else if (sub == 0x04) {
                writeU32BE(&resp[2], FW_VERSION);
            } else if (sub == 0x06) {
                writeU32BE(&resp[2], 0x00000008); // QMK keycode version 0.0.8
            } else {
                resp[0] = 0xFF;
            }
            break;
        }

        case 0x03: { // Set Keyboard Value
            const uint8_t sub = (len > 1) ? req[1] : 0;
            resp[0] = 0x03;
            resp[1] = sub;
            if (sub == 0x02 && len >= 6) {
                g_cfg.layoutOptions = readU32BE(&req[2]);
                memcpy(&resp[2], &req[2], 4);
                storageMarkDirty();
            } else if (sub == 0x05) {
                // Device indication ack
                resp[2] = (len > 2) ? req[2] : 0;
            } else {
                resp[0] = 0xFF;
            }
            break;
        }

        case 0x04: { // Get Keycode
            const uint8_t l = req[1], r = req[2], c = req[3];
            if (l < NUM_LAYERS && r < MATRIX_ROWS && c < MATRIX_COLS) {
                uint16_t kc = g_cfg.keymap[l][r][c];
                resp[0] = 0x04; resp[1] = l; resp[2] = r; resp[3] = c;
                resp[4] = (kc >> 8) & 0xFF;
                resp[5] = kc & 0xFF;
            } else {
                resp[0] = 0xFF;
            }
            break;
        }

        case 0x05: { // Set Keycode
            const uint8_t l = req[1], r = req[2], c = req[3];
            if (l < NUM_LAYERS && r < MATRIX_ROWS && c < MATRIX_COLS) {
                uint16_t kc = (uint16_t(req[4]) << 8) | req[5];
                g_cfg.keymap[l][r][c] = kc;
                storageMarkDirty();
                resp[0] = 0x05; resp[1] = l; resp[2] = r; resp[3] = c;
                resp[4] = req[4]; resp[5] = req[5];
            } else {
                resp[0] = 0xFF;
            }
            break;
        }

        case 0x06: // Reset Keymap
            storageResetKeymap();
            storageMarkDirty();
            resp[0] = 0x06;
            break;

        case 0x0A: // Factory Reset
            storageLoadDefaults();
            storageMarkDirty();
            resp[0] = 0x0A;
            break;

        case 0x0B: // Bootloader Jump -> enters NICENANO UF2 drive
            resp[0] = 0x0B;
            viaDataChar.notify(conn_hdl, resp, VIA_PACKET_SIZE);
            delay(150);
            enterUf2Dfu();
            return;

        case 0x0C: // Get Macro Count
            resp[0] = 0x0C;
            resp[1] = MACRO_COUNT;
            break;

        case 0x0D: // Get Macro Buffer Size
            resp[0] = 0x0D;
            resp[1] = (MACRO_BUFFER_SIZE >> 8) & 0xFF;
            resp[2] = MACRO_BUFFER_SIZE & 0xFF;
            break;

        case 0x0E: { // Get Macro Buffer Chunk
            uint16_t offset = (uint16_t(req[1]) << 8) | req[2];
            uint8_t  size   = req[3];
            if (size > 28) size = 28;
            resp[0] = 0x0E; resp[1] = req[1]; resp[2] = req[2]; resp[3] = size;
            for (uint8_t i = 0; i < size; i++) {
                uint16_t idx = offset + i;
                resp[4 + i] = (idx < MACRO_BUFFER_SIZE) ? g_cfg.macroBuffer[idx] : 0;
            }
            break;
        }

        case 0x0F: { // Set Macro Buffer Chunk
            uint16_t offset = (uint16_t(req[1]) << 8) | req[2];
            uint8_t  size   = req[3];
            if (size > 28) size = 28;
            for (uint8_t i = 0; i < size; i++) {
                uint16_t idx = offset + i;
                if (idx < MACRO_BUFFER_SIZE) g_cfg.macroBuffer[idx] = req[4 + i];
            }
            storageMarkDirty();
            resp[0] = 0x0F; resp[1] = req[1]; resp[2] = req[2]; resp[3] = size;
            break;
        }

        case 0x10: // Reset Macros
            storageResetMacros();
            storageMarkDirty();
            resp[0] = 0x10;
            break;

        case 0x11: // Get Layer Count
            resp[0] = 0x11;
            resp[1] = NUM_LAYERS;
            break;

        case 0x12: { // Get Keymap Buffer (BE u16 stream)
            uint16_t offset = (uint16_t(req[1]) << 8) | req[2];
            uint8_t  size   = req[3];
            if (size > 28) size = 28;
            const uint16_t totalKeys = NUM_LAYERS * NUM_KEYS;
            resp[0] = 0x12; resp[1] = req[1]; resp[2] = req[2]; resp[3] = size;
            for (uint8_t i = 0; i < size; i++) {
                uint16_t byteIdx = offset + i;
                uint16_t keyIdx  = byteIdx >> 1;
                if (keyIdx >= totalKeys) {
                    resp[4 + i] = 0;
                    continue;
                }
                uint8_t l = keyIdx / NUM_KEYS;
                uint8_t rem = keyIdx % NUM_KEYS;
                uint8_t r = rem / MATRIX_COLS;
                uint8_t c = rem % MATRIX_COLS;
                uint16_t kc = g_cfg.keymap[l][r][c];
                resp[4 + i] = (byteIdx & 1) ? (kc & 0xFF) : ((kc >> 8) & 0xFF);
            }
            break;
        }

        case 0x13: { // Set Keymap Buffer (aligned 2-byte writes)
            uint16_t offset = (uint16_t(req[1]) << 8) | req[2];
            uint8_t  size   = req[3];
            if (size > 28) size = 28;
            const uint16_t totalKeys = NUM_LAYERS * NUM_KEYS;
            for (uint8_t i = 0; i + 1 < size; i += 2) {
                uint16_t keyIdx = (offset + i) >> 1;
                if (keyIdx >= totalKeys) break;
                uint8_t l = keyIdx / NUM_KEYS;
                uint8_t rem = keyIdx % NUM_KEYS;
                uint8_t r = rem / MATRIX_COLS;
                uint8_t c = rem % MATRIX_COLS;
                g_cfg.keymap[l][r][c] = (uint16_t(req[4 + i]) << 8) | req[4 + i + 1];
            }
            storageMarkDirty();
            resp[0] = 0x13; resp[1] = req[1]; resp[2] = req[2]; resp[3] = size;
            break;
        }

        case 0x14: { // Get Encoder Keycode
            const uint8_t l = req[1], enc = req[2], cw = req[3];
            if (l < NUM_LAYERS && enc < NUM_ENCODERS && cw <= 1) {
                uint16_t kc = g_cfg.encoderMap[l][enc][cw];
                resp[0] = 0x14; resp[1] = l; resp[2] = enc; resp[3] = cw;
                resp[4] = (kc >> 8) & 0xFF;
                resp[5] = kc & 0xFF;
            } else {
                resp[0] = 0xFF;
            }
            break;
        }

        case 0x15: { // Set Encoder Keycode
            const uint8_t l = req[1], enc = req[2], cw = req[3];
            if (l < NUM_LAYERS && enc < NUM_ENCODERS && cw <= 1) {
                uint16_t kc = (uint16_t(req[4]) << 8) | req[5];
                g_cfg.encoderMap[l][enc][cw] = kc;
                storageMarkDirty();
                resp[0] = 0x15; resp[1] = l; resp[2] = enc; resp[3] = cw;
                resp[4] = req[4]; resp[5] = req[5];
            } else {
                resp[0] = 0xFF;
            }
            break;
        }

        default:
            resp[0] = 0xFF;
            break;
    }

    viaDataChar.write(resp, VIA_PACKET_SIZE);
    viaDataChar.notify(conn_hdl, resp, VIA_PACKET_SIZE);
}

static void onDataWrite(uint16_t conn_hdl, BLECharacteristic* chr, uint8_t* data, uint16_t len) {
    (void)chr;
    handleViaPacket(conn_hdl, data, len);
}

void viaBleBegin() {
    viaService.begin();

    // 0xFF61: Data characteristic (Write Without Response + Notify + Read, 32 bytes)
    viaDataChar.setProperties(CHR_PROPS_READ | CHR_PROPS_WRITE_WO_RESP | CHR_PROPS_WRITE | CHR_PROPS_NOTIFY);
    viaDataChar.setPermission(SECMODE_OPEN, SECMODE_OPEN);
    viaDataChar.setFixedLen(VIA_PACKET_SIZE);
    viaDataChar.setWriteCallback(onDataWrite);
    viaDataChar.begin();
    uint8_t zero[VIA_PACKET_SIZE] = {0};
    viaDataChar.write(zero, VIA_PACKET_SIZE);

    // 0xFF62: Info characteristic ([0..3] BE u32 FW_VERSION, [4..31] device name)
    viaInfoChar.setProperties(CHR_PROPS_READ);
    viaInfoChar.setPermission(SECMODE_OPEN, SECMODE_NO_ACCESS);
    viaInfoChar.setFixedLen(VIA_PACKET_SIZE);
    viaInfoChar.begin();

    uint8_t info[VIA_PACKET_SIZE] = {0};
    writeU32BE(&info[0], FW_VERSION);
    size_t nameLen = strlen(DEVICE_NAME);
    if (nameLen > VIA_PACKET_SIZE - 4) nameLen = VIA_PACKET_SIZE - 4;
    memcpy(&info[4], DEVICE_NAME, nameLen);
    viaInfoChar.write(info, VIA_PACKET_SIZE);
}
