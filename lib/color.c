/*
 * CTK Coreutils - Color support implementation
 */

#include "color.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>

static int color_enabled = 0;

int color_is_enabled(void) {
    return color_enabled;
}

void color_init(void) {
    #ifdef CTK_ENABLE_COLOR
    /* Check if stdout is a terminal */
    if (isatty(STDOUT_FILENO)) {
        const char *term = getenv("TERM");
        const char *no_color = getenv("NO_COLOR");

        /* Respect NO_COLOR environment variable */
        if (no_color && no_color[0] != '\0') {
            color_enabled = 0;
            return;
        }

        /* Check for dumb terminal */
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
    if (!color_is_enabled()) {
        return "";
    }

    if (S_ISDIR(mode)) {
        return COLOR_DIR;
    } else if (S_ISLNK(mode)) {
        return COLOR_LINK;
    } else if (S_ISSOCK(mode)) {
        return COLOR_SOCKET;
    } else if (S_ISFIFO(mode)) {
        return COLOR_PIPE;
    } else if (S_ISBLK(mode)) {
        return COLOR_BLOCK_DEV;
    } else if (S_ISCHR(mode)) {
        return COLOR_CHAR_DEV;
    } else if (mode & S_IXUSR || mode & S_IXGRP || mode & S_IXOTH) {
        return COLOR_EXEC;
    }

    return COLOR_RESET;
}
