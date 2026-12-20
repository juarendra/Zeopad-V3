# Handwire Diagram — Zeopad V3 Wireless (nice!nano v2)

**Positron Electronic** · nice!nano v2 (`nRF52840`) · Matrix 3×4 + Dioda 1N4148 (`COL2ROW`) · LiPo 3.7V + Saklar Power · ZMK Bluetooth

- Versi cetak (A4 Landscape PDF): [`Handwire Diagram Zeopad V3 Wireless (nice!nano).pdf`](Handwire%20Diagram%20Zeopad%20V3%20Wireless%20(nice!nano).pdf)
- Versi vektor (SVG): [`Handwire Diagram Zeopad V3 Wireless (nice!nano).svg`](Handwire%20Diagram%20Zeopad%20V3%20Wireless%20(nice!nano).svg)

![Handwire Diagram Zeopad V3 Wireless](Handwire%20Diagram%20Zeopad%20V3%20Wireless%20(nice!nano).svg)

---

## Kenapa Memakai Matrix 3×4 pada nice!nano v2?

nice!nano v2 memiliki **18 pin GPIO di pinggir** dan 3 pad kecil di tengah (`P1.01`, `P1.02`, `P1.07`). Dengan topologi **Matrix 3×4 + Dioda 1N4148 (`COL2ROW`)**:
- Total hanya memakai **15 dari 18 pin pinggir** (7 pin matrix di kiri bawah + 8 pin rotary encoder di kanan).
- **Tidak perlu menyolder pad kecil di tengah board** (`P1.01`, `P1.02`, `P1.07` tetap kosong).
- Masih tersisa **3 pin pinggir cadangan** (`P0.06`, `P0.08`, `P0.17`).
- Full NKRO, bebas ghosting, dan hemat baterai saat deep-sleep ZMK.

---

## 1. Matrix 3×4 + Dioda 1N4148 (`COL2ROW`)

Arah dioda **1N4148**: **Anoda** ke kaki switch, **Katoda (garis hitam)** menghadap ke jalur **ROW**.

| | **COL 0 (`P1.00`)** | **COL 1 (`P0.11`)** | **COL 2 (`P1.04`)** | **COL 3 (`P1.06`)** |
|---|---|---|---|---|
| **ROW 0 (`P0.20`)** | **Key 1** | **Key 2** | **Key 3** | **Key 4** |
| **ROW 1 (`P0.22`)** | **Key 5** | **Key 6** | **Key 7** | **Key 8** |
| **ROW 2 (`P0.24`)** | **E1 Push** | **E2 Push** | **E3 Push** | **E4 Push** |

---

## 2. Rotary Encoders EC11 (`E1–E4`)

Seluruh 8 pin A/B encoder ditempatkan berurutan di sisi kanan nice!nano v2 agar rapi saat handwire. Pin tengah (`C`) keempat encoder digabungkan ke **GND**.

| Encoder | Posisi Fisik | Pin A | Pin C (Tengah) | Pin B | Push Switch |
|---|---|---|---|---|---|
| **E1 (`ench1`)** | Kiri atas | `P0.31` (`pro_micro 21`) | `GND` | `P0.29` (`pro_micro 20`) | Matrix `ROW 2, COL 0` (+ dioda) |
| **E2 (`ench2`)** | Tengah atas | `P0.02` (`pro_micro 19`) | `GND` | `P1.15` (`pro_micro 18`) | Matrix `ROW 2, COL 1` (+ dioda) |
| **E3 (`ench3`)** | Kanan atas | `P1.13` (`pro_micro 15`) | `GND` | `P1.11` (`pro_micro 14`) | Matrix `ROW 2, COL 2` (+ dioda) |
| **E4 (`ench4`)** | Kanan bawah | `P0.10` (`pro_micro 16`) | `GND` | `P0.09` (`pro_micro 10`) | Matrix `ROW 2, COL 3` (+ dioda) |

---

## 3. Baterai LiPo 3.7V & Saklar Power (SPDT)

| Komponen | Sambungan |
|---|---|
| **LiPo 3.7V `(+)` (Kabel Merah)** | Ke kaki tengah (**COM**) saklar geser SPDT → kaki pinggir (**ON**) saklar → pad **`B+`** nice!nano v2 |
| **LiPo 3.7V `(-)` (Kabel Hitam)** | Langsung ke pad **`B-`** nice!nano v2 (di sebelah USB-C) |
| **Kaki ke-3 Saklar SPDT** | Dibiarkan kosong (**NC**) |

