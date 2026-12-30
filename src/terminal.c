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
#define MOVE_TO_TOP_LEFT "\x1b[H"
#define MOVE_TO_BOTTOM_LEFT "\x1b[%d;1H"
#define NOTICE_COLOR "\x1b[38;2;140;140;140m"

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

void terminal_home(void)
{
    fputs(MOVE_TO_TOP_LEFT, stdout);
}

void terminal_clear(void)
{
    fputs(CLEAR_SCREEN, stdout);
}

void terminal_notice(const char *text)
{
    int columns, rows;
    if (!terminal_size(&columns, &rows)) {
        return;
    }
    // A longer text would wrap and scroll the whole map up by a row.
    printf(MOVE_TO_BOTTOM_LEFT NOTICE_COLOR "%.*s" RESET_COLORS, rows, columns,
        text);
    fflush(stdout);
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
