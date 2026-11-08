%include "asm_io.inc"

section .data
    numbers times 100 dd 0

section .text
global asm_main

asm_main:
    ; Fill the array with numbers from 1 to 100
    mov edi, numbers
    mov eax, 1
    mov ecx, 100

fill_array:
    mov [edi], eax
    add edi, 4
    inc eax
    loop fill_array

    ; Add all 100 numbers together
    mov esi, numbers
    mov eax, 0
    mov ecx, 100

sum_array:
    add eax, [esi]
    add esi, 4
    loop sum_array

    ; Print the total
    call print_int
    call print_nl

    mov eax, 0
    ret