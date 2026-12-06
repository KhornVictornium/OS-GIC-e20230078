# Lab 4 — Redirection and Pipelines: individual report

> Template instructions: Copy this template into your own `lab4/README.md`. No script is required. Prediction/debrief/checkpoint answers stay in `oslab` records.

- **Name / student ID:** `[TODO: Your Name]` / `e20230078`
- **Linux account:** `[TODO: your Linux username]`
- **Personal status and other word:** `pass` / `[TODO: your other word]` *(Note: `pass` is observed in `evidence/selected.txt` and `evidence/checkpoint-selected.txt`; `ready` and `pass-late` also appear in `evidence/both.txt`.)*

## Commands I Used

Save your actual commands, one per line, in `evidence/commands.txt`. Do not execute that file as a script.
*(Note: `evidence/commands.txt` is not in `evidence/` yet — replace the `[TODO]` entries below with the exact commands you ran and save them to `evidence/commands.txt`.)*

| Stage | My command | Input received | Output produced |
| --- | --- | --- | --- |
| Select exact first field | `[TODO: exact command — e.g., grep '^pass,' data/<input>.csv > evidence/selected.txt]` | CSV records (`status,count`, `pass,8`, `ready,1`, `pass,7`, `pass-late,24`, `pass,2`, `ready,4` as seen in `evidence/both.txt`) | `evidence/selected.txt` (`pass,8`, `pass,7`, `pass,2`) |
| Extract field 2 | `[TODO: exact command — e.g., cut -d, -f2 evidence/selected.txt > evidence/fields.txt]` | `evidence/selected.txt` (`pass,8`, `pass,7`, `pass,2`) | `evidence/fields.txt` (`8`, `7`, `2`) |
| Count selected records | `[TODO: exact command — e.g., wc -l < evidence/selected.txt > evidence/normal.txt]` | `evidence/selected.txt` via stdin/pipe (no filename in output) | `evidence/normal.txt` (`3`) |
| Save stdout and stderr separately | `[TODO: exact command — e.g., cat data/missing.csv > evidence/stdout.txt 2> evidence/stderr.txt]` | Missing path `data/missing.csv` | `evidence/stdout.txt` (empty, 0 bytes) and `evidence/stderr.txt` (`cat: data/missing.csv: No such file or directory`) |
| Save exit status immediately | `[TODO: exact command — e.g., echo $? > evidence/status.txt]` | Exit status (`$?`) of the immediately preceding `cat data/missing.csv` command | `evidence/status.txt` (`1`) |

## What My Tests Show

| Test | Expected | Observed | Mistake it would catch |
| --- | --- | --- | --- |
| Original records | 3 exact matches | `3` in `evidence/normal.txt` (matching the 3 rows in `evidence/selected.txt`: `pass,8`, `pass,7`, `pass,2`) | Omitting `^` or `,` in `grep '^pass,'` (which would also match `pass-late,24` and give `4`), or reading the wrong input file |
| No match | 0 records | `0` (line 1 of `evidence/edge.txt`) | Counting the CSV header (`status,count`), counting an empty line, or using an overly broad pattern that matches unrelated rows |
| One added match plus a look-alike | 4 records | `4` (line 2 of `evidence/edge.txt`) | Leaving off the trailing comma in `grep '^pass,'` (matching the look-alike too and giving `5`), or overwriting `evidence/edge.txt` with `>` instead of appending with `>>` |
| Missing input | empty stdout, diagnostic on stderr, nonzero status | `evidence/stdout.txt` is empty (0 bytes); `evidence/stderr.txt` has `cat: data/missing.csv: No such file or directory`; `evidence/status.txt` has `1` | Redirecting only stdout (`>`) so errors go to the terminal, merging streams (`2>&1`) when separation is required, or checking `$?` after another command or pipeline |

## Explain the Commands

1. **Why does the comma in `grep '^WORD,'` matter?**
   `^` anchors the match to the start of the line, and `,` marks the end of the first CSV field. Together they enforce an exact match on the entire first field instead of a prefix match. Without the comma, `grep '^pass'` would also match look-alike values such as `pass-late,24` (seen in `evidence/both.txt` and `evidence/challenge.txt`).

