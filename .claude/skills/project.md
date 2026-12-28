# Project Facts for the Skills — µOS++ build helper

This file is owned by the project; it was created once from the
template `npm-packages-helper/templates/first-time/.claude/skills/project-liquid.md`, and it is never regenerated.

The skills in `.github/skills/` read the facts of the project from
`.github/skills/project-defaults.md` (generated, with the defaults for
the organisation and the project) and from this file. Add below, under
the same heading, only what differs from the default: the text of a
heading extends the default, or overrides it where the two disagree (a
heading that says "None", or "Not applicable", removes the default). A
heading that is absent keeps the default. The headings are: Tests,
Probes, Generated Files, Files Not to Commit, Review
Documents, Breaking Changes, Documentation Updates, and Paths
(see `.github/skills/README.md`).

A skill folder may also have its own `project.md`, for the rules of that
skill only; it takes precedence over this file.

## Tests

This overrides the default.

- The package has no tests of its own; after a change to a template,
  regenerate with `npm run generate-tests-commons` in the `tests` folder
  of each affected project, check the difference, and build at least one
  configuration of each.

## Header Guards

In the µOS++ IIIe templates, this overrides the rule of the review skills
(the path relative to `include/`), since each platform and each device
has headers with the same names:

- the headers of a platform use `PLATFORM_<PLATFORM>_<FILE>_H_` (for
  example `PLATFORM_NUCLEO_F411RE_LED_GREEN_H_`);
- the headers of a device use `DEVICE_<DEVICE>_<FILE>_H_` (for example
  `DEVICE_STM32F411RE_SYSTEM_CLOCK_H_`);
- `<PLATFORM>` and `<DEVICE>` are the names of the folders in
  `tests/platforms` and in `tests/devices`, and `<FILE>` is the name of
  the file, without its folder;
- the SEGGER configuration headers keep the guards of the vendor.
