# Handwire Diagram — Zeopad V3

**Positron Electronic** · STM32F401 Black Pill · Direct-Pin ke GND (Tanpa Dioda)

- Versi cetak (A4 Landscape PDF): [`Handwire Diagram Zeopad V3.pdf`](Handwire%20Diagram%20Zeopad%20V3.pdf)
- Versi vektor (SVG): [`Handwire Diagram Zeopad V3.svg`](Handwire%20Diagram%20Zeopad%20V3.svg)

![Handwire Diagram Zeopad V3](Handwire%20Diagram%20Zeopad%20V3.svg)

---

## Ringkasan Wiring

Zeopad V3 menggunakan topologi **Direct-Pin ke GND** (`DIRECT_PINS` di QMK). Tidak diperlukan dioda 1N4148 — satu kaki setiap switch dan pin tengah (`C`) setiap rotary encoder cukup digabungkan ke jalur **GND bersama**, sedangkan kaki lainnya disambungkan langsung ke pin GPIO Black Pill.

### 1. Direct-Pin Keys (K1–K8)

| Tombol | Posisi Fisik | Matrix QMK | Pin STM32F401 | Sisi Lain |
|---|---|---|---|---|
| **Key 1** | Baris atas, kolom 1 | `[0, 0]` | `PB13` | `GND` |
| **Key 2** | Baris atas, kolom 2 | `[0, 1]` | `PB14` | `GND` |
| **Key 3** | Baris atas, kolom 3 | `[0, 2]` | `PB10` | `GND` |
| **Key 4** | Baris atas, kolom 4 | `[0, 3]` | `PB1` | `GND` |
| **Key 5** | Baris bawah, kolom 1 | `[0, 4]` | `PB15` | `GND` |
| **Key 6** | Baris bawah, kolom 2 | `[0, 5]` | `PA8` | `GND` |
| **Key 7** | Baris bawah, kolom 3 | `[0, 6]` | `PB0` | `GND` |
| **Key 8** | Baris bawah, kolom 4 | `[0, 7]` | `PA7` | `GND` |

### 2. Rotary Encoders EC11 (E1–E4)

Setiap encoder EC11 memiliki 5 kaki: sisi 3 kaki (`A`, `C/GND`, `B`) untuk putaran dan sisi 2 kaki (`SW`, `GND`) untuk tombol tekan.

| Encoder | Posisi Fisik | Pin A | Pin C (Tengah) | Pin B | Push Switch (`SW`) | Push Matrix QMK |
|---|---|---|---|---|---|---|
| **E1 (`ench1`)** | Kiri atas | `PB3` | `GND` | `PB4` | `PA15` | `[0, 8]` |
| **E2 (`ench2`)** | Tengah atas | `PB6` | `GND` | `PB7` | `PB5` | `[0, 9]` |
| **E3 (`ench3`)** | Kanan atas | `PA5` | `GND` | `PA4` | `PA6` | `[0, 10]` |
| **E4 (`ench4`)** | Kanan bawah | `PA2` | `GND` | `PA1` | `PA3` | `[0, 11]` |

### 3. Header SWD (Flash via ST-Link)

| Pin Header Bawah Black Pill | Fungsi |
|---|---|
| `3V3` | Daya 3.3V (opsional bila tidak dicolok USB) |
| `DIO` (`PA13`) | `SWDIO` |
| `CLK` (`PA14`) | `SWCLK` |
| `GND` | Ground |

### Catatan Hardware
- **Tanpa Dioda:** Internal pull-up STM32 diaktifkan otomatis oleh QMK (`DIRECT_PINS`).
- **Arah Putar Encoder:** Jika arah putaran encoder terasa terbalik di software, cukup tukar kabel pin `A` dan `B` pada encoder terkait (atau tukar aksi CW/CCW di VIA).
- **Pin JTAG (`PA15`, `PB3`, `PB4`):** QMK otomatis mengonfigurasi ketiganya menjadi GPIO input biasa saat boot; jalur debugging/flashing SWD (`PA13`/`PA14`) tidak terpengaruh.
- **RGB WS2812:** Nonaktif pada revisi ini (`RGBLIGHT_ENABLE = no`).
