#include "ui.h"
#include "lcd.h"
#include <stdio.h>
#include <string.h>

#define RGB565(r, g, b) ((u16)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3)))

#define COL_BG RGB565(0, 0, 0)
#define COL_CARD RGB565(34, 40, 54)
#define COL_TEXT WHITE
#define COL_MUTED RGB565(155, 165, 180)
#define COL_ACCENT RGB565(0, 200, 255)
#define COL_PLAY RGB565(40, 200, 105)
#define COL_PAUSE RGB565(235, 165, 40)

// Order matched audio_sound_t in audio.h
static const char *const SOUND_NAMES[AUDIO_SOUND_COUNT] = {
    [AUDIO_SOUND_CLICK] = "Click",
    [AUDIO_SOUND_COWBELL] = "Cowbell",
    [AUDIO_SOUND_SNARE] = "Snare",
    [AUDIO_SOUND_WOOD] = "Woodblock",
    [AUDIO_SOUND_HIHAT] = "Hi-Hat",
    [AUDIO_SOUND_BONGO] = "Bongo",
    [AUDIO_SOUND_COUNT] = "Count"
};