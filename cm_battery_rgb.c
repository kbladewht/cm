#include QMK_KEYBOARD_H

#ifdef CM_BATTERY_RGB_INDICATOR

static bool battery_rgb_active = false;
static bool battery_rgb_led_on = false;
static bool battery_rgb_was_enabled = false;
static uint8_t battery_rgb_percent = 0;
static uint8_t battery_rgb_flashes = 0;
static uint32_t battery_rgb_timer = 0;

void rgb_power_enable(bool enable);

void cm_battery_rgb_start(uint8_t percent) {
    if (battery_rgb_active) {
        return;
    }

    battery_rgb_percent = percent;
    battery_rgb_was_enabled = rgb_matrix_is_enabled();
    battery_rgb_led_on = true;
    battery_rgb_flashes = 0;
    battery_rgb_timer = timer_read32();
    battery_rgb_active = true;

    rgb_power_enable(true);
    if (!battery_rgb_was_enabled) {
        rgb_matrix_enable_noeeprom();
    }
}

void cm_battery_rgb_task(void) {
    if (!battery_rgb_active || timer_elapsed32(battery_rgb_timer) < 220) {
        return;
    }

    battery_rgb_timer = timer_read32();
    battery_rgb_led_on = !battery_rgb_led_on;
    if (!battery_rgb_led_on && ++battery_rgb_flashes >= 3) {
        battery_rgb_active = false;
        if (battery_rgb_was_enabled) {
            rgb_matrix_restart_effect_noeeprom();
            rgb_power_enable(true);
        } else {
            rgb_matrix_disable_noeeprom();
            rgb_power_enable(false);
        }
    }
}

bool rgb_matrix_indicators_user(void);

bool rgb_matrix_indicators_kb(void) {
    rgb_matrix_indicators_user();

    if (!battery_rgb_active) {
        return true;
    }

    if (!battery_rgb_led_on) {
        rgb_matrix_set_color_all(0, 0, 0);
    } else if (battery_rgb_percent >= 80) {
        rgb_matrix_set_color_all(100, 100, 100);
    } else if (battery_rgb_percent >= 60) {
        rgb_matrix_set_color_all(0, 100, 0);
    } else if (battery_rgb_percent >= 40) {
        rgb_matrix_set_color_all(50, 100, 0);
    } else if (battery_rgb_percent >= 20) {
        rgb_matrix_set_color_all(100, 35, 0);
    } else {
        rgb_matrix_set_color_all(100, 0, 0);
    }

    return true;
}

#endif