#include "io.h"

#include <stdint.h>

#define VGA_MEMORY      0xB8000
#define SCREEN_COLS     80
#define SCREEN_ROWS     25
#define SCREEN_SIZE     (SCREEN_ROWS * SCREEN_COLS)
#define SAFE_ROWS       6
#define SAFE_POSITION   (SAFE_ROWS * SCREEN_COLS)

#define VGA_SPACE   0x20

#define COLOR_BLACK 		0x00
#define COLOR_DARK_RED 		0x04
#define COLOR_LIGHT_GRAY 	0x07
#define COLOR_LIGHT_CYAN 	0x0B
#define COLOR_LIGHT_RED 	0x0C
#define COLOR_WHITE 		0x0F
#define VGA_COLOR(bg, fg) 	(((bg) << 4) | (fg))

void vga_clear(uint8_t attr) {
    volatile uint16_t *vga = (volatile uint16_t *)VGA_MEMORY;
    uint16_t blank = ((uint16_t)attr << 8) | 0x20;
    for (int i = 0; i < SCREEN_SIZE; ++i) {
        vga[i] = blank;
    }
}

void vga_print_at(const char *str, uint8_t row, uint8_t col, uint8_t attr) {
    volatile uint16_t *vga = (volatile uint16_t *)VGA_MEMORY;
    int offset = row * SCREEN_COLS + col;
    int i = 0;
    while (str[i] != '\0') {
        vga[offset + i] = ((uint16_t)attr << 8) | (uint8_t)str[i];
        ++i;
    }
}

uint32_t cursor_pos = 80 * 6;

void update_cursor(uint16_t pos){
    geass_outb(0x3D4, COLOR_WHITE);
    geass_outb(0x3D5, (uint8_t)(pos & 0xFF));

    geass_outb(0x3D4, 0x0E);
    geass_outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}

void vga_scroll(void){
    volatile uint16_t *vga = (volatile uint16_t *)VGA_MEMORY;

    for(uint32_t i = SAFE_POSITION; i < SCREEN_SIZE - SCREEN_COLS; ++i){
        vga[i] = vga[i + SCREEN_COLS];
    }

    for(uint32_t i = SCREEN_SIZE - SCREEN_COLS; i < SCREEN_SIZE; ++i){
        vga[i] = ((uint16_t)COLOR_WHITE << 8) | VGA_SPACE;
    }

    cursor_pos -= SCREEN_COLS;
}