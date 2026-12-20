#include "ctk.h"
#include "args.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef CTK_SINGLE_BINARY
#define MAIN_FUNC cmd_tail
#else
#define MAIN_FUNC main
#endif

static int lines = 10;
static char *opt_n_val = NULL;

static ctk_option_t options[] = {
    {"n", NULL, ARG_REQUIRED, NULL, &opt_n_val, "print the last NUM lines"},
    {NULL, NULL, ARG_NONE, NULL, NULL, NULL}
};

int MAIN_FUNC(int argc, char *argv[]) {
    ctk_parser_t parser;
    args_parse(argc, argv, options, &parser);

    if (opt_n_val) {
        lines = atoi(opt_n_val);
        if (lines <= 0) lines = 10;
    }

    FILE *fp = stdin;
    if (parser.optind < argc) {
        fp = fopen(argv[parser.optind], "r");
        if (!fp) { ctk_error("cannot open file"); return EXIT_ERROR; }
    }

    char **buffer = calloc(lines, sizeof(char*));
    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    int idx = 0;

    while ((read = getline(&line, &len, fp)) != -1) {
        free(buffer[idx]);
        buffer[idx] = strdup(line);
        idx = (idx + 1) % lines;
    }
    free(line);

    for (int i = 0; i < lines; i++) {
        int pos = (idx + i) % lines;
        if (buffer[pos]) printf("%s", buffer[pos]);
    }

    for (int i = 0; i < lines; i++) free(buffer[i]);
    free(buffer);
    if (fp != stdin) fclose(fp);
    return EXIT_OK;
}
