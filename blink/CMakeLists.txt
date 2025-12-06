add_executable(blink
    blink.c
)

# For Pico W built-in LED
target_link_libraries(blink
    pico_stdlib
    pico_cyw43_arch_none
)

pico_add_extra_outputs(blink)

example_auto_set_url(blink)
