%include "asm_io.inc"

section .data
    start_prompt db "Enter the first number: ", 0
    end_prompt   db "Enter the last number: ", 0
    error_msg    db "Error: the first number must be less than or equal to the last.", 0
    result_msg   db "The total is: ", 0

    start_num dd 0
    end_num   dd 0

section .text
global asm_main

asm_main:
    ; Read the first number
    mov eax, start_prompt
    call print_string
    call read_int
    mov [start_num], eax

    ; Read the last number
    mov eax, end_prompt
    call print_string
    call read_int
    mov [end_num], eax

    ; Check that the range is valid
    mov eax, [start_num]
    cmp eax, [end_num]
    jg invalid_range

    ; Add every number from start_num through end_num
    mov eax, [start_num]   ; current number
    mov ebx, [end_num]     ; final number
    mov esi, 0             ; running total

sum_loop:
    add esi, eax
    cmp eax, ebx
    je print_result
    inc eax
    jmp sum_loop

print_result:
    mov eax, result_msg
    call print_string
    mov eax, esi
    call print_int
    call print_nl

    mov eax, 0
    ret

invalid_range:
    mov eax, error_msg
    call print_string
    call print_nl
    mov eax, 1
    ret