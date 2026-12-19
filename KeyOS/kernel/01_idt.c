#include "01_idt.h"
#include "02_interrupts.h"
#include "../arch/x86/pic.h"
#include <stdint.h>

struct idt_entry idt[IDT_ENTRIES] = {0};
struct idt_ptr idt_descriptor;

extern void idt_load(uint32_t idt_ptr_address);

extern void isr0();
extern void isr1();
extern void isr2();
extern void isr3();
extern void isr4();
extern void isr5();
extern void isr6();
extern void isr7();
extern void isr8();
extern void isr9();
extern void isr10();
extern void isr11();
extern void isr12();
extern void isr13();
extern void isr14();
extern void isr15();
extern void isr16();
extern void isr17();
extern void isr18();
extern void isr19();
extern void isr20();
extern void isr21();
extern void isr22();
extern void isr23();
extern void isr24();
extern void isr25();
extern void isr26();
extern void isr27();
extern void isr28();
extern void isr29();
extern void isr30();
extern void isr31();

extern void isr32();
extern void isr33();
extern void isr34();
extern void isr35();
extern void isr36();
extern void isr37();
extern void isr38();
extern void isr39();

extern void isr40();
extern void isr41();
extern void isr42();
extern void isr43();
extern void isr44();
extern void isr45();
extern void isr46();
extern void isr47();

static void(* const isr_stubs[32])() = {isr0,   isr1,   isr2,   isr3,   isr4,   isr5,   isr6,   isr7 ,
                          isr8,   isr9,  isr10, isr11, isr12, isr13, isr14, isr15,
                         isr16, isr17, isr18, isr19, isr20, isr21, isr22, isr23,
                         isr24, isr25, isr26, isr27, isr28, isr29, isr30, isr31 
};


static void(* const isr_master[8])() = {isr32, isr33, isr34, isr35, isr36, isr37, isr38, isr39};

static void(* const isr_slave[8])() =  {isr40, isr41, isr42, isr43, isr44, isr45, isr46, isr47};

void idt_set_gate(uint8_t num, uint32_t base, uint16_t sel, uint8_t flags){
    idt[num].base_low = base & 0xFFFF;
    idt[num].base_high = (base >> 16) & 0xFFFF;
    idt[num].selector = sel;
    idt[num].flags = flags;
    idt[num].zero = 0;
}

void idt_init(void){
    pic_remap();
    
    idt_descriptor.limit = (sizeof(struct idt_entry) * 256) - 1;
	idt_descriptor.base = (uint32_t)(uintptr_t)&idt;

    for(int i = 0; i < IRQ_BASE; ++i){
        idt_set_gate(i, (uint32_t)(uintptr_t)isr_stubs[i], KERNEL_CS, IDT_FLAG_INT_GATE);  
    }

    for(int i = IRQ_BASE; i < IRQ_MIDDLE; ++i){
        idt_set_gate(i, (uint32_t)(uintptr_t)isr_master[i - IRQ_BASE], KERNEL_CS, IDT_FLAG_INT_GATE);  
    }

    for(int i = IRQ_MIDDLE; i < IRQ_END + 1; ++i){
        idt_set_gate(i, (uint32_t)(uintptr_t)isr_slave[i - IRQ_MIDDLE], KERNEL_CS, IDT_FLAG_INT_GATE);  
    }

    idt_load((uint32_t)(uintptr_t)&idt_descriptor);
}


