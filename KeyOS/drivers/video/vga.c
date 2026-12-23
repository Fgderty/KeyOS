#include "../../arch/x86/io.h"
#include "vga.h"
#include <stdint.h>

volatile uint32_t cursor_pos = SAFE_POSITION;

void vga_clear(uint8_t attr) {
    volatile uint32_t *vga32 = (volatile uint32_t *)VGA_MEMORY;
    uint16_t cell = ((uint16_t)attr << 8) | VGA_SPACE;
    uint32_t pair = ((uint32_t)cell << 16) | cell;

    for (uint32_t i = 0; i < (SCREEN_SIZE >> 1); ++i) {
        vga32[i] = pair;
    }
}

void vga_print_at(const char * __restrict__ str, uint8_t row, uint8_t col, uint8_t attr) {
    if (__builtin_expect(row >= SCREEN_ROWS || col >= SCREEN_COLS, 0)) {
        return;
    }

    volatile uint16_t *vga = (volatile uint16_t *)VGA_MEMORY;
    uint32_t offset = (uint32_t)row * SCREEN_COLS + col;
    uint16_t hi = (uint16_t)attr << 8;

    for (uint32_t i = 0; str[i] != '\0' && (offset + i) < SCREEN_SIZE; ++i) {
        vga[offset + i] = hi | (uint8_t)str[i];
    }
}

void vga_print(const char * __restrict__ str, uint8_t attr) {
    volatile uint16_t *vga = (volatile uint16_t *)VGA_MEMORY;
    uint16_t hi = (uint16_t)attr << 8;

    for (uint32_t i = 0; str[i] != '\0'; ++i) {
        if (str[i] == '\n') {
            cursor_pos = ((cursor_pos / SCREEN_COLS) + 1) * SCREEN_COLS;
            if (cursor_pos >= SCREEN_SIZE) {
                vga_scroll();
            }
            continue;
        }

        if (cursor_pos >= SCREEN_SIZE) {
            vga_scroll();
        }

        vga[cursor_pos] = hi | (uint8_t)str[i];
        ++cursor_pos;
    }

    if (cursor_pos >= SCREEN_SIZE) {
        vga_scroll();
    }
    update_cursor((uint16_t)cursor_pos);
}

void update_cursor(uint16_t pos) {
    if (__builtin_expect(pos >= SCREEN_SIZE, 0)) {
        pos = SCREEN_SIZE - 1;
    }

    geass_outb(VGA_CTRL_PORT, VGA_CURSOR_LOW);
    geass_outb(VGA_DATA_PORT, (uint8_t)(pos & 0xFF));

    geass_outb(VGA_CTRL_PORT, VGA_CURSOR_HIGH);
    geass_outb(VGA_DATA_PORT, (uint8_t)((pos >> 8) & 0xFF));

    volatile uint16_t *vga = (volatile uint16_t *)VGA_MEMORY;
    if ((vga[pos] >> 8) == 0) {
        vga[pos] = ((uint16_t)VGA_ATTR_TEXT << 8) | VGA_SPACE;
    }
}

void vga_scroll(void) {
    volatile uint32_t *vga32 = (volatile uint32_t *)VGA_MEMORY;
    const uint32_t start32 = SAFE_POSITION >> 1;
    const uint32_t end32   = (SCREEN_SIZE - SCREEN_COLS) >> 1;
    const uint32_t step32  = SCREEN_COLS >> 1;

    for (uint32_t i = start32; i < end32; ++i) {
        vga32[i] = vga32[i + step32];
    }

    uint16_t blank = ((uint16_t)VGA_ATTR_TEXT << 8) | VGA_SPACE;
    uint32_t blank32 = ((uint32_t)blank << 16) | blank;

    for (uint32_t i = end32; i < (SCREEN_SIZE >> 1); ++i) {
        vga32[i] = blank32;
    }

    if (cursor_pos >= SAFE_POSITION + SCREEN_COLS) {
        cursor_pos -= SCREEN_COLS;
    } else {
        cursor_pos = SAFE_POSITION;
    }
}