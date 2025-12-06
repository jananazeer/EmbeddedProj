#include "rgb_led.h"

static void init_pwm_pin(uint pin, uint *slice_out)
{
    gpio_set_function(pin, GPIO_FUNC_PWM);
    *slice_out = pwm_gpio_to_slice_num(pin);
    pwm_set_wrap(*slice_out, 255); // 0–255 brightness
    pwm_set_enabled(*slice_out, true);
}

void rgb_init(rgb_led_t *led, uint r, uint g, uint b, bool common_anode)
{
    led->pin_r = r;
    led->pin_g = g;
    led->pin_b = b;
    led->common_anode = common_anode;

    init_pwm_pin(r, &led->slice_r);
    init_pwm_pin(g, &led->slice_g);
    init_pwm_pin(b, &led->slice_b);
}

static void set_channel(uint slice, uint pin, uint8_t value, bool invert)
{
    if (invert)
        value = 255 - value; // common anode
    pwm_set_gpio_level(pin, value);
}

void rgb_set(rgb_led_t *led, uint8_t r, uint8_t g, uint8_t b)
{
    set_channel(led->slice_r, led->pin_r, r, led->common_anode);
    set_channel(led->slice_g, led->pin_g, g, led->common_anode);
    set_channel(led->slice_b, led->pin_b, b, led->common_anode);
}

void rgb_off(rgb_led_t *led)
{
    rgb_set(led, 0, 0, 0);
}
