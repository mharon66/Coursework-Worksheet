%include "asm_io.inc"
extern scanf

section .data
    prompt      db "Enter a repetition count: ", 0
    welcome     db "Welcome, ", 0
    error_msg   db "Error: count must be greater than 50 and less than 100.", 0

    name_prompt db "Enter your name: ", 0
    name_buffer times 32 db 0
    name_format db "%31s", 0
section .text
global asm_main

asm_main:
    ; Ask the user for a repetition count
    mov eax, prompt
    call print_string
    call read_int

    ; Check whether the count is greater than 50
    cmp eax, 50
    jle invalid_count

    ; Check whether the count is less than 100
    cmp eax, 100
    jge invalid_count

       ; Store the valid count in EBX
    mov ebx, eax

    ; Ask for the user's name
    mov eax, name_prompt
    call print_string

    ; Read a single-word name into name_buffer
    push name_buffer
    push name_format
    call scanf
    add esp, 8

welcome_loop:
    mov eax, welcome
    call print_string

    mov eax, name_buffer
    call print_string
    call print_nl

    dec ebx
    jnz welcome_loop

    mov eax, 0
    ret

invalid_count:
    mov eax, error_msg
    call print_string
    call print_nl

    mov eax, 1
    ret