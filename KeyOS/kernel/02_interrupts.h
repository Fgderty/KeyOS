#ifndef INTERRUPTS_H
#define INTERRUPTS_H

#include <stdint.h>

#define IDT_ENTRIES         256
#define EXCEPTIONS_COUNT    32
#define IRQ_BASE            32
#define IRQ_MIDDLE          40
#define IRQ_END             47
#define EOI					0x20			

#define IRQ0_PIT            32
#define IRQ1_KEYBOARD       33
#define IRQ12_MOUSE         44

struct registers{
	uint32_t ds;
	uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax;
	uint32_t int_no, err_code;
	uint32_t eip, cs, eflags, useresp, ss;
};

void isr_handler(struct registers *regs);
void isr_handle_exception(uint32_t int_no);

#endif