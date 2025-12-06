#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "hardware/adc.h"
#include "hardware/pwm.h"

#include "lcd_i2c.h"
#include "keypad.h"
#include "mic.h"
#include "servo.h"
#include "buzzer.h"
#include "touch.h"

#define SERVO_PIN 10
#define BUZZER_PIN 14
#define TOUCH_PIN 15
#define MIC_PIN 26 // ADC0

#define R0 2
#define R1 3
#define R2 4
#define R3 5
#define C0 6
#define C1 7
#define C2 8
#define C3 9

servo_t servo;
buzzer_t buzzer;
mic_t mic;
touch_t touch;
Keypad keypad;

int main()
{
    stdio_init_all();

    i2c_init(i2c0, 100000);
    gpio_set_function(0, GPIO_FUNC_I2C);
    gpio_set_function(1, GPIO_FUNC_I2C);
    gpio_pull_up(0);
    gpio_pull_up(1);

    lcd_init();
    lcd_clear();
    lcd_print("Booting...");
    sleep_ms(800);

    servo_init(&servo, SERVO_PIN);
    buzzer_init(&buzzer, BUZZER_PIN);
    mic_init(&mic, MIC_PIN);
    touch_init(&touch, TOUCH_PIN);

    keypad.row_pins[0] = R0;
    keypad.row_pins[1] = R1;
    keypad.row_pins[2] = R2;
    keypad.row_pins[3] = R3;
    keypad.col_pins[0] = C0;
    keypad.col_pins[1] = C1;
    keypad.col_pins[2] = C2;
    keypad.col_pins[3] = C3;
    keypad_init(&keypad);

    lcd_clear();
    lcd_print("Ready!");
    sleep_ms(800);

    while (1)
    {
        if (touch_is_touched(&touch))
            buzzer_set_freq(&buzzer, 1000);
        else
            buzzer_off(&buzzer);

        char key = keypad_get_key(&keypad);
        if (key)
        {
            lcd_set_cursor(0, 0);
            lcd_print("Key: ");
            lcd_send_char(key);
            lcd_print("      ");
        }

        uint16_t amp = mic_read_amplitude(&mic, 20);

        lcd_set_cursor(0, 1);
        char buf[16];
        snprintf(buf, 16, "Mic:%u   ", amp);
        lcd_print(buf);

        servo_write_angle(&servo, 0);
        sleep_ms(300);

        servo_write_angle(&servo, 90);
        sleep_ms(300);

        servo_write_angle(&servo, 180);
        sleep_ms(300);

        sleep_ms(10);
    }
}
