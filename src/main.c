/*
 * CTK Coreutils - Main entry point dispatcher
 */

#include "ctk.h"
#include "ctk_main.h"
#include "autoconf.h"
#include <string.h>
#include <libgen.h>
#include <stdio.h>

#ifdef CTK_SINGLE_BINARY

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
        fprintf(stderr, "Usage: ctkbox <command> [arguments]\n");
        fprintf(stderr, "Available commands:\n");

        int count = 0;
        for (int i = 0; ctk_commands[i].name != NULL; i++) {
            fprintf(stderr, "  %s\n", ctk_commands[i].name);
            count++;
        }
        if (count == 0) fprintf(stderr, "  (No utilities enabled)\n");
        return EXIT_USAGE;
    }

    const char *cmd_name = argv[1];

    if (strcmp(basename(argv[0]), "ctkbox") == 0) {
        argv++;
        argc--;
        cmd_name = argv[0];
    } else {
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
#endif
