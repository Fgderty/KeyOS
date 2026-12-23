#include <stdint.h>
#include "01_idt.h"
#include "../drivers/input/keyboard.h"
#include "../arch/x86/pit.h"
#include "../drivers/video/vga.h"
#include "../drivers/input/mouse.h"
#include "../lib/lib.h"

void __attribute__((noreturn)) kernel_main(void) {
    vga_clear(VGA_ATTR_TEXT);

    vga_print_at("[ KeyOS ]", 2, 2, VGA_ATTR_PRIMARY);
    vga_print_at("32-bit Protected Mode Kernel Initialized", 2, 12, VGA_ATTR_TEXT);

    vga_print_at("[ IDT ]", 3, 2, VGA_ATTR_SECONDARY);
    vga_print_at("256 Interrupt Vectors & Exception Handlers Active", 3, 12, VGA_ATTR_ACCENT);

    vga_print_at("[ STATUS ]", 4, 2, VGA_ATTR_PRIMARY);
    vga_print_at("System Ready. Zero-Dependency Architecture", 4, 13, VGA_ATTR_TEXT);

    idt_init();
    keyboard_init();
    init_pit();
    init_mouse();

    uint32_t last_tick = 0;
    char tick_str[12];

    __asm__ volatile ("sti");

    for (;;) {
        uint32_t current_tick = ticks;
        if (current_tick != last_tick) {
            uint32_t len;

            if (current_tick < 10) len = 1;
            else if (current_tick < 100) len = 2;
            else if (current_tick < 1000) len = 3;
            else if (current_tick < 10000) len = 4;
            else if (current_tick < 100000) len = 5;
            else if (current_tick < 1000000) len = 6;
            else if (current_tick < 10000000) len = 7;
            else if (current_tick < 100000000) len = 8;
            else if (current_tick < 1000000000) len = 9;
            else len = 10;

            uint32_t col_start = SCREEN_COLS - 7 - len;

            bankai_itoa(current_tick, tick_str);
            vga_print_at("TICKS: ", 1, (uint8_t)col_start, VGA_ATTR_SECONDARY);
            vga_print_at(tick_str, 1, (uint8_t)(col_start + 7), VGA_ATTR_SECONDARY);
            last_tick = current_tick;
        }

        __asm__ volatile ("hlt");
    }
}