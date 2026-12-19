[bits 32]

global bankai_itoa

section .text

bankai_itoa:
	push ebp
	push ebx
	push esi
	push edi

	mov eax, [esp + 0x14]
	mov edi, [esp + 0x18]

	test eax, eax
	jz .is_zero

	xor ecx, ecx
	mov ebx, 0x0A

.start_extract:
	xor edx, edx
	div ebx

	add dl, 0x30
	push edx
	inc ecx

	test eax, eax
	jnz .start_extract

.write_loop:
	pop edx
	mov [edi], dl
	inc edi

	dec ecx
	jnz .write_loop

.done:
	mov byte[edi], 0x00

	pop edi
	pop esi
	pop ebx
	pop ebp
	ret

.is_zero:
	mov byte[edi], 0x30
	inc edi
	jmp .done

