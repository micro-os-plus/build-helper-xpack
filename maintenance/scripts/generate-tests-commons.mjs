#!/usr/bin/env node

/*
 * This file is part of the µOS++ project (http://micro-os-plus.github.io).
 * Copyright (c) 2024-2026 Liviu Ionescu. All rights reserved.
 *
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose is hereby granted, under the terms of the MIT license.
 *
 * If a copy of the license was not distributed with this file, it can be
 * obtained from https://opensource.org/licenses/mit.
 */

// ----------------------------------------------------------------------------
// Generates (or refreshes) the tests common files of a micro-os-plus
// project, from the liquid templates in the sibling `templates` folder.
// Invoked via the consuming project's `generate-tests-commons` npm script
// (in `tests/package.json`).

import {
  chmodSync,
  constants,
  existsSync,
  readFileSync,
  rmSync,
  statSync,
  writeFileSync,
} from 'fs'
import path from 'path'
import { pathToFileURL } from 'url'
import { globSync } from 'glob'

// ----------------------------------------------------------------------------

// Note: `process.argv[1]` is not resolved through symlinks (unlike
// `fileURLToPath(import.meta.url)`), matching bash `$0` behaviour. This
// matters because `@micro-os-plus/build-helper` is typically installed as
// a symlink to a shared checkout, and both the project folder location and
// the sibling `@xpack/npm-packages-helper` package are derived from the
// invocation path, not the real script location. For the same reason, the
// helper is loaded with a dynamic import of a computed absolute path
// rather than a static relative specifier, which Node would resolve
// against the real (symlink-followed) location of this file instead.
const scriptPath = path.resolve(process.argv[1])
const scriptName = path.basename(scriptPath)
const scriptFolderPath = path.dirname(scriptPath)

// Runs as
// .../tests/node_modules/@micro-os-plus/build-helper/maintenance/scripts/generate-tests-commons.mjs
const nodeModulesFolderPath = path.dirname(
  path.dirname(path.dirname(path.dirname(scriptFolderPath)))
)
const npmHelperMaintenanceScriptsPath = path.join(
  nodeModulesFolderPath,
  '@xpack',
  'npm-packages-helper',
  'maintenance',
  'scripts'
)

const {
  parseOptions,
  checkIfShouldIgnorePath,
  prepareToPaths,
  computeContext,
  ExpectedError,
  substitute,
  processFile,
} = await import(
  pathToFileURL(
    path.join(npmHelperMaintenanceScriptsPath, 'scripts-helper.mjs')
  ).href
)

// ----------------------------------------------------------------------------

const templatesFolderPath = path.join(
  path.dirname(path.dirname(scriptFolderPath)),
  'templates'
)
const partialsFolderPath = path.join(templatesFolderPath, 'partials')

// ----------------------------------------------------------------------------

