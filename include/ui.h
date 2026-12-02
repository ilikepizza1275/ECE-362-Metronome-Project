#ifndef UI_H
#define UI_H

#include <stdint.h>
#include <stdbool.h>
#include "audio.h"

#define UI_BPM_MIN 30
#define UI_BPM_MAX 240

typedef enum {
    UI_FOCUS_BPM = 0,
    UI_FOCUS_SOUND
} ui_focus_t;

typedef struct {
    uint16_t bpm;
    audio_sound_t sound;
    bool is_playing;
    ui_focus_t focus;
} ui_state_t;

void ui_init(const ui_state_t *initial);
void ui_render(const ui_state_t *state);

#endif