#ifndef SHELL_H
#define SHELL_H

#include <stdint.h>

extern const struct input_ops shell_ops;
extern volatile uint32_t shell_active;

void init_shell(void);

#endif