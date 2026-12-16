# Project Rules — µOS++ build helper

This file is owned by the project; it was created from the template
`npm-packages-helper/templates/first-time/.claude/project-liquid.md`
and is never regenerated.

`CLAUDE.md` imports this file. Put here only the rules for this
project; the rules common to all projects are generated into
`CLAUDE.md` and are changed in the `npm-packages-helper` templates.
Where a rule here contradicts `CLAUDE.md`, the rule here applies.

## Project overview

The package is `build-helper`, which generates the `tests` folders of
the µOS++ projects from the Liquid templates under `templates/`. It is a
submodule of the µOS++ IIIe Suite (`helpers/tests`); the rules of the
suite are in its `.claude/project.md`.

- It generates both the IIIe tests (`rtos/tests`) and the IVe tests of
  µTest++; a change to the common templates, or to the files outside the
  `_micro-os-plus-iii` folders, affects both.
- Change the templates, never the generated files in the projects.
