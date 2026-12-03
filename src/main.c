#include <stdio.h>
#include "pico/stdlib.h"
#include "led_strip.h"
#include "audio.h"
#include "pwm_audio.h"
#include "lcd.h"
#include "buttons.h"
#include "ui.h"

int main(void) {
    stdio_init_all();

    ui_state_t ui = {
        .bpm = 120,
        .sound = AUDIO_SOUND_CLICK,
        .is_playing = false,
        .focus = UI_FOCUS_BPM
    };
    
    // Initialize display
    LCD_InitSPI();
    ui_init(&ui);

    // Mount SD card and initialize audio
    //gives monitor time to connect
    sleep_ms(2000);

    // Mount the SD card and load the startup sound.
    audio_test();
    pwm_audio_init();
    audio_select_sound(ui.sound);

    // Initialize LED strip
    led_strip_init(ui.bpm);
    buttons_init();

    printf("\nChoose a sound by typing a number:\n");
    printf("1 - Click\n");
    printf("2 - Cowbell\n");
    printf("3 - Snare\n");
    printf("4 - Woodblock\n");
    printf("5 - Hi-hat\n");
    printf("6 - Bongo\n");

    while (true) {
        // Play beat immediately when LED hits either end
        if (trigger_beat_sound) {
            trigger_beat_sound = false;
            if (ui.is_playing) {
                pwm_audio_play();
            }
        }

        // Poll buttons
        uint8_t ev = buttons_poll();

        // Apply UI events
        if (ev & BTN_EVT_PLAY) {
            ui.is_playing = !ui.is_playing;
            if (ui.is_playing) {
                led_strip_resume();
            } else {
                led_strip_pause();
                pwm_audio_stop();
            }
        }

        if (ev & BTN_EVT_MODE) {
            ui.focus = (ui.focus == UI_FOCUS_BPM) ? UI_FOCUS_SOUND : UI_FOCUS_BPM;
        }

        if (ev & (BTN_EVT_UP | BTN_EVT_DOWN)) {
            int delta = (ev & BTN_EVT_UP) ? 1 : -1;

            if (ui.focus == UI_FOCUS_BPM) {
                int next_bpm = (int)ui.bpm + delta;
                if (next_bpm < UI_BPM_MIN) {
                    next_bpm = UI_BPM_MIN;
                } else if (next_bpm > UI_BPM_MAX) {
                    next_bpm = UI_BPM_MAX;
                }
                if (next_bpm != (int)ui.bpm) {
                    ui.bpm = (uint16_t)next_bpm;
                    led_strip_set_bpm(ui.bpm);
                }
            } else {
                int next_sound = ((int)ui.sound + delta + AUDIO_SOUND_COUNT) % AUDIO_SOUND_COUNT;
                if (audio_select_sound((audio_sound_t)next_sound)) {
                    ui.sound = (audio_sound_t)next_sound;
                    trigger_beat_sound = false;
                }
            }
        }

        // Redraw only changed UI elements
        ui_render(&ui);
    }
}
