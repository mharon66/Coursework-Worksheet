%include "asm_io.inc"

section .data
    num1 dd 10
    num2 dd 20

section .text
    global asm_main

asm_main:
    mov eax, [num1]
    add eax, [num2]
    call print_int
    call print_nl

    mov eax, 0
    ret
