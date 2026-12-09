#ifndef VGA_H
#define VGA_H

#include <stdint.h>

void vga_clear(uint8_t attr);
void vga_print_at(const char *str, uint8_t row, uint8_t col, uint8_t attr);

extern uint32_t cursor_pos;

void update_cursor(uint16_t pos);
void vga_scroll(void);

#endif