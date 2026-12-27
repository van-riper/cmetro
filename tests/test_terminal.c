#include "terminal.h"

#include <assert.h>
#include <pty.h>
#include <string.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

static void assert_output_contains(int controller, const char *expected)
{
    char output[256];
    ssize_t length = read(controller, output, sizeof output - 1);
    assert(length > 0);
    output[length] = '\0';
    assert(strstr(output, expected) != NULL);
}

int main(void)
{
    int controller;
    int terminal;
    struct winsize window = {.ws_row = 40, .ws_col = 100};
    assert(openpty(&controller, &terminal, NULL, NULL, &window) == 0);
    assert(dup2(terminal, STDIN_FILENO) != -1);
    assert(dup2(terminal, STDOUT_FILENO) != -1);

    struct termios before;
    assert(tcgetattr(STDIN_FILENO, &before) == 0);
    assert(before.c_lflag & ECHO);

    assert(terminal_open());
    struct termios during;
    assert(tcgetattr(STDIN_FILENO, &during) == 0);
    assert(!(during.c_lflag & (ICANON | ECHO)));
    assert(during.c_lflag & ISIG);
    assert_output_contains(controller, "\x1b[?1049h");

    int rows;
    int columns;
    assert(terminal_size(&rows, &columns));
    assert(rows == 40);
    assert(columns == 100);

    terminal_close();
    struct termios after;
    assert(tcgetattr(STDIN_FILENO, &after) == 0);
    assert(after.c_lflag == before.c_lflag);
    assert_output_contains(controller, "\x1b[?1049l");
    return 0;
}
