#include "ctk.h"
#include "args.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

#ifdef CTK_SINGLE_BINARY
#define MAIN_FUNC cmd_chmod
#else
#define MAIN_FUNC main
#endif

int MAIN_FUNC(int argc, char *argv[]) {
    if (argc < 3) {
        ctk_usage("chmod", "MODE FILE...");
        return EXIT_USAGE;
    }

    char *endptr;
    long mode = strtol(argv[1], &endptr, 8);
    if (*endptr != '\0') {
        ctk_error("invalid mode: %s", argv[1]);
        return EXIT_ERROR;
    }

    for (int i = 2; i < argc; i++) {
        if (chmod(argv[i], (mode_t)mode) != 0) {
            ctk_error("cannot change permissions of '%s': %s", argv[i], strerror(errno));
        }
    }
    return EXIT_OK;
}
