#ifndef SERVO_H
#define SERVO_H

#include "pico/stdlib.h"
#include "hardware/pwm.h"

typedef struct
{
    uint pin;
    uint slice;
} servo_t;

void servo_init(servo_t *servo, uint gpio_pin);

void servo_write_us(servo_t *servo, uint pulse_width_us);

void servo_write_angle(servo_t *servo, float angle);

#endif
