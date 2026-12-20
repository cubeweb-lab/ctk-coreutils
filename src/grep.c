#include "ctk.h"
#include <stdio.h>
#include <string.h>

#ifdef CTK_SINGLE_BINARY
#define MAIN_FUNC cmd_grep
#else
#define MAIN_FUNC main
#endif

int MAIN_FUNC(int argc, char *argv[]) {
    if (argc < 2) { ctk_usage("grep", "PATTERN [FILE...]"); return EXIT_USAGE; }
    const char *pattern = argv[1];
    FILE *fp = stdin;
    if (argc > 2) {
        fp = fopen(argv[2], "r");
        if (!fp) { ctk_error("cannot open file"); return EXIT_ERROR; }
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, pattern)) {
            fputs(line, stdout);
        }
    }
    if (fp != stdin) fclose(fp);
    return EXIT_OK;
}
