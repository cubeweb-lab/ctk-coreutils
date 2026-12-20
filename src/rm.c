#include "ctk.h"
#include "args.h"
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>

#ifdef CTK_SINGLE_BINARY
#define MAIN_FUNC cmd_rm
#else
#define MAIN_FUNC main
#endif

static int opt_force = 0;
static int opt_recursive = 0;
static ctk_option_t options[] = {
    {"f", "force", ARG_NONE, &opt_force, NULL, "ignore nonexistent files"},
    {"r", "recursive", ARG_NONE, &opt_recursive, NULL, "remove directories and their contents recursively"},
    {NULL, NULL, ARG_NONE, NULL, NULL, NULL}
};

static int remove_tree(const char *path) {
    struct stat st;
    if (lstat(path, &st) < 0) return -1;

    if (S_ISDIR(st.st_mode)) {
        // Simple recursive removal would require opendir/readdir loop here
        // For now, just try rmdir (works only on empty dirs) or warn
        if (rmdir(path) != 0 && !opt_force) {
            ctk_warning("'%s' is a directory and not empty (recursive not fully impl)", path);
            return -1;
        }
    } else {
        if (unlink(path) != 0 && !opt_force) {
            ctk_error("cannot remove '%s': %s", path, strerror(errno));
            return -1;
        }
    }
    return 0;
}

int MAIN_FUNC(int argc, char *argv[]) {
    ctk_parser_t parser;
    args_parse(argc, argv, options, &parser);

    if (parser.optind >= argc) {
        ctk_usage("rm", "[OPTION]... FILE...");
        return EXIT_USAGE;
    }

    for (int i = parser.optind; i < argc; i++) {
        remove_tree(argv[i]);
    }
    return EXIT_OK;
}
