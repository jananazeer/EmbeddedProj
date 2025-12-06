#include "lcd_i2c.h"

#define LCD_BACKLIGHT 0x08
#define ENABLE_BIT 0x04

static void lcd_send_byte(uint8_t val, int mode)
{
    uint8_t high = mode | (val & 0xF0) | LCD_BACKLIGHT;
    uint8_t low = mode | ((val << 4) & 0xF0) | LCD_BACKLIGHT;

    uint8_t data[4] = {
        high | ENABLE_BIT,
        high,
        low | ENABLE_BIT,
        low};

    i2c_write_blocking(i2c0, LCD_ADDR, data, 4, false);
}

static void lcd_send_cmd(uint8_t cmd)
{
    lcd_send_byte(cmd, 0);
}

void lcd_send_char(char c)
{
    lcd_send_byte(c, 1);
}

void lcd_init()
{
    sleep_ms(50);

    lcd_send_cmd(0x33);
    lcd_send_cmd(0x32);
    lcd_send_cmd(0x28);
    lcd_send_cmd(0x0C);
    lcd_send_cmd(0x06);
    lcd_send_cmd(0x01);
    sleep_ms(5);
}

void lcd_clear()
{
    lcd_send_cmd(0x01);
    sleep_ms(2);
}

void lcd_set_cursor(int col, int row)
{
    static const uint8_t row_offsets[] = {0x00, 0x40, 0x14, 0x54};
    if (row > 1)
        row = 1; // for 16x2
    lcd_send_cmd(0x80 | (col + row_offsets[row]));
}

void lcd_print(const char *str)
{
    while (*str)
    {
        lcd_send_char(*str++);
    }
}
