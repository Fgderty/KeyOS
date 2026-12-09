#include <stdint.h>
#include "keyboard.h"
#include "io.h"
#include "vga.h"

#define VGA_MEMORY      0xB8000
#define SCREEN_COLS     80
#define SCREEN_ROWS     25
#define SCREEN_SIZE     (SCREEN_ROWS * SCREEN_COLS)
#define SAFE_ROWS       6
#define SAFE_POSITION   (SAFE_ROWS * SCREEN_COLS)

#define COLOR_BLACK 		0x00
#define COLOR_DARK_RED 		0x04
#define COLOR_LIGHT_GRAY 	0x07
#define COLOR_LIGHT_CYAN 	0x0B
#define COLOR_LIGHT_RED 	0x0C
#define COLOR_WHITE 		0x0F
#define VGA_COLOR(bg, fg) 	(((bg) << 4) | (fg))

#define KEY_UP      0x48
#define KEY_DOWN    0x50
#define KEY_LEFT    0x4B
#define KEY_RIGHT   0x4D
#define DELETE      0x4F
#define HOME        0x45
#define END         0x86

static const char scancode_normal[128] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0,   'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0,  '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*',  0,  ' ', 0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,    0,  '7', '8', '9', '-', '4', '5', '6', '+', '1', '2', '3', '0', '.',
    0,    0,   0,   0,   0
};

static const char scancode_shift[128] = {
    0,  27, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
    '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',
    0,   'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~',
    0,   '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0,
    '*',  0,  ' ', 0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,    0,  '7', '8', '9', '-', '4', '5', '6', '+', '1', '2', '3', '0', '.',
    0,    0,   0,   0,   0
};

static const char scancode_extended[128] = {
    KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT
};

static uint8_t shift_pressed = 0;

void keyboard_init(void){
    uint8_t mask = sharingan_inb(0x21);
    mask = mask & ~(1 << 1);
    geass_outb(0x21, mask);

    geass_outb(0x3D4, 0x0A);
    geass_outb(0x3D5, 0x0E);

    geass_outb(0x3D4, 0x0B);
    geass_outb(0x3D5, 0x0F);

    update_cursor(cursor_pos);

    asm volatile ("sti");
}

void keyboard_handler(void){
    uint8_t scancode = sharingan_inb(0x60);
    if(scancode == 0x2A || scancode == 0x36){
        shift_pressed = 1;
        return;
    }

    if(scancode == 0xAA || scancode == 0xB6){
        shift_pressed = 0;
        return;
    }

    static uint8_t is_e0 = 0;

    if(scancode == 0xE0){
        is_e0 = 1;
        return;
    }

    if(is_e0 == 1){
        if((scancode == KEY_UP) && (cursor_pos > SAFE_POSITION + SCREEN_COLS - 1)){
            cursor_pos  = cursor_pos - 80;
        }
        if((scancode == KEY_DOWN) && (cursor_pos <= SCREEN_SIZE - SCREEN_COLS)){
            cursor_pos  = cursor_pos + 80;
        }
        if((scancode == KEY_LEFT) && (cursor_pos > SAFE_POSITION)){
            cursor_pos  = cursor_pos - 1;
        }
        if((scancode == KEY_RIGHT) && (cursor_pos < SCREEN_SIZE)){
            cursor_pos  = cursor_pos + 1;
        }
        if((cursor_pos > SAFE_POSITION && (cursor_pos <= SCREEN_SIZE))) update_cursor(cursor_pos);
        is_e0 = 0;
        return;

    }
    if(((scancode & 0x80) != 0) || (scancode >= 128)) return;

    const char *table = shift_pressed ? scancode_shift : scancode_normal;

    char c = *(table + scancode);

    if(c == '\n'){
        cursor_pos = ((cursor_pos / SCREEN_COLS) + 1) * SCREEN_COLS;

        if(cursor_pos >= SCREEN_SIZE) vga_scroll();
        update_cursor(cursor_pos);
        return;
    }

    if(c == '\b'){
        if(cursor_pos > SAFE_POSITION){
            --cursor_pos;
            *((volatile uint16_t *)VGA_MEMORY + cursor_pos) = (((uint16_t)COLOR_WHITE << 8) | ' ');
            update_cursor(cursor_pos);
        }
        return;
    }

    if(c == 0) return;

    if(cursor_pos >= SCREEN_SIZE){
        vga_scroll();
    }

    if(cursor_pos < SCREEN_SIZE){
        *((volatile uint16_t *)VGA_MEMORY + cursor_pos) = ((uint16_t)COLOR_WHITE << 8) | (uint8_t)c;
        ++cursor_pos;
        update_cursor(cursor_pos);
    }
}