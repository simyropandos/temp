/* args.c - command line parsing for mgrep */

#include <stdio.h>
#include <string.h>

#include "mgrep.h"

int parse_args(int argc, char *argv[], Options *opts)
{
    int i = 1;

    memset(opts, 0, sizeof *opts);

    /* Options: every argument that starts with '-' (a lone "-" is not an
     * option). The first other argument, or "--", ends the option list. */
    for (; i < argc && argv[i][0] == '-' && argv[i][1] != '\0'; i++)
    {
        if (strcmp(argv[i], "--") == 0)
        {
            i++;
            break;
        }
        if (argv[i][1] == '-')  /* a long option like --help: not supported */
        {
            fprintf(stderr, "mgrep: unknown option '%s'\n", argv[i]);
            return -1;
        }
        for (const char *flag = argv[i] + 1; *flag != '\0'; flag++)
        {
            switch (*flag)
            {
            case 'i': opts->ignore_case = 1; break;
            case 'n': opts->numbers = 1;     break;
            case 'c': opts->count_only = 1;  break;
            default:
                fprintf(stderr, "mgrep: unknown option '-%c'\n", *flag);
                return -1;
            }
        }
    }

    if (i >= argc)              /* no PATTERN left */
        return -1;

    opts->pattern = argv[i];
    opts->first_file = i + 1;   /* equals argc if there are no files */
    return 0;
}
