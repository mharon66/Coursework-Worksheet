section .text

extern interrupt_handler

global interrupt_handler_33

; Generic keyboard interrupt handler
interrupt_handler_33:
    pusha

    ; Call the C interrupt handler
    call interrupt_handler

    ; Restore the CPU registers
    popa

    ; Return from interrupt
    iretd

section .note.GNU-stack noalloc noexec nowrite progbits
