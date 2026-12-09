#include "pit.h"
#include "io.h"

volatile uint32_t ticks = 0;

void pit_handler(void){
    ++ticks;
}

void init_pit(void){
    const uint32_t base_freq = 1193182;
    const uint16_t divisor = base_freq / 100;

    geass_outb(0x43, 0x36);
    geass_outb(0x40, (divisor & 0xFF));
    geass_outb(0x40, ((divisor >> 8) & 0xFF));

    uint8_t mask = sharingan_inb(0x21);
    mask = mask & ~(1 << 0);
    geass_outb(0x21, mask);
}