[bits 32]

global rasengan_atoi

section .text

rasengan_atoi:
    push ebp
    push edi
    push esi
    push ebx

    mov esi, [esp + 0x14]

    xor eax, eax
	mov ebx, 0x0A

.loop_atoi:
	movzx ecx, byte [esi]

	cmp ecx, 0x30
	jl .done

	cmp ecx, 0x39
	jg .done

	test ecx, ecx
	jz .done

	sub ecx, 0x30
	imul eax, ebx
	add eax, ecx

	inc esi
	jmp .loop_atoi

.done:
	pop ebx
	pop esi
	pop edi
	pop ebp
	ret