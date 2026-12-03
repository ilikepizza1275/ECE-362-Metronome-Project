#include <stdio.h>
#include <string.h>
#include "ff.h"
#include "audio.h"
#include "pwm_audio.h"

//stores the audio samples in RAM
static uint8_t audio_buffer[AUDIO_MAX_SAMPLES];

//stores the number of audio samples
static uint32_t audio_length = 0;

//stores the sample rate of the audio file
static uint32_t audio_sample_rate = 0;

//stores the SD card filesystem
static FATFS audio_fs;

bool audio_load(const char *filename) {
    FIL file;
    FRESULT result;
    UINT bytes_read;
    uint8_t header[44];

    //resets the previous audio information
    audio_length = 0;
    audio_sample_rate = 0;

    //opens the audio file in read mode
    result = f_open(&file, filename, FA_READ);

    //checks if the file opened successfully
    if (result != FR_OK) {
        printf("Audio open failed: %d\n", result);
        return false;
    }

    //reads the WAV file header
    result = f_read(&file, header, 44, &bytes_read);

    //checks if the entire header was read
    if (result != FR_OK || bytes_read != 44) {
        printf("Failed to read WAV header.\n");
        f_close(&file);
        return false;
    }

    //checks if the file is a valid basic WAV file
    if (memcmp(header, "RIFF", 4) != 0 ||
        memcmp(header + 8, "WAVE", 4) != 0 ||
        memcmp(header + 12, "fmt ", 4) != 0 ||
        memcmp(header + 36, "data", 4) != 0) {
        printf("Invalid or unsupported WAV header.\n");
        f_close(&file);
        return false;
    }

    //gets the audio format
    uint16_t format = header[20] | (header[21] << 8);

    //gets the number of audio channels
    uint16_t channels = header[22] | (header[23] << 8);

    //gets the sample rate
    audio_sample_rate = (uint32_t)header[24] |
                        ((uint32_t)header[25] << 8) |
                        ((uint32_t)header[26] << 16) |
                        ((uint32_t)header[27] << 24);

    //gets the number of bits per sample
    uint16_t bits = header[34] | (header[35] << 8);

    //gets the size of the audio data
    uint32_t data_size = (uint32_t)header[40] |
                         ((uint32_t)header[41] << 8) |
                         ((uint32_t)header[42] << 16) |
                         ((uint32_t)header[43] << 24);

    //prints the audio file information
    printf("Audio format: %u\n", format);
    printf("Channels: %u\n", channels);
    printf("Sample rate: %lu Hz\n",
           (unsigned long)audio_sample_rate);
    printf("Bits per sample: %u\n", bits);
    printf("Audio data size: %lu bytes\n",
           (unsigned long)data_size);

    //checks if the audio format is supported
    if (format != 1 || channels != 1 || bits != 8 ||
        audio_sample_rate == 0) {
        printf("Unsupported audio format.\n");
        f_close(&file);
        return false;
    }

    //checks if the audio fits inside the buffer
    if (data_size == 0 || data_size > AUDIO_MAX_SAMPLES) {
        printf("Invalid audio data size.\n");
        f_close(&file);
        return false;
    }

    //loads the audio samples into RAM
    result = f_read(&file, audio_buffer,
                    data_size, &bytes_read);

    //closes the audio file
    f_close(&file);

    //checks if all the audio samples were loaded
    if (result != FR_OK || bytes_read != data_size) {
        printf("Audio read failed.\n");
        return false;
    }

    //stores the number of samples loaded
    audio_length = bytes_read;

    printf("Audio samples loaded: %lu\n",
           (unsigned long)audio_length);

    printf("Audio ready for playback!\n");

    return true;
}

void audio_test(void) {
    FRESULT result;

    printf("Mounting SD card for audio...\n");

    //mounts the SD card
    result = f_mount(&audio_fs, "", 1);

    //checks if the SD card mounted successfully
    if (result != FR_OK) {
        printf("Audio mount failed: %d\n", result);
        return;
    }

    printf("SD card mounted successfully!\n");
    printf("Opening HIHAT.WAV...\n");
    
    if (!audio_load("HIHAT.WAV")) {
        return;
    }

    //prints the first 20 audio samples
    printf("First audio samples:\n");

    for (uint32_t i = 0; i < 20 && i < audio_length; i++) {
        printf("Sample %lu: %u\n",
               (unsigned long)i, audio_buffer[i]);
    }

    printf("Audio loading test complete!\n");
}

const uint8_t *audio_get_buffer(void) {
    return audio_buffer;
}

uint32_t audio_get_length(void) {
    return audio_length;
}

uint32_t audio_get_sample_rate(void) {
    return audio_sample_rate;
}

bool audio_select_sound(audio_sound_t sound) {
    // Each sound choice maps to a file on the SD card.
    static const char *const filenames[AUDIO_SOUND_COUNT] = {
        "CLICK.WAV",
        "COWBELL.WAV",
        "SNARE.WAV",
        "WOOD.WAV",
        "HIHAT.WAV",
        "BONGO.WAV"
    };

    // Reject invalid choices before indexing the array.
    if ((unsigned int)sound >= AUDIO_SOUND_COUNT) {
        printf("Invalid sound selection.\n");
        return false;
    }

    // Stop the interrupt from reading the buffer while
    // audio_load() replaces its samples.
    pwm_audio_stop();

    printf("Loading %s...\n", filenames[sound]);

    if (!audio_load(filenames[sound])) {
        printf("Sound selection failed.\n");
        return false;
    }

    // The existing beat trigger will play the new buffer.
    printf("Selected %s\n", filenames[sound]);
    return true;
}