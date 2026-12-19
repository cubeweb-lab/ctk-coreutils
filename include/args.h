/*
 * CTK Coreutils - Argument parsing header
 * Simple, GNU-compatible argument parser
 */

#ifndef ARGS_H
#define ARGS_H

#include <stddef.h>

/* Option types */
typedef enum {
    ARG_NONE,        /* No argument (flag) */
    ARG_REQUIRED,    /* Required argument */
    ARG_OPTIONAL     /* Optional argument */
} arg_type_t;

/* Option structure */
typedef struct {
    const char *short_opt;    /* Short option (e.g., "l") */
    const char *long_opt;     /* Long option (e.g., "long") */
    arg_type_t type;          /* Argument type */
    int *flag;                /* Pointer to flag variable (for ARG_NONE) */
    char **value;             /* Pointer to value variable */
    const char *description;  /* Description for help */
} ctk_option_t;

/* Parser state */
typedef struct {
    int optind;               /* Index of next argument */
    char *optarg;             /* Current argument value */
    int error;                /* Error flag */
} ctk_parser_t;

/* Function prototypes */
void args_init(ctk_parser_t *parser);
int args_parse(int argc, char *argv[], const ctk_option_t *options, ctk_parser_t *parser);
void args_print_usage(const char *progname, const char *description,
                      const ctk_option_t *options, const char *arguments_help);
void args_print_version(const char *progname, const char *version);

#endif /* ARGS_H */
