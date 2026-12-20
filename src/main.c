/*
 * CTK Coreutils - Main entry point
 * Dispatches to specific utility based on argv[0]
 */

#include "ctk.h"
#include "ctk_main.h"
#include <string.h>
#include <libgen.h>

#ifdef CTK_SINGLE_BINARY

/* Table of commands */
const ctk_cmd_t ctk_commands[] = {
    #ifdef UTIL_LS
    { "ls", cmd_ls },
    #endif
    #ifdef UTIL_CAT
    { "cat", cmd_cat },
    #endif
    #ifdef UTIL_CP
    { "cp", cmd_cp },
    #endif
    #ifdef UTIL_MV
    { "mv", cmd_mv },
    #endif
    #ifdef UTIL_RM
    { "rm", cmd_rm },
    #endif
    #ifdef UTIL_MKDIR
    { "mkdir", cmd_mkdir },
    #endif
    #ifdef UTIL_ECHO
    { "echo", cmd_echo },
    #endif
    #ifdef UTIL_PWD
    { "pwd", cmd_pwd },
    #endif
    #ifdef UTIL_CHMOD
    { "chmod", cmd_chmod },
    #endif
    #ifdef UTIL_LN
    { "ln", cmd_ln },
    #endif
    #ifdef UTIL_HEAD
    { "head", cmd_head },
    #endif
    #ifdef UTIL_TAIL
    { "tail", cmd_tail },
    #endif
    #ifdef UTIL_WC
    { "wc", cmd_wc },
    #endif
    #ifdef UTIL_SORT
    { "sort", cmd_sort },
    #endif
    #ifdef UTIL_UNIQ
    { "uniq", cmd_uniq },
    #endif
    #ifdef UTIL_GREP
    { "grep", cmd_grep },
    #endif
    { NULL, NULL }
};

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "CTK Coreutils %s\n", CTK_VERSION);
        fprintf(stderr, "Usage: ctk <command> [arguments]\n");
        fprintf(stderr, "Available commands:\n");

        for (int i = 0; ctk_commands[i].name != NULL; i++) {
            fprintf(stderr, "  %s\n", ctk_commands[i].name);
        }
        return EXIT_USAGE;
    }

    const char *cmd_name = argv[1];

    /* Handle --cmd flag if called as just 'ctk' */
    if (strcmp(argv[0], "ctk") == 0 || strcmp(basename(argv[0]), "ctk") == 0) {
        /* Standard busybox style: ctk ls ... */
        /* Shift arguments */
        argv++;
        argc--;
        cmd_name = argv[0];
    } else {
        /* Called via symlink: /usr/bin/ls -> ctk */
        cmd_name = basename(argv[0]);
    }

    for (int i = 0; ctk_commands[i].name != NULL; i++) {
        if (strcmp(ctk_commands[i].name, cmd_name) == 0) {
            return ctk_commands[i].func(argc, argv);
        }
    }

    fprintf(stderr, "Unknown command: %s\n", cmd_name);
    return EXIT_ERROR;
}

#else
/* Normal mode: each utility has its own main() */
/* This file is empty in normal mode */
#endif
