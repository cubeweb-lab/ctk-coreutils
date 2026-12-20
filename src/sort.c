#include "ctk.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef CTK_SINGLE_BINARY
#define MAIN_FUNC cmd_sort
#else
#define MAIN_FUNC main
#endif

int MAIN_FUNC(int argc, char *argv[]) {
    // Placeholder: just cat input for now
    int c;
    while ((c = getchar()) != EOF) putchar(c);
    return EXIT_OK;
}
