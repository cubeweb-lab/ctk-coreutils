#include "ctk.h"
#include <stdio.h>
#include <string.h>

#ifdef CTK_SINGLE_BINARY
#define MAIN_FUNC cmd_uniq
#else
#define MAIN_FUNC main
#endif

int MAIN_FUNC(int argc, char *argv[]) {
    char prev[1024] = {0};
    char curr[1024];
    while (fgets(curr, sizeof(curr), stdin)) {
        if (strcmp(curr, prev) != 0) {
            fputs(curr, stdout);
            strcpy(prev, curr);
        }
    }
    return EXIT_OK;
}
