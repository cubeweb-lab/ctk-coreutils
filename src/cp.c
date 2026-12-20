/*
 * CTK Coreutils - cp implementation
 */

#include "ctk.h"
#include "args.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>

#ifdef CTK_SINGLE_BINARY
#define MAIN_FUNC cmd_cp
#else
#define MAIN_FUNC main
#endif

static int opt_recursive = 0;
static int opt_verbose = 0;

static ctk_option_t options[] = {
    {"r", "recursive", ARG_NONE, &opt_recursive, NULL, "copy directories recursively"},
    {"v", "verbose", ARG_NONE, &opt_verbose, NULL, "explain what is being done"},
    {NULL, NULL, ARG_NONE, NULL, NULL, NULL}
};

static int copy_file(const char *src, const char *dst) {
    int src_fd = open(src, O_RDONLY);
    if (src_fd < 0) {
        ctk_error("cannot open '%s': %s", src, strerror(errno));
        return -1;
    }

    struct stat st;
    fstat(src_fd, &st);

    int dst_fd = open(dst, O_WRONLY | O_CREAT | O_TRUNC, st.st_mode);
    if (dst_fd < 0) {
        ctk_error("cannot create '%s': %s", dst, strerror(errno));
        close(src_fd);
        return -1;
    }

    char buffer[8192];
    ssize_t bytes;
    while ((bytes = read(src_fd, buffer, sizeof(buffer))) > 0) {
        write(dst_fd, buffer, bytes);
    }

    close(src_fd);
    close(dst_fd);

    if (opt_verbose) printf("'%s' -> '%s'\n", src, dst);
    return 0;
}

int MAIN_FUNC(int argc, char *argv[]) {
    ctk_parser_t parser;
    if (args_parse(argc, argv, options, &parser) < 0) return EXIT_ERROR;

    if (parser.optind + 1 >= argc) {
        ctk_usage("cp", "[OPTION]... SOURCE... DIRECTORY");
        return EXIT_USAGE;
    }

    const char *dest = argv[argc - 1];
    int dest_is_dir = ctk_is_directory(dest);

    for (int i = parser.optind; i < argc - 1; i++) {
        const char *src = argv[i];
        char dst_path[PATH_MAX];

        if (dest_is_dir) {
            const char *base = strrchr(src, '/');
            base = base ? base + 1 : src;
            snprintf(dst_path, sizeof(dst_path), "%s/%s", dest, base);
        } else {
            strncpy(dst_path, dest, sizeof(dst_path) - 1);
        }

        struct stat st;
        if (lstat(src, &st) != 0) {
            ctk_error("cannot stat '%s'", src);
            continue;
        }

        if (S_ISDIR(st.st_mode)) {
            if (!opt_recursive) {
                ctk_error("omitting directory '%s'", src);
                continue;
            }
            // TODO: Implement recursive directory copy logic here
            ctk_warning("recursive copy not fully implemented yet");
        } else {
            copy_file(src, dst_path);
        }
    }
    return EXIT_OK;
}
