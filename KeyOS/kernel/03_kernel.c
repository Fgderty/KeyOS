#include <stdint.h>
#include "idt.h"
#include "../drivers/keyboard.h"
#include "../drivers/pit.h"
#include "../drivers/vga.h"
#include "../drivers/mouse.h"
#include "../lib/libkey.h"

#define VGA_MEMORY      0xB8000
#define SCREEN_COLS     80
#define SCREEN_ROWS     25
#define SCREEN_SIZE     (SCREEN_ROWS * SCREEN_COLS)

#define COLOR_BLACK 		0x00
#define COLOR_DARK_RED 		0x04
#define COLOR_LIGHT_GRAY 	0x07
#define COLOR_LIGHT_CYAN 	0x0B
#define COLOR_LIGHT_RED 	0x0C
#define COLOR_WHITE 		0x0F
#define VGA_COLOR(bg, fg) 	(((bg) << 4) | (fg))

extern void idt_init(void);
extern void bankai_itoa(uint32_t val, char *buf);
extern uint32_t rasengan_atoi(const char* str);

void kernel_main(void) {
    idt_init();
    keyboard_init();
    init_pit();
    init_mouse();

    uint8_t default_attr = VGA_COLOR(COLOR_BLACK, COLOR_LIGHT_GRAY);
    uint8_t crimson_attr = VGA_COLOR(COLOR_BLACK, COLOR_LIGHT_RED);
    uint8_t cyan_attr =    VGA_COLOR(COLOR_BLACK, COLOR_LIGHT_CYAN);
    uint8_t pink_attr =    VGA_COLOR(COLOR_BLACK, COLOR_DARK_RED);

    vga_clear(default_attr);

    vga_print_at("[ KeyOS ]", 2, 2, crimson_attr);
    vga_print_at("32-bit Protected Mode Kernel Initialized", 2, 12, default_attr);

    vga_print_at("[ IDT ]", 3, 2, cyan_attr);
    vga_print_at("256 Interrupt Vectors & Exception Handlers Active", 3, 12, pink_attr);

    vga_print_at("[ STATUS ]", 4, 2, crimson_attr);
    vga_print_at("System Ready. Zero-Dependency Architecture", 4, 13, default_attr);

	//asm volatile ("int $0x03");

    static uint32_t last_tick = 0;

    asm volatile ("sti");

    char* test = "1337";
    uint32_t num = rasengan_atoi(test);
    char buf[12];
    bankai_itoa(num, buf);
    vga_print_at(buf, 0, 70, cyan_attr);

    char tick_str[12];
    while (1) { 
        if(ticks != last_tick){
            uint32_t col_start;
            uint32_t len;

            if(ticks < 10) len = 1;
            else if(ticks < 100) len = 2;
            else if(ticks < 1000) len = 3;
            else if(ticks < 10000) len = 4;
            else if(ticks < 100000) len = 5;
            else if(ticks < 1000000) len = 6;
            else if(ticks < 10000000) len = 7;
            else if(ticks < 100000000) len = 8;
            else if(ticks < 1000000000) len = 9;
            else len = 10;

            col_start = 80 - 7 - len;

            bankai_itoa(ticks, tick_str);
            vga_print_at("TICKS: ", 1, col_start, cyan_attr);
            vga_print_at(tick_str, 1, col_start + 7, cyan_attr);
            last_tick = ticks;
        }

        asm volatile ("hlt");
    }
}
