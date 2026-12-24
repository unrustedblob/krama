# Log

## Versions

| Tool     | Version         |
| ---      | ---             |
| `sh`     | dash 0.5.12-12  |
| `bash`   | GNU bash 5.2.37 |
| `python3`| Python 3.13.5   |

---

## Guide Set 1

Only the lower 8 bits of the exit code reach the parent. The rest is truncated
by the OS. On exit, the program hands control to the OS which truncates the
result before passing it back to the parent process.

**On Reading**

- Technically, any value is allowed

- [Wrong] ~~`wait()` and `waitpid()` truncate the value of the exit code and pass along
  only the least significant 8 bits~~

- [Corrected] The kernel truncates the value at exit and that truncated value
  reaches `wait`, `waitpid` and `waitid` (on Linux at least)

- Per POSIX, the full value is available in `waitid()`

### Experiment

**Ran the following script:**

```py
# Saved in c.py

import os

pid = os.fork()
if pid == 0:
  os._exit(258)

print(os.waitid(os.P_PID, pid, os.WEXITED).si_status)
```

Expected - 258

Got - 2

The result got wrapped somewhere.

**Checking the trace:**

```text
strace -o m.txt -f -e trace=exit_group,waitid python3 c.py
```

```text
1 | 206045 waitid(P_PID, 206046,  <unfinished ...>
2 | 206046 exit_group(258)                  = ?
3 | 206046 +++ exited with 2 +++
4 | 206045 <... waitid resumed>{si_signo=SIGCHLD, si_code=CLD_EXITED, si_pid=206046, si_uid=1000, si_status=2, si_utime=0, si_stime=0}, WEXITED, NULL) = 0
5 | 206045 --- SIGCHLD {si_signo=SIGCHLD, si_code=CLD_EXITED, si_pid=206046, si_uid=1000, si_status=2, si_utime=0, si_stime=0} ---
6 | 206045 exit_group(0)                    = ?
7 | 206045 +++ exited with 0 +++
```
Line 2 shows `exit_group` receiving the full value 258 and line 4 shows the
`si_status` field is set to 2, wrapped. The kernel does the wrapping.

**Checking `man` Pages:**

**Linux:**

1. `waitid()`, `wait()`, `waitpid()` are in the same page
 
2. `_exit()`: States that `status & 0xFF` is sent back to the parent process

3. `waitid()`: states `si_status`, on normal exit, holds the status code as
   given to `_exit`; reading that as the argument passed to `_exit` whole

**POSIX:**

1. `waitid()` is on its own page 

2. `_exit()`: Explicitly states that the least significant 8 bits are available
   via `wait()` and `waitpid()` while the whole value is available in `waitid()`

   *Quoting*:
  
   > [...] though only the least significant 8 bits (that is, status & 0377)
   > shall be available from wait() and waitpid(); the full value shall be
   > available from waitid() [...]
  
3. The [status information](https://pubs.opengroup.org/onlinepubs/9799919799/functions/V2_chap02.html#tag_16_12)
   page explicitly mentions `si_status` holds the full value

4. [Exit status for commands](https://pubs.opengroup.org/onlinepubs/9799919799/utilities/V3_chap02.html#tag_19_08_02)
   states that exit codes 126 ~~and above~~, 127 and those above 128 hold special
   meaning to the shell; keeping it here as a potential baseline for `kramac`
  
Thought it might be worth checking the only other counterpart system I know of.

**OpenBSD:**

> No way of checking this...

[OpenBSD](https://man.openbsd.org/waitid.2#CLD_EXITED) states that the "full int"
goes into `si_status` - no way to verify this. Also, its [`_exit` page](https://man.openbsd.org/_exit.2#DESCRIPTION)
does not mention truncating to the least significant 8 bits. The same page does
mention that a `wait(2)` usually sends only the least significant 8 bits and its
[page on `wait()`](https://man.openbsd.org/wait.2) does not include `waitid()`

#### Refs

[Linux](https://man7.orgllinux/man-pages/)

- [`wait`, `waitid`](https://man7.orgllinux/man-pages/man2/waitpid.2.html)

- [`_exit`](https://man7.orgllinux/man-pages/man2/_exit.2.html)

[POSIX.1-2024](https://pubs.opengroup.org/onlinepubs/9799919799/)

- [`wait`, `waitpid`](https://pubs.opengroup.org/onlinepubs/9799919799/functions/wait.html)

- [`waitid`](https://pubs.opengroup.org/onlinepubs/9799919799/functions/waitid.html)

- [`_exit`](https://pubs.opengroup.org/onlinepubs/9799919799/functions/_exit.html)

- [`exit`](https://pubs.opengroup.org/onlinepubs/9799919799/functions/exit.html)

- [Exit Status for Commands](https://pubs.opengroup.org/onlinepubs/9799919799/utilities/V3_chap02.html#tag_19_08_02)

- [Status Information](https://pubs.opengroup.org/onlinepubs/9799919799/functions/V2_chap02.html#tag_16_12)

[OpenBSD](https://man.openbsd.org/)

- [`waitid`](https://man.openbsd.org/waitid)

- [`wait`](https://man.openbsd.org/wait)

- [`exit`](https://man.openbsd.org/exit)

- [`_exit`](https://man.openbsd.org/_exit.2)

### Notes

1. ~~I'm reading the grouping of `waitid()` as "intent of use" - so in Linux, I'm
   viewing it as "should produce similar results to what you get from `wait()`"
   and on POSIX its purpose is different from `wait()`~~ Read too much into it;
   the inconsistency between `waitid` `si_status` and `_exit` still stands though

2. The fact that Linux truncates `si_status` while POSIX requires `si_status` to
   be the full value passed to `_exit()` and OpenBSD seems to be doing the POSIX
   thing now brings a "fork" in how `kramac` should lean when `fork`ing a process
   itself. When it came to CLI arguments, the decision went in favour of the
   stricter POSIX-like approach at the same time clearly defying its
   "no long option" guideline. But that convention was between two standards POSIX
   vs GNU, here it's a system level decision - the answer varies between `kramac`
   running on Linux vs OpenBSD, at least in theory

### (Little) Synopsis

What is clearly a safe line is that `wait` and `waitpid` use the lower 8 bits and
`waitid` may or may not - so it really depends on whether the tool (e.g., python)
uses `wait` or `waitid` and that would alter what happens. So perhaps a simple
"check what the tool does" so I can interpret the result correctly within that
tool should help resolve if not fix the gap.

`kramac` forks nothing so no decision is needed for now but at least so far in
my mind it's use `wait` since `waitid` can have different behaviour.  

## Guide Set 2

## Guide Set 3

## Guide Set 4
 
