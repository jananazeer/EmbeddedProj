#include "buzzer.h"

#define BUZZER_BASE_CLK 125000 // 125 MHz / 1000 = 125 kHz after divider

void buzzer_init(buzzer_t *buzzer, uint gpio_pin)
{
    buzzer->pin = gpio_pin;

    gpio_set_function(gpio_pin, GPIO_FUNC_PWM);

    buzzer->slice = pwm_gpio_to_slice_num(gpio_pin);

    pwm_set_enabled(buzzer->slice, true);

    buzzer_off(buzzer);
}

void buzzer_set_freq(buzzer_t *buzzer, uint freq)
{
    if (freq == 0)
    {
        buzzer_off(buzzer);
        return;
    }

    pwm_set_clkdiv(buzzer->slice, 1000.0f);

    uint wrap = BUZZER_BASE_CLK / freq;

    pwm_set_wrap(buzzer->slice, wrap);

    pwm_set_gpio_level(buzzer->pin, wrap / 2);
}

void buzzer_off(buzzer_t *buzzer)
{
    pwm_set_gpio_level(buzzer->pin, 0);
}
