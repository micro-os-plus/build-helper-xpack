# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code)
when working with code in this repository.
It includes the rules common to all projects; the project-specific
rules are in `.claude/project.md`:

@.claude/project.md

<!--
DO NOT EDIT! Automatically generated from template file:
npm-packages-helper/templates/common/CLAUDE-liquid.md.
-->

## Project Overview

This is the **µOS++ build helper** project, part of
µOS++.

## General

- Avoid sycophantic behaviour; for all conversation, never soften criticism
  to protect the person's ego.
- If something has a flaw, say so directly.
- When the meaning of a question is uncertain, say so and ask questions
  rather than guess.
- When multiple valid answers are possible, say so and ask questions to
  identify the most appropriate one, rather than assuming a single
  correct answer.
- This applies to every response.
- Avoid running `find /` commands that search the entire filesystem, as
  this always times out.

## Language and Tone

- Use British English spelling and grammar (e.g., "behaviour", "colour",
  "organise", "analyse", "favour", "initialise", etc.).
- Maintain a professional and formal tone in all generated content.
- Avoid colloquialisms, slang, or informal expressions.
- Avoid humour, jokes, or casual remarks.
- Use clear, precise, and professional language appropriate for technical
  documentation.
- Avoid contractions (e.g., use "do not" instead of "don't").
- Use the Oxford comma in lists for clarity.
- Maintain consistency in terminology throughout the codebase.
- Prefer "folder" to "directory".

## Code Style

- Follow the existing C++ code style, with the formatting defined in
  `maintenance/config/.clang-format`.
- Use consistent naming conventions; for C and C++, the naming
  convention is snake_case.
- For C++, write nested namespaces on the same line (for example
  `namespace micro_os_plus::micro_test_plus`).

## Includes Order

- Project-specific headers.
- µOS++ headers.
- Third-party library headers.
- Standard library headers.
- Use alphabetical order within each group.
- Separate each group with a blank line.
- Enclose the whole group of includes between separator lines.

## Compiler Pragmas

When needed to silence warnings, use separate groups of pragmas for
each compiler.

Always use `__GNUC__` guards, and, if necessary, `__clang__` guards to apply
compiler-specific pragmas. Clang also defines `__GNUC__`, and warns about
the warning options it does not know, so the pragmas of the options known
only to Clang go in a `defined(__clang__)` branch, and those known only to
GCC in an `#elif defined(__GNUC__)` branch that follows it, not in a plain
`#else`, which would also apply to any other compiler. Comment each
condition with the compilers that it matches, as in the example.

```c++
#if defined(__GNUC__) // Both GCC and Clang, since Clang defines it too.
#pragma GCC diagnostic ignored "-Waggregate-return"
#endif // defined(__GNUC__)

#if defined(__clang__) // Clang only.
#pragma clang diagnostic ignored "-Wc++98-compat"
#pragma clang diagnostic ignored "-Wc++98-compat-pedantic"
#elif defined(__GNUC__) // GCC only, since Clang is handled above.
#pragma GCC diagnostic ignored "-Wredundant-tags"
#endif // defined(__clang__)
```

Enclose the whole group of pragmas between separator lines.

## Documentation

- Add comprehensive documentation comments accepted by Doxygen.
- Document all classes, member functions, data members, parameters, and
  return types.
- The declarations should be in the headers, the definitions in the `src`
  folder, and the inline definitions in the `inlines/` folders under
  `include/` (for example
  `include/micro-os-plus/<name>/inlines/<file>-inlines.h`).
- Add @details sections to all declarations and definitions.
- The @brief and @details sections are displayed sequentially, so ensure the
  @details section expands on the @brief without repeating it. The @brief
  should be a concise summary of the member's purpose, whilst the @details
  should provide a more in-depth explanation, including any relevant
  information about the implementation, usage, or edge cases.
- Document private and protected members as well.
- Keep the line length below 80 characters.
- If the code already includes documentation, review and possibly
  improve it.

## Folder Structure

- `/maintenance`: contains the project maintenance resources, which are
  not published with the package: `/maintenance/config` (the formatter
  configuration files), `/maintenance/scripts` (the maintenance scripts
  and their templates), and `/maintenance/docs` (the developer notes).

## Tool Binaries

The compiler and the other binary tools are installed in the
`build/<configuration>/xpacks/.bin` folder of each build configuration,
or in the `<project>/xpacks/.bin` folder of the project root; the
JavaScript tools are in the `node_modules/.bin` folders.

## Testing

The project has no tests.

## Reviews

When asked for one of the following reviews, follow the separate
instructions of the corresponding skill:

- a design review, or an API review:
  `.github/skills/design-review/SKILL.md`;
- a code review: `.github/skills/code-review/SKILL.md`;
- a review of the Doxygen comments:
  `.github/skills/doxygen-review/SKILL.md`;
- a consistency check: `.github/skills/consistency-check/SKILL.md`.

The review skills share the rules in `.github/skills/review-common.md`,
and all the skills read the facts of this project in
`.github/skills/project-defaults.md` (the defaults) and in
`.github/skills/project.md` (the differences of the project). Most
skills are generated from the `npm-packages-helper` templates
(`npm run generate-top-commons`), so the project-specific rules go in
`.github/skills/project.md`, or in a `project.md` file in the folder of
the skill, never in a generated `SKILL.md` (see
`.github/skills/README.md`).

## Git Commits

- When asked to commit, or to write a commit message, follow the separate
  instructions in `.github/skills/github-commit/SKILL.md`, which cover the
  commit message format, the GitHub issue references, and the closing
  comment of the GitHub issue.
- Do not commit without user review and approval.

## Issues

- When asked to open an issue, follow the separate instructions in
  `.github/skills/create-github-issue/SKILL.md`.
- After a commit with a `Fixes #N` trailer is pushed, add the closing
  comment to that GitHub issue, as described in
  `.github/skills/github-commit/SKILL.md` ("Issue Comment").

## Verbal Questions

When more input from the user is required, first ask a short version
of the question aloud, with the macOS `say` program, and only then show
the full question in the chat window (in the text of the reply, or in a
question dialog), so that the spoken question draws the attention of
the user before the text appears.
