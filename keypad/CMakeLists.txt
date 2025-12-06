cmake_minimum_required(VERSION 3.13)

include(../pico_sdk_import.cmake)

project(keypad_project C CXX ASM)

pico_sdk_init()

add_executable(keypad
    main.c
    keypad.c
    lcd_i2c.c
    mic.c
    servo.c
    buzzer.c
    rgb_led.c
    touch.c
)

target_link_libraries(keypad
    pico_stdlib
    hardware_gpio
    hardware_i2c
    hardware_adc       
    hardware_pwm        
)

pico_add_extra_outputs(keypad)
