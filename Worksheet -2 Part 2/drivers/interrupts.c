#include "interrupts.h"
#include "pic.h"
#include "io.h"
#include "keyboard.h"
#include "input.h"

idt_entry_t idt_entries[256];
idt_ptr_t idt_pointer;

void idt_set_gate(u8int number, u32int base, u16int selector, u8int flags)
{
    idt_entries[number].base_low = base & 0xFFFF;
    idt_entries[number].base_high = (base >> 16) & 0xFFFF;
    idt_entries[number].selector = selector;
    idt_entries[number].always0 = 0;
    idt_entries[number].flags = flags;
}

void idt_install(void)
{
    u32int i;

    idt_pointer.limit = sizeof(idt_entry_t) * 256 - 1;
    idt_pointer.base = (u32int)&idt_entries;

    for (i = 0; i < 256; i++)
    {
        idt_set_gate(i, 0, 0, 0);
    }

    idt_set_gate(33, (u32int)interrupt_handler_33, 0x08, 0x8E);

    load_idt((u32int)&idt_pointer);

    pic_remap();

    /* Mask all IRQs except keyboard IRQ1 */
    outb(PIC1_DATA, 0xFD);
    outb(PIC2_DATA, 0xFF);
}

void interrupt_handler(void)
{
    u8int status;
    u8int scan_code;
    char character;

    status = inb(0x64);

    if (status & 0x01)
    {
        scan_code = keyboard_read_scan_code();
        character = keyboard_scan_code_to_ascii(scan_code);

        if (character != 0)
        {
            input_buffer_put(character);
        }
    }

    pic_acknowledge(33);
}
