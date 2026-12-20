/*
 * CTK Coreutils - echo implementation
 */

#include "ctk.h"
#include "args.h"
#include <stdio.h>
#include <string.h>

#ifdef CTK_SINGLE_BINARY
#define MAIN_FUNC cmd_echo
#else
#define MAIN_FUNC main
#endif

static int opt_no_newline = 0;
static int opt_enable_escapes = 0;

static ctk_option_t options[] = {
    {"n", NULL, ARG_NONE, &opt_no_newline, NULL, "do not output the trailing newline"},
    {"e", NULL, ARG_NONE, &opt_enable_escapes, NULL, "enable interpretation of backslash escapes"},
    {NULL, NULL, ARG_NONE, NULL, NULL, NULL}
};

static void print_escaped(const char *str) {
    while (*str) {
        if (*str == '\\' && opt_enable_escapes) {
            str++;
            switch (*str) {
                case '\\': putchar('\\'); break;
                case 'a': putchar('\a'); break;
                case 'b': putchar('\b'); break;
                case 'c': return; // suppress further output
                case 'e': putchar('\x1B'); break;
                case 'f': putchar('\f'); break;
                case 'n': putchar('\n'); break;
                case 'r': putchar('\r'); break;
                case 't': putchar('\t'); break;
                case 'v': putchar('\v'); break;
                case '0':
                {
                    int octal = 0;
                    int i;
                    for (i = 0; i < 3 && str[1+i] >= '0' && str[1+i] <= '7'; i++) {
                        octal = octal * 8 + (str[1+i] - '0');
                    }
                    putchar(octal);
                    str += i;
                }
                break;
                default:
                    putchar('\\');
                    putchar(*str);
                    break;
            }
        } else {
            putchar(*str);
        }
        str++;
    }
}

int MAIN_FUNC(int argc, char *argv[]) {
    ctk_parser_t parser;
    args_parse(argc, argv, options, &parser);

    // Skip --help/version check for brevity, but you can add it back

    for (int i = parser.optind; i < argc; i++) {
        if (i > parser.optind) putchar(' ');

        if (opt_enable_escapes) {
            print_escaped(argv[i]);
        } else {
            printf("%s", argv[i]);
        }
    }

    if (!opt_no_newline) putchar('\n');
    return EXIT_OK;
}
