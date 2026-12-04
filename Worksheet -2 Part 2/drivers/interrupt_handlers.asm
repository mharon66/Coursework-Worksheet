section .text
    global load_idt

; Load the Interrupt Descriptor Table
; [esp + 4] contains the address of the IDT pointer

load_idt:
    mov eax, [esp + 4]
    lidt [eax]
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
