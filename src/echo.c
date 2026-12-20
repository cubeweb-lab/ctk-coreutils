#include "ctk.h"
#include "args.h"
#include <stdio.h>

#ifdef CTK_SINGLE_BINARY
#define MAIN_FUNC cmd_echo
#else
#define MAIN_FUNC main
#endif

static int opt_no_newline = 0;
static ctk_option_t options[] = {
    {"n", NULL, ARG_NONE, &opt_no_newline, NULL, "do not output the trailing newline"},
    {NULL, NULL, ARG_NONE, NULL, NULL, NULL}
};

int MAIN_FUNC(int argc, char *argv[]) {
    ctk_parser_t parser;
    args_parse(argc, argv, options, &parser);

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0) {
            args_print_usage("echo", "Display a line of text.", options, "[STRING]...");
            return EXIT_OK;
        }
    }

    for (int i = parser.optind; i < argc; i++) {
        if (i > parser.optind) putchar(' ');
        printf("%s", argv[i]);
    }
    if (!opt_no_newline) putchar('\n');
    return EXIT_OK;
}
