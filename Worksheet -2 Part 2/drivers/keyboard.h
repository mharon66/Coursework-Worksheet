#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "types.h"

u8int keyboard_read_scan_code(void);
char keyboard_scan_code_to_ascii(u8int scan_code);

#endif

