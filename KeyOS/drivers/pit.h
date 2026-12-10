#ifndef PIT_H
#define PIT_H

#include <stdint.h>

#define PIT_CHANNEL0_DATA       0x40
#define PIT_COMMAND_PORT        0x43

#define PIT_CMD_SQUARE_WAVE     0x36
#define PIT_BASE_FREQ           1193182
#define PIT_TARGET_FREQ         100

#define PIT_BYTE_MASK           0xFF

extern volatile uint32_t ticks;
void init_pit(void);
void pit_handler(void);

#endif