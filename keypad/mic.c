#include "mic.h"

void mic_init(mic_t *mic, uint gpio_pin)
{
    mic->gpio_pin = gpio_pin;

    if (gpio_pin == 26)
        mic->adc_channel = 0;
    else if (gpio_pin == 27)
        mic->adc_channel = 1;
    else if (gpio_pin == 28)
        mic->adc_channel = 2;
    else
        mic->adc_channel = 0;

    adc_init();
    adc_gpio_init(gpio_pin);
    adc_select_input(mic->adc_channel);
}

uint16_t mic_read_raw(mic_t *mic)
{
    adc_select_input(mic->adc_channel);
    return adc_read();
}

uint16_t mic_read_amplitude(mic_t *mic, uint sample_time_ms)
{
    uint16_t minv = 4095;
    uint16_t maxv = 0;

    uint sample_count = (sample_time_ms * 1000) / 10;

    for (uint i = 0; i < sample_count; i++)
    {
        uint16_t val = mic_read_raw(mic);
        if (val < minv)
            minv = val;
        if (val > maxv)
            maxv = val;
        sleep_us(10);
    }

    return maxv - minv;
}