// Removes the destination folder corresponding to a template folder
// named `_common`, replacing the `--remove-folder` branch of the bash
// `process-template-item.sh` script.
const removeCommonFolder = (relativeFolderPath, projectFolderPath, options) => {
  if (checkIfShouldIgnorePath(relativeFolderPath, options.acceptedPath)) {
    return
  }

  const fromRelativeFolderPath = relativeFolderPath.replace(/^\.\//, '')
  const fromAbsoluteFolderPath = path.join(
    templatesFolderPath,
    'common',
    fromRelativeFolderPath
  )
  if (!statSync(fromAbsoluteFolderPath).isDirectory()) {
    throw new ExpectedError(`${fromRelativeFolderPath} not a folder`)
  }

  // Note: unlike prepareToPaths(), _micro-os-plus is intentionally not
  // substituted here, matching the original bash behaviour.
  const toRelativeFolderPath = relativeFolderPath
    .replace('/_xpack/', '/')
    .replace('/_xpack-dev-tools/', '/')
    .replace(/^\.\//, '')
  const toAbsoluteFolderPath = path.join(
    projectFolderPath,
    toRelativeFolderPath
  )

  if (existsSync(toAbsoluteFolderPath)) {
    console.log(`rm ${toRelativeFolderPath}`)
    if (!options.doDryRun) {
      rmSync(toAbsoluteFolderPath, { recursive: true, force: true })
    }
  }
}

// Removes the destination file corresponding to a template item, replacing
// the `--remove` branch of the bash `process-template-item.sh` script.
const removeTemplateItem = (relativeFilePath, projectFolderPath, options) => {
  if (checkIfShouldIgnorePath(relativeFilePath, options.acceptedPath)) {
    return
  }

  const { fromRelativeFilePath, toRelativeFilePath, toAbsoluteFilePath } =
    prepareToPaths(relativeFilePath, projectFolderPath)

  if (path.basename(fromRelativeFilePath) === '.DS_Store') {
    console.log(`${fromRelativeFilePath} ignored`) // Skip macOS specifics.
    return
  }

  if (existsSync(toAbsoluteFilePath)) {
    console.log(`removing: ${toRelativeFilePath}`)
    if (!options.doDryRun) {
      rmSync(toAbsoluteFilePath, { force: true })
    }
  }
}

// Copies, or renders and copies, a single template item to its
// destination, replacing the default branch of the bash
// `process-template-item.sh` script. Unlike the org-level
// `process-top-template-item.sh`, there are currently no destination
// paths to skip for the micro-os-plus tests templates.
const processTemplateItem = (relativeFilePath, projectFolderPath, params) => {
  const {
    context,
    options,
    doForce,
    fromAbsoluteFolderPath,
    substitutionPrefix,
  } = params

  if (checkIfShouldIgnorePath(relativeFilePath, options.acceptedPath)) {
    return
  }

  const { fromRelativeFilePath, toRelativeFilePath, toAbsoluteFilePath } =
    prepareToPaths(relativeFilePath, projectFolderPath)

  if (path.basename(fromRelativeFilePath) === '.DS_Store') {
    console.log(`${fromRelativeFilePath} ignored`) // Skip macOS specifics.
    return
  }

  // Duplicate, already present in processFile().
  // if (existsSync(toAbsoluteFilePath) && !doForce) {
  //   console.log(`already present: ${toRelativeFilePath}`)
  //   return
  // }

  // --------------------------------------------------------------------------
  // Compute exclusions.

  const skipPages = ['.gitkeep']

  if (context.testsConfig.skipMeson) {
    skipPages.push('tests/meson/common-options-library/meson.build')
    skipPages.push('tests/meson/define-executables/meson.build')
    skipPages.push('tests/meson/enable-all-warnings/meson.build')
    skipPages.push('tests/meson/project-definitions/meson.build')
    skipPages.push('tests/meson/toolchains/aarch64-none-elf-gcc-darwin.ini')
    skipPages.push('tests/meson/toolchains/aarch64-none-elf-gcc-linux.ini')
    skipPages.push('tests/meson/toolchains/aarch64-none-elf-gcc.ini')
    skipPages.push('tests/meson/toolchains/aarch64-none-elf-gcc-win32.ini')
    skipPages.push('tests/meson/toolchains/arm-none-eabi-gcc-darwin.ini')
    skipPages.push('tests/meson/toolchains/arm-none-eabi-gcc-linux.ini')
    skipPages.push('tests/meson/toolchains/arm-none-eabi-gcc.ini')
    skipPages.push('tests/meson/toolchains/arm-none-eabi-gcc-win32.ini')
    skipPages.push('tests/meson/toolchains/clang-darwin.ini')
    skipPages.push('tests/meson/toolchains/clang-linux.ini')
    skipPages.push('tests/meson/toolchains/clang.ini')
    skipPages.push('tests/meson/toolchains/clang-win32.ini')
    skipPages.push('tests/meson/toolchains/gcc-darwin.ini')
    skipPages.push('tests/meson/toolchains/gcc-linux.ini')
    skipPages.push('tests/meson/toolchains/gcc.ini')
    skipPages.push('tests/meson/toolchains/gcc-win32.ini')
    skipPages.push('tests/meson/toolchains/riscv-none-elf-gcc-darwin.ini')
    skipPages.push('tests/meson/toolchains/riscv-none-elf-gcc-linux.ini')
    skipPages.push('tests/meson/toolchains/riscv-none-elf-gcc.ini')
    skipPages.push('tests/meson/toolchains/riscv-none-elf-gcc-win32.ini')
  }

  if (context.testsConfig.skipXcdl) {
    // The xcdl folder of the tests, and the xcdl folders of the platforms.
    if (
      toRelativeFilePath.startsWith('tests/xcdl/') ||
      /^tests\/platforms\/[^/]+\/xcdl\//.test(toRelativeFilePath)
    ) {
      skipPages.push(toRelativeFilePath)
    }
  }

  if (skipPages.includes(toRelativeFilePath)) {
    console.log(`skipped: ${toRelativeFilePath}`)
    return
  }

  // --------------------------------------------------------------------------

  processFile({
    context,
    fromAbsoluteFolderPath,
    partialsFolderPath,
    fromRelativeFilePath,
    toRelativeFilePath,
    toAbsoluteFilePath,
    substitutionPrefix,
    doForce,
    doDryRun: options.doDryRun,
  })
}

// Returns the name segment following a prefix (like `tests/platforms/`) in a
// relative path, or undefined if the path does not contain the prefix.
const nameAfter = (relativeFilePath, marker) => {
  const index = relativeFilePath.indexOf(marker)
  if (index === -1) {
    return undefined
  }
  const rest = relativeFilePath.slice(index + marker.length)
  return rest.split('/')[0]
}

// Tells whether a template must be processed: the templates of the platforms
// and of the devices only if the platform, or the device, is included in the
// configuration of the project; all the others always.
const isIncluded = (relativeFilePath, testsConfig) => {
  if (relativeFilePath.includes('platforms')) {
    const platformName = nameAfter(relativeFilePath, 'tests/platforms/')
    return testsConfig.platforms.includes(platformName)
  }
  const deviceName = nameAfter(relativeFilePath, 'tests/devices/')
  if (deviceName !== undefined) {
    return (testsConfig.devices ?? []).includes(deviceName)
  }
  return true
}

// ----------------------------------------------------------------------------

// Empties, in the tests package.json, the sections that the template
// (package-merge-liquid.json) recreates entirely, so that the renamed or
// removed entries, which the deep merge would otherwise keep, disappear:
// `scripts`, `xpack.actions`, and `xpack.buildConfigurations`. The
// objects are kept, so that their position in the file is preserved. The
// dependencies and `xpack.properties` hold entries added by the projects,
// and are not touched.
const cleanTestsPackageJson = ({ testsFolderPath, doDryRun }) => {
  const packageJsonPath = path.join(testsFolderPath, 'package.json')
  if (!existsSync(packageJsonPath)) {
    return
  }
  const json = JSON.parse(readFileSync(packageJsonPath, 'utf8'))

  const sections = [
    json.scripts,
    json.xpack?.actions,
    json.xpack?.buildConfigurations,
  ]
  for (const section of sections) {
    for (const key of Object.keys(section ?? {})) {
      delete section[key]
    }
  }

  console.log('package.json, emptied the sections that are regenerated')

  if (doDryRun) {
    return
  }

  const mode = statSync(packageJsonPath).mode
  chmodSync(packageJsonPath, mode | constants.S_IWUSR)
  writeFileSync(packageJsonPath, `${JSON.stringify(json, undefined, 2)}\n`)
  chmodSync(packageJsonPath, mode)
}

const main = () => {
  const argv = process.argv.slice(2)

  // Parse --init, --dry-run, --quiet, --micro-os-plus.
  const options = parseOptions(argv)

  if (!options.isMicroOsPlus && !options.isMicroOsPlusIII) {
    console.log('Unsupported configuration...')
    return 1
  }

  // The script is invoked via the following tests npm script:
  // "generate-tests-commons": "node node_modules/@micro-os-plus/build-helper/maintenance/scripts/generate-tests-commons.mjs"
  const currentFolderPath = path.dirname(
    path.dirname(path.dirname(path.dirname(path.dirname(scriptFolderPath))))
  )
  const projectFolderPath = path.dirname(currentFolderPath)
  const testsFolderPath = path.join(projectFolderPath, 'tests')

  let templatesRelativeFolderPath = templatesFolderPath.startsWith(
    `${projectFolderPath}/`
  )
    ? templatesFolderPath.slice(projectFolderPath.length + 1)
    : templatesFolderPath
  templatesRelativeFolderPath = templatesRelativeFolderPath.replace(
    /^.*?node_modules\/@xpack\//,
    ''
  )
  templatesRelativeFolderPath = templatesRelativeFolderPath.replace(
    /^.*?node_modules\/@micro-os-plus\//,
    ''
  )

  // --------------------------------------------------------------------------

  // Process package.json files and leave results in the context object.
  const context = computeContext({
    projectFolderPath,
    testsFolderPath,
    options,
  })

  // --------------------------------------------------------------------------

  if (options.doDryRun) {
    console.log()
    console.log('Dry run!')
  }

  // --------------------------------------------------------------------------

  if (options.doInit) {
    substitute({
      context,
      fromAbsoluteFolderPath: path.join(
        templatesFolderPath,
        'common',
        '_micro-os-plus',
        'tests'
      ),
      partialsFolderPath,
      fromRelativeFilePath: 'package-merge-liquid.json',
      toAbsoluteFilePath: path.join(testsFolderPath, 'package.json'),
      substitutionPrefix: '',
      doDryRun: options.doDryRun,
    })
  } else {
    console.log()
    console.log(`Processing template from ${templatesFolderPath}...`)
    console.log()
    console.log('Common files, cleanups...')

    const commonFolderPath = path.join(templatesFolderPath, 'common')
    // Preliminary pass to remove _common folders. It might not be used:
    // the templates have no `_common` folder at present.
    const commonDirs = globSync('**/_common', {
      cwd: commonFolderPath,
      dot: true,
    })
      .filter((entry) =>
        statSync(path.join(commonFolderPath, entry)).isDirectory()
      )
      .sort()

    for (const relativeFolderPath of commonDirs) {
      removeCommonFolder(`./${relativeFolderPath}`, projectFolderPath, options)
    }

    if (options.doClean) {
      cleanTestsPackageJson({ testsFolderPath, doDryRun: options.doDryRun })
    }

    console.log()
    console.log('Common files, overridden...')

    const commonSubstitutionPrefix = `${templatesRelativeFolderPath}/common`

    const commonFiles = globSync('**/*', {
      cwd: commonFolderPath,
      dot: true,
      nodir: true,
    }).sort()

    for (const relativeFilePath of commonFiles) {
      const item = `./${relativeFilePath}`

      // Process the templates specific to a platform or to a device only if
      // it is included in the configuration.
      if (isIncluded(item, context.testsConfig)) {
        processTemplateItem(item, projectFolderPath, {
          context,
          options,
          doForce: true,
          fromAbsoluteFolderPath: commonFolderPath,
          substitutionPrefix: commonSubstitutionPrefix,
        })
      }
    }

    console.log()
    console.log('First time proposals...')
    console.log()

    const firstTimeFolderPath = path.join(templatesFolderPath, 'first-time')
    const firstTimeSubstitutionPrefix = `${templatesRelativeFolderPath}/first-time`

    const firstTimeFiles = globSync('**/*', {
      cwd: firstTimeFolderPath,
      dot: true,
      nodir: true,
    }).sort()

    for (const relativeFilePath of firstTimeFiles) {
      const item = `./${relativeFilePath}`
      if (isIncluded(item, context.testsConfig)) {
        processTemplateItem(item, projectFolderPath, {
          context,
          options,
          doForce: false,
          fromAbsoluteFolderPath: firstTimeFolderPath,
          substitutionPrefix: firstTimeSubstitutionPrefix,
        })
      }
    }
  }

  console.log()
  console.log(`'${scriptName} ${argv.join(' ')}' done`)

  return 0
}

// ----------------------------------------------------------------------------

try {
  process.exitCode = main()
} catch (err) {
  if (err instanceof ExpectedError) {
    console.error(err.message)
    process.exitCode = 1
  } else {
    console.error(err.stderr?.trim() || err.message || err)
    process.exitCode = 2
  }
}

// ----------------------------------------------------------------------------
