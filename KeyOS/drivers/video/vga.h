#ifndef VGA_H
#define VGA_H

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

#define VGA_CTRL_PORT       0x3D4
#define VGA_DATA_PORT       0x3D5

#define VGA_CURSOR_START    0x0A
#define VGA_CURSOR_END      0x0B
#define VGA_CURSOR_LOW      0x0F
#define VGA_CURSOR_HIGH     0x0E

extern uint8_t default_attr;
extern uint8_t crimson_attr;
extern uint8_t cyan_attr;
extern uint8_t pink_attr;

void vga_clear(uint8_t attr);
void vga_print_at(const char *str, uint8_t row, uint8_t col, uint8_t attr);
void vga_print(const char *str, uint8_t attr);

extern uint32_t cursor_pos;

void update_cursor(uint16_t pos);
void vga_scroll(void);

#endif