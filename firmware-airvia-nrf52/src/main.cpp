// Copyright 2026 Positron Electronic
// SPDX-License-Identifier: GPL-2.0-or-later
//
// Zeopad V3 Wireless — Custom nRF52840 (nice!nano v2) Firmware:
//   - BLE HID Keyboard + Consumer Media (BLEHidAdafruit)
//   - Native Apple BLE-MIDI Controller (BLEMidi, 4 encoder CC groups x 11 banks)
//   - AirVIA VIA v13 BLE GATT Configurator (0xFF60 / 0xFF61 / 0xFF62)
//   - BLE Battery Service (BLEBas, reads nRF52840 VDDH)
//   - Persistent LittleFS storage for keymap, 4x encoder maps, and 16 macros

#include <Arduino.h>
#include <bluefruit.h>
#include <nrf_saadc.h>
#include "config.h"
#include "storage.h"
#include "via_ble.h"

static BLEDis         bledis;
static BLEBas         blebas;
static BLEHidAdafruit blehid;
static BLEMidi        blemidi;

// Layer state
static uint8_t  s_defaultLayer = 0;
static uint8_t  s_layerMask    = 0x01; // bitmask of active layers (bit 0 = layer 0)

// MIDI CC bank state (matching Zeopad V3 QMK/Vial 1:1)
static uint8_t  s_midiCc[NUM_ENCODERS] = { 1, 16, 31, 46 };

// Matrix scan & debounce state
static bool     s_rawState[MATRIX_ROWS][MATRIX_COLS]     = {};
static bool     s_stableState[MATRIX_ROWS][MATRIX_COLS]  = {};
static uint32_t s_lastEdgeMs[MATRIX_ROWS][MATRIX_COLS]   = {};
static uint16_t s_activeCode[MATRIX_ROWS][MATRIX_COLS]   = {};
static constexpr uint32_t DEBOUNCE_MS = 5;

// Active HID report state (6KRO + modifier byte)
static uint8_t  s_hidMods    = 0;
static uint8_t  s_hidKeys[6] = {0};

// 4x EC11 quadrature state
static uint8_t  s_encPrev[NUM_ENCODERS]  = {0};
static int8_t   s_encAccum[NUM_ENCODERS] = {0};
static constexpr int8_t ENC_TABLE[16] = {
     0, -1,  1,  0,
     1,  0,  0, -1,
    -1,  0,  0,  1,
     0,  1, -1,  0
};

// Battery update timer
static uint32_t s_lastBattMs = 0;

static uint16_t resolveKeycode(uint8_t row, uint8_t col) {
    for (int8_t l = NUM_LAYERS - 1; l >= 0; l--) {
        if (!(s_layerMask & (1u << l))) continue;
        uint16_t kc = g_cfg.keymap[l][row][col];
        if (kc != KC_TRNS) return kc;
    }
    return g_cfg.keymap[0][row][col];
}

static uint16_t resolveEncoderKeycode(uint8_t enc, uint8_t cw) {
    for (int8_t l = NUM_LAYERS - 1; l >= 0; l--) {
        if (!(s_layerMask & (1u << l))) continue;
        uint16_t kc = g_cfg.encoderMap[l][enc][cw];
        if (kc != KC_TRNS) return kc;
    }
    return g_cfg.encoderMap[0][enc][cw];
}

static void sendHidReport() {
    if (!Bluefruit.connected()) return;
    blehid.keyboardReport(s_hidMods, s_hidKeys);
}

static void addHidKey(uint8_t usage) {
    for (uint8_t i = 0; i < 6; i++) {
        if (s_hidKeys[i] == usage) return;
    }
    for (uint8_t i = 0; i < 6; i++) {
        if (s_hidKeys[i] == 0) {
            s_hidKeys[i] = usage;
            return;
        }
    }
}

static void removeHidKey(uint8_t usage) {
    for (uint8_t i = 0; i < 6; i++) {
        if (s_hidKeys[i] == usage) s_hidKeys[i] = 0;
    }
}

static uint16_t mapConsumerUsage(uint16_t kc) {
    switch (kc) {
        case KC_MUTE: return HID_USAGE_CONSUMER_MUTE;
        case KC_VOLU: return HID_USAGE_CONSUMER_VOLUME_INCREMENT;
        case KC_VOLD: return HID_USAGE_CONSUMER_VOLUME_DECREMENT;
        case KC_MNXT: return HID_USAGE_CONSUMER_SCAN_NEXT;
        case KC_MPRV: return HID_USAGE_CONSUMER_SCAN_PREVIOUS;
        case KC_MSTP: return HID_USAGE_CONSUMER_STOP;
        case KC_MPLY: return HID_USAGE_CONSUMER_PLAY_PAUSE;
        default:      return 0;
    }
}

