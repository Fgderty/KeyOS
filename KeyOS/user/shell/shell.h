#ifndef SHELL_H
#define SHELL_H

#include <stdint.h>

extern uint32_t shell_active;

void init_shell(void);
void shell_disp(uint8_t c);

#endif