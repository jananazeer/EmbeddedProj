#ifndef RGB_LED_H
#define RGB_LED_H

#include "pico/stdlib.h"
#include "hardware/pwm.h"

typedef struct
{
    uint pin_r;
    uint pin_g;
    uint pin_b;
    uint slice_r;
    uint slice_g;
    uint slice_b;
    bool common_anode;
} rgb_led_t;

void rgb_init(rgb_led_t *led, uint r, uint g, uint b, bool common_anode);

void rgb_set(rgb_led_t *led, uint8_t r, uint8_t g, uint8_t b);

void rgb_off(rgb_led_t *led);

#endif
