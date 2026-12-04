
#include "framebuffer.h"
#include "io.h"

#define FB_ADDRESS 0x000B8000
#define FB_WIDTH 80
#define FB_HEIGHT 25

#define FB_COMMAND_PORT 0x3D4
#define FB_DATA_PORT 0x3D5
#define FB_HIGH_BYTE_COMMAND 14
#define FB_LOW_BYTE_COMMAND 15

static unsigned short cursor_position = 0;
static unsigned char foreground = 15;
static unsigned char background = 0;

void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg)
{
    volatile unsigned char *fb = (volatile unsigned char *)FB_ADDRESS;

    fb[i * 2] = c;
    fb[i * 2 + 1] = (bg << 4) | (fg & 0x0F);
}

static void fb_update_cursor(void)
{
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT, (cursor_position >> 8) & 0xFF);

    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT, cursor_position & 0xFF);
}

void fb_move(unsigned short x, unsigned short y)
{
    if (x >= FB_WIDTH || y >= FB_HEIGHT)
        return;

    cursor_position = y * FB_WIDTH + x;
    fb_update_cursor();
}

void fb_set_colour(unsigned char fg, unsigned char bg)
{
    foreground = fg & 0x0F;
    background = bg & 0x0F;
}

void fb_clear(void)
{
    unsigned int i;

    for (i = 0; i < FB_WIDTH * FB_HEIGHT; i++)
        fb_write_cell(i, ' ', foreground, background);

    cursor_position = 0;
    fb_update_cursor();
}

void fb_newline(void)
{
    cursor_position = ((cursor_position / FB_WIDTH) + 1) * FB_WIDTH;

    if (cursor_position >= FB_WIDTH * FB_HEIGHT)
        cursor_position = 0;

    fb_update_cursor();
}

void fb_backspace(void)
{
    if (cursor_position > 0)
    {
        cursor_position--;

        fb_write_cell(cursor_position, ' ', foreground, background);
        fb_update_cursor();
    }
}

void fb_write_char(char c)
{
    if (c == '\n')
    {
        fb_newline();
    }
    else
    {
        fb_write_cell(cursor_position, c, foreground, background);
        cursor_position++;

        if (cursor_position >= FB_WIDTH * FB_HEIGHT)
            cursor_position = 0;

        fb_update_cursor();
    }
}

void fb_write(char *str)
{
    while (*str)
    {
        fb_write_char(*str);
        str++;
    }
}

void fb_write_dec(unsigned int number)
{
    char buffer[11];
    int i = 0;

    if (number == 0)
    {
        fb_write("0");
        return;
    }

    while (number > 0)
    {
        buffer[i++] = '0' + (number % 10);
        number /= 10;
    }

    while (i > 0)
    {
        char digit[2];
        digit[0] = buffer[--i];
        digit[1] = '\0';
        fb_write(digit);
    }
}

