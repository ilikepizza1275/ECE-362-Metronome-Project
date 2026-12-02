#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "lcd.h"
#include <stdio.h>
#include <string.h>
#include <math.h>   

/****************************************** */
#define PIN_SDI    31
#define PIN_CS     13
#define PIN_SCK    30
#define PIN_DC     15
#define PIN_nRESET 14

// Uncomment the following #define when 
// you are ready to run Step 3.

// WARNING: The process will take a VERY 
// long time as it compiles and uploads 
// all the image frames into the uploaded 
// binary!  Expect to wait 5 minutes.
//#define ANIMATION

/****************************************** */
#ifdef ANIMATION
#include "images.h"
#endif
/****************************************** */

void init_spi_lcd() {
    gpio_set_function(PIN_CS, GPIO_FUNC_SIO);
    gpio_set_function(PIN_DC, GPIO_FUNC_SIO);
    gpio_set_function(PIN_nRESET, GPIO_FUNC_SIO);

    gpio_set_dir(PIN_CS, GPIO_OUT);
    gpio_set_dir(PIN_DC, GPIO_OUT);
    gpio_set_dir(PIN_nRESET, GPIO_OUT);

    gpio_put(PIN_CS, 1); // CS high
    gpio_put(PIN_DC, 0); // DC low
    gpio_put(PIN_nRESET, 1); // nRESET high

    // initialize SPI1 with 48 MHz clock
    gpio_set_function(PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(PIN_SDI, GPIO_FUNC_SPI);
    spi_init(spi1, 12 * 1000 * 1000);
    spi_set_format(spi1, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
}

Picture* load_image(const char* image_data);
void free_image(Picture* pic);

int main() {
    stdio_init_all();

    init_spi_lcd();

    LCD_Setup();

    LCD_Clear(BLACK);
    int bpm = 50;
    char buffer[50];
    snprintf(buffer, sizeof(buffer), "BPM: %d", bpm);
    // LCD_Circle(50, 200, 20, 0, RED);
    // LCD_Circle(120, 200, 20, 0, BLACK);
    // LCD_Circle(190, 200, 20, 0, BLACK);
    LCD_DrawString(84, 80, WHITE, BLACK, "METRONOME", 16, 0);
    LCD_DrawString(84, 100, WHITE, BLACK, buffer, 16, 0);

    int delay = 60000 / bpm;

    while (1) {
        LCD_Circle(30, 200, 17, 1, RED);
        LCD_Circle(90, 200, 17, 1, BLACK);
        LCD_Circle(150, 200, 17, 1, BLACK);
        LCD_Circle(210, 200, 17, 1, BLACK);
        sleep_ms(delay);
        
        LCD_Circle(30, 200, 17, 1, BLACK);
        LCD_Circle(90, 200, 17, 1, BLUE);
        LCD_Circle(150, 200, 17, 1, BLACK);
        LCD_Circle(210, 200, 17, 1, BLACK);
        sleep_ms(delay);
        
        LCD_Circle(30, 200, 17, 1, BLACK);
        LCD_Circle(90, 200, 17, 1, BLACK);
        LCD_Circle(150, 200, 17, 1, GREEN);
        LCD_Circle(210, 200, 17, 1, BLACK);
        sleep_ms(delay);
        
        LCD_Circle(30, 200, 17, 1, BLACK);
        LCD_Circle(90, 200, 17, 1, BLACK);
        LCD_Circle(150, 200, 17, 1, BLACK);
        LCD_Circle(210, 200, 17, 1, YELLOW);
        sleep_ms(delay);
    }
}
