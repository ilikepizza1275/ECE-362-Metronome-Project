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
};

static ui_state_t prev_state;
static bool force_redraw = true;

static void draw_thick_border(u16 x1, u16 y1, u16 x2, u16 y2, u16 t, u16 color) {
    LCD_DrawFillRectangle(x1, y1, x2, y1 + t - 1, color);
    LCD_DrawFillRectangle(x1, y2 - t + 1, x2, y2, color);
    LCD_DrawFillRectangle(x1, y1, x1 + t - 1, y2, color);
    LCD_DrawFillRectangle(x2 - t + 1, y1, x2, y2, color);
}

static void format_sound_label(char out[14], const char *name) {
    size_t len = strlen(name);
    if (len > 9) {
        len = 9;
    }
    size_t pad_left = (9 - len) / 2;
    size_t pad_right = 9 - len - pad_left;

    snprintf(out, 14, "< %*s%.*s%*s >", (int)pad_left, "", (int)len, name, (int)pad_right, "");
}

static void draw_bpm_card(uint16_t bpm, bool focused) {
    char buf[8];
    snprintf(buf, sizeof(buf), "%3u", bpm);

    draw_thick_border(10, 10, 307, 110, 3, focused ? COL_ACCENT : COL_CARD);
    LCD_DrawStringScaled(80, 28, COL_TEXT, COL_CARD, buf, 4);
    LCD_DrawStringScaled(190, 55, COL_TEXT, COL_CARD, "BPM", 2);
}

static void draw_sound_card(audio_sound_t sound, bool focused) {
    char buf[14];
    const char *name = (sound < AUDIO_SOUND_COUNT) ? SOUND_NAMES[sound] : "Unknown";
    format_sound_label(buf, name);

    draw_thick_border(12, 118, 307, 166, 3, focused ? COL_ACCENT : COL_CARD);
    LCD_DrawStringScaled(56, 126, COL_TEXT, COL_CARD, buf, 2);
}

static void draw_play_bar(bool is_playing) {
    u16 fill = is_playing ? COL_PLAY : COL_PAUSE;

    LCD_DrawFillRectangle(12, 174, 307, 214, fill);

    if (is_playing) {
        LCD_DrawStringScaled(105, 178, COL_BG, fill, "Running", 2);
    } else {
        LCD_DrawStringScaled(105, 178, COL_BG, fill, "Stopped", 2);
    }
}

void ui_init(const ui_state_t *initial) {
    LCD_Setup();
    LCD_Clear(COL_BG);

    // Draw static card backgrounds
    LCD_DrawFillRectangle(12, 10, 307, 110, COL_CARD);
    LCD_DrawFillRectangle(12, 118, 307, 166, COL_CARD);

    prev_state = *initial;
    force_redraw = true;
    ui_render(initial);
}

void ui_render(const ui_state_t *cur) {
    if (force_redraw || cur->bpm != prev_state.bpm || (cur->focus == UI_FOCUS_BPM) != (prev_state.focus == UI_FOCUS_BPM)) {
        draw_bpm_card(cur->bpm, cur->focus == UI_FOCUS_BPM);
    }

    if (force_redraw || cur->sound != prev_state.sound || (cur->focus == UI_FOCUS_SOUND) != (prev_state.focus == UI_FOCUS_SOUND)) {
        draw_sound_card(cur->sound, cur->focus == UI_FOCUS_SOUND);
    }

    if (force_redraw || cur->is_playing != prev_state.is_playing) {
        draw_play_bar(cur->is_playing);
    }

    prev_state = *cur;
    force_redraw = false;
}