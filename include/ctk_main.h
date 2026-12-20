/*
 * CTK Coreutils - Main entry point dispatcher
 * Used only in SINGLE_BINARY mode
 */

#ifndef CTK_MAIN_H
#define CTK_MAIN_H

#ifdef CTK_SINGLE_BINARY

/* Entry points for each utility */
int cmd_ls(int argc, char *argv[]);
int cmd_cat(int argc, char *argv[]);
int cmd_cp(int argc, char *argv[]);
int cmd_mv(int argc, char *argv[]);
int cmd_rm(int argc, char *argv[]);
int cmd_mkdir(int argc, char *argv[]);
int cmd_echo(int argc, char *argv[]);
int cmd_pwd(int argc, char *argv[]);
int cmd_chmod(int argc, char *argv[]);
int cmd_ln(int argc, char *argv[]);
int cmd_head(int argc, char *argv[]);
int cmd_tail(int argc, char *argv[]);
int cmd_wc(int argc, char *argv[]);
int cmd_sort(int argc, char *argv[]);
int cmd_uniq(int argc, char *argv[]);
int cmd_grep(int argc, char *argv[]);

typedef struct {
    const char *name;
    int (*func)(int, char**);
} ctk_cmd_t;

extern const ctk_cmd_t ctk_commands[];

#endif /* CTK_SINGLE_BINARY */

#endif /* CTK_MAIN_H */
