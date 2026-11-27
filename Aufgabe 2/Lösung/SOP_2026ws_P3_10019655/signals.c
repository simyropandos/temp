/* signals.c - SIGINT handling of mgrep */

#include <signal.h>
#include <string.h>

#include "mgrep.h"

volatile sig_atomic_t g_interrupted = 0;

/* The handler only sets a flag: nothing else is async-signal-safe enough to
 * be done here (no printf, malloc, exit, ...). The main program polls it. */
static void on_sigint(int signo)
{
    (void)signo;
    g_interrupted = 1;
}

int install_sigint_handler(void)
{
    struct sigaction sa;

    memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_sigint;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;    /* deliberately NO SA_RESTART: a blocking read() must
                           fail with EINTR so that fgets returns NULL */
    return sigaction(SIGINT, &sa, NULL);
}
