#include "pit.h"
#include "io.h"
#include "pic.h"

#define PIT_CHANNEL0_DATA       0x40
#define PIT_COMMAND_PORT        0x43
#define PIT_CMD_SQUARE_WAVE     0x36
#define PIT_BASE_FREQ           1193182
#define PIT_BYTE_MASK           0xFF

volatile uint32_t ticks = 0;

void __attribute__((hot)) pit_handler(void) {
    ++ticks;
}

void init_pit(void) {
    const uint16_t divisor = PIT_BASE_FREQ / PIT_TARGET_FREQ;

    geass_outb(PIT_COMMAND_PORT, PIT_CMD_SQUARE_WAVE);
    geass_outb(PIT_CHANNEL0_DATA, (uint8_t)(divisor & PIT_BYTE_MASK));
    geass_outb(PIT_CHANNEL0_DATA, (uint8_t)((divisor >> 8) & PIT_BYTE_MASK));

    uint8_t mask = sharingan_inb(PIC_MASTER_DATA);
    mask &= (uint8_t)~(1 << IRQ_TIMER);
    geass_outb(PIC_MASTER_DATA, mask);
}