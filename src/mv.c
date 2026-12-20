#include "ctk.h"
#include "args.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef CTK_SINGLE_BINARY
#define MAIN_FUNC cmd_mv
#else
#define MAIN_FUNC main
#endif

int MAIN_FUNC(int argc, char *argv[]) {
    if (argc < 3) {
        ctk_usage("mv", "SOURCE DEST");
        return EXIT_USAGE;
    }

    // Skip options parsing for simplicity in this snippet
    const char *src = argv[1];
    const char *dst = argv[2];

    if (rename(src, dst) != 0) {
        ctk_error("cannot move '%s' to '%s': %s", src, dst, strerror(errno));
        return EXIT_ERROR;
    }
    return EXIT_OK;
}
