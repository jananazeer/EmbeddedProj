#ifndef MIC_H
#define MIC_H

#include "pico/stdlib.h"
#include "hardware/adc.h"

typedef struct
{
    uint adc_channel;
    uint gpio_pin;
} mic_t;

void mic_init(mic_t *mic, uint gpio_pin);

uint16_t mic_read_raw(mic_t *mic);

uint16_t mic_read_amplitude(mic_t *mic, uint sample_time_ms);

#endif
