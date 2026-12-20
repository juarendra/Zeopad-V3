# Zeopad V3 Wireless — Custom AirVIA + BLE-MIDI + BLE Keyboard Firmware (nice!nano v2)

Firmware wireless custom berbasis **PlatformIO + Adafruit Bluefruit nRF52** untuk **nice!nano v2 (`nRF52840`)** yang menggabungkan:

- **BLE HID Keyboard + Consumer/Media** (Windows, macOS, Android, iOS)
- **Native Apple BLE-MIDI Controller** (`03B80E5A-EDE8-4B33-A751-6CE34EC4C700`) — 4 grup encoder CC × 11 bank (`CC 1–11`, `16–26`, `31–41`, `46–56`, relative `65` CW / `63` CCW)
- **AirVIA VIA v13 over BLE** (`0xFF60` / `0xFF61` / `0xFF62`) — remap keymap 4 layer, 4 rotary encoder (`CW/CCW`), 16 slot macro, dan keycode BLE-MIDI langsung dari browser via **AirVIA** tanpa kabel!
- **BLE Battery Service (`0x180F`)** — membaca tegangan internal `VDDH` baterai LiPo 3.7V
- **LittleFS Flash Storage** — semua perubahan dari AirVIA otomatis tersimpan permanen di memori flash nRF52840

## Pinout Hardware
Mengikuti 100% diagram wiring [`DOC/Handwire Diagram Zeopad V3 Wireless (nice!nano).pdf`](../DOC/Handwire%20Diagram%20Zeopad%20V3%20Wireless%20(nice!nano).pdf) (Matrix 3×4 `COL2ROW` + 4× EC11 + LiPo 3.7V pada `B+`/`B-`).

## Build & Flash (`.uf2`)

```sh
cd firmware-airvia-nrf52
pio run
```

Output siap flash: `.pio/build/nicenano/zeopad_v3_airvia.uf2`

1. Colok **nice!nano v2** via USB-C, sentuhkan `RST` ke `GND` **2× cepat** sampai muncul drive **`NICENANO`**.
2. Drag-and-drop `zeopad_v3_airvia.uf2` ke dalam drive **`NICENANO`** (board otomatis reboot).

## Cara Setting di AirVIA
1. Buka **AirVIA** (Chrome / Edge).
2. Di layar awal, klik tombol preset **`Zeopad V3 Wireless (BLE + MIDI)`** (atau load file `zeopadv3_airvia_definition.json`).
3. Klik **Connect** → pilih **`Zeopad V3 AirVIA`** di popup Web Bluetooth.
4. Atur **Keymap (4 layer)**, **4 Encoder (CW/CCW)**, **16 Macro (`M0–M15`)**, serta keycode BLE-MIDI di kategori **Custom** (`MIDI_CC1–11`, `MIDI_E1–E4`) secara wireless — tersimpan otomatis di flash nice!nano!
