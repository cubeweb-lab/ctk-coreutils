/*
 * CTK Coreutils - cat implementation
 */

#include "ctk.h"
#include "args.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef CTK_SINGLE_BINARY
#define MAIN_FUNC cmd_cat
#else
#define MAIN_FUNC main
#endif

static int opt_number = 0;
static int opt_squeeze = 0;
static int opt_show_ends = 0;

static ctk_option_t options[] = {
    {"n", "number", ARG_NONE, &opt_number, NULL, "number all output lines"},
    {"s", "squeeze-blank", ARG_NONE, &opt_squeeze, NULL, "suppress repeated empty output lines"},
    {"E", "show-ends", ARG_NONE, &opt_show_ends, NULL, "display $ at end of each line"},
    {NULL, NULL, ARG_NONE, NULL, NULL, NULL}
};

static void process_file(FILE *fp) {
    char buffer[8192];
    int line_num = 1;
    int prev_blank = 0;

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        int is_blank = (buffer[0] == '\n' || buffer[0] == '\0');

        if (opt_squeeze && is_blank && prev_blank) continue;
        prev_blank = is_blank;

        if (opt_number) printf("%6d\t", line_num++);

        for (int i = 0; buffer[i] != '\0'; i++) {
            if (buffer[i] == '\n' && opt_show_ends) {
                printf("$\n");
            } else {
                putchar(buffer[i]);
            }
        }
    }
}

int MAIN_FUNC(int argc, char *argv[]) {
    ctk_parser_t parser;
    if (args_parse(argc, argv, options, &parser) < 0) return EXIT_ERROR;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0) {
            args_print_usage("cat", "Concatenate FILE(s) to standard output.", options, "[FILE]...");
            return EXIT_OK;
        }
    }

    if (parser.optind >= argc) {
        process_file(stdin);
    } else {
        for (int i = parser.optind; i < argc; i++) {
            if (strcmp(argv[i], "-") == 0) {
                process_file(stdin);
            } else {
                FILE *fp = fopen(argv[i], "r");
                if (!fp) {
                    ctk_error("cannot open '%s': %s", argv[i], strerror(errno));
                    continue;
                }
                process_file(fp);
                fclose(fp);
            }
        }
    }
    return EXIT_OK;
}
