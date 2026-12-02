#include "led-task.h"

#include "systime/systime.h"
#include "platform/platform.h"


#define LED_DEFAULT_PERIOD_US 1000000u
// Состояние задачи: внутреннее связывание, только для этого файла
static led_state_t led_state;
static uint64_t half_period_us;
static uint64_t last_toggle_us;


typedef enum {
    LED_PERIOD_SHORT  = 250,
    LED_PERIOD_MEDIUM = 500,
    LED_PERIOD_LONG   = 1000
} led_period_t;
// Вспомогательная функция: из других файлов её не вызвать



void led_task_init(void)
{
    
    led_state = LED_STATE_OFF;
    half_period_us = LED_DEFAULT_PERIOD_US / 2;
    last_toggle_us = systime_us();
}

void led_task_set_state(led_state_t state)
{
    led_state = state;

    // Действие при входе: выполняется один раз, в момент перехода
    switch (led_state) {
    case LED_STATE_OFF:
        platform_led_set(false);
        break;
    case LED_STATE_ON:
        platform_led_set(true);
        break;
    case LED_STATE_BLINK:
        // Первое переключение — на ближайшей итерации
        last_toggle_us = 0;
        break;
    }
}

led_state_t led_task_get_state(void)
{
    return led_state;
}

void led_task_handle(void)
{
    switch (led_state) {
    case LED_STATE_OFF:
    case LED_STATE_ON:
        // Светодиод установлен при входе в состояние, делать нечего
        break;
    case LED_STATE_BLINK:
        if (systime_period_elapsed(&last_toggle_us, half_period_us)) {
           platform_led_set(!platform_led_get());
        }
        break;
    }
}

bool led_task_set_period_ms(uint32_t period_ms)
{
    // С нулевым полупериодом светодиод переключался бы
    // на каждой итерации: такой период не принимается
    if (period_ms == 0) {
        return false;
    }

    half_period_us = (uint64_t)period_ms * 1000 / 2;
    return true;
}

uint32_t led_task_get_period_ms(void)
{
    return (uint32_t)(half_period_us * 2 / 1000);
}

void led_task_next_state(void)
{
    switch (led_state) {
    case LED_STATE_OFF:
        led_task_set_state(LED_STATE_ON);
        break;

    case LED_STATE_ON:
        led_task_set_state(LED_STATE_BLINK);
        break;

    case LED_STATE_BLINK:
        led_task_set_state(LED_STATE_OFF);
        break;
    }
}

void led_task_next_period(void)
{
    switch (led_task_get_period_ms()) {
    case LED_PERIOD_SHORT:
        led_task_set_period_ms(LED_PERIOD_MEDIUM);
        break;

    case LED_PERIOD_MEDIUM:
        led_task_set_period_ms(LED_PERIOD_LONG);
        break;

    case LED_PERIOD_LONG:
    default:
        led_task_set_period_ms(LED_PERIOD_SHORT);
        break;
    }
}

void led_task_blink(void){
    led_task_set_state(LED_STATE_BLINK);
}