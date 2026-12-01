#include "pico/stdlib.h"
#include "led_strip.h"
#include "sd_test.h"
#include "audio.h"
#include "pwm_audio.h"
#include <stdio.h>

int main() {
    stdio_init_all();
    //gives monitor time to connect
    sleep_ms(2000);
    //tests sd card communication
    //test_sdcard();
    //tests loading audio from the SD card
    audio_test();

    // Initialize PWM audio at GP36 with 50% duty cycle
    pwm_audio_init();

    // Start the LED strip
    led_strip_init(120);

    while (true) {
        if (trigger_beat_sound) {
            trigger_beat_sound = false;
            // Restart the loaded sound on each beat.
            if (!pwm_audio_play()) {
                printf("Playback failed: check that audio loaded.\n");
            }
        }

        // UI calls this whenever the user enters a new BPM:
        // led_strip_set_bpm(new_bpm);

        tight_loop_contents();
    }
}