static void sendMidiCC(uint8_t channel, uint8_t cc, uint8_t value) {
    if (!Bluefruit.connected()) return;
    uint8_t msg[3] = { uint8_t(0xB0 | (channel & 0x0F)), uint8_t(cc & 0x7F), uint8_t(value & 0x7F) };
    blemidi.send(msg, sizeof(msg));
}

static void runMacroSlot(uint8_t slot) {
    if (slot >= MACRO_COUNT || !Bluefruit.connected()) return;
    // AirVIA MacroEditor stores leading 0x00, then slot 0..N as null-terminated ASCII strings.
    uint16_t idx = (g_cfg.macroBuffer[0] == 0x00) ? 1 : 0;
    uint8_t currentSlot = 0;
    while (idx < MACRO_BUFFER_SIZE && currentSlot < slot) {
        if (g_cfg.macroBuffer[idx] == 0x00) currentSlot++;
        idx++;
    }
    if (currentSlot != slot || idx >= MACRO_BUFFER_SIZE) return;

    char text[128];
    uint8_t outLen = 0;
    while (idx < MACRO_BUFFER_SIZE && g_cfg.macroBuffer[idx] != 0x00 && outLen < sizeof(text) - 1) {
        text[outLen++] = char(g_cfg.macroBuffer[idx++]);
    }
    text[outLen] = '\0';
    if (outLen > 0) {
        blehid.keySequence(text, 8);
    }
}

static uint8_t qkModMaskToHid(uint8_t mod5) {
    // QK_MODS bits: 0=Ctrl, 1=Shift, 2=Alt, 3=GUI, 4=Right-side flag
    uint8_t base = mod5 & 0x0F;
    return (mod5 & 0x10) ? uint8_t(base << 4) : base;
}

static void executeKeycode(uint16_t kc, bool pressed) {
    if (kc == KC_NO || kc == KC_TRNS) return;

    // 1. Bootloader jump
    if (kc == QK_BOOT) {
        if (pressed) enterUf2Dfu();
        return;
    }

    // 2. Layer switching (0x5200..0x52FF)
    if ((kc & 0xFF00) == 0x5200) {
        uint8_t action = (kc >> 5) & 0x07;
        uint8_t layer  = kc & 0x1F;
        if (layer >= NUM_LAYERS) return;
        if (action == 0) { // MO(layer)
            if (pressed) s_layerMask |= (1u << layer);
            else         s_layerMask &= ~(1u << layer);
        } else if (action == 1 && pressed) { // TG(layer)
            s_layerMask ^= (1u << layer);
        } else if (action == 2 && pressed) { // TO(layer)
            s_layerMask = (1u << layer);
        } else if (action == 3 && pressed) { // DF(layer)
            s_defaultLayer = layer;
            s_layerMask = (1u << layer);
        }
        if (s_layerMask == 0) s_layerMask = (1u << s_defaultLayer);
        return;
    }

    // 3. Macros M0..M15 (0x7700..0x770F)
    if (kc >= QK_MACRO_0 && kc <= QK_MACRO_MAX) {
        if (pressed) runMacroSlot(uint8_t(kc - QK_MACRO_0));
        return;
    }

    // 4. Custom BLE-MIDI keycodes (0x7E00..0x7E12)
    if (kc >= MIDI_CC1 && kc <= MIDI_CC11) {
        if (pressed) {
            uint8_t bank = uint8_t(kc - MIDI_CC1 + 1);
            s_midiCc[0] = bank;
            s_midiCc[1] = bank + 15;
            s_midiCc[2] = bank + 30;
            s_midiCc[3] = bank + 45;
        }
        return;
    }
    if (kc >= MIDI_E1_CW && kc <= MIDI_E4_CCW) {
        if (pressed) {
            uint8_t idx = uint8_t(kc - MIDI_E1_CW);
            uint8_t enc = idx >> 1;
            uint8_t val = (idx & 1) ? 63 : 65; // even = CW (65), odd = CCW (63)
            sendMidiCC(0, s_midiCc[enc], val);
        }
        return;
    }

    // 5. Consumer / Media keys
    uint16_t consumer = mapConsumerUsage(kc);
    if (consumer != 0) {
        if (!Bluefruit.connected()) return;
        if (pressed) blehid.consumerKeyPress(consumer);
        else         blehid.consumerKeyRelease();
        return;
    }

    // 6. Raw modifier keys (0x00E0..0x00E7)
    if (kc >= 0x00E0 && kc <= 0x00E7) {
        uint8_t bit = uint8_t(1u << (kc - 0x00E0));
        if (pressed) s_hidMods |= bit;
        else         s_hidMods &= ~bit;
        sendHidReport();
        return;
    }

    // 7. Modified basic keycodes QK_MODS (0x0100..0x1FFF)
    if (kc >= 0x0100 && kc < 0x2000) {
        uint8_t modBits = qkModMaskToHid((kc >> 8) & 0x1F);
        uint8_t usage   = kc & 0xFF;
        if (pressed) {
            s_hidMods |= modBits;
            addHidKey(usage);
        } else {
            removeHidKey(usage);
            s_hidMods &= ~modBits;
        }
        sendHidReport();
        return;
    }

    // 8. Basic HID usage keycodes (0x0004..0x00DF)
    if (kc >= 0x0004 && kc <= 0x00DF) {
        if (pressed) addHidKey(uint8_t(kc));
        else         removeHidKey(uint8_t(kc));
        sendHidReport();
    }
}

