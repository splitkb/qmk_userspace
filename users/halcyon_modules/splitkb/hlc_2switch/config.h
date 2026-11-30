// Copyright 2024 splitkb.com (support@splitkb.com)
// SPDX-License-Identifier: GPL-2.0-or-later

// Any QMK options should go here

#pragma once

#define HLC_2SWITCH

#define BUTTON_PINS ((const pin_t[]){26, 27})

// The module's 2 RGB LEDs are chained after the last LED of each half.
#if defined(RGB_MATRIX_ENABLE) && !defined(CONVERT_TO_HALCYON)
#    define HLC_2SWITCH_LED_COUNT 2

// LEDs per half of the keyboard itself, as in its keyboard.json
#    if defined(KEYBOARD_splitkb_halcyon_corne_rev2)
#        define HLC_KEYBOARD_LEDS_PER_HALF 27
#    elif defined(KEYBOARD_splitkb_halcyon_elora_rev2)
#        define HLC_KEYBOARD_LEDS_PER_HALF 37
#    elif defined(KEYBOARD_splitkb_halcyon_ferris_rev1)
#        define HLC_KEYBOARD_LEDS_PER_HALF 23
#    elif defined(KEYBOARD_splitkb_halcyon_kyria_rev4)
#        define HLC_KEYBOARD_LEDS_PER_HALF 31
#    elif defined(KEYBOARD_splitkb_halcyon_lily58_rev2)
#        define HLC_KEYBOARD_LEDS_PER_HALF 34
#    elif defined(KEYBOARD_splitkb_halcyon_sofle_v2_rev2)
#        define HLC_KEYBOARD_LEDS_PER_HALF 36
#    else
#        error "hlc_2switch: add this keyboard's LEDs per half to HLC_KEYBOARD_LEDS_PER_HALF"
#    endif

#    undef RGB_MATRIX_LED_COUNT
#    undef RGB_MATRIX_SPLIT
#    define RGB_MATRIX_LED_COUNT ((HLC_KEYBOARD_LEDS_PER_HALF + HLC_2SWITCH_LED_COUNT) * 2)
#    define RGB_MATRIX_SPLIT {HLC_KEYBOARD_LEDS_PER_HALF + HLC_2SWITCH_LED_COUNT, HLC_KEYBOARD_LEDS_PER_HALF + HLC_2SWITCH_LED_COUNT}
#endif
