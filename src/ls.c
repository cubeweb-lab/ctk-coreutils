/*
 * CTK Coreutils - ls implementation
 */

#include "ctk.h"
#include "args.h"
#include "color.h"
#include "format.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>

#ifdef CTK_SINGLE_BINARY
#define MAIN_FUNC cmd_ls
#else
#define MAIN_FUNC main
#endif

static int opt_long = 0;
static int opt_all = 0;
static int opt_human = 0;
static int opt_color = 0;
static int opt_no_color = 0;
static int opt_recursive = 0;
static int opt_sort_time = 0;
static int opt_reverse = 0;

static ctk_option_t options[] = {
    {"l", "long", ARG_NONE, &opt_long, NULL, "use a long listing format"},
    {"a", "all", ARG_NONE, &opt_all, NULL, "do not ignore entries starting with ."},
    {"h", "human-readable", ARG_NONE, &opt_human, NULL, "print sizes in human readable format"},
    {NULL, "color", ARG_OPTIONAL, &opt_color, NULL, "colorize the output"},
    {NULL, "no-color", ARG_NONE, &opt_no_color, NULL, "disable color output"},
    {"R", "recursive", ARG_NONE, &opt_recursive, NULL, "list subdirectories recursively"},
    {"t", NULL, ARG_NONE, &opt_sort_time, NULL, "sort by modification time"},
    {"r", "reverse", ARG_NONE, &opt_reverse, NULL, "reverse order while sorting"},
    {NULL, NULL, ARG_NONE, NULL, NULL, NULL}
};

typedef struct {
    char *name;
    struct stat stat;
} file_entry_t;

static int compare_entries(const void *a, const void *b) {
    const file_entry_t *ea = (const file_entry_t *)a;
    const file_entry_t *eb = (const file_entry_t *)b;

    if (opt_sort_time) {
        if (eb->stat.st_mtime > ea->stat.st_mtime) return 1;
        if (eb->stat.st_mtime < ea->stat.st_mtime) return -1;
    }
    return strcmp(ea->name, eb->name);
}

static void print_long_format(file_entry_t *entries, int count) {
    for (int i = 0; i < count; i++) {
        file_entry_t *entry = &entries[i];
        struct stat *st = &entry->stat;

        char perms[11] = "----------";
        if (S_ISDIR(st->st_mode)) perms[0] = 'd';
        else if (S_ISLNK(st->st_mode)) perms[0] = 'l';

        if (st->st_mode & S_IRUSR) perms[1] = 'r';
        if (st->st_mode & S_IWUSR) perms[2] = 'w';
        if (st->st_mode & S_IXUSR) perms[3] = 'x';
        if (st->st_mode & S_IRGRP) perms[4] = 'r';
        if (st->st_mode & S_IWGRP) perms[5] = 'w';
        if (st->st_mode & S_IXGRP) perms[6] = 'x';
        if (st->st_mode & S_IROTH) perms[7] = 'r';
        if (st->st_mode & S_IWOTH) perms[8] = 'w';
        if (st->st_mode & S_IXOTH) perms[9] = 'x';

        printf("%s ", perms);
        printf("%3ld ", (long)st->st_nlink);

        struct passwd *pw = getpwuid(st->st_uid);
        struct group *gr = getgrgid(st->st_gid);
        printf("%-8s %-8s ", pw ? pw->pw_name : "?", gr ? gr->gr_name : "?");

        if (opt_human) {
            printf("%6s ", format_size_human(st->st_size, SIZE_AUTO));
        } else {
            printf("%8lld ", (long long)st->st_size);
        }

        printf("%s ", format_time(st->st_mtime, 0));

        const char *color = color_for_file_type(st->st_mode);
        printf("%s%s" COLOR_RESET "\n", color, entry->name);
    }
}

static void list_directory(const char *path) {
    DIR *dir = opendir(path);
    if (!dir) {
        ctk_error("cannot access '%s': %s", path, strerror(errno));
        return;
    }

    file_entry_t *entries = NULL;
    int count = 0;
    int capacity = 0;

    struct dirent *dent;
    while ((dent = readdir(dir)) != NULL) {
        if (!opt_all && dent->d_name[0] == '.') continue;

        char fullpath[PATH_MAX];
        snprintf(fullpath, sizeof(fullpath), "%s/%s", path, dent->d_name);

        struct stat st;
        if (lstat(fullpath, &st) != 0) continue;

        if (count >= capacity) {
            capacity = capacity == 0 ? 64 : capacity * 2;
            entries = realloc(entries, capacity * sizeof(file_entry_t));
        }

        entries[count].name = strdup(dent->d_name);
        entries[count].stat = st;
        count++;
    }
    closedir(dir);

    if (count == 0) { free(entries); return; }

    qsort(entries, count, sizeof(file_entry_t), compare_entries);

    if (opt_reverse) {
        for (int i = 0; i < count / 2; i++) {
            file_entry_t tmp = entries[i];
            entries[i] = entries[count - 1 - i];
            entries[count - 1 - i] = tmp;
        }
    }

    if (opt_long) {
        print_long_format(entries, count);
    } else {
        column_format_t fmt;
        format_columns_init(&fmt, 80);
        for (int i = 0; i < count; i++) {
            format_columns_add(&fmt, entries[i].name);
        }
        format_columns_print(&fmt);
        format_columns_free(&fmt);
    }

    for (int i = 0; i < count; i++) free(entries[i].name);
    free(entries);
}

int MAIN_FUNC(int argc, char *argv[]) {
    color_init();

    ctk_parser_t parser;
    if (args_parse(argc, argv, options, &parser) < 0) return EXIT_ERROR;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0) {
            args_print_usage("ls", "List directory contents.", options, "[FILE]...");
            return EXIT_OK;
        }
        if (strcmp(argv[i], "--version") == 0) {
            args_print_version("ls", CTK_VERSION);
            return EXIT_OK;
        }
    }

    if (parser.optind >= argc) {
        list_directory(".");
    } else {
        for (int i = parser.optind; i < argc; i++) {
            if (ctk_is_directory(argv[i])) {
                if (argc - parser.optind > 1) printf("%s:\n", argv[i]);
                list_directory(argv[i]);
            } else {
                printf("%s\n", argv[i]);
            }
        }
    }
    return EXIT_OK;
}
