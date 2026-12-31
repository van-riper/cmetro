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
    assert(before.c_cc[VQUIT] != _POSIX_VDISABLE);
    assert(before.c_cc[VSUSP] != _POSIX_VDISABLE);

    assert(terminal_open());
    struct termios during;
    assert(tcgetattr(STDIN_FILENO, &during) == 0);
    assert(!(during.c_lflag & (ICANON | ECHO)));
    assert(during.c_lflag & ISIG);
    assert(during.c_cc[VQUIT] == _POSIX_VDISABLE);
    assert(during.c_cc[VSUSP] == _POSIX_VDISABLE);
    assert_output_contains(controller, "\x1b[?1049h");

    int columns, rows;
    assert(terminal_size(&columns, &rows));
    assert(columns == 100);
    assert(rows == 40);

    window.ws_col = 4;
    assert(ioctl(terminal, TIOCSWINSZ, &window) == 0);
    terminal_notice("abcdef");
    char notice[64];
    ssize_t length = read(controller, notice, sizeof notice - 1);
    assert(length > 0);
    notice[length] = '\0';
    assert(strstr(notice, "\x1b[40;1H") != NULL);
    assert(strstr(notice, "abcd") != NULL);
    assert(strstr(notice, "abcde") == NULL);

    terminal_close();
    struct termios after;
    assert(tcgetattr(STDIN_FILENO, &after) == 0);
    assert(after.c_lflag == before.c_lflag);
    assert(after.c_cc[VQUIT] == before.c_cc[VQUIT]);
    assert(after.c_cc[VSUSP] == before.c_cc[VSUSP]);
    assert_output_contains(controller, "\x1b[?1049l");
    return 0;
}
