#include "../../arch/x86/io.h"
#include "vga.h"

#include <stdint.h>

uint8_t default_attr = VGA_COLOR(COLOR_BLACK, COLOR_LIGHT_GRAY);
uint8_t crimson_attr = VGA_COLOR(COLOR_BLACK, COLOR_LIGHT_RED);
uint8_t cyan_attr =    VGA_COLOR(COLOR_BLACK, COLOR_LIGHT_CYAN);
uint8_t pink_attr =    VGA_COLOR(COLOR_BLACK, COLOR_DARK_RED);

uint32_t cursor_pos = SAFE_POSITION;

void vga_clear(uint8_t attr) {
    volatile uint16_t *vga = (volatile uint16_t *)VGA_MEMORY;
    uint16_t blank = ((uint16_t)attr << 8) | VGA_SPACE;
    for (int i = 0; i < SCREEN_SIZE; ++i) {
        vga[i] = blank;
    }
}

void vga_print_at(const char *str, uint8_t row, uint8_t col, uint8_t attr) {
    volatile uint16_t *vga = (volatile uint16_t *)VGA_MEMORY;
    uint32_t offset = row * SCREEN_COLS + col;
    uint32_t i = 0;
    while (str[i] != '\0') {
        vga[offset + i] = ((uint16_t)attr << 8) | (uint8_t)str[i];
        ++i;
    }
}

void vga_print(const char *str, uint8_t attr){
    volatile uint16_t *vga = (volatile uint16_t *)VGA_MEMORY;
    uint32_t i = 0;
    while (str[i] != '\0') {
        if(str[i] == '\n') {
            cursor_pos = (cursor_pos / 80 - 1) * 80;
            continue;
        }
        vga[cursor_pos] = ((uint16_t)attr << 8) | (uint8_t)str[i];
        if(cursor_pos >= SCREEN_SIZE) {
            vga_scroll();
            cursor_pos -= SCREEN_COLS;
        }
        ++i;
        ++cursor_pos;
    }
    update_cursor(cursor_pos);
}

void update_cursor(uint16_t pos){
    geass_outb(VGA_CTRL_PORT, VGA_CURSOR_LOW);
    geass_outb(VGA_DATA_PORT, (uint8_t)(pos & 0xFF));

    geass_outb(VGA_CTRL_PORT, VGA_CURSOR_HIGH);
    geass_outb(VGA_DATA_PORT, (uint8_t)((pos >> 8) & 0xFF));

    volatile uint16_t *vga = (volatile uint16_t *)VGA_MEMORY;
    if((vga[pos] >> 8) == 0){
        vga[pos] = ((uint16_t)default_attr << 8) | VGA_SPACE;
    }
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