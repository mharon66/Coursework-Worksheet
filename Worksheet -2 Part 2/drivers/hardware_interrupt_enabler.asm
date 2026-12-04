section .text

global enable_interrupts
global disable_interrupts

enable_interrupts:
    sti
    ret

disable_interrupts:
    cli
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
