#ifndef PIT_H
#define PIT_H

#include <stdint.h>

extern volatile uint32_t ticks;
void init_pit(void);
void pit_handler(void);

#endif