#include <pico/stdlib.h>
#include <stdbool.h>
#include <stdio.h>

#define BTN_PIN 14
#define LED_PIN 15

void configure_pins(void)
{
    gpio_init(BTN_PIN);
    gpio_set_dir(BTN_PIN, GPIO_IN);
    gpio_pull_up(BTN_PIN);

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
}

int main(void)
{
    stdio_init_all();
    configure_pins();

    bool btn_state = false;

    for (;;) {

        bool pressed = gpio_get(BTN_PIN) == 0; //active low
        if (btn_state != pressed) {
            btn_state = pressed;
            gpio_put(LED_PIN, pressed);
            printf("LED %s\n", pressed ? "ON" : "OFF");
        }
        sleep_ms(10);
    }
    return 0;
}
