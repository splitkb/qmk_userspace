// Copyright 2026 splitkb.com (support@splitkb.com)
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

#ifdef HLC_2SWITCH_LED_COUNT

#    define KB_LEDS HLC_KEYBOARD_LEDS_PER_HALF
#    define MODULE_LEDS HLC_2SWITCH_LED_COUNT
#    define HALF_LEDS (KB_LEDS + MODULE_LEDS)

// The module sits right of the two top right keys of the left half (mirrored on the right half),
// so its LEDs go one key further inwards than the innermost key of row 0 and row 1.
// To set them by hand, in RGB Matrix coordinates (x 0-224, y 0-64) for the left half:
// #define HLC_2SWITCH_LED_POINTS {{100, 4}, {100, 21}}

#    ifndef HLC_2SWITCH_KEY_PITCH
#        define HLC_2SWITCH_KEY_PITCH 17 // Largest key pitch to use
#    endif

static void place_module_leds(uint8_t first_module_led, uint8_t first_row, uint8_t first_button_col, bool left) {
#    ifdef HLC_2SWITCH_LED_POINTS
    const led_point_t points[MODULE_LEDS] = HLC_2SWITCH_LED_POINTS;
    for (uint8_t i = 0; i < MODULE_LEDS; i++) {
        g_led_config.point[first_module_led + i].x = left ? points[i].x : 224 - points[i].x;
        g_led_config.point[first_module_led + i].y = points[i].y;
    }
#    else
    // Distances are measured inwards from the outer edge, so both halves work the same
    int16_t inner = -1;
    int16_t pitch = HLC_2SWITCH_KEY_PITCH;
    uint8_t y[MODULE_LEDS] = {0};

    for (uint8_t i = 0; i < MODULE_LEDS; i++) {
        // Innermost and next innermost key of this row
        int16_t row_inner = -1, row_next = -1;
        for (uint8_t col = 0; col < first_button_col; col++) {
            uint8_t led = g_led_config.matrix_co[first_row + i][col];
            if (led == NO_LED) continue;
            int16_t x = left ? g_led_config.point[led].x : 224 - g_led_config.point[led].x;
            if (x > row_inner) {
                row_next  = row_inner;
                row_inner = x;
                y[i]      = g_led_config.point[led].y;
            } else if (x > row_next) {
                row_next = x;
            }
        }
        if (row_inner > inner) inner = row_inner;
        if (row_next >= 0 && row_inner - row_next < pitch) pitch = row_inner - row_next;
    }

    // Both LEDs one key further inwards than the innermost key, without crossing the middle
    int16_t x = inner < 0 ? 112 : (inner + pitch > 112 ? 112 : inner + pitch);
    for (uint8_t i = 0; i < MODULE_LEDS; i++) {
        g_led_config.point[first_module_led + i].x = left ? x : 224 - x;
        g_led_config.point[first_module_led + i].y = y[i];
    }
#    endif

    for (uint8_t i = 0; i < MODULE_LEDS; i++) {
        g_led_config.flags[first_module_led + i] = LED_FLAG_KEYLIGHT;
    }
}

// The keyboard's g_led_config has LEDs 0 to KB_LEDS - 1 on the left and KB_LEDS to 2 * KB_LEDS - 1
// on the right. With the module's LEDs at the end of each half's chain, the order becomes:
// [left keyboard][left module][right keyboard][right module]
void hlc_2switch_led_config_init(uint8_t first_button_col, uint8_t rows_per_hand) {
    // Make room for the left module's LEDs by moving the right half's LEDs up
    for (int16_t i = KB_LEDS - 1; i >= 0; i--) {
        g_led_config.point[HALF_LEDS + i] = g_led_config.point[KB_LEDS + i];
        g_led_config.flags[HALF_LEDS + i] = g_led_config.flags[KB_LEDS + i];
    }

    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            uint8_t led = g_led_config.matrix_co[row][col];
            if (led != NO_LED && led >= KB_LEDS) {
                g_led_config.matrix_co[row][col] = led + MODULE_LEDS;
            }
        }
    }

    place_module_leds(KB_LEDS, 0, first_button_col, true);
    place_module_leds(HALF_LEDS + KB_LEDS, rows_per_hand, first_button_col, false);

    // Light up the LED under a switch when it is pressed, for the reactive effects
    for (uint8_t i = 0; i < MODULE_LEDS; i++) {
        g_led_config.matrix_co[0][first_button_col + i]             = KB_LEDS + i;
        g_led_config.matrix_co[rows_per_hand][first_button_col + i] = HALF_LEDS + KB_LEDS + i;
    }
}

#endif // HLC_2SWITCH_LED_COUNT
