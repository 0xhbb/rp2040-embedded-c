
#include "shift_reg.h"
#include "pico/stdlib.h"
#include <stdint.h>
#include <stdio.h>

void shift_init(void)
{
    gpio_init(DATA);
    gpio_set_dir(DATA, GPIO_OUT);
    gpio_put(DATA, 0);

    gpio_init(LATCH);
    gpio_set_dir(LATCH, GPIO_OUT);
    gpio_put(LATCH, 0);

    gpio_init(CLOCK);
    gpio_set_dir(CLOCK, GPIO_OUT);
    gpio_put(CLOCK, 0);
}

void shift_reg_write_byte(uint8_t bytes)
{
    gpio_put(LATCH, 0);

    for (int i = 7; i >= 0; i--) {
        uint8_t bits = (bytes >> i) & 1U;
        gpio_put(DATA, bits);
        busy_wait_us(1);

        gpio_put(CLOCK, 1);
        busy_wait_us(1);
        gpio_put(CLOCK, 0);
    }
    gpio_put(LATCH, 1);
    busy_wait_us(1);
    gpio_put(LATCH, 0);
}