2. **Why does `wc -l` count records here, rather than add quantities?**
   `wc -l` counts newline characters (lines), not numeric values inside the fields. Because each CSV record occupies one line (`pass,8`, `pass,7`, `pass,2` in `evidence/selected.txt`), `wc -l` outputs the number of matching records (`3` in `evidence/normal.txt`) rather than summing `8 + 7 + 2`.

3. **Where did you use `>>`, and what would `>` do instead?**
   `>>` was used to append the second line in `evidence/practice.txt` (`second observation` after `first observation`) and `evidence/edge.txt` (`4` after `0`), and `tee -a` performed an equivalent append in `evidence/tee-demo.txt` (`one more line` after `shown and saved`). Using `>` instead would truncate (overwrite) the file before writing, erasing the first line and keeping only the latest output.

4. **What does `tee` do that `>` alone does not?**
   `tee` copies standard input to both standard output (remaining visible on the terminal or passing to the next pipe stage) and one or more files at the same time, whereas `>` sends stdout only to the file. With `-a` (`tee -a`), it appends rather than overwriting, as recorded in `evidence/tee-demo.txt`.

5. **Why must `echo $?` immediately follow the command being checked?**
   `$?` holds the exit status of only the most recently executed foreground command. Running any other command in between overwrites `$?` with that intervening command's status instead of preserving `1` from the failing `cat data/missing.csv` command (saved in `evidence/status.txt`).

6. **Why can `cat missing-file | wc -l` report pipeline status `0`?**
   By default in POSIX/Bash shells (without `set -o pipefail`), a pipeline's exit status (`$?`) is the exit status of its last command (`wc -l`). When `cat missing-file` fails and prints a diagnostic to stderr, `wc -l` still receives empty input (EOF) on stdin, outputs `0`, and exits with status `0`, hiding `cat`'s failure.

## Limits and Evidence

These commands assume simple comma-separated text without quoted commas. Saved results describe one run; they do not prove every future input works or who typed a command.

Check the submission tree in the instruction: include `checkpoint.txt` and all required evidence files, including the empty `stdout.txt`. No `report.sh` is required.

- **Verified present in `lab4/`:** `checkpoint.txt` (`2`, matching the 2 rows in `evidence/checkpoint-selected.txt`), and 14 files in `evidence/` (`both.txt`, `challenge.txt`, `checkpoint-selected.txt`, `demo-error.txt`, `demo-out.txt`, `edge.txt`, `fields.txt`, `normal.txt`, `practice.txt`, `selected.txt`, `status.txt`, `stderr.txt`, `stdout.txt`, `tee-demo.txt`).
- **Remaining before submission:** Create `evidence/commands.txt` with your actual commands (one per line) and replace all `[TODO]` fields above.

## Optional Work / AI Note

- **Extra / Challenge observations from `evidence/`:**
  - `evidence/demo-out.txt` (empty) and `evidence/demo-error.txt` (`cat: data/not-present.csv: No such file or directory`) show stdout and stderr separated when reading `data/not-present.csv`.
  - `evidence/both.txt` and `evidence/challenge.txt` show stdout (the 7 CSV lines `status,count` through `ready,4`) and stderr (`cat: data/not-present.csv: ...` in `both.txt`; `cat: data/missing.csv: ...` in `challenge.txt`) combined into a single file (e.g., via `> file 2>&1` or `&> file`).
  - `evidence/practice.txt` (`first observation`, `second observation`) demonstrates overwriting (`>`) followed by appending (`>>`).
  - `evidence/tee-demo.txt` (`shown and saved`, `one more line`) demonstrates `tee` followed by `tee -a`.
  - `evidence/checkpoint-selected.txt` (`pass,10`, `pass,8`) contains 2 selected lines, matching the value `2` in `checkpoint.txt`.
- **AI Note:** `[TODO: Record any AI suggestion you tested and what you observed, if applicable.]`
