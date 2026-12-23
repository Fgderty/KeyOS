#include <stdint.h>
#include "02_interrupts.h"
#include "../drivers/input/keyboard.h"
#include "../arch/x86/io.h"
#include "../arch/x86/pic.h"
#include "../arch/x86/pit.h"
#include "../drivers/input/mouse.h"
#include "../drivers/video/vga.h"
#include "../user/shell/shell.h"

#define EXCEPTIONS_COUNT    32
#define IRQ_COUNT           16

#define IRQ0_PIT            0
#define IRQ1_KEYBOARD       1
#define IRQ12_MOUSE         12

volatile uint8_t panic_mode = 0;

static void (*const isr_int_no[IRQ_COUNT])(void) __attribute__((aligned(32))) = {
    [IRQ0_PIT]      = pit_handler,
    [IRQ1_KEYBOARD] = keyboard_handler,
    [IRQ12_MOUSE]   = mouse_handler
};

static const char *const exceptions_msg[EXCEPTIONS_COUNT] __attribute__((aligned(32))) = {
    " - Divide Error",
    " - Debug Exception",
    " - NMI Interrupts",
    " - Breakpoint",
    " - Overflow",
    " - Bound Range Exceeded",
    " - Invalid Opcode",
    " - Device Not Available",
    " - Double Fault",
    " - Coprocessor Segment Overrun",
    " - Invalid TSS",
    " - Segment Not Present",
    " - Stack-Segment Fault",
    " - General Protection",
    " - Page Fault",
    " - Reserved",
    " - x87 FPU Floating-Point Error",
    " - Alignment Check",
    " - Machine Check",
    " - SIMD Floating-Point Exception",
    " - Virtualization Exception",
    " - Control Protection Exception",
    " - Reserved",
    " - Reserved",
    " - Reserved",
    " - Reserved",
    " - Reserved",
    " - Reserved",
    " - Reserved",
    " - Reserved",
    " - Reserved",
    " - Reserved"
};

static void __attribute__((cold, noreturn, regparm(3)))
isr_handle_exception(uint32_t int_no) {
    static const char hex_digits[] = "0123456789ABCDEF";

    if (__builtin_expect(panic_mode != 0, 0)) {
        for (;;) {
            __asm__ volatile ("cli; hlt");
        }
    }
    panic_mode = 1;

    vga_print_at("INT: ", 0, 0, VGA_ATTR_PANIC);

    char hex_str[3];
    hex_str[0] = hex_digits[(int_no >> 4) & 0x0F];
    hex_str[1] = hex_digits[int_no & 0x0F];
    hex_str[2] = '\0';
    vga_print_at(hex_str, 0, 5, VGA_ATTR_PANIC);

    if (__builtin_expect(int_no < EXCEPTIONS_COUNT, 1)) {
        vga_print_at(exceptions_msg[int_no], 0, 7, VGA_ATTR_PANIC);
    }

    cursor_pos = SCREEN_COLS * (SCREEN_ROWS - 1);
    init_shell();
    shell_active = 1;
    __asm__ volatile ("sti");

    for (;;) {
        __asm__ volatile ("hlt");
    }
}

void __attribute__((hot))
isr_handler(struct registers *regs) {
    uint32_t int_no = regs->int_no;

    if (__builtin_expect(int_no < EXCEPTIONS_COUNT, 0)) {
        isr_handle_exception(int_no);
    }

    if (__builtin_expect(int_no >= IRQ_BASE && int_no <= IRQ_END, 1)) {
        uint32_t irq = int_no - IRQ_BASE;
        if (isr_int_no[irq] != 0) {
            isr_int_no[irq]();
        }

        if (int_no >= IRQ_MIDDLE) {
            geass_outb(PIC_SLAVE_COMMAND, PIC_EOI);
        }

        geass_outb(PIC_MASTER_COMMAND, PIC_EOI);
    }
}