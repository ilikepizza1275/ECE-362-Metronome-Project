#include <stdio.h>
#include "pico/stdlib.h"
#include "led_strip.h"
#include "audio.h"
#include "pwm_audio.h"

int main(void) {
    stdio_init_all();
    sleep_ms(2000);

    // Mount the SD card and load the startup sound.
    audio_test();

    pwm_audio_init();

    // Start the LED strip
    led_strip_init(60);
    led_strip_resume();

    printf("\nChoose a sound by typing a number:\n");
    printf("1 - Click\n");
    printf("2 - Cowbell\n");
    printf("3 - Snare\n");
    printf("4 - Woodblock\n");
    printf("5 - Hi-hat\n");
    printf("6 - Bongo\n");

    while (true) {
        // Check for keyboard input without waiting.
        // Beat handling continues when no key is available.
        int key = getchar_timeout_us(0);

        if (key >= '1' && key <= '6') {
            // Convert keys 1–6 into enum values 0–5.
            audio_sound_t sound =
                (audio_sound_t)(key - '1');

            if (!audio_select_sound(sound)) {
                printf("Could not load that sound.\n");
            }

            // Discard any beat that occurred during loading.
            // Playback resumes on the next beat.
            trigger_beat_sound = false;
        }

        // Play the selected RAM buffer on each beat.
        if (trigger_beat_sound) {
            trigger_beat_sound = false;

            if (!pwm_audio_play()) {
                printf("Playback failed: check audio loading.\n");
            }
        }

        // Future display code can call:
        // audio_select_sound(AUDIO_SOUND_COWBELL);
        // led_strip_set_bpm(new_bpm);

        tight_loop_contents();
    }
}