[bits 32]

;======================================================
; CONSTANTS (Preprocessor Directive)
;======================================================
%define DATA_SEG                0x10
%define STACK_TOP               0x90000

;======================================================
; EXPORTS & IMPORTS
;======================================================
global kernel_entry
global idt_load

extern kernel_main
extern isr_handler

section .entry

;======================================================
; KERNEL ENTRY POINT (32-bit)
;======================================================
kernel_entry:
        mov ax, DATA_SEG
        mov ds, ax
        mov es, ax
        mov fs, ax
        mov gs, ax
        mov ss, ax

        mov esp, STACK_TOP
        xor ebp, ebp

        call kernel_main

        cli
.done_pm:
        hlt
        jmp .done_pm

section .text

;======================================================
; IDT LOAD
;======================================================
align 16
idt_load:
        mov eax, [esp + 4]
        lidt [eax]
        ret

;======================================================
; ISR COMMON STUB
;======================================================
align 16
isr_common_stub:
        pusha

        xor eax, eax
        mov ax, ds
        push eax

        mov ax, DATA_SEG
        mov ds, ax
        mov es, ax
        mov fs, ax
        mov gs, ax

        cld
        push esp
        call isr_handler

        add esp, 4

        pop eax
        mov ds, ax
        mov es, ax
        mov fs, ax
        mov gs, ax

        popa

        add esp, 8
        iret

;======================================================
; MACROS
;======================================================
%macro ISR_NOERRCODE 1
global isr%1
isr%1:
        push dword 0
        push dword %1
        jmp isr_common_stub
%endmacro

%macro ISR_ERRCODE 1
global isr%1
isr%1:
        push dword %1
        jmp isr_common_stub
%endmacro

;======================================================
; GENERATION 32 VECTORS INTERRUPTIONS + 16 IRQ
;======================================================
ISR_NOERRCODE 0
ISR_NOERRCODE 1
ISR_NOERRCODE 2
ISR_NOERRCODE 3
ISR_NOERRCODE 4
ISR_NOERRCODE 5
ISR_NOERRCODE 6
ISR_NOERRCODE 7
ISR_ERRCODE   8
ISR_NOERRCODE 9
ISR_ERRCODE   10
ISR_ERRCODE   11
ISR_ERRCODE   12
ISR_ERRCODE   13
ISR_ERRCODE   14
ISR_NOERRCODE 15
ISR_NOERRCODE 16
ISR_ERRCODE   17
ISR_NOERRCODE 18
ISR_NOERRCODE 19
ISR_NOERRCODE 20
ISR_ERRCODE   21
ISR_NOERRCODE 22
ISR_NOERRCODE 23
ISR_NOERRCODE 24
ISR_NOERRCODE 25
ISR_NOERRCODE 26
ISR_NOERRCODE 27
ISR_NOERRCODE 28
ISR_ERRCODE   29
ISR_ERRCODE   30
ISR_NOERRCODE 31

ISR_NOERRCODE 32
ISR_NOERRCODE 33
ISR_NOERRCODE 34
ISR_NOERRCODE 35
ISR_NOERRCODE 36
ISR_NOERRCODE 37
ISR_NOERRCODE 38
ISR_NOERRCODE 39

ISR_NOERRCODE 40
ISR_NOERRCODE 41
ISR_NOERRCODE 42
ISR_NOERRCODE 43
ISR_NOERRCODE 44
ISR_NOERRCODE 45
ISR_NOERRCODE 46
ISR_NOERRCODE 47