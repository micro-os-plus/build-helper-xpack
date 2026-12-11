[![license](https://img.shields.io/github/license/micro-os-plus/build-helper-xpack)](https://github.com/micro-os-plus/build-helper-xpack/blob/master/LICENSE)
[![GitHub issues](https://img.shields.io/github/issues/micro-os-plus/build-helper-xpack.svg)](https://github.com/micro-os-plus/build-helper-xpack/issues/)
[![GitHub pulls](https://img.shields.io/github/issues-pr/micro-os-plus/build-helper-xpack.svg)](https://github.com/micro-os-plus/build-helper-xpack/pulls)

# Maintainer info

## Project repository

The project is hosted on GitHub:

- <https://github.com/micro-os-plus/build-helper-xpack.git>

All the development is done in the `master` branch. To clone it, run the
following commands in a terminal (on Windows use the _Git Bash_ console):

```sh
rm -rf ~/Work/micro-os-plus/build-helper-xpack.git && \
mkdir -p ~/Work/micro-os-plus && \
git clone \
  https://github.com/micro-os-plus/build-helper-xpack.git \
  ~/Work/micro-os-plus/build-helper-xpack.git
```

To link it to the central xPack store:

```sh
xpm link -C ~/Work/micro-os-plus/build-helper-xpack.git
```

## Prerequisites

A recent [xpm](https://xpack.github.io/xpm/), which is a portable
[Node.js](https://nodejs.org/) command line application.

## Generated files

Some of the files of this project are generated from the templates of
`npm-packages-helper`; do not edit them. How to link the helper and
regenerate them is described in
[`README-TOP-COMMONS.md`](README-TOP-COMMONS.md).

Do not confuse them with the templates of this project, in `templates/`,
which are rendered by this project into the `tests` folders of other
projects, as described in the top [`README.md`](../../README.md).

## How to make new releases

### Release schedule

There are no fixed releases.

### Check Git

In the `micro-os-plus/build-helper-xpack` Git repo:

- switch to the `master` branch
- check that there are no uncommitted changes, and that the branch is up to
  date with `origin`

There is no need to add a tag here; it will be added when the release is created.

### Increase the version

Update the `package.json` file: set the version of the next release, with
the `-pre` suffix, for example `6.0.0-pre`; the final version is set later,
by `npm version` (see below).

A major version is required when the generated files are no longer
compatible with the projects that use them (see "Change log - incompatible
changes" in the top `README.md`).

### Fix possible open issues

Check GitHub issues and pull requests:

- <https://github.com/micro-os-plus/build-helper-xpack/issues/>

and fix them; assign them to a milestone (like `6.0.0`).

### Test

Test the templates, before the release:

- run `xpm run install-ci` and `xpm run test-ci`, which configure the CMake
  project in `tests/`
- link the helper into at least one project of each kind (the RTOS tests,
  generated with `--micro-os-plus-iii`, and the µTest++ tests, generated
  with `--micro-os-plus`), run `npm run generate-tests-commons` in their
  `tests` folders, and check that the generated files build and that the
  tests pass; see the top `README.md` for the commands
- commit the regenerated files in those projects separately, in their own
  repositories

### Update the `README*.md` files

Update the following files to reflect the changes
related to the new version:

- `README-MAINTAINER.md`
- `README.md`; in a major version, add the incompatible changes to the
  "Change log - incompatible changes" section

### Update `CHANGELOG.md`

- run `npm run update-changelog`, which adds to `CHANGELOG.md` the commits
  more recent than the latest one already listed, as `- <hash> <subject>`
  items, under a `## <date>` heading
- open the `CHANGELOG.md` file, and check if all previous fixed issues are
  in; edit the items if needed
- commit with a message like _prepare v6.0.0_

The commit created by `npm version` (see below) is listed in the next run,
as the item that marks the release.

### Push changes

- commit and push

### Commit the new version

- select the `master` branch
- commit all changes
- `npm version 6.0.0`
- the `postversion` npm script pushes the branches and the tags (via
  `git push origin --all` and `git push origin --tags`)

The GitHub workflow `test-ci.yml` runs only on the `xpack` and
`xpack-development` branches, so it does not run on `master`; the tests of
the "Test" section must be run locally.
