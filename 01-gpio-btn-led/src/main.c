#include <pico/stdlib.h>
#include <stdbool.h>

#define BTN_PIN 14
#define LED_PIN 15

int main(void)
{
    stdio_init_all();

    gpio_init(BTN_PIN);
    gpio_set_dir(BTN_PIN, GPIO_IN);

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    gpio_pull_up(BTN_PIN);

    for (;;) {
        bool is_pressed = gpio_get(BTN_PIN) == 0;
        if (is_pressed) {
            gpio_put(LED_PIN, 1);
        } else {
            gpio_put(LED_PIN, 0);
        }
        sleep_ms(10);
    }

    return 0;
}
