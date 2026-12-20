# Zeopad V3

8-key macropad + 4 rotary encoders on STM32F401 (Black Pill). QMK firmware base:
VIA configurable, USB MIDI controller mode, 32 macros with expanded macro memory,
WS2812 underglow.

## Hardware

| | |
|---|---|
| MCU | STM32F401 (Black Pill F401) |
| Keys | 8 direct-wired + 4 encoder push switches |
| Encoders | 4× EC11 rotary, resolution 4 |
| Matrix | 1 × 12 direct pins (to GND) |
| RGB | Disabled |
| Bootloader | STM32 DFU (system bootloader) |
| USB | VID `0x3454` / PID `0x5446` |

### Pinout

| Function | Pins |
|---|---|
| Keys 1-8 (direct to GND) | `B13 B14 B10 B1 B15 A8 B0 A7` |
| Encoder pushes 1-4 (direct to GND) | `A15 B5 A6 A3` |
| Encoder 1 A/B | `B3` / `B4` |
| Encoder 2 A/B | `B6` / `B7` |
| Encoder 3 A/B | `A5` / `A4` |
| Encoder 4 A/B | `A2` / `A1` |

### Matrix map

| Positions | Used for |
|---|---|
| 0-7 | Keys K1-K8 |
| 8-11 | Encoder pushes E1-E4 |

## Firmware

- **VIA** enabled → 32 macro slots, wear-levelled EEPROM (4 KB logical / 8 KB backing)
- **MIDI controller** (`MIDI_ADVANCED`): 4 encoder groups; on FN3 select a CC
  number per group, then turn the encoders to send CC values
- **LT0** tap keys, **Bootmagic Lite**, **NKRO**, **Mousekey**, **Extrakey**
- Layers: `_BASE` (1-8 + FN), `_FN1`/`_FN2` (layer chain), `_FN3` (MIDI CC select)

## Build

```sh
qmk compile -kb zeopad/v3 -km default
```

Output: `.build/zeopad_v3_default.hex` (+ `.bin`).

## Flash

1. Hold **BOOT0**, press/release **RESET** (board enumerates as DFU)
2. Flash with QMK Toolbox or `dfu-util` / STM32CubeProgrammer
3. Release BOOT0

See the repo README for the full docker/WSL build flow.