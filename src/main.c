#include "pico/stdlib.h"
#include "led_strip.h"
#include "sd_test.h"
#include "audio.h"

int main() {
    stdio_init_all();
    //gives monitor time to connect
    sleep_ms(2000);
    //tests sd card communication
    //test_sdcard();
    //tests loading audio from the SD card
    audio_test();

    // Start the LED strip
    led_strip_init(60);
    led_strip_resume();

    while (true) {
        if (trigger_beat_sound) {
            trigger_beat_sound = false;
            // Trigger PWM sound effect here
        }

        // UI calls this whenever the user enters a new BPM:
        // led_strip_set_bpm(new_bpm);

        tight_loop_contents();
    }
}