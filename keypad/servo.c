#include "servo.h"

#define PWM_DIVIDER 125.0f // 125 MHz / 125 = 1 MHz → 1µs per tick
#define PWM_WRAP 20000     // 20 ms period → 50Hz
#define SERVO_MIN_US 1000
#define SERVO_MAX_US 2000

void servo_init(servo_t *servo, uint gpio_pin)
{
    servo->pin = gpio_pin;

    gpio_set_function(gpio_pin, GPIO_FUNC_PWM);

    servo->slice = pwm_gpio_to_slice_num(gpio_pin);

    pwm_set_clkdiv(servo->slice, PWM_DIVIDER);
    pwm_set_wrap(servo->slice, PWM_WRAP);

    pwm_set_enabled(servo->slice, true);
}

void servo_write_us(servo_t *servo, uint pulse_width_us)
{
    if (pulse_width_us < SERVO_MIN_US)
        pulse_width_us = SERVO_MIN_US;
    if (pulse_width_us > SERVO_MAX_US)
        pulse_width_us = SERVO_MAX_US;

    pwm_set_gpio_level(servo->pin, pulse_width_us);
}

void servo_write_angle(servo_t *servo, float angle)
{
    if (angle < 0)
        angle = 0;
    if (angle > 180)
        angle = 180;

    uint pulse = SERVO_MIN_US + (angle / 180.0f) * (SERVO_MAX_US - SERVO_MIN_US);
    servo_write_us(servo, pulse);
}
