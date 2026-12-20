#include "ctk.h"
#include "args.h"
#include <stdio.h>
#include <unistd.h>

#ifdef CTK_SINGLE_BINARY
#define MAIN_FUNC cmd_ln
#else
#define MAIN_FUNC main
#endif

static int opt_symbolic = 0;
static ctk_option_t options[] = {
    {"s", "symbolic", ARG_NONE, &opt_symbolic, NULL, "make symbolic links instead of hard links"},
    {NULL, NULL, ARG_NONE, NULL, NULL, NULL}
};

int MAIN_FUNC(int argc, char *argv[]) {
    ctk_parser_t parser;
    args_parse(argc, argv, options, &parser);

    if (parser.optind + 1 >= argc) {
        ctk_usage("ln", "[OPTION]... TARGET LINK_NAME");
        return EXIT_USAGE;
    }

    const char *target = argv[parser.optind];
    const char *link_name = argv[parser.optind + 1];

    int ret;
    if (opt_symbolic) {
        ret = symlink(target, link_name);
    } else {
        ret = link(target, link_name);
    }

    if (ret != 0) {
        ctk_error("cannot create link '%s': %s", link_name, strerror(errno));
        return EXIT_ERROR;
    }
    return EXIT_OK;
}
