#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "lcd.h"
#include <stdio.h>
#include <string.h>
#include <math.h>   

spi_inst_t *spi = LCD_SPI_PORT;

#define CS_HIGH gpio_put(LCD_PIN_CS, 1)
#define CS_LOW gpio_put(LCD_PIN_CS, 0)
#define RESET_HIGH gpio_put(LCD_PIN_RESET, 1)
#define RESET_LOW gpio_put(LCD_PIN_RESET, 0)
#define DC_HIGH gpio_put(LCD_PIN_DC, 1)
#define DC_LOW gpio_put(LCD_PIN_DC, 0)

void LCD_InitSPI() {
    gpio_init(LCD_PIN_CS);
    gpio_init(LCD_PIN_DC);
    gpio_init(LCD_PIN_RESET);

    gpio_set_dir(LCD_PIN_CS, GPIO_OUT);
    gpio_set_dir(LCD_PIN_DC, GPIO_OUT);
    gpio_set_dir(LCD_PIN_RESET, GPIO_OUT);

    CS_HIGH;
    DC_LOW;
    RESET_HIGH;

    gpio_set_function(LCD_PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(LCD_PIN_MOSI, GPIO_FUNC_SPI);

    spi_init(SPI, LCD_SPI_BAUD);
    spi_set_format(SPI, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
}

int main() {
    stdio_init_all();

    LCD_InitSPI();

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
