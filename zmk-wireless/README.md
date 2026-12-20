# Zeopad V3 Wireless — Firmware ZMK (nice!nano v2)

Firmware Bluetooth + USB untuk **Zeopad V3 Wireless** berbasis **nice!nano v2 (`nRF52840`)** + baterai LiPo 3.7V, lengkap dengan dukungan **ZMK Studio (`https://zmk.studio`)** untuk ganti keymap langsung dari browser tanpa compile ulang.

- Diagram Wiring: [`DOC/Handwire Diagram Zeopad V3 Wireless (nice!nano).pdf`](../DOC/Handwire%20Diagram%20Zeopad%20V3%20Wireless%20(nice!nano).pdf) · [`HANDWIRE_WIRELESS_NICENANO.md`](../DOC/HANDWIRE_WIRELESS_NICENANO.md)

---

## 1. Cara Mendapatkan & Flash Firmware (`.uf2`)

1. Setiap push ke folder `zmk-wireless/` otomatis memicu workflow **Build ZMK Wireless Firmware** di tab **GitHub Actions**.
2. Unduh artifact **`zeopad_v3_wireless_zmk`**, ekstrak file:
   - `zeopad_v3_wireless-nice_nano_v2-zmk.uf2` (firmware utama + ZMK Studio)
   - `settings_reset-nice_nano_v2-zmk.uf2` (opsional, untuk reset total pairing Bluetooth)
3. Hubungkan **nice!nano v2** via USB-C ke PC.
4. Sentuhkan pin **`RST`** ke **`GND`** sebanyak **2× cepat** (atau tekan `E2 Push` pada Layer 2 jika firmware sudah terpasang) → muncul flashdisk bernama **`NICENANO`**.
5. Drag-and-drop file `zeopad_v3_wireless-nice_nano_v2-zmk.uf2` ke dalam drive **`NICENANO`**. Board otomatis reboot dan siap dipakai!

---

## 2. Cara Setting di Browser — ZMK Studio (`zmk.studio`)

nice!nano v2 (Bluetooth) menggunakan **ZMK**, bukan QMK/Vial, sehingga pengganti Vial Web adalah **ZMK Studio**:

1. Hubungkan Zeopad V3 Wireless ke PC via **USB-C** (atau BLE lewat aplikasi ZMK Studio Desktop).
2. Buka **[https://zmk.studio](https://zmk.studio)** di Chrome / Edge → pilih **USB** → pilih **Zeopad V3 Wireless**.
3. Saat diminta **Unlock**, tekan **Key 1 + Key 4** bersamaan (atau tekan `E1 Push` pada Layer 2).
4. Klik tombol di layar untuk mengubah keycode, shortcut, layer, atau mengaktifkan 2 layer tambahan (`extra1`, `extra2`), lalu klik **Save** — tersimpan permanen di memori nice!nano!

> **Catatan Encoder & Macro:** ZMK Studio saat ini berfokus pada keymap tombol & layer. Untuk mengubah aksi putaran **4 rotary encoder (`sensor-bindings`)** atau menambah definisi macro baru, edit [`config/zeopad_v3.keymap`](config/zeopad_v3.keymap) (bisa juga secara visual lewat [Keymap Editor](https://nickcoutsos.github.io/keymap-editor/)), lalu push ke GitHub untuk auto-build `.uf2` baru.

---

## 3. Peta Layer Bawaan

| Layer | `K1–K4` | `K5–K8` | `E1–E4 Push` | `E1–E4 Putar (CW / CCW)` |
|---|---|---|---|---|
| **0: Base** | `1`, `2`, `3`, `TG(1)` | `5`, `6`, `7`, `8` | Mute, Play/Pause, Copy, Paste | Vol ±, PgUp/Dn, Zoom ±, Arrow →/← |
| **1: Edit** | Undo, Redo, Save, `TG(2)` | Cut, Copy, Paste, `TO(0)` | Prev, Next, Reset Zoom, `TO(0)` | Vol ±, Brightness ±, Brush `]`/`[`, Arrow →/← |
| **2: BT / Sys** | `BT 1`, `BT 2`, `BT 3`, `BT 4` | `BT 5`, `OUT_TOG` (USB/BLE), `BT_CLR`, `TO(0)` | `Studio Unlock`, `Bootloader`, `Reset`, `TO(0)` | Vol ±, PgUp/Dn, Zoom ±, Arrow →/← |
| **3–4: Extra** | *Reserved untuk ZMK Studio* | *Reserved untuk ZMK Studio* | *Reserved untuk ZMK Studio* | — |
