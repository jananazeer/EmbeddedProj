#ifndef TOUCH_H
#define TOUCH_H

#include "pico/stdlib.h"

typedef struct
{
    uint pin;
} touch_t;

void touch_init(touch_t *touch, uint gpio_pin);

bool touch_is_touched(touch_t *touch);

#endif
