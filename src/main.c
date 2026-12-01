#include <stdio.h>
#include "pico/stdlib.h"
#include "led_strip.h"
#include "audio.h"
#include "pwm_audio.h"

int main(void) {
    stdio_init_all();

    // Give the serial monitor time to connect.
    sleep_ms(2000);

    // Mount the SD card and load CLICK.WAV into RAM.
    audio_test();

    // Configure GP36 for PWM audio playback.
    pwm_audio_init();

    // Initialize the LED strip and beat timing at 120 BPM.
    led_strip_init(120);

    while (true) {
        // The beat timer signals when to start the sound.
        if (trigger_beat_sound) {
            trigger_beat_sound = false;

            // Restart the loaded sound on each beat.
            if (!pwm_audio_play()) {
                printf("Playback failed: check audio loading.\n");
            }
        }

        // UI calls this whenever the user enters a new BPM:
        // led_strip_set_bpm(new_bpm);

        tight_loop_contents();
    }
}