#pragma once


#define QF_ADC_PIN B1

//#define LED_CAPS_LOCK_PIN C5
#define USB_PIN_LED B15
#define WK_PIN B9
#define POWER_PIN A1
#undef HAND_WIRE_DETECT
#define HAND_WIRE_DETECT B14

#define QF_LED_COUNT 23

#undef RGBLED_NUM
#define RGBLED_NUM 23

#define POWER_LED -1

#define MATRIX_ROWS 4
#define MATRIX_COLS 6

#define MATRIX_ROW_PINS     { A3, A4, A5, A6 }
#define MATRIX_COL_PINS     { B5, B4, D2, C12, C11, C10 }


#define SLEEP_MS 500


#define RADIO_LED_INDEX 18
#define BLE1_LED_INDEX 15
#define BLE2_LED_INDEX 16
#define BLE3_LED_INDEX 17

#define CAPS_LED_INDEX 28
#define RGB_BLE_LED
// #define BLINK_BLE_LED
