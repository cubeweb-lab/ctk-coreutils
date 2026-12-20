/*
 * CTK Coreutils - Argument parsing implementation
 */

#include "args.h"
#include "ctk.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void args_init(ctk_parser_t *parser) {
    parser->optind = 1;
    parser->optarg = NULL;
    parser->error = 0;
}

static const ctk_option_t* find_short_opt(char ch, const ctk_option_t *options) {
    for (int i = 0; options[i].short_opt || options[i].long_opt; i++) {
        if (options[i].short_opt && options[i].short_opt[0] == ch) {
            return &options[i];
        }
    }
    return NULL;
}

static const ctk_option_t* find_long_opt(const char *arg, const ctk_option_t *options) {
    for (int i = 0; options[i].short_opt || options[i].long_opt; i++) {
        if (options[i].long_opt && strncmp(arg, "--", 2) == 0) {
            const char *opt_name = arg + 2;
            const char *eq = strchr(opt_name, '=');
            size_t len = eq ? (size_t)(eq - opt_name) : strlen(opt_name);

            if (strncmp(opt_name, options[i].long_opt, len) == 0 &&
                strlen(options[i].long_opt) == len) {
                return &options[i];
                }
        }
    }
    return NULL;
}

int args_parse(int argc, char *argv[], const ctk_option_t *options, ctk_parser_t *parser) {
    args_init(parser);

    while (parser->optind < argc) {
        char *arg = argv[parser->optind];

        /* End of options */
        if (strcmp(arg, "--") == 0) {
            parser->optind++;
            break;
        }

        /* Not an option */
        if (arg[0] != '-') {
            break;
        }

        /* Long option */
        if (arg[1] == '-') {
            const ctk_option_t *opt = find_long_opt(arg, options);
            if (!opt) {
                fprintf(stderr, "Unknown option: %s\n", arg);
                parser->error = 1;
                return -1;
            }

            // Handle long option logic (similar to previous version)
            if (opt->type == ARG_REQUIRED) {
                parser->optind++;
                if (parser->optind >= argc) {
                    fprintf(stderr, "Option %s requires an argument\n", arg);
                    return -1;
                }
                parser->optarg = argv[parser->optind];
                if (opt->value) *opt->value = parser->optarg;
            } else if (opt->type == ARG_OPTIONAL) {
                if (parser->optind + 1 < argc && argv[parser->optind + 1][0] != '-') {
                    parser->optind++;
                    parser->optarg = argv[parser->optind];
                    if (opt->value) *opt->value = parser->optarg;
                }
            } else if (opt->flag) {
                *opt->flag = 1;
            }
            parser->optind++;
            continue;
        }

        /* Short options (handle clustering like -la) */
        for (int j = 1; arg[j] != '\0'; j++) {
            char ch = arg[j];
            const ctk_option_t *opt = find_short_opt(ch, options);

            if (!opt) {
                fprintf(stderr, "Unknown option: -%c\n", ch);
                parser->error = 1;
                return -1;
            }

            if (opt->type == ARG_NONE) {
                if (opt->flag) *opt->flag = 1;
            } else {
                /* If it requires an argument, the rest of the string or next argv is the arg */
                if (arg[j+1] != '\0') {
                    parser->optarg = &arg[j+1];
                    if (opt->value) *opt->value = parser->optarg;
                } else {
                    parser->optind++;
                    if (parser->optind >= argc) {
                        fprintf(stderr, "Option -%c requires an argument\n", ch);
                        return -1;
                    }
                    parser->optarg = argv[parser->optind];
                    if (opt->value) *opt->value = parser->optarg;
                }
                break; /* Stop processing this cluster */
            }
        }
        parser->optind++;
    }

    return parser->optind;
}

void args_print_usage(const char *progname, const char *description,
                      const ctk_option_t *options, const char *arguments_help) {
    printf("Usage: %s [OPTIONS] %s\n", progname, arguments_help ? arguments_help : "");
    if (description) printf("\n%s\n", description);
    printf("\nOptions:\n");

    for (int i = 0; options[i].short_opt || options[i].long_opt; i++) {
        printf("  ");
        if (options[i].short_opt) printf("-%s", options[i].short_opt);
        if (options[i].short_opt && options[i].long_opt) printf(", ");
        if (options[i].long_opt) printf("--%s", options[i].long_opt);

        if (options[i].type == ARG_REQUIRED) printf(" ARG");
        else if (options[i].type == ARG_OPTIONAL) printf(" [ARG]");

        int len = 4;
        if (options[i].short_opt) len += 2;
        if (options[i].long_opt) len += 2 + (int)strlen(options[i].long_opt);
        if (options[i].type == ARG_REQUIRED) len += 5;
        if (options[i].type == ARG_OPTIONAL) len += 7;
        while (len < 30) { printf(" "); len++; }

        if (options[i].description) printf("%s", options[i].description);
        printf("\n");
    }
                      }

                      void args_print_version(const char *progname, const char *version) {
                          printf("%s %s\n", progname, version);
                          printf("CTK Coreutils - Portable core utilities\n");
                          printf("Platform: %s / %s\n", ctk_platform_name(), ctk_libc_name());
                      }
