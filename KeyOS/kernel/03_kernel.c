#include <stdint.h>
#include "01_idt.h"
#include "../drivers/keyboard.h"
#include "../drivers/pit.h"
#include "../drivers/vga.h"
#include "../drivers/mouse.h"
#include "../lib/libkey.h"

extern void idt_init(void);
extern void bankai_itoa(uint32_t val, char *buf);
extern uint32_t rasengan_atoi(const char* str);

void kernel_main(void) {
    vga_clear(default_attr);

    vga_print_at("[ KeyOS ]", 2, 2, crimson_attr);
    vga_print_at("32-bit Protected Mode Kernel Initialized", 2, 12, default_attr);

    vga_print_at("[ IDT ]", 3, 2, cyan_attr);
    vga_print_at("256 Interrupt Vectors & Exception Handlers Active", 3, 12, pink_attr);

    vga_print_at("[ STATUS ]", 4, 2, crimson_attr);
    vga_print_at("System Ready. Zero-Dependency Architecture", 4, 13, default_attr);

    idt_init();
    keyboard_init();
    init_pit();
    init_mouse();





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
