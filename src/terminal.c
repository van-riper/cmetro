#include "terminal.h"

#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
#define ASK_BACKGROUND "\x1b]11;?\x1b\\"
#define ASK_TERMINAL_TYPE "\x1b[c"
#define NOTICE_COLOR "\x1b[38;2;140;140;140m"

enum { REPLY_SIZE = 256, REPLY_WAIT_MILLISECONDS = 500 };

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
    // Ctrl+\ and Ctrl+Z would leave the map on screen, so only Ctrl+C works
    settings.c_cc[VQUIT] = _POSIX_VDISABLE;
    settings.c_cc[VSUSP] = _POSIX_VDISABLE;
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

static bool has_terminal_type(const char *reply)
{
    const char *type = strstr(reply, "\x1b[?");
    return type != NULL && strchr(type, 'c') != NULL;
}

/* Reads a hex number of 1 to 4 digits as a share of its highest value. */
static bool read_share(const char **text, double *share)
{
    char *end;
    unsigned long value = strtoul(*text, &end, 16);
    long digits = end - *text;
    if (digits < 1 || digits > 4) {
        return false;
    }
    *share = (double)value / (double)((1UL << (4 * digits)) - 1);
    *text = *end == '/' ? end + 1 : end;
    return true;
}

bool terminal_is_light(void)
{
    // Nearly every terminal answers the second question, so its answer means
    // the wait is over even if the first one was ignored.
    fputs(ASK_BACKGROUND ASK_TERMINAL_TYPE, stdout);
    fflush(stdout);

    char reply[REPLY_SIZE] = "";
    size_t length = 0;
    struct pollfd input = {.fd = STDIN_FILENO, .events = POLLIN};
    while (!has_terminal_type(reply) && length < sizeof reply - 1
        && poll(&input, 1, REPLY_WAIT_MILLISECONDS) == 1) {
        ssize_t count
            = read(STDIN_FILENO, reply + length, sizeof reply - 1 - length);
        if (count <= 0) {
            break;
        }
        length += (size_t)count;
        reply[length] = '\0';
    }

    const char *color = strstr(reply, "]11;rgb");
    color = color == NULL ? NULL : strchr(color, ':');
    if (color == NULL) {
        return false;
    }
    color++;

    double red, green, blue;
    if (!read_share(&color, &red) || !read_share(&color, &green)
        || !read_share(&color, &blue)) {
        return false;
    }
    // Eyes are most sensitive to green and least to blue.
    return 0.299 * red + 0.587 * green + 0.114 * blue > 0.5;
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
