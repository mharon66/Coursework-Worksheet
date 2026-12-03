section .text
    global outb
    global inb

; Send one byte of data to an I/O port.
; [esp + 4] = port
; [esp + 8] = data

outb:
    mov al, [esp + 8]
    mov dx, [esp + 4]
    out dx, al
    ret

; Read one byte of data from an I/O port.
; [esp + 4] = port

inb:
    mov dx, [esp + 4]
    in al, dx
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
