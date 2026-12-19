/*
 * CTK Coreutils - Output formatting header
 * Column formatting, human-readable sizes, etc.
 */

#ifndef FORMAT_H
#define FORMAT_H

#include <stddef.h>
#include <time.h>
#include <sys/types.h>

/* Column formatting */
typedef struct {
    char **entries;           /* Array of strings */
    int count;                /* Number of entries */
    int max_width;            /* Maximum terminal width */
    int col_width;            /* Width of each column */
    int num_cols;             /* Number of columns */
} column_format_t;

/* Human-readable size */
typedef enum {
    SIZE_AUTO,      /* Automatic (B, K, M, G) */
    SIZE_BYTES,     /* Always bytes */
    SIZE_KB,        /* Kilobytes */
    SIZE_MB,        /* Megabytes */
    SIZE_GB         /* Gigabytes */
} size_format_t;

/* Function prototypes */
void format_columns_init(column_format_t *fmt, int max_width);
void format_columns_add(column_format_t *fmt, const char *entry);
void format_columns_print(const column_format_t *fmt);
void format_columns_free(column_format_t *fmt);

char* format_size_human(off_t size, size_format_t fmt_type);
const char* format_size_suffix(size_format_t fmt_type);

char* format_time(time_t timestamp, int full_format);

char* format_pad_right(const char *str, int width);
char* format_pad_left(const char *str, int width);

#endif /* FORMAT_H */
