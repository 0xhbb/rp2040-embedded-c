#include <pico/stdlib.h>
#include "shift_reg.h"
#include <stdint.h>

int main(void)
{
    stdio_init_all();
    shift_init();

    uint8_t pattern = 0b00000001;

    for (;;) {
        shift_reg_write_byte(pattern);
        sleep_ms(250);
        pattern <<= 1U;

        if (pattern == 0b00000000) {
            pattern = 0b00000001;
        }
    }

    return 0;
}
