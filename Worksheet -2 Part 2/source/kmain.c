#include "framebuffer.h"
#include "interrupts.h"
#include "hardware_interrupt_enabler.h"
#include "terminal.h"

void kmain(void)
{
    /* Clear the screen */
    fb_clear();

    /* Install the interrupt descriptor table */
    idt_install();

    /* Initialise the terminal display */
    terminal_initialize();

    /* Enable hardware interrupts */
    enable_interrupts();

    /* Start the terminal */
    terminal_run();

    /* Keep the kernel running */
    while (1)
    {
    }
}
