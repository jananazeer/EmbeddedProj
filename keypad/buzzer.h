#ifndef BUZZER_H
#define BUZZER_H

#include "pico/stdlib.h"
#include "hardware/pwm.h"

typedef struct
{
    uint pin;
    uint slice;
} buzzer_t;

void buzzer_init(buzzer_t *buzzer, uint gpio_pin);

void buzzer_set_freq(buzzer_t *buzzer, uint freq);

void buzzer_off(buzzer_t *buzzer);

#endif