### Catatan Keamanan Baterai & Charging
- **Wajib pakai baterai LiPo 3.7V dengan PCB proteksi bawaan** (misal ukuran `301230` 110 mAh, `402030` 200 mAh, atau `503040` 500 mAh sesuai ruang dalam case).
- **JANGAN PERNAH** menyambung baterai ke pin `RAW` atau `VCC` — selalu gunakan pad khusus **`B+` / `B-`** agar charger onboard nice!nano v2 dan pembacaan persentase baterai ZMK bekerja aman.
- **Posisi saklar harus ON saat mengisi daya (charging) via USB-C**, karena saklar memutus jalur `B+`.
- **Masuk Bootloader UF2 (tanpa tombol Reset eksternal):** Sentuhkan pin `RST` ke `GND` dengan pinset/kabel **2× cepat** — nice!nano muncul sebagai flashdisk `NICENANO` untuk drag-and-drop file `.uf2`.

---

## 4. Referensi Devicetree ZMK (`.overlay`)

Snipset devicetree siap pakai jika ingin membuat firmware **ZMK** (`nice_nano_v2`):

```dts
/ {
    kscan0: kscan_0 {
        compatible = "zmk,kscan-gpio-matrix";
        diode-direction = "col2row";
        wakeup-source;

        row-gpios
            = <&pro_micro 3 (GPIO_ACTIVE_HIGH | GPIO_PULL_DOWN)>  /* ROW 0: P0.20 */
            , <&pro_micro 4 (GPIO_ACTIVE_HIGH | GPIO_PULL_DOWN)>  /* ROW 1: P0.22 */
            , <&pro_micro 5 (GPIO_ACTIVE_HIGH | GPIO_PULL_DOWN)>  /* ROW 2: P0.24 */
            ;

        col-gpios
            = <&pro_micro 6 GPIO_ACTIVE_HIGH>  /* COL 0: P1.00 */
            , <&pro_micro 7 GPIO_ACTIVE_HIGH>  /* COL 1: P0.11 */
            , <&pro_micro 8 GPIO_ACTIVE_HIGH>  /* COL 2: P1.04 */
            , <&pro_micro 9 GPIO_ACTIVE_HIGH>  /* COL 3: P1.06 */
            ;
    };

    enc1: encoder_1 {
        compatible = "alps,ec11";
        a-gpios = <&pro_micro 21 (GPIO_ACTIVE_HIGH | GPIO_PULL_UP)>; /* P0.31 */
        b-gpios = <&pro_micro 20 (GPIO_ACTIVE_HIGH | GPIO_PULL_UP)>; /* P0.29 */
        steps = <80>;
        status = "okay";
    };

    enc2: encoder_2 {
        compatible = "alps,ec11";
        a-gpios = <&pro_micro 19 (GPIO_ACTIVE_HIGH | GPIO_PULL_UP)>; /* P0.02 */
        b-gpios = <&pro_micro 18 (GPIO_ACTIVE_HIGH | GPIO_PULL_UP)>; /* P1.15 */
        steps = <80>;
        status = "okay";
    };

    enc3: encoder_3 {
        compatible = "alps,ec11";
        a-gpios = <&pro_micro 15 (GPIO_ACTIVE_HIGH | GPIO_PULL_UP)>; /* P1.13 */
        b-gpios = <&pro_micro 14 (GPIO_ACTIVE_HIGH | GPIO_PULL_UP)>; /* P1.11 */
        steps = <80>;
        status = "okay";
    };

    enc4: encoder_4 {
        compatible = "alps,ec11";
        a-gpios = <&pro_micro 16 (GPIO_ACTIVE_HIGH | GPIO_PULL_UP)>; /* P0.10 */
        b-gpios = <&pro_micro 10 (GPIO_ACTIVE_HIGH | GPIO_PULL_UP)>; /* P0.09 */
        steps = <80>;
        status = "okay";
    };

    sensors: sensors {
        compatible = "zmk,keymap-sensors";
        sensors = <&enc1 &enc2 &enc3 &enc4>;
        triggers-per-rotation = <20>;
    };
};
```
