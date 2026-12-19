#ifndef IDT_H
#define IDT_H

#include <stdint.h>

#define KERNEL_CS				0x08
#define IDT_FLAG_INT_GATE		0x8E

struct idt_entry{
	uint16_t base_low;
	uint16_t selector;
	uint8_t zero;
	uint8_t flags;
	uint16_t base_high;
} __attribute__((packed));

struct idt_ptr{
	uint16_t limit;
	uint32_t base;
} __attribute__((packed));

extern void idt_load(uint32_t idt_ptr_address);

void idt_init(void);
void idt_set_gate(uint8_t num, uint32_t base, uint16_t sel, uint8_t flags);

#endif