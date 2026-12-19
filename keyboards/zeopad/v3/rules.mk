# MCU name
MCU = STM32F401

# Bootloader selection
BOOTLOADER = stm32-dfu

# Build Options
#   change yes to no to disable
#
# NOTE: feature flags (bootmagic, mousekey, extrakey, nkro, encoder,
# backlight, audio, command, console) live in the features block of
# keyboards/zeopad/info.json; KEYBOARD_SHARED_EP comes from
# usb.shared_endpoint in keyboards/zeopad/v3/keyboard.json.
VIA_ENABLE = yes
LT0_ENABLE = yes
RGBLIGHT_ENABLE = yes      # WS2812 underglow (config in keyboard.json)
WPM_ENABLE = no             # Words per minute (needed by WPM/OLED displays)
ENCODER_MAP_ENABLE = yes    # Per-layer encoder maps
RGB_MATRIX_ENABLE = no      # Per-key RGB matrix (we use underglow)
MIDI_ENABLE = yes           # USB MIDI controller