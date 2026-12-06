# Lab 3 — Wildcards, Hard Links and Symbolic Links: individual report

> Your prediction, debrief and checkpoint answers are already saved by `oslab`; do not copy them here. The marks come from those records and your evidence files; this report is your own record of the lab.

- **Student name/ID:** `KHORN VICTOR` / `e20230078`
- **Ubuntu username:** `gic-khorn-victor`
- **My values (`oslab values lab3`):** `name = rocket`, `tag = [TODO: check oslab values lab3]`, `v1 = 666`, `v2 = 743`
- **Files:** `evidence/wildcards.txt`, `evidence/links.txt`, `evidence/replacement.txt`, `evidence/checkpoint.txt`

## What I Saw

| State | What `cat` printed for the hard link | What `cat` printed for the symbolic link | What `readlink` printed |
| --- | --- | --- | --- |
| Before the rename | `version 666` | `version 666` | `rocket-saved.txt` *(captured after repair in `evidence/links.txt`; expected pre-rename target: `rocket.txt`)* |
| After the rename, before the repair | `version 666` | `cat: missing-rocket-target.txt: No such file or directory` *(captured literally in `evidence/links.txt`; `ls -li` in this block also shows post-repair `rocket-soft.txt -> rocket-saved.txt`)* | `rocket.txt` |
| After a new file took the old name | `version 666` | `version 666` *(in `evidence/replacement.txt`, `rocket-soft.txt` already pointed to `rocket-saved.txt` from `13:33` before `rocket.txt` was created at `13:35`; before repair it would print `version 743`)* | *(not printed separately in `evidence/replacement.txt`; `ls -li` shows `rocket-soft.txt -> rocket-saved.txt`)* |
| After my repair | `version 666` | `version 666` | `rocket-saved.txt` |

- **My repair (the two commands I wrote):** `[TODO: confirm the exact two commands you ran — typically: rm rocket-soft.txt and ln -s rocket-saved.txt rocket-soft.txt]`

## Explanation

A hard link (`rocket-hard.txt`) points directly to the file's inode (`19669366`), which it shares with `rocket-saved.txt`, so renaming `rocket.txt` to `rocket-saved.txt` and creating a new `rocket.txt` does not alter `rocket-hard.txt`—it still reads `version 666` from inode `19669366`. In contrast, a symbolic link (`rocket-soft.txt`, inode `19669379`) is a separate link file that stores a target pathname (`rocket.txt` before repair) rather than an inode number. When a new `rocket.txt` containing `version 743` is created at the old name, the filesystem assigns it a new inode (`19669380`), so a symlink still targeting `rocket.txt` follows that pathname to inode `19669380` and prints `version 743` while the hard link stays bound to inode `19669366` (`version 666`). *(Note: in the currently saved `evidence/replacement.txt`, `rocket-soft.txt` had already been repaired to point to `rocket-saved.txt` at `13:33` before `rocket.txt` was created at `13:35`, so `soft:` printed `version 666` instead of `version 743`.)*

## What My Tests Do Not Prove

`cat` only prints file contents, so seeing `version 666` from two filenames does not prove whether they share the same inode (a hard link), are separate copies with identical text, or resolve through a symbolic link. Only `ls -li` (together with `readlink` for symlinks) proves the file type (`-` vs `l`), inode numbers (`19669366`, `19669379`, `19669380`), hard-link counts (`2` vs `1`), and stored symlink target.

## Plus / Challenge (only if you did them)

- **Link counts observed in `evidence/`:**
  - `evidence/links.txt` & `evidence/replacement.txt`: `rocket-hard.txt` and `rocket-saved.txt` share inode `19669366` with link count `2`; `rocket-soft.txt` (inode `19669379`) has link count `1`; the new `rocket.txt` (inode `19669380`) has link count `1`.
  - `evidence/checkpoint.txt`: `cp-tiger/garden-saved.txt` and `cp-tiger/links/hard.txt` share inode `19669389` with link count `2`; `cp-tiger/links/first.txt` (inode `19669390`, `-> ../garden-saved.txt`) and `cp-tiger/links/second.txt` (inode `19669391`, `-> first.txt`) each have link count `1`.
- **Bracket pattern (`evidence/wildcards.txt`):** `evidence/wildcards.txt` records wildcard matches (`notes/rocket12.txt`, `notes/rocket1.txt`, `notes/rocket2.txt`) and the quoted literal (`notes/*.txt`); `[TODO: add your bracket-pattern answer if you completed the bracket-pattern challenge]`.

## AI Note (optional)

`[TODO: Record one suggestion an AI tool gave you and the test you used to check it, if applicable.]`
