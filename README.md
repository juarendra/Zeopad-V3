# Zeopad V3

![Build firmware](https://github.com/juarendra/Zeopad-V3/actions/workflows/build.yml/badge.svg)

QMK firmware base for the **Zeopad V3** macropad — 8 direct-wired keys + 4 rotary
encoders (with push switches), USB MIDI controller mode, and 32 macros with
expanded macro memory.

Successor of [Zeapad-Pro](https://github.com/juarendra/Zeapad-Pro-QMK-VIA).

| | |
|---|---|
| MCU | STM32F401 (Black Pill F401, `blackpill_f401`) |
| Firmware | QMK, VIA programmable |
| Keys | 8 keys + 4 encoder pushes, 1×12 direct-pin (to GND) |
| Encoders | 4× EC11 (resolution 4), per-layer encoder maps |
| MIDI | USB MIDI controller (`MIDI_ADVANCED`), 4 encoder CC groups |
| Macros | 32 slots, wear-levelled EEPROM 4 KB logical / 8 KB backing |
| RGB | Disabled |
| Bootloader | STM32 DFU |
| USB | VID `0x3454` / PID `0x5446` |

## Pinout

| Function | Pins |
|---|---|
| Keys 1-8 (direct to GND) | `B13 B14 B10 B1 B15 A8 B0 A7` |
| Encoder pushes 1-4 (direct to GND) | `A15 B5 A6 A3` |
| Encoder 1 A/B | `B3` / `B4` |
| Encoder 2 A/B | `B6` / `B7` |
| Encoder 3 A/B | `A5` / `A4` |
| Encoder 4 A/B | `A2` / `A1` |

Matrix positions `0-7` = keys, `8-11` = encoder pushes (E1-E4).

## Firmware layout

| Layer | Content |
|---|---|
| `_BASE` | `KC_1`-`KC_8`, `TG(_FN1)` at position 3 |
| `_FN1` | `TG(_FN2)` at position 3 |
| `_FN2` | `TG(_FN3)` at position 3 |
| `_FN3` | `MIDI_CC1`-`MIDI_CC11` + `TO(_BASE)` |

Encoders on `_BASE` = volume; on `_FN3` = MIDI CC send (per selected CC group).

## Build

Keyboard source lives in `keyboards/zeopad/`. Build it against a QMK firmware tree
(e.g. one kept at `D:\Pribadi\Docker\qmk_firmware`):

```bash
# 1. sync keyboard source into the QMK tree
cp -r keyboards/zeopad /path/to/qmk_firmware/keyboards/

# 2a. build with docker (QMK CLI image)
docker run --rm -v /path/to/qmk_firmware:/data -w /data \
    ghcr.io/qmk/qmk_cli qmk compile -kb zeopad/v3 -km default

# 2b. ... or with a local QMK toolchain
cd /path/to/qmk_firmware
qmk compile -kb zeopad/v3 -km default
```

Output: `.build/zeopad_v3_default.hex` (+ `.bin`).

CI (`.github/workflows/build.yml`) does the same on every change under
`keyboards/` and uploads the firmware as an artifact.

## Flash

1. Hold **BOOT0**, press/release **RESET** — board enumerates as STM32 DFU
2. Flash `.hex`/`.bin` with QMK Toolbox, `dfu-util`, or STM32CubeProgrammer
3. Release BOOT0

## VIA

1. Open [usevia.app](https://usevia.app) → Design tab → load
   `zeopadv3_via_definitions.json`
2. Configure tab → the keyboard shows up (VID `0x3454` / PID `0x5446`)
3. Macros: 32 slots available in the Macro tab (expanded wear-levelled memory)

## MIDI controller

On `_FN3`, keys `MIDI_CC1`-`MIDI_CC11` select which CC number each encoder group
sends:

| CC key | ENC1 | ENC2 | ENC3 | ENC4 |
|---|---|---|---|---|
| `MIDI_CC1` | 1 | 16 | 31 | 46 |
| `MIDI_CC2` | 2 | 17 | 32 | 47 |
| … | … | … | … | … |
| `MIDI_CC11` | 11 | 26 | 41 | 56 |

Turning an encoder on `_FN3` sends the selected CC; pressing an encoder push
sends a fixed CC value (65 up / 63 down) for quick taps.

## Repo structure

```
keyboards/zeopad/
├── info.json                 # family metadata (USB, encoders, layout)
└── v3/
    ├── keyboard.json         # matrix pins, board, ws2812, rgblight
    ├── config.h              # macro memory, MIDI_ADVANCED, tap delay
    ├── rules.mk              # features: VIA, MIDI, encoders, RGB
    ├── chconf.h / halconf.h / mcuconf.h   # ChibiOS config
    ├── readme.md
    └── keymaps/default/keymap.c
zeopadv3_via_definitions.json # VIA design-tab definition
```