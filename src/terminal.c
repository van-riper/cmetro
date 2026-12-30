#include "terminal.h"

#include <poll.h>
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
#define MOVE_TO_TOP_LEFT "\x1b[H"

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
    fputs(ENTER_ALTERNATE_SCREEN HIDE_CURSOR CLEAR_SCREEN MOVE_TO_TOP_LEFT,
        stdout);
    return fflush(stdout) == 0;
}

bool terminal_size(int *columns, int *rows)
{
    struct winsize size;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) == -1) {
        return false;
    }
    *columns = size.ws_col;
    *rows = size.ws_row;
    return true;
}

char terminal_key(int milliseconds)
{
    struct pollfd input = { .fd = STDIN_FILENO, .events = POLLIN };
    char key;
    if (poll(&input, 1, milliseconds) > 0
        && read(STDIN_FILENO, &key, 1) == 1) {
        return key;
    }
    return 0;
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
