#include "keyboard.h"
#include "io.h"

/* Read the keyboard scan code from port 0x60 */
u8int keyboard_read_scan_code(void)
{
    return inb(0x60);
}

/* Convert a keyboard scan code into an ASCII character */
char keyboard_scan_code_to_ascii(u8int scan_code)
{
    static const char keyboard_map[128] = {
        0,  27, '1', '2', '3', '4', '5', '6',
        '7', '8', '9', '0', '-', '=', '\b', '\t',
        'q', 'w', 'e', 'r', 't', 'y', 'u', 'i',
        'o', 'p', '[', ']', '\n', 0, 'a', 's',
        'd', 'f', 'g', 'h', 'j', 'k', 'l', ';',
        '\'', '`', 0, '\\', 'z', 'x', 'c', 'v',
        'b', 'n', 'm', ',', '.', '/', 0, '*',
        0, ' '
    };

    /* Ignore key-release scan codes */
    if (scan_code & 0x80)
    {
        return 0;
    }

    /* Ignore scan codes outside the mapping */
    if (scan_code >= 128)
    {
        return 0;
    }

    return keyboard_map[scan_code];
}
