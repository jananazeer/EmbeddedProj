#ifndef KEYPAD_H
#define KEYPAD_H

#include "pico/stdlib.h"

#define ROWS 4
#define COLS 4

typedef struct
{
    uint row_pins[ROWS];
    uint col_pins[COLS];
} Keypad;

void keypad_init(Keypad *k);
int keypad_get_column(Keypad *k);
char keypad_get_key(Keypad *k);

#endif
