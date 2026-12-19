/*
 * CTK Coreutils - Output formatting implementation
 */

#include "format.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

void format_columns_init(column_format_t *fmt, int max_width) {
    fmt->entries = NULL;
    fmt->count = 0;
    fmt->max_width = max_width > 0 ? max_width : 80;
    fmt->col_width = 0;
    fmt->num_cols = 0;
}

void format_columns_add(column_format_t *fmt, const char *entry) {
    fmt->count++;
    fmt->entries = realloc(fmt->entries, fmt->count * sizeof(char*));
    if (!fmt->entries) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    fmt->entries[fmt->count - 1] = strdup(entry);

    /* Update column width */
    int len = strlen(entry);
    if (len + 2 > fmt->col_width) {
        fmt->col_width = len + 2;
    }
}

void format_columns_print(const column_format_t *fmt) {
    if (fmt->count == 0) return;

    /* Calculate number of columns */
    fmt->num_cols = fmt->max_width / fmt->col_width;
    if (fmt->num_cols < 1) fmt->num_cols = 1;

    /* Calculate number of rows */
    int num_rows = (fmt->count + fmt->num_cols - 1) / fmt->num_cols;

    /* Print in column-major order */
    for (int row = 0; row < num_rows; row++) {
        for (int col = 0; col < fmt->num_cols; col++) {
            int index = col * num_rows + row;
            if (index < fmt->count) {
                printf("%-*s", fmt->col_width, fmt->entries[index]);
            }
        }
        printf("\n");
    }
}

void format_columns_free(column_format_t *fmt) {
    if (fmt->entries) {
        for (int i = 0; i < fmt->count; i++) {
            free(fmt->entries[i]);
        }
        free(fmt->entries);
        fmt->entries = NULL;
    }
    fmt->count = 0;
}

char* format_size_human(off_t size, size_format_t fmt_type) {
    static char buffer[32];
    double value;

    switch (fmt_type) {
        case SIZE_BYTES:
            snprintf(buffer, sizeof(buffer), "%lld B", (long long)size);
            break;

        case SIZE_KB:
            value = (double)size / 1024.0;
            snprintf(buffer, sizeof(buffer), "%.1f K", value);
            break;

        case SIZE_MB:
            value = (double)size / (1024.0 * 1024.0);
            snprintf(buffer, sizeof(buffer), "%.1f M", value);
            break;

        case SIZE_GB:
            value = (double)size / (1024.0 * 1024.0 * 1024.0);
            snprintf(buffer, sizeof(buffer), "%.1f G", value);
            break;

        case SIZE_AUTO:
        default:
            if (size < 1024) {
                snprintf(buffer, sizeof(buffer), "%lld B", (long long)size);
            } else if (size < 1024 * 1024) {
                value = (double)size / 1024.0;
                snprintf(buffer, sizeof(buffer), "%.1f K", value);
            } else if (size < 1024 * 1024 * 1024) {
                value = (double)size / (1024.0 * 1024.0);
                snprintf(buffer, sizeof(buffer), "%.1f M", value);
            } else {
                value = (double)size / (1024.0 * 1024.0 * 1024.0);
                snprintf(buffer, sizeof(buffer), "%.1f G", value);
            }
            break;
    }

    return buffer;
}

const char* format_size_suffix(size_format_t fmt_type) {
    switch (fmt_type) {
        case SIZE_BYTES: return "B";
        case SIZE_KB: return "K";
        case SIZE_MB: return "M";
        case SIZE_GB: return "G";
        default: return "";
    }
}

char* format_time(time_t timestamp, int full_format) {
    static char buffer[64];
    struct tm *tm_info = localtime(&timestamp);

    if (full_format) {
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info);
    } else {
        time_t now = time(NULL);
        struct tm *now_info = localtime(&now);

        double diff = difftime(now, timestamp);
        if (diff < 180 * 24 * 60 * 60 && tm_info->tm_year == now_info->tm_year) {
            strftime(buffer, sizeof(buffer), "%b %d %H:%M", tm_info);
        } else {
            strftime(buffer, sizeof(buffer), "%b %d  %Y", tm_info);
        }
    }

    return buffer;
}

char* format_pad_right(const char *str, int width) {
    static char buffer[1024];
    snprintf(buffer, sizeof(buffer), "%-*s", width, str);
    return buffer;
}

char* format_pad_left(const char *str, int width) {
    static char buffer[1024];
    snprintf(buffer, sizeof(buffer), "%*s", width, str);
    return buffer;
}
