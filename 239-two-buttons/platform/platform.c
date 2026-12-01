#include "platform.h"

#include "pico/stdlib.h"


#define PICO_DEFAULT_LED_PIN 25
#define PICO_BUTTON_1_PIN 15
#define PICO_BUTTON_2_PIN 17

static const uint32_t button_pins[BUTTON_COUNT] = {
    [BUTTON_1] = PICO_BUTTON_1_PIN,
    [BUTTON_2] = PICO_BUTTON_2_PIN
};

void platform_init(void)
{
    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);
    gpio_put(PICO_DEFAULT_LED_PIN, false);

    for (int i = 0; i < BUTTON_COUNT; i++) {
        gpio_init(button_pins[i]);
        gpio_set_dir(button_pins[i], GPIO_IN);
        gpio_pull_up(button_pins[i]);
    }
}

void platform_led_set(bool on)
{
    gpio_put(PICO_DEFAULT_LED_PIN, on);
}

bool platform_led_get(void)
{
    return gpio_get(PICO_DEFAULT_LED_PIN);
}

bool platform_button_read(button_id_t id)
{
    if ((unsigned)id >= BUTTON_COUNT) {
        return false;
    }

    return !gpio_get(button_pins[id]);
}

