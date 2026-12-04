#ifndef INTERRUPTS_H
#define INTERRUPTS_H

#include "types.h"

/* IDT entry */
typedef struct
{
    u16int base_low;
    u16int selector;
    u8int always0;
    u8int flags;
    u16int base_high;
} __attribute__((packed)) idt_entry_t;

/* IDT pointer */
typedef struct
{
    u16int limit;
    u32int base;
} __attribute__((packed)) idt_ptr_t;

/* CPU register state */
typedef struct
{
    u32int edi;
    u32int esi;
    u32int ebp;
    u32int esp;
    u32int ebx;
    u32int edx;
    u32int ecx;
    u32int eax;
} cpu_state_t;

/* CPU state saved when an interrupt occurs */
typedef struct
{
    u32int eip;
    u32int cs;
    u32int eflags;
} stack_state_t;

void idt_set_gate(u8int number, u32int base, u16int selector, u8int flags);
void idt_install(void);

extern void load_idt(u32int address);
extern void interrupt_handler_33(void);

#endif
