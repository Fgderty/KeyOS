#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdint.h>

#define KEY_UP      0x48
#define KEY_DOWN    0x50
#define KEY_LEFT    0x4B
#define KEY_RIGHT   0x4D
#define HOME        0x47
#define END         0x4F
#define DELETE      0x53

#define KBD_CMD_PORT    0x64
#define KBD_CMD_RESET   0xFE

struct input_ops{
    void (*on_char)(uint8_t c);
    void (*on_enter)(void);
    uint8_t (*on_backspace)(void);
    uint8_t (*on_extended)(uint8_t scancode);
} __attribute__ ((aligned(32)));

void keyboard_init(void);
void keyboard_handler(void);

static void handle_extended_key(uint8_t scancode);
static void handle_enter(void);
static void handle_backspace(void);
static void handle_char(uint8_t c);

#endif