#include "01_idt.h"
#include "02_interrupts.h"
#include "../arch/x86/pic.h"
#include <stdint.h>

#define IDT_ENTRIES        256
#define KERNEL_CS          0x08
#define IDT_FLAG_INT_GATE  0x8E

struct idt_entry {
    uint16_t base_low;
    uint16_t selector;
    uint8_t  zero;
    uint8_t  flags;
    uint16_t base_high;
} __attribute__((packed));

struct idt_ptr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

static struct idt_entry idt[IDT_ENTRIES] __attribute__((aligned(32))) = {0};
static struct idt_ptr idt_descriptor __attribute__((aligned(4)));

extern void idt_load(uint32_t idt_ptr_address);

extern void isr0(void);
extern void isr1(void);
extern void isr2(void);
extern void isr3(void);
extern void isr4(void);
extern void isr5(void);
extern void isr6(void);
extern void isr7(void);
extern void isr8(void);
extern void isr9(void);
extern void isr10(void);
extern void isr11(void);
extern void isr12(void);
extern void isr13(void);
extern void isr14(void);
extern void isr15(void);
extern void isr16(void);
extern void isr17(void);
extern void isr18(void);
extern void isr19(void);
extern void isr20(void);
extern void isr21(void);
extern void isr22(void);
extern void isr23(void);
extern void isr24(void);
extern void isr25(void);
extern void isr26(void);
extern void isr27(void);
extern void isr28(void);
extern void isr29(void);
extern void isr30(void);
extern void isr31(void);

extern void isr32(void);
extern void isr33(void);
extern void isr34(void);
extern void isr35(void);
extern void isr36(void);
extern void isr37(void);
extern void isr38(void);
extern void isr39(void);

extern void isr40(void);
extern void isr41(void);
extern void isr42(void);
extern void isr43(void);
extern void isr44(void);
extern void isr45(void);
extern void isr46(void);
extern void isr47(void);

static void (*const isr_stubs[32])(void) __attribute__((aligned(32))) = {
    isr0,  isr1,  isr2,  isr3,  isr4,  isr5,  isr6,  isr7,
    isr8,  isr9,  isr10, isr11, isr12, isr13, isr14, isr15,
    isr16, isr17, isr18, isr19, isr20, isr21, isr22, isr23,
    isr24, isr25, isr26, isr27, isr28, isr29, isr30, isr31
};

static void (*const isr_master[8])(void) __attribute__((aligned(32))) = {
    isr32, isr33, isr34, isr35, isr36, isr37, isr38, isr39
};

static void (*const isr_slave[8])(void) __attribute__((aligned(32))) = {
    isr40, isr41, isr42, isr43, isr44, isr45, isr46, isr47
};

static void __attribute__((regparm(3)))
idt_set_gate(uint8_t num, uint32_t base, uint16_t sel, uint8_t flags) {
    idt[num].base_low  = base & 0xFFFF;
    idt[num].base_high = (base >> 16) & 0xFFFF;
    idt[num].selector  = sel;
    idt[num].flags     = flags;
    idt[num].zero      = 0;
}

void idt_init(void) {
    pic_remap();

    idt_descriptor.limit = sizeof(idt) - 1;
    idt_descriptor.base  = (uint32_t)(uintptr_t)&idt;

    for (uint32_t i = 0; i < IRQ_BASE; ++i) {
        idt_set_gate((uint8_t)i, (uint32_t)(uintptr_t)isr_stubs[i], KERNEL_CS, IDT_FLAG_INT_GATE);
    }

    for (uint32_t i = IRQ_BASE; i < IRQ_MIDDLE; ++i) {
        idt_set_gate((uint8_t)i, (uint32_t)(uintptr_t)isr_master[i - IRQ_BASE], KERNEL_CS, IDT_FLAG_INT_GATE);
    }

    for (uint32_t i = IRQ_MIDDLE; i <= IRQ_END; ++i) {
        idt_set_gate((uint8_t)i, (uint32_t)(uintptr_t)isr_slave[i - IRQ_MIDDLE], KERNEL_CS, IDT_FLAG_INT_GATE);
    }

    idt_load((uint32_t)(uintptr_t)&idt_descriptor);
}