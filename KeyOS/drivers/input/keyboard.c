#include <stdint.h>
#include "keyboard.h"
#include "../../arch/x86/io.h"
#include "../../arch/x86/pic.h"
#include "../../drivers/video/vga.h"
#include "../../user/shell/shell.h"

#define KBD_RELEASE_MASK    0x80
#define KBD_EXTENDED_PREFIX 0xE0
#define SCANCODE_LSHIFT     0x2A
#define SCANCODE_RSHIFT     0x36

static const char scancode_normal[128] __attribute__((aligned(32))) = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0,   'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0,  '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*',  0,  ' ', 0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,    0,  '7', '8', '9', '-', '4', '5', '6', '+', '1', '2', '3', '0', '.',
    0,    0,   0,   0,   0
};

static const char scancode_shift[128] __attribute__((aligned(32))) = {
    0,  27, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
    '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',
    0,   'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~',
    0,   '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0,
    '*',  0,  ' ', 0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,    0,  '7', '8', '9', '-', '4', '5', '6', '+', '1', '2', '3', '0', '.',
    0,    0,   0,   0,   0
};

static const struct input_ops *const input_targets[] __attribute__((aligned(32))) = {
    &shell_ops
};

#define INPUT_TARGETS_COUNT (sizeof(input_targets) / sizeof(input_targets[0]))

static uint8_t shift_pressed = 0;

static void __attribute__((regparm(3))) handle_extended_key(uint8_t scancode);
static void handle_enter(void);
static void handle_backspace(void);
static void __attribute__((regparm(3))) handle_char(uint8_t c);

void keyboard_init(void) {
    uint8_t mask = sharingan_inb(PIC_MASTER_DATA);
    mask &= (uint8_t)~(1 << IRQ_KEYBOARD);
    geass_outb(PIC_MASTER_DATA, mask);

    geass_outb(VGA_CTRL_PORT, VGA_CURSOR_START);
    geass_outb(VGA_DATA_PORT, 0x0E);

    geass_outb(VGA_CTRL_PORT, VGA_CURSOR_END);
    geass_outb(VGA_DATA_PORT, 0x0F);

    update_cursor((uint16_t)cursor_pos);
}

void __attribute__((hot)) keyboard_handler(void) {
    static uint8_t is_e0 = 0;
    uint8_t scancode = sharingan_inb(PS2_DATA_PORT);

    if (scancode == KBD_EXTENDED_PREFIX) {
        is_e0 = 1;
        return;
    }

    if (is_e0) {
        is_e0 = 0;
        if (scancode & KBD_RELEASE_MASK) {
            return;
        }
        for (uint32_t i = 0; i < INPUT_TARGETS_COUNT; ++i) {
            if (input_targets[i]->on_extended != 0) {
                if (!input_targets[i]->on_extended(scancode)) {
                    return;
                }
            }
        }
        handle_extended_key(scancode);
        return;
    }

    if (scancode == SCANCODE_LSHIFT || scancode == SCANCODE_RSHIFT) {
        shift_pressed = 1;
        return;
    }

    if (scancode == (SCANCODE_LSHIFT | KBD_RELEASE_MASK) ||
        scancode == (SCANCODE_RSHIFT | KBD_RELEASE_MASK)) {
        shift_pressed = 0;
        return;
    }

    if (scancode & KBD_RELEASE_MASK) {
        return;
    }

    const char *table = shift_pressed ? scancode_shift : scancode_normal;
    char c = table[scancode];

    if (c == '\n') {
        handle_enter();
        for (uint32_t i = 0; i < INPUT_TARGETS_COUNT; ++i) {
            if (input_targets[i]->on_enter != 0) {
                input_targets[i]->on_enter();
            }
        }
        return;
    }

    if (c == '\b') {
        uint8_t allow_erase = 1;
        for (uint32_t i = 0; i < INPUT_TARGETS_COUNT; ++i) {
            if (input_targets[i]->on_backspace != 0) {
                if (!input_targets[i]->on_backspace()) {
                    allow_erase = 0;
                }
            }
        }
        if (allow_erase) {
            handle_backspace();
        }
        return;
    }

    if (c == 0) {
        return;
    }

    handle_char((uint8_t)c);
    for (uint32_t i = 0; i < INPUT_TARGETS_COUNT; ++i) {
        if (input_targets[i]->on_char != 0) {
            input_targets[i]->on_char((uint8_t)c);
        }
    }
}

static void __attribute__((regparm(3))) handle_extended_key(uint8_t scancode) {
    if (scancode == KEY_UP && cursor_pos >= SAFE_POSITION + SCREEN_COLS) {
        cursor_pos -= SCREEN_COLS;
    } else if (scancode == KEY_DOWN && cursor_pos < SCREEN_SIZE - SCREEN_COLS) {
        cursor_pos += SCREEN_COLS;
    } else if (scancode == KEY_LEFT && cursor_pos > SAFE_POSITION) {
        --cursor_pos;
    } else if (scancode == KEY_RIGHT && cursor_pos < SCREEN_SIZE - 1) {
        ++cursor_pos;
    }

    if (cursor_pos >= SAFE_POSITION && cursor_pos < SCREEN_SIZE) {
        update_cursor((uint16_t)cursor_pos);
    }
}

static void handle_enter(void) {
    cursor_pos = ((cursor_pos / SCREEN_COLS) + 1) * SCREEN_COLS;
    if (cursor_pos >= SCREEN_SIZE) {
        vga_scroll();
    }
    update_cursor((uint16_t)cursor_pos);
}

static void handle_backspace(void) {
    if (cursor_pos > SAFE_POSITION) {
        --cursor_pos;
        *((volatile uint16_t *)VGA_MEMORY + cursor_pos) = ((uint16_t)COLOR_WHITE << 8) | VGA_SPACE;
        update_cursor((uint16_t)cursor_pos);
    }
}

static void __attribute__((regparm(3))) handle_char(uint8_t c) {
    if (cursor_pos >= SCREEN_SIZE) {
        vga_scroll();
    }

    if (cursor_pos < SCREEN_SIZE) {
        *((volatile uint16_t *)VGA_MEMORY + cursor_pos) = ((uint16_t)COLOR_WHITE << 8) | c;
        ++cursor_pos;
        update_cursor((uint16_t)cursor_pos);
    }
}