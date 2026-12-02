#ifndef AUDIO_H
#define AUDIO_H

#include <stdint.h>
#include <stdbool.h>

#define AUDIO_MAX_SAMPLES 20000

// Available sounds, in display-menu order.
typedef enum {
    AUDIO_SOUND_CLICK,
    AUDIO_SOUND_COWBELL,
    AUDIO_SOUND_SNARE,
    AUDIO_SOUND_WOOD,
    AUDIO_SOUND_HIHAT,
    AUDIO_SOUND_BONGO,
    AUDIO_SOUND_COUNT
} audio_sound_t;

bool audio_load(const char *filename);
void audio_test(void);

// Stop playback and load the selected sound into RAM.
// Call from the main loop after the SD card is mounted.
bool audio_select_sound(audio_sound_t sound);

const uint8_t *audio_get_buffer(void);
uint32_t audio_get_length(void);
uint32_t audio_get_sample_rate(void);

#endif