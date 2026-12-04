#ifndef INCLUDE_FRAMEBUFFER_H
#define INCLUDE_FRAMEBUFFER_H

void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg);
void fb_move(unsigned short x, unsigned short y);
void fb_set_colour(unsigned char fg, unsigned char bg);
void fb_clear(void);
void fb_write(char *str);
void fb_write_char(char c);
void fb_write_dec(unsigned int number);
void fb_newline(void);
void fb_backspace(void);

#endif
