#ifndef INPUT_H
#define INPUT_H

int getc(void);
void readline(char *buffer, unsigned int size);

void input_buffer_put(char character);
void input_buffer_backspace(void);

#endif
