#ifndef SHELL_H
#define SHELL_H

#include <stdint.h>

extern const struct input_ops shell_ops;

extern volatile uint8_t panic_mode;

void init_shell(void);
void shell_on_char(uint8_t c);
void shell_on_enter(void);
uint8_t shell_on_backspace(void);
uint8_t shell_on_extended(uint8_t);


#endif