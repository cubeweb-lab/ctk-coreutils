/*
 * CTK Coreutils - mkdir implementation
 */

#include "ctk.h"
#include "args.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>

#ifdef CTK_SINGLE_BINARY
#define MAIN_FUNC cmd_mkdir
#else
#define MAIN_FUNC main
#endif

static int opt_parents = 0;
static int opt_verbose = 0;

static ctk_option_t options[] = {
    {"p", "parents", ARG_NONE, &opt_parents, NULL, "no error if existing, make parent directories"},
    {"v", "verbose", ARG_NONE, &opt_verbose, NULL, "print a message for each created directory"},
    {NULL, NULL, ARG_NONE, NULL, NULL, NULL}
};

int MAIN_FUNC(int argc, char *argv[]) {
    ctk_parser_t parser;
    if (args_parse(argc, argv, options, &parser) < 0) return EXIT_ERROR;

    if (parser.optind >= argc) {
        ctk_usage("mkdir", "[OPTION]... DIRECTORY...");
        return EXIT_USAGE;
    }

    mode_t mode = 0777;

    for (int i = parser.optind; i < argc; i++) {
        if (opt_parents) {
            // Simple recursive mkdir using system call or manual loop
            // For portability, we'll use a simple loop approach or rely on mkdir -p if available in libc wrapper
            // Here is a simple manual implementation:
            char tmp[PATH_MAX];
            snprintf(tmp, sizeof(tmp), "%s", argv[i]);
            for (char *p = tmp + 1; *p; p++) {
                if (*p == '/') {
                    *p = 0;
                    mkdir(tmp, mode);
                    *p = '/';
                }
            }
            mkdir(tmp, mode);
        } else {
            if (mkdir(argv[i], mode) != 0) {
                if (errno != EEXIST) {
                    ctk_error("cannot create directory '%s': %s", argv[i], strerror(errno));
                }
            }
        }

        if (opt_verbose) {
            printf("mkdir: created directory '%s'\n", argv[i]);
        }
    }
    return EXIT_OK;
}
