#include <stdint.h>
#include "02_interrupts.h"
#include "../drivers/keyboard.h"
#include "../drivers/io.h"
#include "../drivers/pit.h"
#include "../drivers/mouse.h"
#include "../drivers/vga.h"

static void (*const isr_int_no[16])() = {
	[0] = pit_handler, [1] = keyboard_handler, [12] = mouse_handler
};


static const char * const exceptions_msg[EXCEPTIONS_COUNT] = {
	" - Devide Error", " - Debug Exception", " - NMI Interrupts", " - Breakpoint", " - Overflow", " - Bound Range Exceeded", " - Invalid Opcode", " - Device Not Available",
	" - Double Fault", " - Coprocessor Segment Overrrun", " - Invalid TSS", " - Segment Not Present", " - Stack-Segment Fault", " - General Protection", " - Page Fault",
	" - Reserved", " - x87 FPU Floating-Point Error", " - Alignment Check", " - Machine Check", " - SIMD Floating-Point Exception", " - Virtualization Exception", " - Control Protection Exception",
	" - Reserved", " - Reserved", " - Reserved", " - Reserved", " - Reserved", " - Reserved", " - Reserved", " - Reserved", " - Reserved", " - Reserved",
};

void isr_handler(struct registers *regs){
	uint32_t int_no = regs -> int_no;

	if(int_no >= IRQ_BASE && int_no <= IRQ_END){
		uint32_t irq = int_no - IRQ_BASE;
		if(isr_int_no[irq] != 0) isr_int_no[irq]();
		
		if(int_no >= 40){
			geass_outb(0xA0, 0x20);
		}

		geass_outb(0x20, 0x20);
		return;
	}

	if(int_no < 32) isr_handle_exception(int_no);
}

void isr_handle_exception(uint32_t int_no){
	vga_print_at("INT: ", 0, 0, 0x4F);

		for (int i = 0; i < 2; ++i){
			uint8_t digit = (int_no >> (4 * (1 - i))) & 0x0F;

			char c;
			if(digit < 10) c = '0' + digit;
			else c = 'A' + (digit - 10);
			
			char str[2];
			str[0] = c;
			str[1] = '\0';

			vga_print_at(str, 0, 5 + i, 0x4F);
		}
	vga_print_at(exceptions_msg[int_no], 0, 7, 0x4F);

    while(1){ asm volatile ("cli; hlt"); }
}