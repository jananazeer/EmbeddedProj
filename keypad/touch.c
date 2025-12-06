#include "touch.h"

void touch_init(touch_t *touch, uint gpio_pin)
{
    touch->pin = gpio_pin;

    gpio_init(touch->pin);
    gpio_set_dir(touch->pin, GPIO_IN);

    gpio_pull_down(touch->pin);
}

bool touch_is_touched(touch_t *touch)
{
    return gpio_get(touch->pin);
}
