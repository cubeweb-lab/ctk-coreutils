#include "ctk.h"
#include "args.h"
#include <stdio.h>

#ifdef CTK_SINGLE_BINARY
#define MAIN_FUNC cmd_wc
#else
#define MAIN_FUNC main
#endif

int MAIN_FUNC(int argc, char *argv[]) {
    FILE *fp = stdin;
    if (argc > 1) {
        fp = fopen(argv[1], "r");
        if (!fp) { ctk_error("cannot open file"); return EXIT_ERROR; }
    }

    int lines = 0, words = 0, bytes = 0;
    int c;
    int in_word = 0;

    while ((c = fgetc(fp)) != EOF) {
        bytes++;
        if (c == '\n') lines++;
        if (c == ' ' || c == '\n' || c == '\t') {
            in_word = 0;
        } else if (!in_word) {
            in_word = 1;
            words++;
        }
    }

    printf("%d %d %d\n", lines, words, bytes);
    if (fp != stdin) fclose(fp);
    return EXIT_OK;
}
