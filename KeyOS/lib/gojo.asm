[bits 32]

global gojo_memset

section .text

gojo_memset:
    push edi
    push esi

	mov edi, [esp + 12]
	cld
	mov al, byte [esp + 16]
	mov ecx, [esp + 20]
	rep stosb

    pop esi
    pop edi
	ret