#include <pico/stdlib.h>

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
        if (!gpio_get(BTN_PIN)) {
            gpio_put(LED_PIN, 1);
        } else {
            gpio_put(LED_PIN, 0);
        }

        sleep_ms(10);
    }

    return 0;
}
