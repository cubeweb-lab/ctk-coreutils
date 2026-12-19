/*
 * CTK Coreutils - Main header
 * Portable, minimal, ergonomic core utilities
 */

#ifndef CTK_H
#define CTK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <limits.h>

/* Platform detection */
#if defined(__linux__)
#define CTK_PLATFORM_LINUX 1
#elif defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__)
#define CTK_PLATFORM_BSD 1
#elif defined(__APPLE__) && defined(__MACH__)
#define CTK_PLATFORM_MACOS 1
#elif defined(_WIN32) || defined(_WIN64)
#define CTK_PLATFORM_WINDOWS 1
#else
#define CTK_PLATFORM_UNKNOWN 1
#endif

/* libc detection */
#if defined(__GLIBC__)
#define CTK_LIBC_GLIBC 1
#elif defined(__MUSL__)
#define CTK_LIBC_MUSL 1
#elif defined(__NEWLIB__)
#define CTK_LIBC_NEWLIB 1
#elif defined(__UCLIBC__)
#define CTK_LIBC_UCLIBC 1
#else
#define CTK_LIBC_UNKNOWN 1
#endif

/* Version information */
#define CTK_VERSION "0.1.0"
#define CTK_NAME "CTK Coreutils"

/* Common exit codes */
#define EXIT_OK      0
#define EXIT_ERROR   1
#define EXIT_USAGE   2

/* Maximum path length */
#ifndef PATH_MAX
#ifdef _WIN32
#define PATH_MAX 260
#else
#define PATH_MAX 4096
#endif
#endif

/* Utility function prototypes */
void ctk_error(const char *fmt, ...);
void ctk_warning(const char *fmt, ...);
void ctk_usage(const char *progname, const char *usage_str);
int ctk_check_argc(int argc, int expected_min, const char *progname, const char *usage_str);

/* File utility functions */
int ctk_file_exists(const char *path);
int ctk_is_directory(const char *path);
int ctk_is_readable(const char *path);
int ctk_is_writable(const char *path);

/* String utilities */
char *ctk_strdup(const char *str);
int ctk_streq(const char *s1, const char *s2);

/* Platform-specific helpers */
const char* ctk_platform_name(void);
const char* ctk_libc_name(void);

#endif /* CTK_H */
