#include "pit.h"
#include "io.h"
#include "pic.h"

volatile uint32_t ticks = 0;

void pit_handler(void){
    ++ticks;
}

void init_pit(void){
    const uint16_t divisor = PIT_BASE_FREQ / PIT_TARGET_FREQ;

    geass_outb(PIT_COMMAND_PORT, PIT_CMD_SQUARE_WAVE);
    geass_outb(PIT_CHANNEL0_DATA, (divisor & PIT_BYTE_MASK));
    geass_outb(PIT_CHANNEL0_DATA, ((divisor >> 8) & PIT_BYTE_MASK));

    uint8_t mask = sharingan_inb(PIC_MASTER_DATA);
    mask = mask & ~(1 << 0);
    geass_outb(PIC_MASTER_DATA, mask);
}