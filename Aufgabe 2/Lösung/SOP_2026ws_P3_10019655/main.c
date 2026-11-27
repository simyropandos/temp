/* main.c - mgrep: a small grep with a self-written matcher */

#include <errno.h>
#include <stdio.h>
#include <string.h>

#include "mgrep.h"

static void usage(void)
{
    fprintf(stderr, "usage: mgrep [-i] [-n] [-c] [--] PATTERN [FILE...]\n");
}

/* Searches one named file. Returns the number of matching lines and sets
 * *error if the file could not be opened, read or closed. */
static long grep_file(const char *name, const Matcher *m, int *error)
{
    FILE *fp = fopen(name, "r");
    long found;

    if (fp == NULL)
    {
        fprintf(stderr, "mgrep: %s: %s\n", name, strerror(errno));
        *error = 1;
        return 0;
    }
    found = grep_stream(fp, m, stdout);
    if (ferror(fp) && !g_interrupted)           /* e.g. EISDIR or EIO */
    {
        fprintf(stderr, "mgrep: %s: read error\n", name);
        *error = 1;
    }
    if (fclose(fp) != 0)
    {
        fprintf(stderr, "mgrep: %s: %s\n", name, strerror(errno));
        *error = 1;
    }
    return found;
}

int main(int argc, char *argv[])
{
    Options opts;
    Matcher m;
    long total = 0;
    int error = 0;

    if (parse_args(argc, argv, &opts) != 0)
    {
        usage();
        return 2;
    }
    if (matcher_init(&m, &opts) != 0)
    {
        fprintf(stderr, "mgrep: out of memory\n");
        return 2;
    }
    if (install_sigint_handler() != 0)
    {
        fprintf(stderr, "mgrep: sigaction: %s\n", strerror(errno));
        matcher_free(&m);
        return 2;
    }

    if (opts.first_file >= argc)                /* no FILE: standard input */
    {
        total = grep_stream(stdin, &m, stdout);
        if (ferror(stdin) && !g_interrupted)
        {
            fprintf(stderr, "mgrep: standard input: read error\n");
            error = 1;
        }
    }
    for (int i = opts.first_file; i < argc && !g_interrupted; i++)
        total += grep_file(argv[i], &m, &error);

    if (opts.count_only && printf("%ld\n", total) < 0)
        error = 1;
    if (fflush(stdout) != 0 || ferror(stdout))  /* the result must be out before we exit */
    {
        fprintf(stderr, "mgrep: write error\n");
        error = 1;
    }
    matcher_free(&m);

    if (g_interrupted)
    {
        fprintf(stderr, "mgrep: interrupted\n");
        return 130;
    }
    if (error)
        return 2;
    return total > 0 ? 0 : 1;
}
