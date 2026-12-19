# Changelog

All notable changes to this project will be documented in this file.

## [0.1.0] - 2026-12-19

### Added

- Initial Zeopad V3 QMK firmware base — STM32F401 Black Pill (`blackpill_f401`),
  VIA programmable, VID `0x3454` / PID `0x5446`.
- 1×12 direct-pin matrix (COL2ROW): 8 keys + 4 encoder push switches.
- 4 rotary encoders (EC11, resolution 4) with per-layer encoder maps.
- USB MIDI controller (`MIDI_ADVANCED`): 4 encoder CC groups with CC-select
  keys (`MIDI_CC1`-`MIDI_CC11`) on the `_FN3` layer.
- Expanded macro memory: 32 macro slots, wear-levelled EEPROM
  (4 KB logical / 8 KB backing).
- WS2812 underglow, 16 LEDs, pin `B14`.
- Default keymap: `_BASE` → `_FN1` → `_FN2` → `_FN3` (MIDI CC select),
  encoders = volume on `_BASE`, MIDI CC send on `_FN3`.
- ChibiOS `chconf.h` / `halconf.h` / `mcuconf.h` (Black Pill F401 config).
- GitHub Actions firmware build workflow using `ghcr.io/qmk/qmk_cli`.
- VIA design-tab definition (`zeopadv3_via_definitions.json`).