/*
 * CTK Coreutils - Color support implementation
 */

#include "color.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h> /* Добавлено */
#include <sys/stat.h>

static int color_enabled = 0;

int color_is_enabled(void) {
    return color_enabled;
}

void color_init(void) {
    #ifdef CTK_ENABLE_COLOR
    if (isatty(STDOUT_FILENO)) {
        const char *term = getenv("TERM");
        const char *no_color = getenv("NO_COLOR");

        if (no_color && no_color[0] != '\0') {
            color_enabled = 0;
            return;
        }

        if (term && strcmp(term, "dumb") == 0) {
            color_enabled = 0;
            return;
        }

        color_enabled = 1;
    } else {
        color_enabled = 0;
    }
    #else
    color_enabled = 0;
    #endif
}

const char* color_for_file_type(mode_t mode) {
    if (!color_is_enabled()) return "";

    if (S_ISDIR(mode)) return COLOR_DIR;
    if (S_ISLNK(mode)) return COLOR_LINK;
    if (S_ISSOCK(mode)) return COLOR_SOCKET;
    if (S_ISFIFO(mode)) return COLOR_PIPE;
    if (S_ISBLK(mode)) return COLOR_BLOCK_DEV;
    if (S_ISCHR(mode)) return COLOR_CHAR_DEV;
    if (mode & S_IXUSR || mode & S_IXGRP || mode & S_IXOTH) return COLOR_EXEC;

    return COLOR_RESET;
}
