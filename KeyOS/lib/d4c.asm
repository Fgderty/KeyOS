[bits 32]

global strcmp_d4c

section .text

strcmp_d4c:
    mov edx, [esp + 0x04]
    mov ecx, [esp + 0x08]

.loop:
    xor eax, eax

    mov al, byte [edx]
    cmp byte [ecx], al
    jne .not_equal

    test al, al
    je .return

    inc ecx
    inc edx

    jmp .loop

.return:
    ret

.not_equal:
    mov al, 0x01
    jmp .return