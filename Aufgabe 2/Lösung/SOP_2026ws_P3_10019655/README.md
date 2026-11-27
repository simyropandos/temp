# mgrep – a small grep with a self-written matcher

Usage: `./mgrep [-i] [-n] [-c] [--] PATTERN [FILE...]`

Build with `make`. Exit codes: 0 = a line matched, 1 = no match, 2 = error
(unknown option, missing pattern, a file that cannot be opened/read),
130 = interrupted by Ctrl+C. Priority: 130 before 2 before 0/1.

## Files

| File        | Content                                                        |
|-------------|----------------------------------------------------------------|
| `mgrep.h`   | interface (from the material; `Matcher` got a few fields)      |
| `args.c`    | `parse_args`                                                   |
| `matcher.c` | `matcher_init`, `matcher_match`, `matcher_free` (the new matcher) |
| `grep.c`    | `grep_stream` (line reading, output, long lines)               |
| `signals.c` | `g_interrupted`, `install_sigint_handler`                      |
| `main.c`    | `main`: files, counting, exit codes, orderly shutdown          |

## The idea of the matcher

The pattern language has no repetition (no `*`), so every pattern has a fixed
length. `matcher_init` therefore splits the pattern once:

* a leading `^` (only as the *first* character) sets `anchor_start`,
* a trailing `$` (only as the *last* character) sets `anchor_end`,
* the rest is the *body*; with `-i` it is converted to lower case once.
  In all other positions `^` and `$` are ordinary characters, and `.` stays `.`.

A match is then a window of exactly `len` characters in the line. For a line of
length `n` the window may start at positions `0 … n-len`; the anchors only
restrict this range: `^` allows only position 0, `$` only position `n-len`
(the window must end at the end of the line), both together only position 0
with `n == len`. For every allowed position `match_at` compares the body
character by character (`.` matches any character; with `-i` the line character
is converted with `tolower`). If one comparison fails, the window simply moves
one step to the right; there is nothing to backtrack. Example: pattern `aab`
in the line `aaab`: at position 0 the third character `a` is not `b`, at
position 1 `aab` matches. No `strstr`, `strcasestr`, `memmem`, `fnmatch` or
`regex.h` is used. The empty pattern matches every line.

## Reading lines

`grep_stream` reads with `fgets` into a buffer of 256 bytes. If the buffer does
not end with a line feed, the line is longer than the buffer: it still counts
as **one** line, only its first 255 characters are searched, and the rest is
read in further chunks and written (if the line matched), so the line is
printed completely. Line numbers start at 1 in every file; with `-c` only the
sum of the matching lines over all files is printed.

## Example

```
$ ./mgrep -in '^hello' data/poem.txt
3:Hello World is old,
5:hello from the other side
```

## Linux API calls (in my own words)

* **`sigaction`** installs the SIGINT handler. Unlike `signal`, its behaviour
  is exactly defined, and I choose the flags myself. I set `sa_flags = 0`, so
  `SA_RESTART` is **not** set. With `SA_RESTART` the kernel would restart a
  `read` that was interrupted by the signal, and the program would sleep on
  without noticing Ctrl+C. Without it, the blocking `read` fails with `EINTR`.
* **The handler** only sets `g_interrupted`, a `volatile sig_atomic_t`. A
  handler may run at any moment, even in the middle of `malloc` or `printf`, so
  it may only call async-signal-safe functions. All real work (printing,
  closing files, exiting) is done by the normal program flow, which checks the
  flag.
* **`fgets` and `EINTR`**: when the interrupted `read` fails, `fgets` returns
  `NULL` and sets the error flag of the stream with `errno == EINTR` (`ferror`
  is true). `read_chunk` in `grep.c` recognises this case. If the flag is set,
  it stops reading; if `EINTR` came from another source, it clears the error
  with `clearerr` and reads again. A last, unfinished line (without line feed)
  that was cut by the interruption is dropped.
* **`fopen` / `fclose`**: every opened file is closed again, also after an
  interruption or a read error; their results are checked, a file that cannot
  be opened is reported with `strerror(errno)` on stderr and the other files
  are still processed (exit code 2).
* **`fflush(stdout)`**: before the program ends (also with 130) the result is
  flushed and the result is checked. After that, the message `interrupted` is
  written to stderr and `main` returns 130, so all buffers are flushed and
  nothing is lost.

## Known limitation

There is a tiny window between checking `g_interrupted` and entering the
blocking `read` in which a signal could be missed. Closing it completely would
need `pselect`/`ppoll` with a signal mask; this was not required here.
The matcher works on bytes, so `-i` only folds ASCII letters (C locale).

## Tests

Besides the examples of the task I tested: all options and `--`, anchors in
the middle of a pattern, missing files and directories, lines longer than the
buffer, Ctrl+C on a pipe without data and on a terminal (with and without
`-c`), and a build with `-fsanitize=address,undefined` without findings.
