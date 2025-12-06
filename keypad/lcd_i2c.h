#ifndef LCD_I2C_H
#define LCD_I2C_H

#include "pico/stdlib.h"
#include "hardware/i2c.h"

#define LCD_ADDR 0x27

void lcd_init();
void lcd_clear();
void lcd_set_cursor(int col, int row);
void lcd_print(const char *str);
void lcd_send_char(char c);

#endif
