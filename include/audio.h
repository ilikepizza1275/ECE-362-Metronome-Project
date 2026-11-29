#ifndef AUDIO_H
#define AUDIO_H

#include <stdint.h>
#include <stdbool.h>

//sets the maximum number of audio samples
#define AUDIO_MAX_SAMPLES 20000

//loads an audio file from the SD card
bool audio_load(const char *filename);

//tests the audio loading function
void audio_test(void);

#endif