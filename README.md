[![GitHub package.json version](https://img.shields.io/github/package-json/v/micro-os-plus/build-helper-xpack)](https://github.com/micro-os-plus/build-helper-xpack/blob/master/package.json)
[![GitHub tag (latest by date)](https://img.shields.io/github/v/tag/micro-os-plus/build-helper-xpack)](https://github.com/micro-os-plus/build-helper-xpack/tags/)
[![npm (scoped)](https://img.shields.io/npm/v/@micro-os-plus/build-helper.svg?color=blue)](https://www.npmjs.com/package/@micro-os-plus/build-helper/)
[![license](https://img.shields.io/github/license/micro-os-plus/build-helper-xpack)](https://github.com/micro-os-plus/build-helper-xpack/blob/master/LICENSE)
[![Test on Push](https://github.com/micro-os-plus/build-helper-xpack/actions/workflows/test-ci.yml/badge.svg)](https://github.com/micro-os-plus/build-helper-xpack/actions/workflows/test-ci.yml)

# µOS++ Build Helper

This project generates the `tests` folders of the µOS++ projects, from
Liquid templates, so that all the projects share the same test
platforms, CMake configurations, scripts, and `xpm` actions.

It is a development tool, addressed to those who maintain the µOS++
subprojects (the RTOS, the architecture ports, the devices, and µTest++).
Applications that use µOS++ do not need it, and do not depend on it.

The project is hosted on GitHub as
[micro-os-plus/build-helper-xpack](https://github.com/micro-os-plus/build-helper-xpack).

For the release procedure, see the
[README-MAINTAINER](maintenance/docs/README-MAINTAINER.md) file.

## What it generates

The generator renders the files under `templates/` into the `tests` folder
of the project that runs it:

- `templates/common/tests/`: the files common to all projects, such as
  `CMakeLists.txt`, the CMake helpers, the scripts, and the
  `package.json` of the tests (merged with the existing one);
- `templates/common/_micro-os-plus/tests/` and
  `templates/common/_micro-os-plus-iii/tests/`: the files specific to each
  kind of project, mainly the platforms (`tests/platforms/<name>`), with
  their startup code, device libraries, and linker scripts, and, for some
  of the µOS++ IIIe platforms, the devices (`tests/devices/<name>`);
- `templates/first-time/`: the files created only the first time, which
  the project is then free to edit;
- `templates/partials/`: the fragments included by the other templates.

The generated files carry a `DO NOT EDIT!` notice that names the template;
a problem in such a file is fixed in the template, here, and the file is
regenerated, never edited in place.

The two kinds of project are selected by the option given to the
generator:

| Option                | Templates            | Used by                                                              |
| --------------------- | -------------------- | -------------------------------------------------------------------- |
| `--micro-os-plus`     | `_micro-os-plus`     | the projects shared by µOS++ IIIe and the future µOS++ IVe (µTest++) |
| `--micro-os-plus-iii` | `_micro-os-plus-iii` | the µOS++ IIIe projects (the RTOS)                                   |

## Usage

The helper is not installed in the projects; it is cloned once, and linked
into the `tests` folder of each project that uses it.

Clone the repository, and link it to the central xPack store and to the npm
global folder (the generator also needs
[npm-packages-helper](https://github.com/xpack/npm-packages-helper), linked
the same way):

```sh
git clone https://github.com/micro-os-plus/build-helper-xpack.git \
  ~/Work/micro-os-plus/build-helper-xpack.git
(cd ~/Work/micro-os-plus/build-helper-xpack.git; npm install; npm link)
```

In the `tests` folder of the project, link the helpers, and run the
generator, through the `package.json` scripts of the project:

```sh
npm run npm-link-helpers
npm run generate-tests-commons
```

The `generate-tests-commons` script of a project runs
`maintenance/scripts/generate-tests-commons.mjs` with the option of its kind,
for example:

```json
"generate-tests-commons": "node node_modules/@micro-os-plus/build-helper/maintenance/scripts/generate-tests-commons.mjs --micro-os-plus-iii"
```

The generator reads the configuration of the project from
`tests/config/tests-templates.json` (or from the `testsConfig` property of
`tests/package.json`):

- `platforms` - the platforms whose folders are generated;
- `devices` - the devices whose folders are generated (`tests/devices/<name>`,
  used by some of the µOS++ IIIe platforms); optional;
- `tests` - the test applications whose libraries are defined in the
  generated CMake files;
- `hasUnitCommon`, `hasFootprintBenchmarks`, `skipMeson`, and `skipXcdl` -
  the optional parts.

The `boards` and `boardConfigurations` lists are not yet read by the
generator; they are kept for a planned use, and must be kept in step with
the `configs-boards` property of `tests/package.json` by hand.

To preview the changes without writing the files, add the `--dry-run`
option.

## Developer info

- the templates are in `templates/`;
- the generator and the formatters are in `maintenance/scripts/`; the
  formatter actions of `package.json` skip `templates/`, since the
  templates are not valid source files before they are rendered;
- the folders `cmake/`, `dev-scripts/`, `doxygen/`, and `vscode/` hold
  older material, used by other projects, which is not part of the
  generated tests;
- the project is tested by `xpm run test-ci`, which configures the
  CMake project in `tests/`.

After a change to a template, regenerate the `tests` folder of at least one
project of each kind, build it, and check the result with the tests of that
project, before committing; then regenerate the other projects.

## Branches

All the development is done in the `master` branch.

## Change log - incompatible changes

According to [semver](https://semver.org) rules:

> Major version X (X.y.z | X > 0) MUST be incremented if any
> backwards incompatible changes are introduced to the public API.

For this project, the public API is the set of files that the generator
writes in the `tests` folder of a project, and the options that it accepts.

The incompatible changes, in reverse chronological order,
are:

- v6.x: the test platforms of the STM32CubeMX devices use
  the `@micro-os-plus/device-stm32*-cubemx` xPacks, instead of their own
  copies of the CubeMX code; the generated `package.json` files no longer
  have the `git-pull-helper` script
- v5.x: add the `--micro-os-plus-iii` option and the µOS++ IIIe templates;
  the generated tests use the µOS++ IIIe tests and devices xPacks; remove
  the `xcdl-export` script and the `CMakeLists-rawliquid.txt` and
  `meson-rawliquid.build` templates from the generated tests
- v4.x: the generator is a Node.js script (`generate-tests-commons.mjs`),
  instead of the bash script; the platform build files are generated from
  the common templates
- v3.x: the support code (the CMake and Meson helpers and toolchain files)
  moved from this project into the templates, and is generated in the `tests`
  folder of each project
- v2.x: add `xpack_` prefix
- v1.x: initial version

The complete list of changes, including the compatible ones, with the commits
that made them, is in [CHANGELOG.md](CHANGELOG.md).

## License

Unless otherwise stated, the content is released under the terms of the
[MIT License](https://opensource.org/licenses/mit),
with all rights reserved to
[Liviu Ionescu](https://github.com/ilg-ul).
