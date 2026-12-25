// SPDX-License-Identifier: GPL-2.0-or-later
RGB_MATRIX_EFFECT(PERKEY_SAVED)

#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS
#    include "perkey.h"

static bool PERKEY_SAVED(effect_params_t *params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    uint8_t val = rgb_matrix_get_val();
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();
        uint8_t r, g, b;
        perkey_led_color(i, &r, &g, &b);
        rgb_matrix_set_color(i, scale8(r, val), scale8(g, val), scale8(b, val));
    }
    return rgb_matrix_check_finished_leds(led_max);
}
#endif
