
#include "terminal.h"
#include "framebuffer.h"
#include "input.h"

/* Compare two strings */
static int string_equals(char *first, char *second)
{
    int i = 0;

    while (first[i] != '\0' && second[i] != '\0')
    {
        if (first[i] != second[i])
            return 0;

        i++;
    }

    return first[i] == '\0' && second[i] == '\0';
}

/* Display available terminal commands */
static void terminal_help(void)
{
    fb_write("Available commands:\n");
    fb_write("help    - Show available commands\n");
    fb_write("clear   - Clear the screen\n");
    fb_write("echo    - Display a message\n");
    fb_write("version - Display OS version\n");
}

/* Execute a terminal command */
void terminal_execute_command(char *command)
{
    char *arguments = command;

    /* Find the end of the command name */
    while (*arguments != '\0' && *arguments != ' ')
    {
        arguments++;
    }

    /* Separate command name from arguments */
    if (*arguments == ' ')
    {
        *arguments = '\0';
        arguments++;

        while (*arguments == ' ')
            arguments++;
    }

    if (string_equals(command, "help"))
    {
        terminal_help();
    }
    else if (string_equals(command, "clear"))
    {
        fb_clear();
    }
    else if (string_equals(command, "echo"))
    {
        fb_write(arguments);
        fb_write("\n");
    }
    else if (string_equals(command, "version"))
    {
        fb_write("MyOS Version 1.0\n");
    }
    else if (command[0] != '\0')
    {
        fb_write("Unknown command. Type help for assistance.\n");
    }
}

/* Initialise the terminal */
void terminal_initialize(void)
{
    fb_clear();
    fb_write("MyOS Terminal\n");
    fb_write("Type help to see available commands.\n\n");
}

/* Main terminal loop */
void terminal_run(void)
{
    char command[128];

    while (1)
    {
        fb_write("myos> ");

        readline(command, sizeof(command));

        terminal_execute_command(command);
    }
}
