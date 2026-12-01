#include <stdio.h>
#include "ff.h"
#include "sd_test.h"
#include "sd_interface.h"
#include "pico/stdlib.h"
#include "hardware/spi.h"


void test_spi_loopback(void) {
    //initializes the SPI interface
    init_spi_sdcard();

    uint8_t tx[] = {0xAA, 0x55, 0x00, 0xFF, 0x42};
    uint8_t rx[5];

    printf("Starting SPI loopback test...\n");

    //transmits and receives 5 bytes through SPI0
    spi_write_read_blocking(spi0, tx, rx, 5);

    //compares each transmitted and received byte
    for (int i = 0; i < 5; i++) {
        printf("Sent: 0x%02X | Received: 0x%02X | %s\n",
               tx[i], rx[i],
               tx[i] == rx[i] ? "PASS" : "FAIL");
    }

    printf("SPI loopback test complete.\n");
}

void test_gpio_pins(void) {
    //sets GP16 and GP19 as inputs
    gpio_init(16);
    gpio_set_dir(16, GPIO_IN);

    gpio_init(19);
    gpio_set_dir(19, GPIO_IN);

    //sets GP17 and GP18 as outputs
    gpio_init(17);
    gpio_set_dir(17, GPIO_OUT);

    gpio_init(18);
    gpio_set_dir(18, GPIO_OUT);

    printf("Starting GPIO test...\n");

    //tests GP17 and GP18 with LOW and HIGH signals
    for (int i = 0; i < 2; i++) {
        gpio_put(17, i);
        gpio_put(18, i);

        //allows the signals to settle
        sleep_ms(10);

        int cs = gpio_get(16);
        int sck = gpio_get(19);

        printf("GP17 sent: %d | GP16 received: %d | %s\n",
               i, cs, i == cs ? "PASS" : "FAIL");

        printf("GP18 sent: %d | GP19 received: %d | %s\n",
               i, sck, i == sck ? "PASS" : "FAIL");
    }

    printf("GPIO test complete.\n");
}

void test_sdcard(void) {
    static FATFS fs;
    FIL file;
    FRESULT result;
    UINT bytes_read;
    char buffer[100];

    printf("Mounting SD card...\n");

    //mounts the SD card
    result = f_mount(&fs, "", 1);

    //checks if the SD card mounted successfully
    if (result != FR_OK) {
        printf("Mount failed: %d\n", result);
        return;
    }

    printf("SD card mounted successfully!\n");

    //opens the test file in read mode
    result = f_open(&file, "TEST.TXT", FA_READ);

    //checks if the file opened successfully
    if (result != FR_OK) {
        printf("File open failed: %d\n", result);
        return;
    }

    //reads the contents of the test file
    result = f_read(&file, buffer, sizeof(buffer) - 1, &bytes_read);

    //checks if the file was read successfully
    if (result == FR_OK) {
        //adds a null character to terminate the string
        buffer[bytes_read] = '\0';

        //prints the contents to the serial monitor
        printf("File contents: %s\n", buffer);
    }
    else {
        printf("File read failed: %d\n", result);
    }

    //closes the test file
    f_close(&file);
}