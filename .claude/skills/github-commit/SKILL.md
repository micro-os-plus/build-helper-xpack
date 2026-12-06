---
name: github-commit
description: 'Prepare and create a git commit in the build-helper-xpack repository (micro-os-plus/build-helper-xpack), following its commit message conventions. A GitHub issue is optional. Use when the user asks to "commit", "make a commit", or to write a commit message for the current changes.'
argument-hint: 'Optional: the GitHub issue number (#N), if there is one'
---

# Commit — build-helper-xpack

## When to Use

- The user asks to commit the current changes, or a subset of them.
- The user asks for a commit message for the staged or unstaged changes.

Commits are made on the branch that is currently checked out. Do not
switch branches, push, tag, or amend unless the user asks.

## GitHub Issues

A GitHub issue is **not** mandatory. Most commits of this project have
none, and the user does not have to give a number.

- Do not ask for an issue number, and do not offer to create an issue.
- If the user gives a number, or the change obviously completes an open
  issue that the user mentioned, refer to it as described under
  "Subject" and "Trailers".
- Post a closing comment to an issue only when the user asks for it, and
  not when the user says "no gh"; never close the issue.

## Procedure

1. **Inspect the working tree.** Run `git status` and `git diff` (and
   `git diff --cached` if anything is staged). Identify which changes
   belong to this commit. If something is staged, commit exactly the
   staged files, unless the user says otherwise; the working tree often
   has unrelated changes, which must not be included.
2. **Check the change.** The project has no automated tests. For a
   template or a script change, read the diff for mistakes, and say what
   was not verified (for example, that the templates were not rendered
   in a consuming project). Do not claim in the message what was not
   checked.
3. **Draft the message** (see "Message Format") and write it to a file
   in the scratchpad folder.
4. **Show the user** the list of files and the message, unless the user
   has already asked to commit the staged files, in which case commit
   and report the message afterwards.
5. **Commit** the approved files, by name, with the message file:

   ```sh
   git commit -F <scratchpad>/commit-message.txt
   ```

   If nothing is staged, stage only the approved files, by name (no
   `git add -A` or `git add .`). Do not skip the hooks.
6. **Report** the short hash and subject, with
   `git log -1 --format='%h %s'`, and anything left uncommitted.

## Message Format

### Subject

The subjects follow the history of the repository: an optional prefix,
then a summary in lower case, `[<prefix>: ]<summary>`.

- The prefix is the name of the file, or of the folder, that the change
  is limited to (`package.json: add xpack.minimumXpmRequired`). When the
  change touches several unrelated places, there is no prefix. When a
  GitHub issue is given, the prefix is `#N` instead
  (`#12: fix the quoting of the platform names`).
- The summary starts with a lower-case letter, unless its first word has
  a fixed case (`CHANGELOG`, `README`, an identifier or a file name).
- It is in the imperative mood and describes the change, not the problem.
- At most 50 characters when possible; up to 72 when a long path is the
  prefix. No period at the end, and no backticks.
- No type prefixes (`fix:`, `feat:`).

Examples from the history:

- `package-merge-liquid.json: add the iii devices-qemu-cortexm xpack`
- `templates/common/tests: use the iii tests xpack`

### Body

Messages are usually short: the subject alone is enough for a small
or obvious change, and one or two lines of body are enough for most
others. Only a large commit (many files, a change of behaviour, or
decisions that are not obvious from the diff) needs a longer text; do
not pad the body to look thorough.

When there is a body, separate it from the subject by a blank line, wrap
it at 72 characters, and write it in British English, formal, with no
contractions and with the Oxford comma. Identifiers, files, and options
are written plainly, without backticks. Explain what and why, not how.
A long body usually has up to three short paragraphs:

1. the previous state, in the past tense, and why it was a problem;
2. the change, in the imperative, and the decisions that are not obvious
   from the diff;
3. what was verified, and what was not.

Do not state in the body what was not checked as if it were verified.

### Trailers

After the body, separated by a blank line:

- `Fixes #N`, only if a GitHub issue was given and this commit completes
  it;
- the attribution trailer required by the agent's environment, if any
  (for example `Co-Authored-By: ...`), copied exactly as given there, as
  the last line.

## Generated Files

The files that carry a "DO NOT EDIT! Automatically generated from
template file" header are generated; they are changed in their template.
A commit that changes a template does not include the regenerated
files, which are committed in the projects that use them.

## Files Not to Commit

Do not commit `node_modules/`, `package-lock.json` files that the user
did not stage, scratch files, or files with secrets.
