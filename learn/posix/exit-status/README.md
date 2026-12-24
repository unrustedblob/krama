# posix/exit-status

| Field         | Holds                                                         |
|---------------|---------------------------------------------------------------|
| **Score**     | 4 at open                                                     |
| **Opened**    | 2026-12-24                                                    |
| **Branch**    | `learn/posix/exit-status`                                     |
| **Surfaced**  | `m1/harness`, `krama-notes-30` §7 and §11                     |
| **Scope**     | reading + lab                                                 |

**Evidence at open.** Proposed widening the exit-class enum to `uint16_t` when the classes
outgrow `uint8_t`, so the 8-bit limit on what a parent receives was not known. Followed the
explanation afterwards. Knew the sanitizer's 1 and that `abort` ends a process. `subprocess`'s
negative `returncode` was new.

**Why this packet.** The harness judges kramac only by its exit status (D-035, D-079, D-082).
Its D2 and F4 checks must read that status correctly at each layer: kramac, a shell, and Python.

---

## Brief

A process ends in one of two ways: it exits with a value, or a signal kills it. The parent does
not get the value directly. It gets a wait status, and macros decode it. Only the low 8 bits of
an exit value survive that path. A shell turns a signal death into a number above 128, and
Python turns it into a negative number. So the same event can look different at each layer, and
some values carry meanings that the program did not choose.

## Guide set

Answer these in `lab-log.md`, before and during the lab.

1. What part of the value passed to `exit()` does a parent receive, and where is the rest lost?
2. How does a parent tell "exited with N" from "killed by signal N"? What does a shell show for
   each, and what does Python's `subprocess` show?
3. Which exit values have a meaning that someone other than the program gives them, and who
   gives it?
4. In the harness, which layer reports kramac's status: kramac, a shell, or `subprocess`? What
   does each layer change?

## Reading

Checked reachable on 2026-12-24.

1. **POSIX `exit()`.** [R1] What it is for: the primary rule. Read the DESCRIPTION paragraph
   on `status`: only `status & 0377` reaches `wait()` and `waitpid()`, but `waitid()` gets the
   full value. Why it is good: it is the normative text, and it names the exception. Read first.
2. **POSIX `<sys/wait.h>`.** [R2] What it is for: the decoding side. Read the list of macros:
   `WIFEXITED`, `WEXITSTATUS`, `WIFSIGNALED`, `WTERMSIG`. Why it is good: it shows that "exited"
   and "killed" are two states, not two ranges of one number. Read second.
3. **POSIX `exit` utility, RATIONALE.** [R3] What it is for: the values the shell reserves:
   126, 127 and above 128. Also: a shell's `exit n` is undefined outside 0–255. Why it is good:
   it is short and normative. Read before lab stage 4. The full rule is Shell Command Language
   §2.8.2 [R4].
4. **Bash manual, §3.7.5 Exit Status.** [R5] What it is for: one real shell's choices, 128 + N
   for a signal, 126 and 127. Why it is good: it states plainly that values above 125 are
   special to the shell. Read with stage 2.
5. **Python `subprocess`, `CompletedProcess.returncode`, and "Frequently Used Arguments" on
   text mode.** [R6] What it is for: the layer the harness uses. `-N` means killed by signal N
   (POSIX only). In text mode, every line ending in stdout becomes `\n`. Why it is good: it is
   the contract that the harness code depends on. Read with stage 3. Use the 3.13 page (D-040).
6. **Autoconf manual, "Signal Handling".** [R7] What it is for: the counter-view. Shells do not
   agree: ksh and some `/bin/sh` report signal deaths differently, and a shell that dies by a
   signal can look to `wait()` like a normal exit. Why it is good: it shows that "128 + N" is a
   convention, not a rule. Read last.

## Activity: lab

Work in a temporary directory outside the repository. Record the versions of `sh`, `bash` and
`python3` at the top of `lab-log.md`. For each step, write **Predict:** first, then run it and
record the result and `$?`. A wrong prediction is the most useful line in the log.

### Stage 1: truncation

- Predict: `bash -c 'exit 258'; echo $?`
- Predict: `python3 -c 'import sys; sys.exit(258)'; echo $?`
- Predict: `python3 -c 'import sys; sys.exit(256)'; echo $?`
- Predict: `bash -c 'exit -1'; echo $?`, then the same with `sh -c`. Compare with R3.

Log question: which value did the parent see each time, and where was the rest lost?
(Guide 1.)

### Stage 2: a signal death, seen by a shell

- Predict: `bash -c 'kill -TERM $$'; echo $?`
- Predict: `bash -c 'kill -ABRT $$'; echo $?`
- Predict: `sleep 30 & kill -KILL $!; wait $!; echo $?`
- Predict: `sh -c 'kill -TERM $$'; echo $?`. Is your `sh` the same program as `bash`?

Log question: from `$?` alone, can you tell `exit 143` from a death by SIGTERM? (Guide 2.)

### Stage 3: the same events, seen by `subprocess`

Run each step as a `python3 -c` one-liner that prints `subprocess.run([...]).returncode`.

- Predict: the list `["sh", "-c", "exit 258"]`
- Predict: the list `["sh", "-c", "kill -ABRT $$"]`
- Predict: the string `"sleep 30 & kill -KILL $!; wait $!"` with `shell=True`
- Predict: the list `["sleep", "30"]`, killed from a second terminal with `kill -KILL`

Log question: the third and fourth steps are one event, a SIGKILL. Why do they give different
numbers? Which process does Python actually wait for? (Guides 2 and 4.)

### Stage 4: values the shell gives

- Predict: `touch notexec; sh -c ./notexec; echo $?`
- Predict: `sh -c no-such-command; echo $?`
- Predict: `sh -c 'exit 127'; echo $?`

Log question: can a caller tell the second step from the third? What does that mean for an
exit class with the value 126, 127 or above 128? (Guide 3.)

### Stage 5: kramac

- Predict: `build/kramac-san --dump-exit-codes > /dev/null; echo $?`, run from the repository
  root.
- Predict: the same command through `subprocess.run([...])`, and its `returncode`.

Log question: in the harness, which layer reports this status, and which of stages 1–4 can
change it on the way? (Guide 4.)

## Summary specification

Answer these in `summary.md`, one page, with a source pointer for each answer that rests on the
reading.

1. Why is `uint8_t` the exact domain for kramac's exit classes, and why is a wider type wrong?
2. For `exit(N)` and for a death by signal N, give what each layer shows: the wait status
   macros, a shell's `$?`, and `subprocess`'s `returncode`.
3. Which values should an exit class avoid, and who gives them their meaning? This feeds
   `krama-notes-30` item 101 and D-082's *Revisit if*.
4. What should the harness's D2 and F4 messages show for a negative `returncode`?

## Check set

Not issued. Issued when the gate is clear.

---

## References

- [R1] https://pubs.opengroup.org/onlinepubs/9799919799/functions/exit.html
- [R2] https://pubs.opengroup.org/onlinepubs/9799919799/basedefs/sys_wait.h.html
- [R3] https://man7.org/linux/man-pages/man1/exit.1p.html
- [R4] https://pubs.opengroup.org/onlinepubs/9799919799/utilities/V3_chap02.html
- [R5] https://www.gnu.org/software/bash/manual/html_node/Exit-Status.html
- [R6] https://docs.python.org/3.13/library/subprocess.html
- [R7] https://www.gnu.org/software/autoconf/manual/autoconf-2.71/html_node/Signal-Handling.html
