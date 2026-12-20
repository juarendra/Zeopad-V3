# Buku Panduan Zeopad V3

**Positron Electronic** · Macropad 8 Tombol + 4 Rotary Encoder EC11 · STM32F401 Black Pill · QMK + VIA + USB MIDI

- Versi cetak (A4 PDF): [`Buku Panduan Zeopad V3.pdf`](Buku%20Panduan%20Zeopad%20V3.pdf)
- Dokumentasi Wiring: [`Handwire Diagram Zeopad V3.pdf`](Handwire%20Diagram%20Zeopad%20V3.pdf) · [`HANDWIRE_DIAGRAM.md`](HANDWIRE_DIAGRAM.md)

<div align="center">
<img src="../3D/Isometric.png" width="480" alt="Zeopad V3 Macropad">
</div>

---

## 1. Mulai dalam 3 Langkah

1. **Colok USB-C** — Hubungkan Zeopad V3 ke PC. Tidak perlu driver; langsung dikenali sebagai keyboard & USB MIDI device (`VID 0x3454` / `PID 0x5446`).
2. **Buka VIA** — Kunjungi [usevia.app](https://usevia.app) di Chrome/Edge atau buka aplikasi VIA.
3. **Klik & atur** — Klik tombol atau knob di layar dan pilih fungsi baru. Pengaturan tersimpan langsung di memori internal macropad.

---

## 2. Kenali Perangkat & Peta Bawaan

<div align="center">
<img src="../3D/Top%20View.png" width="420" alt="Zeopad V3 Top View">
</div>

- **Tombol 2×4:** Baris atas `K1–K4` (kiri → kanan), baris bawah `K5–K8` (kiri → kanan).
- **4 Rotary Encoder:** `E1` (kiri atas), `E2` (tengah atas), `E3` (kanan atas), `E4` (kanan bawah) — masing-masing punya putaran CW/CCW dan push switch.

### Layer Bawaan

| Layer | Tombol `K1–K4` | Tombol `K5–K8` | Encoder Push (`E1–E4`) | Encoder Putar (`E1–E4`) |
|---|---|---|---|---|
| **Layer 0 (`_BASE`)** | `1`, `2`, `3`, `TG(_FN1)` | `5`, `6`, `7`, `8` | `KC_TRNS` | Volume Down / Up (`KC_VOLD` / `KC_VOLU`) |
| **Layer 1 (`_FN1`)** | `KC_TRNS`, `KC_TRNS`, `KC_TRNS`, `TG(_FN2)` | `KC_TRNS` | `KC_TRNS` | `KC_TRNS` |
| **Layer 2 (`_FN2`)** | `KC_TRNS`, `KC_TRNS`, `KC_TRNS`, `TG(_FN3)` | `KC_TRNS` | `KC_TRNS` | `KC_TRNS` |
| **Layer 3 (`_FN3` MIDI)** | `MIDI_CC1`–`MIDI_CC4` | `MIDI_CC5`–`MIDI_CC8` | `MIDI_CC9`–`MIDI_CC11`, `TO(_BASE)` | Kirim MIDI CC grup aktif (CW `65` / CCW `63`) |

---

## 3. Hubungkan ke VIA (Sideload JSON)

1. Colok Zeopad V3 ke PC, buka [usevia.app](https://usevia.app).
2. Masuk tab **Settings**, aktifkan **Show Design Tab**.
3. Buka tab **Design** (ikon kuas).
4. Pastikan opsi **Use V2 definitions (deprecated)** tetap **nonaktif (OFF)**.
5. Klik **Load**, pilih [`zeopadv3_via_definitions.json`](../zeopadv3_via_definitions.json).
6. Buka tab **Configure** → klik **Authorize device** → pilih **Zeopad V3**.

Jika masih muncul *searching*, cabut-colok kabel USB-C lalu ulangi dari langkah 3.

---

## 4. Kustomisasi Tombol, Encoder & Mode USB MIDI

### Contoh Keycode Any Key

| Keycode | Fungsi |
|---|---|
| `LALT(KC_TAB)` | Alt + Tab — ganti jendela |
| `LCTL(KC_C)` / `LCTL(KC_V)` | Ctrl + C / Ctrl + V |
| `LGUI(KC_V)` | Win + V — riwayat clipboard |
| `LSFT(LCTL(KC_END))` | Shift + Ctrl + End |
| `LCA(KC_DEL)` | Ctrl + Alt + Del |
| `MT(MOD_RSFT, KC_ENT)` | Tahan = Shift, ketuk = Enter |
| `MO(1)` / `TG(1)` / `TO(0)` | Pindah layer sementara / toggle / langsung |
| `M0 … M31` | Jalankan slot macro 0–31 |

### Mode USB MIDI (Layer 3 / `_FN3`)

| Tombol Pemilih | ENC 1 | ENC 2 | ENC 3 | ENC 4 |
|---|---|---|---|---|
| `MIDI_CC1` (`K1`) | CC 1 | CC 16 | CC 31 | CC 46 |
| `MIDI_CC2` (`K2`) | CC 2 | CC 17 | CC 32 | CC 47 |
| … | … | … | … | … |
| `MIDI_CC11` (`E3 Push`) | CC 11 | CC 26 | CC 41 | CC 56 |

- Putar encoder pada Layer 3 mengirim MIDI CC relative di **Channel 1** (`65` CW / `63` CCW).
- Tekan **E4 Push** (`TO(_BASE)`) untuk kembali ke Layer 0.

---

## 5. Macro (32 Slot)

Zeopad V3 menyediakan **32 slot macro (`M0–M31`)** dengan wear-levelled EEPROM **4 KB logical / 8 KB backing**:
1. Buka panel **Macros** di VIA → pilih slot `M0–M31` → klik ikon pensil.
2. Ketik teks atau rekam kombinasi tombol (contoh `{+KC_LCTL}{KC_C}{-KC_LCTL}`, jeda `{250}`).
3. Klik **Save**, lalu pasang `M0–M31` ke tombol yang diinginkan.

---

## 6. Update Firmware & Recovery

### Opsi A — USB DFU
1. Tahan **BOOT0**, tekan & lepas **NRST** pada board Black Pill.
2. Flash `zeopad_v3_default.hex` (atau `.bin` di `0x08000000`) via QMK Toolbox / STM32CubeProgrammer.
3. Lepas **BOOT0** dan tekan **NRST**.

### Opsi B — ST-Link (SWD)
1. Cabut USB-C, hubungkan ST-Link ke header SWD bawah (`3V3`, `SWDIO`, `SWCLK`, `GND`).
2. Jalankan:
   ```sh
   STM32_Programmer_CLI.exe -c port=SWD mode=UR freq=480 -w zeopad_v3_default.hex -v -rst
   ```
   *(Tambahkan `-e all` jika ingin Mass Erase untuk mereset EEPROM VIA ke bawaan pabrik.)*

---

## 7. Troubleshooting

| Gejala | Solusi |
|---|---|
| VIA tidak mendeteksi Zeopad V3 | Gunakan Chrome/Edge di `usevia.app`, sideload `zeopadv3_via_definitions.json`. |
| Muncul "searching…" terus | Pastikan *Use V2 definitions* OFF, cabut-colok USB-C, ulangi load JSON. |
| Layer "nyasar" / tombol berubah | Tekan `E4 Push` bila di Layer 3 (MIDI) atau cek layer aktif di VIA. |
| Macro tidak jalan | Pastikan tombol berisi `M0–M31` yang sesuai dan sudah klik **Save**. |
| Arah putaran encoder terbalik | Tukar aksi CW/CCW di VIA, atau tukar kabel pin A & B pada encoder tersebut. |
| Tidak merespons sama sekali | Coba kabel/port lain, atau flash ulang via DFU / ST-Link. |

---

© Positron Electronic · Firmware Open Source (GPL-2.0) · [github.com/juarendra/Zeopad-V3](https://github.com/juarendra/Zeopad-V3)
