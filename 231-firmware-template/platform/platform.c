#include "platform.h"

#include "pico/stdlib.h"


#define PICO_DEFAULT_LED_PIN 25
#define PICO_BUTTON_PIN 15


void platform_init(void)
{
    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);
    gpio_put(PICO_DEFAULT_LED_PIN, false);

    gpio_init(PICO_BUTTON_PIN);
    gpio_set_dir(PICO_BUTTON_PIN, GPIO_IN);
    gpio_pull_up(PICO_BUTTON_PIN);
}

void platform_led_set(bool on)
{
    gpio_put(PICO_DEFAULT_LED_PIN, on);
}

bool platform_led_get(void)
{
    return gpio_get(PICO_DEFAULT_LED_PIN);
}

bool platform_button_read(void)
{
    return !gpio_get(PICO_BUTTON_PIN);
}
