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

typedef struct {
    button_state_t state;
    uint64_t start_time_us;
    uint32_t count;
    button_task_callback_t press_callback;
} button_t;

static button_t buttons[BUTTON_COUNT];
static const uint64_t BUTTON_DEBOUNCE_US = 20000;




void button_task_init(button_id_t button, button_task_callback_t on_press)
{
   if ((unsigned)button >= BUTTON_COUNT) {
        return;
    }

    buttons[button].state = RELEASED;
    buttons[button].start_time_us = 0;
    buttons[button].count = 0;
    buttons[button].press_callback = on_press;
}


static void button_handle(button_id_t id)
{   

    button_t *button = &buttons[id];
    // Читаем состояние кнопки
    bool pressed = platform_button_read(id);

    // Читаем текущее время в микросекундах
    uint64_t now_us = systime_us();

    switch (button->state) {
    case RELEASED:
        if (pressed) {
            button->start_time_us = now_us;
            button->state = PRESSING;
        }
        break;

    case PRESSING:
        if (!pressed) {
            button->state = RELEASED;
        } else if (now_us - button->start_time_us >= BUTTON_DEBOUNCE_US) {
            button->state = PRESSED;
            button->count++;
            if (button->press_callback != NULL) {
                 button->press_callback();
            }
        }
        break;

    case PRESSED:
        if (!pressed) {
            button->start_time_us = now_us;
            button->state = RELEASING;
        }
        break;

    case RELEASING:
        if (pressed) {
            button->state = PRESSED;
        } else if (now_us - button->start_time_us >= BUTTON_DEBOUNCE_US) {
            button->state = RELEASED;
        }
        break;
    }
}

void button_task_handle(void)
{
    for (uint32_t i = 0; i < BUTTON_COUNT; i++) {
        button_handle((button_id_t)i);
    }
}


bool button_task_is_pressed(button_id_t id)
{
    if ((unsigned)id >= BUTTON_COUNT) {
        return false;
    }
    return buttons[id].state == PRESSED ||
           buttons[id].state == RELEASING;
}

uint32_t button_task_get_press_count(button_id_t id)
{
    if ((unsigned)id >= BUTTON_COUNT) {
        return 0;
    }

    return buttons[id].count;
}