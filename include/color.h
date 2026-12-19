/*
 * CTK Coreutils - Color support header
 * ANSI color codes for terminal output
 */

#ifndef COLOR_H
#define COLOR_H

#include <sys/stat.h>

#ifdef CTK_ENABLE_COLOR

/* Reset */
#define COLOR_RESET     "\033[0m"

/* Regular colors */
#define COLOR_BLACK     "\033[0;30m"
#define COLOR_RED       "\033[0;31m"
#define COLOR_GREEN     "\033[0;32m"
#define COLOR_YELLOW    "\033[0;33m"
#define COLOR_BLUE      "\033[0;34m"
#define COLOR_MAGENTA   "\033[0;35m"
#define COLOR_CYAN      "\033[0;36m"
#define COLOR_WHITE     "\033[0;37m"

/* Bold colors */
#define COLOR_BOLD_BLACK     "\033[1;30m"
#define COLOR_BOLD_RED       "\033[1;31m"
#define COLOR_BOLD_GREEN     "\033[1;32m"
#define COLOR_BOLD_YELLOW    "\033[1;33m"
#define COLOR_BOLD_BLUE      "\033[1;34m"
#define COLOR_BOLD_MAGENTA   "\033[1;35m"
#define COLOR_BOLD_CYAN      "\033[1;36m"
#define COLOR_BOLD_WHITE     "\033[1;37m"

/* Background colors */
#define BG_BLACK     "\033[40m"
#define BG_RED       "\033[41m"
#define BG_GREEN     "\033[42m"
#define BG_YELLOW    "\033[43m"
#define BG_BLUE      "\033[44m"
#define BG_MAGENTA   "\033[45m"
#define BG_CYAN      "\033[46m"
#define BG_WHITE     "\033[47m"

/* File type colors (for ls) */
#define COLOR_DIR         COLOR_BOLD_BLUE
#define COLOR_EXEC        COLOR_BOLD_GREEN
#define COLOR_LINK        COLOR_BOLD_CYAN
#define COLOR_SOCKET      COLOR_BOLD_MAGENTA
#define COLOR_PIPE        COLOR_YELLOW
#define COLOR_BLOCK_DEV   COLOR_BOLD_YELLOW
#define COLOR_CHAR_DEV    COLOR_BOLD_YELLOW
#define COLOR_ORPHAN      COLOR_BOLD_RED
#define COLOR_SETUID      BG_RED COLOR_WHITE
#define COLOR_SETGID      BG_MAGENTA COLOR_WHITE
#define COLOR_STICKY      BG_BLUE COLOR_WHITE

#else
/* No color support - define empty macros */
#define COLOR_RESET     ""
#define COLOR_BLACK     ""
#define COLOR_RED       ""
#define COLOR_GREEN     ""
#define COLOR_YELLOW    ""
#define COLOR_BLUE      ""
#define COLOR_MAGENTA   ""
#define COLOR_CYAN      ""
#define COLOR_WHITE     ""
#define COLOR_BOLD_BLACK     ""
#define COLOR_BOLD_RED       ""
#define COLOR_BOLD_GREEN     ""
#define COLOR_BOLD_YELLOW    ""
#define COLOR_BOLD_BLUE      ""
#define COLOR_BOLD_MAGENTA   ""
#define COLOR_BOLD_CYAN      ""
#define COLOR_BOLD_WHITE     ""
#define BG_BLACK     ""
#define BG_RED       ""
#define BG_GREEN     ""
#define BG_YELLOW    ""
#define BG_BLUE      ""
#define BG_MAGENTA   ""
#define BG_CYAN      ""
#define BG_WHITE     ""
#define COLOR_DIR         ""
#define COLOR_EXEC        ""
#define COLOR_LINK        ""
#define COLOR_SOCKET      ""
#define COLOR_PIPE        ""
#define COLOR_BLOCK_DEV   ""
#define COLOR_CHAR_DEV    ""
#define COLOR_ORPHAN      ""
#define COLOR_SETUID      ""
#define COLOR_SETGID      ""
#define COLOR_STICKY      ""

#endif /* CTK_ENABLE_COLOR */

/* Function prototypes */
int color_is_enabled(void);
void color_init(void);
const char* color_for_file_type(mode_t mode);

#endif /* COLOR_H */
