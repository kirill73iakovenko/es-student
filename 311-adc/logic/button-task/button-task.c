#include "button-task.h"
#include "platform/platform.h"

#include "systime/systime.h"


#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>



typedef enum {
    RELEASED,
    PRESSING,
    PRESSED,
    RELEASING
} button_state_t;


static button_state_t button_state = RELEASED;
static uint64_t start_time_us = 0;
static uint32_t button_count = 0;
static const uint64_t BUTTON_DEBOUNCE_US = 20000;


static button_task_callback_t press_callback;

void button_task_init(button_task_callback_t on_press)
{
    press_callback = on_press;

    button_state = RELEASED;
    start_time_us = 0;
    button_count = 0;
}


void button_task_handle(void)
{
    // Читаем состояние кнопки
    bool pressed = platform_button_read();

    // Читаем текущее время в микросекундах
    uint64_t now_us = systime_us();

    switch (button_state) {
    case RELEASED:
        if (pressed) {
            start_time_us = now_us;
            button_state = PRESSING;
        }
        break;

    case PRESSING:
        if (!pressed) {
            button_state = RELEASED;
        } else if (now_us - start_time_us >= BUTTON_DEBOUNCE_US) {
            button_state = PRESSED;
            button_count++;
            if (press_callback != NULL) {
                 press_callback();
            }
        }
        break;

    case PRESSED:
        if (!pressed) {
            start_time_us = now_us;
            button_state = RELEASING;
        }
        break;

    case RELEASING:
        if (pressed) {
            button_state = PRESSED;
        } else if (now_us - start_time_us >= BUTTON_DEBOUNCE_US) {
            button_state = RELEASED;
        }
        break;
    }
}

bool button_task_is_pressed(void)
{
    return button_state == PRESSED ||
           button_state == RELEASING;
}

uint32_t button_task_get_press_count(void)
{
    return button_count;
}