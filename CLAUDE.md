# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code)
when working with code in this repository.

## Project Overview

This is **build-helper-xpack** (`@micro-os-plus/build-helper`), the
support files shared by the builds and the tests of the µOS++ projects:
the templates and the script that generate the test common files, the
CMake helper, the common Doxygen configuration, and the development
scripts. In the µOS++ IIIe Suite it is the `helpers/tests` submodule.

It contains no library code of its own. A change here is visible only
after the tests commons are regenerated in the projects that use it, so
the effect of every change must be considered for all of them. It
depends on the sibling package `@xpack/npm-packages-helper`
(`helpers/top` in the suite), whose functions it loads.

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

## Language and Tone

- Use British English spelling and grammar (e.g., "behaviour", "colour",
  "organise", "analyse", "favour", "initialise", etc.)
- Maintain a professional and formal tone in all generated content
- Avoid colloquialisms, slang, or informal expressions
- Avoid humour, jokes, or casual remarks
- Use clear, precise, and professional language appropriate for technical
  documentation
- Avoid contractions (e.g., use "do not" instead of "don't")
- Use the Oxford comma in lists for clarity
- Maintain consistency in terminology throughout the codebase
- Prefer "folder" to "directory"

## Folder Structure

- `/templates`: the Liquid templates of the files generated in the
  `tests` folder of the projects: `common/tests` (the test project, its
  CMake files, and scripts), `common/_micro-os-plus` and
  `common/_micro-os-plus-iii` (the files specific to the µOS++ editions,
  including the test platforms), `partials`, and `first-time` (files
  created once, then owned by the project)
- `/maintenance/scripts`: the generator, `generate-tests-commons.mjs`,
  and its helpers
- `/maintenance/docs`: the maintainer notes (`README-MAINTAINER.md`,
  `README-WARNINGS.md`)
- `/cmake`: the CMake helper included by the projects
  (`xpack-helper.cmake`)
- `/doxygen`: the common Doxygen configuration, themes, and pages
- `/dev-scripts`: the shell scripts (and macOS `.command` launchers) used
  during development, to update, format, and commit several projects
- `/vscode`: the shared VS Code launch configuration
- `/tests`: a minimal CMake file

## How the Templates Work

- The generator runs from the consuming project, with the
  `generate-tests-commons` npm script of its `tests/package.json`; it
  loads the processing functions of `@xpack/npm-packages-helper` by
  absolute path, derived from the location of the script.
- The naming of the templates follows that of `npm-packages-helper`
  (`-liquid`, `-merge-liquid`, and `-rawliquid` suffixes); the rules
  are in its `maintenance/scripts/scripts-helper.mjs`.
- The generated files carry a "DO NOT EDIT! Automatically generated from
  template file" header, with the path of the template.
- `package-merge-liquid.json` merges into the `package.json` of the
  tests; it pins the versions of the µOS++ packages, so a new release of
  a package is reflected here.

## Making Changes

- Change the template, never a generated file.
- When a template changes, regenerate the tests commons in at least one
  project of each edition that uses it, and read the difference.
- A change to a test platform template (`nucleo-*`, `qemu-cortex-m*`,
  `synthetic-posix`, `raspberrypi-pico`) is verified by building and
  running that platform in a project, not only by reading the output.
- Commit the template change in this repository first, then the
  regenerated files in each project, as separate commits.
- `CHANGELOG.md` is a hand-maintained release log; do not edit it unless
  asked.

## Git Commits

- When asked to commit, or to write a commit message, follow the separate
  instructions in `.claude/skills/github-commit/SKILL.md`.
- Do not commit without user review and approval.
- A GitHub issue is not mandatory for a commit of this project; refer to
  one only when it exists.

## Verbal Questions

When more input from the user is required, first ask a short version
of the question aloud, with the macOS `say` program, and only then show
the full question in the chat window (in the text of the reply, or in a
question dialog), so that the spoken question draws the attention of
the user before the text appears.
