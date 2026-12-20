#include "ctk.h"
#include "args.h"
#include <stdio.h>
#include <unistd.h>
#include <limits.h>

#ifdef CTK_SINGLE_BINARY
#define MAIN_FUNC cmd_pwd
#else
#define MAIN_FUNC main
#endif

int MAIN_FUNC(int argc, char *argv[]) {
    char buf[PATH_MAX];
    if (getcwd(buf, sizeof(buf)) != NULL) {
        printf("%s\n", buf);
        return EXIT_OK;
    } else {
        ctk_error("cannot access parent directories");
        return EXIT_ERROR;
    }
}
