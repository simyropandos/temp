/* grep.c - reads a stream line by line and prints the matching lines */

#include <errno.h>
#include <stdio.h>
#include <string.h>

#include "mgrep.h"

#define LINE_BUF 256    /* size of the fgets buffer; longer lines are cut for
                           the search, but written completely */

/* fgets that survives an interrupted system call which was NOT caused by our
 * SIGINT handler. Returns NULL on end of file, on a read error and as soon as
 * g_interrupted is set. In the last case fgets has failed with EINTR (no
 * SA_RESTART); we clear the error flag of the stream and stop. */
static char *read_chunk(char *buf, size_t size, FILE *in)
{
    while (!g_interrupted)
    {
        errno = 0;
        if (fgets(buf, (int)size, in) != NULL)
            return buf;
        if (!(ferror(in) && errno == EINTR))
            break;                  /* end of file or a real read error */
        clearerr(in);               /* EINTR: the loop condition re-checks the flag */
    }
    return NULL;
}

/* Removes the final line feed of buf. Returns 1 if there was one, which means
 * that the line is complete; 0 if the buffer was full (or the file ended). */
static int chop_newline(char *buf)
{
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n')
    {
        buf[len - 1] = '\0';
        return 1;
    }
    return 0;
}

/* Consumes the rest of a line that did not fit into the buffer and writes it
 * if emit is set. Returns -1 on a write error. */
static int finish_line(FILE *in, FILE *out, char *buf, size_t size, int emit)
{
    int complete = 0;

    while (!complete && read_chunk(buf, size, in) != NULL)
    {
        complete = chop_newline(buf);
        if (emit && fputs(buf, out) == EOF)
            return -1;
    }
    return 0;
}

long grep_stream(FILE *in, const Matcher *m, FILE *out)
{
    char buf[LINE_BUF];
    long count = 0, lineno = 0;
    const int print = !m->opts->count_only;

    while (read_chunk(buf, sizeof buf, in) != NULL)
    {
        lineno++;
        int complete = chop_newline(buf);
        int hit = matcher_match(m, buf);    /* only the first chunk is searched */

        if (hit)
            count++;
        if (hit && print)
        {
            if (m->opts->numbers && fprintf(out, "%ld:", lineno) < 0)
                break;
            if (fputs(buf, out) == EOF)
                break;
        }
        if (!complete && finish_line(in, out, buf, sizeof buf, hit && print) != 0)
            break;
        if (hit && print && fputc('\n', out) == EOF)
            break;
    }
    return count;
}
