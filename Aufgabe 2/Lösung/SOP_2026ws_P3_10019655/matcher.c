/* matcher.c - the self-written search algorithm of mgrep
 *
 * Idea: the pattern is split once (in matcher_init) into an optional leading
 * '^', an optional trailing '$' and the "body" in between. The body has a
 * fixed length, because the pattern language has no repetition. A match is
 * therefore a window of exactly len characters in the line, and the only
 * question is which window positions are allowed:
 *   no anchor : 0 .. n-len   (try every position)
 *   ^         : only 0
 *   $         : only n-len   (the window must end at the end of the line)
 *   ^ and $   : only 0, and only if n == len
 * For every allowed position the body is compared character by character.
 * There is no backtracking state, so a failed comparison just moves the
 * window one step (pattern "aab" in line "aaab": window 0 fails at the third
 * character, window 1 matches). */

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "mgrep.h"

int matcher_init(Matcher *m, const Options *opts)
{
    const char *p = opts->pattern;
    size_t n;

    m->opts = opts;
    m->anchor_start = (p[0] == '^');          /* only as the FIRST character */
    if (m->anchor_start)
        p++;
    n = strlen(p);
    m->anchor_end = (n > 0 && p[n - 1] == '$'); /* only as the LAST character */
    if (m->anchor_end)
        n--;

    m->body = malloc(n + 1);
    if (m->body == NULL)
        return -1;
    for (size_t k = 0; k < n; k++)            /* '.' stays '.', so -i is safe */
        m->body[k] = opts->ignore_case ? (char)tolower((unsigned char)p[k]) : p[k];
    m->body[n] = '\0';
    m->len = n;
    return 0;
}

/* Does the body match the line starting exactly at position pos?
 * The caller guarantees that pos + len characters exist in the line. */
static int match_at(const Matcher *m, const char *line, size_t pos)
{
    for (size_t k = 0; k < m->len; k++)
    {
        char c = line[pos + k];
        if (m->opts->ignore_case)
            c = (char)tolower((unsigned char)c);
        if (m->body[k] != '.' && m->body[k] != c)
            return 0;
    }
    return 1;
}

int matcher_match(const Matcher *m, const char *line)
{
    size_t n = strlen(line);
    if (n < m->len)
        return 0;                              /* line too short for a window */

    size_t last  = n - m->len;                 /* last window that fits       */
    size_t first = m->anchor_end   ? last : 0; /* $: window ends at line end  */
    size_t stop  = m->anchor_start ? 0 : last; /* ^: window starts at 0       */

    for (size_t pos = first; pos <= stop; pos++)
        if (match_at(m, line, pos))
            return 1;
    return 0;
}

void matcher_free(Matcher *m)
{
    free(m->body);
    m->body = NULL;
}
