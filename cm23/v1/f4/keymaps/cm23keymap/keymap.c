#include <stdint.h>
#include QMK_KEYBOARD_H

#include "quantum.h"
#include "uart.h"
#include "dynamic_keymap.h"
#include "main_master.h"
#include "hal_pal.h"


// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  { \
	{ KC_ESC, KC_1, KC_2, KC_3, KC_4, KC_5}, \
	{ KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T}, \
	{ MO(1), KC_A, KC_S, KC_D, KC_F, KC_G}, \
	{ KC_LCTL, KC_Z, KC_X, KC_C, KC_SPC} \
},
{ \
	{ KC_ESC, BL_SW_1, BL_SW_2, BL_SW_3, ADC_SHOW, BLE_DEL}, \
	{ KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T}, \
	{ MO(1), KC_A, KC_S, KC_D, KC_F, KC_G}, \
	{ KC_LCTL, KC_Z, RGB_RMOD, RGB_MOD, RGB_TOG} \
},
{ \
	{ KC_ESC, KC_1, KC_2, KC_3, KC_4, KC_5}, \
	{ KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T}, \
	{ MO(1), KC_A, KC_S, KC_D, KC_F, KC_G}, \
	{ KC_LCTL, KC_Z, KC_X, KC_C, KC_SPC} \
},
{ \
	{ KC_ESC, KC_1, KC_2, KC_3, KC_4, KC_5}, \
	{ KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T}, \
	{ MO(1), KC_A, KC_S, KC_D, KC_F, KC_G}, \
	{ KC_LCTL, KC_Z, KC_X, KC_C, KC_SPC} \
}
};

extern uint8_t tmp_max_sleep_one_time;
extern uint32_t        counterD ;
#ifdef RGB_MATRIX_ENABLE

led_config_t g_led_config = {
    {
{0,  1,  2,  3,  4,  5},
{11,  10,  9,  8,  7,  6},
{12,  13,  14,  15,  16,  17},
{23,  22,  21,  20,  19,  18}
    },
    {
      // LED Index to Physical Position
{0,0},{21,0},{43,0},{64,0},{85,0},{107,0},
{107,21},{85,21},{64,21},{43,21},{21,21},{0,21},   
{0,43},{21,43},{43,43},{64,43},{85,43},{107,43},
{107,64},{85,64},{64,64},{43,64},{11,64}

    },
    {
      // LED Index to Flag
      4, 4, 4, 4, 4, 4,
      4, 4, 4, 4, 4, 4,
      4, 4, 4, 4, 4, 4,
      4, 4, 4, 4,  4
    }
};
bool rgb_matrix_indicators_user(void) {
    if (host_keyboard_led_state().caps_lock) { 
        rgb_matrix_set_color(15, 255, 215, 0);
    }
    if (layer_state_is(1)) {
        rgb_matrix_set_color(0, 0, 255, 0);
        }
    if (layer_state_is(2)) {
        rgb_matrix_set_color(1, 0, 0, 255);
        }
    if (layer_state_is(3)) {
        rgb_matrix_set_color(2, 255, 255, 255);
        }
    return true;
}
#endif