static void tapKeycode(uint16_t kc) {
    executeKeycode(kc, true);
    if (kc < MIDI_CC1 || kc > MIDI_E4_CCW) {
        delay(6);
        executeKeycode(kc, false);
    }
}

static void hardwareInit() {
    // Rows: input with pulldown (COL2ROW: driving COL high raises ROW through 1N4148)
    for (uint8_t r = 0; r < MATRIX_ROWS; r++) {
        nrf_gpio_cfg_input(ROW_PINS[r], NRF_GPIO_PIN_PULLDOWN);
    }
    // Cols: output driven low at idle
    for (uint8_t c = 0; c < MATRIX_COLS; c++) {
        nrf_gpio_cfg_output(COL_PINS[c]);
        nrf_gpio_pin_clear(COL_PINS[c]);
    }
    // 4x EC11 Encoders: input with pullup (C pin wired to GND)
    for (uint8_t e = 0; e < NUM_ENCODERS; e++) {
        nrf_gpio_cfg_input(ENC_A_PINS[e], NRF_GPIO_PIN_PULLUP);
        nrf_gpio_cfg_input(ENC_B_PINS[e], NRF_GPIO_PIN_PULLUP);
        uint8_t a = nrf_gpio_pin_read(ENC_A_PINS[e]) ? 1 : 0;
        uint8_t b = nrf_gpio_pin_read(ENC_B_PINS[e]) ? 1 : 0;
        s_encPrev[e] = (a << 1) | b;
    }
}

static void scanMatrix() {
    const uint32_t now = millis();
    for (uint8_t c = 0; c < MATRIX_COLS; c++) {
        nrf_gpio_pin_set(COL_PINS[c]);
        delayMicroseconds(15);

        for (uint8_t r = 0; r < MATRIX_ROWS; r++) {
            bool pressed = (nrf_gpio_pin_read(ROW_PINS[r]) != 0);
            if (pressed != s_rawState[r][c]) {
                s_rawState[r][c]   = pressed;
                s_lastEdgeMs[r][c] = now;
            }
            if ((now - s_lastEdgeMs[r][c]) >= DEBOUNCE_MS && pressed != s_stableState[r][c]) {
                s_stableState[r][c] = pressed;
                if (pressed) {
                    uint16_t kc = resolveKeycode(r, c);
                    s_activeCode[r][c] = kc;
                    executeKeycode(kc, true);
                } else {
                    executeKeycode(s_activeCode[r][c], false);
                    s_activeCode[r][c] = KC_NO;
                }
            }
        }

        nrf_gpio_pin_clear(COL_PINS[c]);
    }
}

static void scanEncoders() {
    for (uint8_t e = 0; e < NUM_ENCODERS; e++) {
        uint8_t a = nrf_gpio_pin_read(ENC_A_PINS[e]) ? 1 : 0;
        uint8_t b = nrf_gpio_pin_read(ENC_B_PINS[e]) ? 1 : 0;
        uint8_t cur = (a << 1) | b;
        if (cur == s_encPrev[e]) continue;

        int8_t delta = ENC_TABLE[(s_encPrev[e] << 2) | cur];
        s_encPrev[e] = cur;
        s_encAccum[e] += delta;

        if (s_encAccum[e] >= 4) {
            s_encAccum[e] = 0;
            tapKeycode(resolveEncoderKeycode(e, 1)); // CW
        } else if (s_encAccum[e] <= -4) {
            s_encAccum[e] = 0;
            tapKeycode(resolveEncoderKeycode(e, 0)); // CCW
        }
    }
}

