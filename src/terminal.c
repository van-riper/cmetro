#include "terminal.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

#define ENTER_ALTERNATE_SCREEN "\x1b[?1049h"
#define LEAVE_ALTERNATE_SCREEN "\x1b[?1049l"
#define HIDE_CURSOR "\x1b[?25l"
#define SHOW_CURSOR "\x1b[?25h"
#define RESET_COLORS "\x1b[0m"
#define CLEAR_SCREEN "\x1b[2J"

static struct termios original_settings;
static bool is_open;

bool terminal_open(void)
{
    if (!isatty(STDOUT_FILENO)
        || tcgetattr(STDIN_FILENO, &original_settings) == -1) {
        return false;
    }

    struct termios settings = original_settings;
    settings.c_lflag &= ~(tcflag_t)(ICANON | ECHO);
    if (atexit(terminal_close) != 0
        || tcsetattr(STDIN_FILENO, TCSAFLUSH, &settings) == -1) {
        return false;
    }

    is_open = true;
    fputs(ENTER_ALTERNATE_SCREEN HIDE_CURSOR CLEAR_SCREEN, stdout);
    return fflush(stdout) == 0;
}

bool terminal_size(int *rows, int *columns)
{
    struct winsize size;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) == -1) {
        return false;
    }
    *rows = size.ws_row;
    *columns = size.ws_col;
    return true;
}

void terminal_close(void)
{
    if (!is_open) {
        return;
    }
    is_open = false;
    fputs(RESET_COLORS SHOW_CURSOR LEAVE_ALTERNATE_SCREEN, stdout);
    fflush(stdout);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &original_settings);
}
