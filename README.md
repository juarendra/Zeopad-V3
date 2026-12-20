<div align="center">

# Zeopad V3

**Macropad 8 Tombol + 4 Rotary Encoder EC11 · QMK · VIA · USB MIDI Controller**  
*Open-source hardware, 3D case, handwire diagram, & firmware by **Positron Electronic***

[![Build firmware](https://github.com/juarendra/Zeopad-V3/actions/workflows/build.yml/badge.svg)](https://github.com/juarendra/Zeopad-V3/actions/workflows/build.yml)
![MCU](https://img.shields.io/badge/MCU-STM32F401%20Black%20Pill-1a1a2e?style=flat)
![Firmware](https://img.shields.io/badge/Firmware-QMK%20%2B%20VIA-007acc?style=flat)
![MIDI](https://img.shields.io/badge/USB-MIDI%20Controller-b83a2d?style=flat)
![License](https://img.shields.io/badge/License-GPL--2.0-green?style=flat)

<br>

<img src="3D/Isometric.png" alt="Zeopad V3 Isometric Render" width="47%" />
<img src="3D/Top%20View.png" alt="Zeopad V3 Top View Render" width="47%" />

<p>
  <a href="DOC/Buku%20Panduan%20Zeopad%20V3.pdf"><b>Buku Panduan (PDF)</b></a> ·
  <a href="DOC/Handwire%20Diagram%20Zeopad%20V3.pdf"><b>Handwire Diagram (PDF)</b></a> ·
  <a href="zeopadv3_via_definitions.json"><b>File JSON VIA</b></a> ·
  <a href="3D/Case"><b>3D Case (STL/STEP)</b></a>
</p>

</div>

---

## Apa itu Zeopad V3?

**Zeopad V3** adalah macropad mekanikal open-source (penerus dari [Zeapad-Pro](https://github.com/juarendra/Zeapad-Pro-QMK-VIA)) yang dirancang untuk kebutuhan **editing video/foto, produksi musik (DAW), desain grafis, streaming, dan produktivitas harian**.

Dibangun di atas mikrokontroler **STM32F401 Black Pill**, seluruh **8 tombol MX** dan **4 rotary encoder EC11** (putar CW/CCW + tekan) bisa diprogram ulang secara instan lewat browser di [usevia.app](https://usevia.app) tanpa perlu coding atau compile ulang, lengkap dengan **32 slot macro** dan mode **USB MIDI Controller**.

### Fitur Utama

- **8 Tombol MX + 4 Rotary Encoder EC11** — Grid 2×4 tombol mekanikal ditambah 4 knob putar dengan push switch (`1×12` direct-pin ke GND, tanpa dioda).
- **Kustomisasi Instan via VIA** — Atur ulang semua tombol, aksi putar & tekan tiap encoder per layer langsung dari browser (`usevia.app`).
- **32 Slot Macro (Expanded EEPROM)** — Wear-levelled EEPROM `4 KB logical / 8 KB backing` untuk menyimpan teks panjang dan rangkaian shortcut.
- **Mode USB MIDI Controller (`MIDI_ADVANCED`)** — 4 grup encoder MIDI CC relative (`65` CW / `63` CCW) dengan 11 bank pilihan (`44` kontrol CC virtual) untuk Ableton, FL Studio, Reaper, Lightroom (MIDI2LR), Premiere, dan DaVinci Resolve.
- **Siap Cetak 3D & Rakit Sendiri** — Termasuk file STL case & knob siap print, CAD `.step`, skematik handwire lengkap, dan buku panduan pengguna.

---

## Isi Repository Ini

| Kategori | File / Folder | Keterangan |
|---|---|---|
| **Buku Panduan User** | [`DOC/Buku Panduan Zeopad V3.pdf`](DOC/Buku%20Panduan%20Zeopad%20V3.pdf) · [`PANDUAN_ZEOPAD_V3.md`](DOC/PANDUAN_ZEOPAD_V3.md) | Panduan lengkap pemakaian, VIA, macro, mode USB MIDI, update firmware, dan troubleshooting |
| **Handwire Diagram (Wired)** | [`DOC/Handwire Diagram Zeopad V3.pdf`](DOC/Handwire%20Diagram%20Zeopad%20V3.pdf) · [`.svg`](DOC/Handwire%20Diagram%20Zeopad%20V3.svg) · [`HANDWIRE_DIAGRAM.md`](DOC/HANDWIRE_DIAGRAM.md) | Skematik wiring STM32F401 direct-pin (tanpa dioda), kaki EC11, & pinout Black Pill |
| **Handwire Diagram (Wireless)** | [`DOC/Handwire Diagram Zeopad V3 Wireless (nice!nano).pdf`](DOC/Handwire%20Diagram%20Zeopad%20V3%20Wireless%20(nice!nano).pdf) · [`.svg`](DOC/Handwire%20Diagram%20Zeopad%20V3%20Wireless%20(nice!nano).svg) · [`HANDWIRE_WIRELESS_NICENANO.md`](DOC/HANDWIRE_WIRELESS_NICENANO.md) | Skematik wiring nice!nano v2 Matrix 3×4 + dioda 1N4148, 4× EC11, & LiPo 3.7V + saklar power |
| **File 3D Case & CAD** | [`3D/Case/`](3D/Case) (`Top Case.stl`, `Bottom Case.stl`, `Knob.stl`) · [`3D/zeopad v3.step`](3D/zeopad%20v3.step) | File 3D print case & knob, file CAD editable `.step`, serta gambar render |
| **Konfigurasi VIA** | [`zeopadv3_via_definitions.json`](zeopadv3_via_definitions.json) | Definisi layout untuk tab **Design** di [usevia.app](https://usevia.app) |
| **Firmware QMK / Vial (Wired)** | [`keyboards/zeopad/`](keyboards/zeopad) | Source code firmware QMK (`default` untuk VIA & `vial` untuk **Vial Web** di `vial.rocks`) |
| **Firmware ZMK (Wireless)** | [`zmk-wireless/`](zmk-wireless) · [`zmk-wireless/README.md`](zmk-wireless/README.md) | Shield & keymap ZMK v0.3 untuk **nice!nano v2** (Bluetooth 5-profile + **ZMK Studio**) |
| **CI Build Otomatis** | [`build.yml`](.github/workflows/build.yml) · [`build-zmk.yml`](.github/workflows/build-zmk.yml) | Otomatis compile `zeopad_v3_default` (VIA), `zeopad_v3_vial` (Vial), & `zeopad_v3_wireless_zmk` (`.uf2`) |

---

## Spesifikasi Hardware

| Parameter | Detail |
|---|---|
| **MCU** | STM32F401CC/CE (Black Pill F401, `blackpill_f401`) |
| **Firmware** | QMK Firmware · VIA programmable |
| **Tombol** | 8× MX switch + 4× encoder push switch, `1×12` direct-pin ke GND (tanpa dioda) |
| **Rotary Encoder** | 4× EC11 (resolusi 4), mendukung per-layer encoder map (`ENCODER_MAP_ENABLE`) |
| **USB MIDI** | `MIDI_ADVANCED`, 4 grup CC × 11 bank pilihan pada Layer 3 |
| **Macro Memory** | 32 slot (`M0–M31`), wear-levelled EEPROM `4 KB` logical / `8 KB` backing |
| **RGB** | Nonaktif (`RGBLIGHT_ENABLE = no`) |
| **Bootloader / Flash** | STM32 DFU (USB) atau ST-Link (SWD) |
| **USB ID** | VID `0x3454` / PID `0x5446` |

---

## Handwire Diagram & Pinout

Zeopad V3 memakai wiring **Direct-Pin ke GND** (`DIRECT_PINS`), sehingga **tidak memerlukan dioda 1N4148**. Lihat diagram cetak resolusi tinggi di [`DOC/Handwire Diagram Zeopad V3.pdf`](DOC/Handwire%20Diagram%20Zeopad%20V3.pdf) atau [`DOC/HANDWIRE_DIAGRAM.md`](DOC/HANDWIRE_DIAGRAM.md).

<div align="center">
  <a href="DOC/Handwire%20Diagram%20Zeopad%20V3.pdf">
    <img src="DOC/Handwire%20Diagram%20Zeopad%20V3.svg" alt="Handwire Diagram Zeopad V3" width="100%" />
  </a>
</div>

| Fungsi | Posisi | Pin STM32F401 |
|---|---|---|
| **Keys 1–4** (baris atas, kiri → kanan) | Matrix `0–3` | `PB13`, `PB14`, `PB10`, `PB1` *(ke GND)* |
| **Keys 5–8** (baris bawah, kiri → kanan) | Matrix `4–7` | `PB15`, `PA8`, `PB0`, `PA7` *(ke GND)* |
| **Encoder 1 (`E1` — kiri atas)** | Push `8` · A / B | Push `PA15` · A `PB3` / B `PB4` *(C ke GND)* |
| **Encoder 2 (`E2` — tengah atas)** | Push `9` · A / B | Push `PB5` · A `PB6` / B `PB7` *(C ke GND)* |
| **Encoder 3 (`E3` — kanan atas)** | Push `10` · A / B | Push `PA6` · A `PA5` / B `PA4` *(C ke GND)* |
| **Encoder 4 (`E4` — kanan bawah)** | Push `11` · A / B | Push `PA3` · A `PA2` / B `PA1` *(C ke GND)* |

---

## Layout Layer & Mode USB MIDI

```text
[E1]        [E2]
[K1][K2][K3][K4]        [E3]
[K5][K6][K7][K8]        [E4]
```

| Layer | Fungsi Bawaan |
|---|---|
| **Layer 0 (`_BASE`)** | `K1–K3`: `1–3`, `K4`: `TG(_FN1)`, `K5–K8`: `5–8` · Putar `E1–E4`: Volume Down/Up |
| **Layer 1 (`_FN1`)** | `K4`: `TG(_FN2)` · Posisi lain `KC_TRNS` (siap dikustomisasi di VIA) |
| **Layer 2 (`_FN2`)** | `K4`: `TG(_FN3)` · Posisi lain `KC_TRNS` (siap dikustomisasi di VIA) |
| **Layer 3 (`_FN3` — MIDI)** | `K1–K8` + Push `E1–E3`: pilih bank `MIDI_CC1`–`MIDI_CC11` · Push `E4`: `TO(_BASE)` · Putar `E1–E4`: kirim MIDI CC relative (`65` CW / `63` CCW) |

<details>
<summary><b>Lihat tabel pemetaan Bank MIDI CC (Layer 3)</b></summary>

| Tombol Pemilih | ENC 1 (`E1`) | ENC 2 (`E2`) | ENC 3 (`E3`) | ENC 4 (`E4`) |
|---|---|---|---|---|
| `MIDI_CC1` (`K1`) | CC 1 | CC 16 | CC 31 | CC 46 |
| `MIDI_CC2` (`K2`) | CC 2 | CC 17 | CC 32 | CC 47 |
| `MIDI_CC3` … `MIDI_CC10` | CC 3 … 10 | CC 18 … 25 | CC 33 … 40 | CC 48 … 55 |
| `MIDI_CC11` (`E3 Push`) | CC 11 | CC 26 | CC 41 | CC 56 |

</details>

---

## Cara Menggunakan dengan Vial Web (`vial.rocks`) atau VIA

### Opsi 1 — Vial Web (Rekomendasi, Tanpa Upload JSON)

Jika menggunakan firmware **`zeopad_v3_vial`**, definisi layout & semua custom keycode MIDI sudah tertanam langsung di dalam firmware:

1. Colok **Zeopad V3** ke PC via kabel USB-C data.
2. Buka [vial.rocks](https://vial.rocks) di Chrome / Edge (atau aplikasi Vial Desktop).
3. Klik **Start Vial** → pilih **Zeopad V3** → layout 8 tombol + 4 encoder (`CCW / Push / CW`) langsung muncul otomatis **tanpa perlu upload JSON**.
4. Saat diminta unlock (untuk ubah Macro, Tap Dance, Combo, Key Override, atau QMK Settings), tahan **Key 1 + Key 4** bersamaan selama ~2 detik.

### Opsi 2 — VIA (`usevia.app`)

Jika menggunakan firmware **`zeopad_v3_default`**:

1. Colok **Zeopad V3** ke PC via kabel USB-C data.
2. Buka [usevia.app](https://usevia.app) di Chrome / Edge → tab **Settings** → aktifkan **Show Design Tab**.
3. Masuk tab **Design**, pastikan **Use V2 definitions (deprecated)** dalam keadaan **OFF**, lalu klik **Load** dan pilih [`zeopadv3_via_definitions.json`](zeopadv3_via_definitions.json).
4. Buka tab **Configure** → klik **Authorize device** → pilih **Zeopad V3**.
5. Atur tombol, putaran/tekan encoder, dan **32 slot macro** sesuai kebutuhan.

---

## Build & Flash Firmware

### Compile Firmware

Source keyboard berada di `keyboards/zeopad/`. Anda dapat mengunduh hasil compile otomatis (`.hex` & `.bin`) langsung dari tab **Actions** GitHub, atau compile lokal terhadap tree `qmk_firmware`:

```bash
# 1. Salin folder keyboard ke tree qmk_firmware
cp -r keyboards/zeopad /path/to/qmk_firmware/keyboards/

# 2a. Compile firmware VIA (default) dengan Docker
docker run --rm -v /path/to/qmk_firmware:/data -w /data \
    ghcr.io/qmk/qmk_cli qmk compile -kb zeopad/v3 -km default

# 2b. Compile firmware Vial (untuk vial.rocks) terhadap tree vial-qmk
cp -r keyboards/zeopad /path/to/vial-qmk/keyboards/
docker run --rm -v /path/to/vial-qmk:/data -w /data \
    ghcr.io/qmk/qmk_cli qmk compile -kb zeopad/v3 -km vial
```

Output: `.build/zeopad_v3_default.hex` dan `zeopad_v3_default.bin`.

### Flash ke Board Black Pill

- **Via USB DFU (tanpa alat tambahan):**
  1. Tahan tombol **BOOT0**, tekan & lepas **NRST** (board masuk mode STM32 DFU).
  2. Flash `zeopad_v3_default.hex` / `.bin` (`0x08000000`) menggunakan QMK Toolbox, `dfu-util`, atau STM32CubeProgrammer.
  3. Lepas **BOOT0** dan tekan **NRST**.

- **Via ST-Link (SWD):**
  1. Cabut USB-C, sambungkan ST-Link ke header SWD bawah (`3V3`, `SWDIO`, `SWCLK`, `GND`).
  2. Jalankan perintah berikut (tambahkan `-e all` jika ingin Mass Erase untuk mereset EEPROM VIA):
     ```sh
     STM32_Programmer_CLI.exe -c port=SWD mode=UR freq=480 -w zeopad_v3_default.hex -v -rst
     ```

---

## Struktur Repository

```text
Zeopad-V3/
├── 3D/
│   ├── Case/
│   │   ├── Top Case.stl               # Casing atas siap 3D print
│   │   ├── Bottom Case.stl            # Casing bawah siap 3D print
│   │   └── Knob.stl                   # Knob rotary encoder EC11
│   ├── zeopad v3.step                 # Model CAD 3D editable
│   ├── Isometric.png                  # Render 3D isometrik
│   └── Top View.png                   # Render tampak atas
├── DOC/
│   ├── Buku Panduan Zeopad V3.pdf     # User manual siap cetak (6 hal. A4)
│   ├── PANDUAN_ZEOPAD_V3.md           # User manual versi Markdown
│   ├── Handwire Diagram Zeopad V3.pdf # Diagram wiring cetak (A4 Landscape)
│   ├── Handwire Diagram Zeopad V3.svg # Diagram wiring vektor
│   └── HANDWIRE_DIAGRAM.md            # Tabel pinout & catatan handwire
├── keyboards/zeopad/
│   ├── info.json                      # Metadata USB, 4 encoder, & layout
│   └── v3/
│       ├── keyboard.json              # Direct-pin 1×12 & board blackpill_f401
│       ├── config.h                   # 32 macro EEPROM, MIDI_ADVANCED
│       ├── rules.mk                   # Feature toggles (VIA, MIDI, Encoder Map)
│       ├── chconf.h / halconf.h / mcuconf.h
│       └── keymaps/default/keymap.c   # 4 layer, MIDI CC logic, & encoder_map
├── .github/workflows/build.yml        # GitHub Actions auto-build firmware
├── zeopadv3_via_definitions.json      # Definisi VIA Design Tab
└── CHANGELOG.md
```

---

<div align="center">
  <sub>© Positron Electronic · Open Source Firmware (GPL-2.0-or-later)</sub>
</div>