static uint8_t readBatteryPercent() {
    // Measure internal nRF52840 VDDH/5 via SAADC (0.6V internal ref, gain 1/2 -> 1.2V FS -> 6.0V VDDH FS)
    nrf_saadc_value_t raw = 0;
    nrf_saadc_channel_config_t cfg = {};
    cfg.resistor_p = NRF_SAADC_RESISTOR_DISABLED;
    cfg.resistor_n = NRF_SAADC_RESISTOR_DISABLED;
    cfg.gain       = NRF_SAADC_GAIN1_2;
    cfg.reference  = NRF_SAADC_REFERENCE_INTERNAL;
    cfg.acq_time   = NRF_SAADC_ACQTIME_10US;
    cfg.mode       = NRF_SAADC_MODE_SINGLE_ENDED;
    cfg.burst      = NRF_SAADC_BURST_DISABLED;

    nrf_saadc_channel_init(NRF_SAADC, 0, &cfg);
    nrf_saadc_channel_input_set(NRF_SAADC, 0, NRF_SAADC_INPUT_VDDHDIV5, NRF_SAADC_INPUT_DISABLED);
    nrf_saadc_resolution_set(NRF_SAADC, NRF_SAADC_RESOLUTION_12BIT);
    nrf_saadc_enable(NRF_SAADC);
    nrf_saadc_buffer_init(NRF_SAADC, &raw, 1);
    nrf_saadc_task_trigger(NRF_SAADC, NRF_SAADC_TASK_START);
    while (!nrf_saadc_event_check(NRF_SAADC, NRF_SAADC_EVENT_STARTED)) {}
    nrf_saadc_event_clear(NRF_SAADC, NRF_SAADC_EVENT_STARTED);
    nrf_saadc_task_trigger(NRF_SAADC, NRF_SAADC_TASK_SAMPLE);
    while (!nrf_saadc_event_check(NRF_SAADC, NRF_SAADC_EVENT_END)) {}
    nrf_saadc_event_clear(NRF_SAADC, NRF_SAADC_EVENT_END);
    nrf_saadc_disable(NRF_SAADC);

    if (raw < 0) raw = 0;
    // mV = raw * 6000 / 4096
    uint32_t mv = (uint32_t(raw) * 6000UL) >> 12;
    if (mv >= 4200) return 100;
    if (mv <= 3300) return 0;
    return uint8_t(((mv - 3300) * 100UL) / 900UL);
}

static void startAdvertising() {
    Bluefruit.Advertising.addFlags(BLE_GAP_ADV_FLAGS_LE_ONLY_GENERAL_DISC_MODE);
    Bluefruit.Advertising.addTxPower();
    Bluefruit.Advertising.addAppearance(BLE_APPEARANCE_HID_KEYBOARD);

    // Primary adv packet: HID + AirVIA VIA v13 service (0xFF60) so Web Bluetooth filter finds us immediately!
    Bluefruit.Advertising.addService(blehid);
    Bluefruit.Advertising.addService(viaService);

    // Scan response packet: full device name + BLE-MIDI 128-bit UUID
    Bluefruit.ScanResponse.addName();
    Bluefruit.ScanResponse.addService(blemidi);

    Bluefruit.Advertising.restartOnDisconnect(true);
    Bluefruit.Advertising.setInterval(32, 244); // 20 ms fast, 152.5 ms slow
    Bluefruit.Advertising.setFastTimeout(30);
    Bluefruit.Advertising.start(0);
}

void setup() {
    storageInit();
    hardwareInit();

    Bluefruit.configPrphBandwidth(BANDWIDTH_MAX);
    Bluefruit.begin();
    Bluefruit.setTxPower(8); // +8 dBm max on nRF52840
    Bluefruit.setName(DEVICE_NAME);

    bledis.setManufacturer("Positron Electronic");
    bledis.setModel("Zeopad V3 Wireless");
    bledis.begin();

    blebas.begin();
    blebas.write(readBatteryPercent());

    blehid.begin();
    blemidi.begin();
    viaBleBegin();

    startAdvertising();
}

void loop() {
    scanMatrix();
    scanEncoders();
    storageTick();

    if (millis() - s_lastBattMs >= 30000UL) {
        s_lastBattMs = millis();
        if (Bluefruit.connected()) {
            blebas.notify(readBatteryPercent());
        }
    }

    delay(1);
}
