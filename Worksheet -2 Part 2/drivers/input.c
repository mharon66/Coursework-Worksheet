#include "input.h"
#include "framebuffer.h"

#define INPUT_BUFFER_SIZE 128

static char input_buffer[INPUT_BUFFER_SIZE];

static volatile unsigned int read_position = 0;
static volatile unsigned int write_position = 0;

/* Add a character to the input buffer */
void input_buffer_put(char character)
{
    unsigned int next_position;

    next_position = (write_position + 1) % INPUT_BUFFER_SIZE;

    if (next_position != read_position)
    {
        input_buffer[write_position] = character;
        write_position = next_position;
    }
}

/* Retrieve one character from the buffer */
int getc(void)
{
    int character;

    while (read_position == write_position)
    {
        /* Wait until a character is available */
    }

    character = input_buffer[read_position];
    read_position = (read_position + 1) % INPUT_BUFFER_SIZE;

    return character;
}

/* Read and display a line of keyboard input */
void readline(char *buffer, unsigned int size)
{
    unsigned int i = 0;
    int character;

    if (size == 0)
        return;

    while (1)
    {
        character = getc();

        if (character == '\n')
        {
            fb_newline();
            break;
        }

        if (character == '\b')
        {
            if (i > 0)
            {
                i--;
                buffer[i] = '\0';
                fb_backspace();
            }

            continue;
        }

        if (character >= 32 && character <= 126)
        {
            if (i < size - 1)
            {
                buffer[i++] = (char)character;
                fb_write_char((char)character);
            }
        }
    }

    buffer[i] = '\0';
}
