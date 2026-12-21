#include "input.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int read_line(const char *prompt, char *buf, size_t size) {
    size_t n; int c;
    printf("%s", prompt); fflush(stdout);
    if (!fgets(buf, (int)size, stdin)) return 0;
    n = strlen(buf);
    if (n && buf[n-1] == '\n') buf[--n] = '\0';
    else { c = getchar(); if (c != '\n' && c != EOF) { while ((c=getchar()) != '\n' && c != EOF) {} puts("Input too long."); return -1; } }
    if (n && buf[n-1] == '\r') buf[n-1] = '\0';
    return 1;
}
int read_int(const char *prompt, int *out) {
    char buf[64], *end; long v; int r = read_line(prompt, buf, sizeof buf);
    if (r != 1) return r;
    errno = 0; v = strtol(buf, &end, 10);
    if (errno || end == buf || *end != '\0' || v < INT_MIN || v > INT_MAX) { puts("Invalid number."); return -1; }
    *out = (int)v; return 1;
}
