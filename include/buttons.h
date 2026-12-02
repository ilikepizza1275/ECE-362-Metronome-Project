#ifndef BUTTONS_H
#define BUTTONS_H

#include <stdint.h>

// Button GPIOs
#define BTN_PIN_UP 26
#define BTN_PIN_DOWN 21
#define BTN_PIN_MODE 40
#define BTN_PIN_PLAY 44

// Timing in milliseconds
#define BTN_DEBOUNCE_MS 25
#define BTN_REPEAT_DELAY_MS 400
#define BTN_REPEAT_PERIOD_MS 60

// Event bitmask returned by buttons_poll()
#define BTN_EVT_UP (1u << 0)
#define BTN_EVT_DOWN (1u << 1)
#define BTN_EVT_MODE (1u << 2)
#define BTN_EVT_PLAY (1u << 3)

void buttons_init(void);
uint8_t buttons_poll(void);

#endif
