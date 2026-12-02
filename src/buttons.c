#include "buttons.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"

typedef struct {
    uint pin;
    uint8_t event_bit;
    bool repeatable;
    bool last_raw;
    bool stable_pressed;
    uint32_t last_change_ms;
    uint32_t last_repeat_ms;
} button_t;

static button_t buttons[] = {
    { BTN_PIN_UP, BTN_EVT_UP, true, false, false, 0, 0 },
    { BTN_PIN_DOWN, BTN_EVT_DOWN, true, false, false, 0 ,0 },
    { BTN_PIN_MODE, BTN_EVT_MODE, false, false, false, 0 ,0 },
    { BTN_PIN_PLAY, BTN_EVT_PLAY, false, false, false, 0 ,0 }
};

#define NUM_BUTTONS (sizeof(buttons) / sizeof(button_t))

void buttons_init(void) {
    for (size_t i = 0; i < NUM_BUTTONS; i++) {
        gpio_init(buttons[i].pin);
        gpio_set_dir(buttons[i].pin, GPIO_IN);
        gpio_pull_up(buttons[i].pin);
    }
}

uint8_t buttons_poll(void) {
    uint32_t now = to_ms_since_boot(get_absolute_time());
    uint8_t events = 0;

    for (size_t i = 0; i < NUM_BUTTONS; i++) {
        button_t *b = &buttons[i];
        bool raw_state = !gpio_get(b->pin); // Active low
        
        // Debounce logic
        if (raw_state != b->last_raw) {
            b->last_raw = raw_state;
            b->last_change_ms = now;
        }


        if ((now - b->last_change_ms) >= BTN_DEBOUNCE_MS) {
            // If the stable state has changed, update it and generate an event if pressed
            if (raw_state != b->stable_pressed) {
                b->stable_pressed = raw_state;
                if (b->stable_pressed) {
                    events |= b->event_bit;
                    b->next_repeat_ms = now + BTN_REPEAT_DELAY_MS;
                }
            // Handle repeatable buttons
            } else if (b->stable_pressed && b->repeatable && now >= b->next_repeat_ms) {
                events |= b->event_bit;
                b->next_repeat_ms = now + BTN_REPEAT_PERIOD_MS;
            }
        }
    }

    return events;
}