/*
 * CTK Coreutils - Common utility functions
 */

#include "ctk.h"
#include <stdarg.h>
#include <sys/stat.h>

void ctk_error(const char *fmt, ...) {
    va_list args;
    fprintf(stderr, "error: ");
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    fprintf(stderr, "\n");
}

void ctk_warning(const char *fmt, ...) {
    va_list args;
    fprintf(stderr, "warning: ");
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    fprintf(stderr, "\n");
}

void ctk_usage(const char *progname, const char *usage_str) {
    fprintf(stderr, "Usage: %s %s\n", progname, usage_str);
    fprintf(stderr, "Try '%s --help' for more information.\n", progname);
}

int ctk_check_argc(int argc, int expected_min, const char *progname, const char *usage_str) {
    if (argc < expected_min) {
        ctk_usage(progname, usage_str);
        return EXIT_USAGE;
    }
    return EXIT_OK;
}

int ctk_file_exists(const char *path) {
    struct stat st;
    return stat(path, &st) == 0;
}

int ctk_is_directory(const char *path) {
    struct stat st;
    if (stat(path, &st) != 0) {
        return 0;
    }
    return S_ISDIR(st.st_mode);
}

int ctk_is_readable(const char *path) {
    return access(path, R_OK) == 0;
}

int ctk_is_writable(const char *path) {
    return access(path, W_OK) == 0;
}

char *ctk_strdup(const char *str) {
    if (!str) return NULL;
    size_t len = strlen(str) + 1;
    char *dup = malloc(len);
    if (dup) {
        memcpy(dup, str, len);
    }
    return dup;
}

int ctk_streq(const char *s1, const char *s2) {
    if (!s1 || !s2) return 0;
    return strcmp(s1, s2) == 0;
}

const char* ctk_platform_name(void) {
    #if defined(CTK_PLATFORM_LINUX)
    return "Linux";
    #elif defined(CTK_PLATFORM_BSD)
    return "BSD";
    #elif defined(CTK_PLATFORM_SETUNIX)
    return "Setunix";
    #elif defined(CTK_PLATFORM_MACOS)
    return "macOS";
    #elif defined(CTK_PLATFORM_WINDOWS)
    return "Windows";
    #else
    return "Unknown";
    #endif
}

const char* ctk_libc_name(void) {
    #if defined(CTK_LIBC_GLIBC)
    return "glibc";
    #elif defined(CTK_LIBC_MUSL)
    return "musl";
    #elif defined(CTK_LIBC_NEWLIB)
    return "newlib";
    #elif defined(CTK_LIBC_UCLIBC)
    return "uClibc";
    #elif defined(CTK_LIBC_QLIBC)
    return "qlibc";
    #else
    return "unknown";
    #endif
}
