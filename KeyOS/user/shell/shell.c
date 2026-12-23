#include "shell.h"
#include "../../kernel/02_interrupts.h"
#include "../../drivers/video/vga.h"
#include "../../drivers/input/keyboard.h"
#include "../../arch/x86/io.h"
#include "../../arch/x86/pic.h"
#include "../../lib/lib.h"
#include <stdint.h>

struct shell_command {
    const char *name;
    uint8_t name_len;
    void (*handler)(void);
};

static char buffer[256] __attribute__((aligned(32)));
static const char key_shell[9] = "KeyShell";

volatile uint32_t shell_active = 0;
static uint32_t count_in_shell = 0;

static void shell_on_char(uint8_t c);
static void shell_on_enter(void);
static uint8_t shell_on_backspace(void);
static uint8_t shell_on_extended(uint8_t scancode);

const struct input_ops shell_ops = {
    .on_char      = shell_on_char,
    .on_enter     = shell_on_enter,
    .on_backspace = shell_on_backspace,
    .on_extended  = shell_on_extended
};

static void cmd_exit(void);
static void cmd_clear(void);
static void cmd_panic(void);
static void cmd_reboot(void);

static const struct shell_command commands[] __attribute__((aligned(32))) = {
    { "exit",   4, cmd_exit   },
    { "clear",  5, cmd_clear  },
    { "panic",  5, cmd_panic  },
    { "reboot", 6, cmd_reboot }
};

#define COMMANDS_COUNT (sizeof(commands) / sizeof(commands[0]))

void init_shell(void) {
    if (!shell_active) {
        volatile uint8_t *vga = (volatile uint8_t *)(VGA_MEMORY + SAFE_POSITION * 2);
        gojo_memset((void *)vga, 0, (SCREEN_SIZE - SAFE_POSITION) * 2);
        cursor_pos = SAFE_POSITION;
    }

    uint8_t row = (uint8_t)(cursor_pos / SCREEN_COLS);
    vga_print_at("KeyShell> ", row, 0, VGA_ATTR_TEXT);

    cursor_pos = (uint32_t)row * SCREEN_COLS + 10;
    update_cursor((uint16_t)cursor_pos);
}

static void cmd_exit(void) {
    volatile uint8_t *vga = (volatile uint8_t *)(VGA_MEMORY + SAFE_POSITION * 2);
    gojo_memset((void *)vga, 0, (SCREEN_SIZE - SAFE_POSITION) * 2);
    cursor_pos = SAFE_POSITION;
    shell_active = 0;
    update_cursor((uint16_t)cursor_pos);
}

static void cmd_clear(void) {
    volatile uint8_t *vga = (volatile uint8_t *)(VGA_MEMORY + SAFE_POSITION * 2);
    gojo_memset((void *)vga, 0, (SCREEN_SIZE - SAFE_POSITION) * 2);
    cursor_pos = SAFE_POSITION;
    update_cursor((uint16_t)cursor_pos);
}

static void cmd_reboot(void) {
    geass_outb(KBD_CMD_PORT, KBD_CMD_RESET);
}

static void cmd_panic(void) {
    gojo_memset(buffer, 0, sizeof(buffer));
    count_in_shell = 0;

    sharingan_inb(KBD_CMD_PORT);
    geass_outb(PIC_MASTER_COMMAND, PIC_EOI);

    volatile uint32_t zero = 0;
    volatile uint32_t one = 1;
    one = one / zero;
    (void)one;
}

static void shell_execute(void) {
    if (panic_mode) {
        if (count_in_shell == 6 && !strcmp_d4c(buffer, "reboot")) {
            cmd_reboot();
        }
        return;
    }

    char first = buffer[0];
    for (uint32_t i = 0; i < COMMANDS_COUNT; ++i) {
        if (commands[i].name_len < count_in_shell) {
            continue;
        }
        if (commands[i].name_len > count_in_shell) {
            break;
        }
        if (commands[i].name[0] < first) {
            continue;
        }
        if (commands[i].name[0] > first) {
            break;
        }
        if (!strcmp_d4c(buffer, commands[i].name)) {
            commands[i].handler();
            return;
        }
    }
}

static void shell_on_char(uint8_t c) {
    if (!shell_active) {
        if (c == 'K') {
            count_in_shell = 0;
            gojo_memset(buffer, 0, sizeof(buffer));
            buffer[0] = 'K';
            count_in_shell = 1;
            return;
        }

        if (count_in_shell < 8) {
            buffer[count_in_shell] = (char)c;
            ++count_in_shell;
        }

        if (count_in_shell == 8) {
            buffer[8] = '\0';
            if (!strcmp_d4c(buffer, key_shell)) {
                init_shell();
                shell_active = 1;
                gojo_memset(buffer, 0, sizeof(buffer));
            }
            count_in_shell = 0;
        }
        return;
    }

    if (count_in_shell < sizeof(buffer) - 1) {
        buffer[count_in_shell] = (char)c;
        ++count_in_shell;
    }
}

static void shell_on_enter(void) {
    if (!shell_active) {
        return;
    }

    if (count_in_shell > 0) {
        buffer[count_in_shell] = '\0';
        shell_execute();
        gojo_memset(buffer, 0, sizeof(buffer));
        count_in_shell = 0;
    }

    if (shell_active) {
        init_shell();
    }
}

static uint8_t shell_on_backspace(void) {
    if (!shell_active) {
        return 1;
    }

    if (count_in_shell > 0) {
        --count_in_shell;
        buffer[count_in_shell] = '\0';
        return 1;
    }

    return 0;
}

static uint8_t shell_on_extended(uint8_t scancode) {
    (void)scancode;
    return !shell_active;
}