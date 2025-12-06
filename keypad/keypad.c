#include "keypad.h"

static const char keymap[ROWS][COLS] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}};

void keypad_init(Keypad *k)
{
    for (int r = 0; r < ROWS; r++)
    {
        gpio_init(k->row_pins[r]);
        gpio_set_dir(k->row_pins[r], GPIO_OUT);
        gpio_put(k->row_pins[r], 1);
    }

    for (int c = 0; c < COLS; c++)
    {
        gpio_init(k->col_pins[c]);
        gpio_set_dir(k->col_pins[c], GPIO_IN);
        gpio_pull_up(k->col_pins[c]);
    }
}

char keypad_get_key(Keypad *k)
{
    for (int r = 0; r < ROWS; r++)
    {
        gpio_put(k->row_pins[r], 0);
        sleep_us(300);

        for (int c = 0; c < COLS; c++)
        {
            if (gpio_get(k->col_pins[c]) == 0)
            {
                gpio_put(k->row_pins[r], 1);

                sleep_ms(20);
                while (gpio_get(k->col_pins[c]) == 0)
                    ;

                return keymap[r][c];
            }
        }

        gpio_put(k->row_pins[r], 1);
    }

    return 0; // no key
}
