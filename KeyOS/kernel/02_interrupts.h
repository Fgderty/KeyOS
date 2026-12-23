#ifndef INTERRUPTS_H
#define INTERRUPTS_H

#include <stdint.h>

#define IRQ_BASE            32
#define IRQ_MIDDLE          40
#define IRQ_END             47

struct registers {
    uint32_t ds;
    uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax;
    uint32_t int_no, err_code;
    uint32_t eip, cs, eflags, useresp, ss;
};

extern volatile uint8_t panic_mode;

void isr_handler(struct registers *regs);

#endif