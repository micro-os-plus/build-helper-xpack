/*
 * DO NOT EDIT! Automatically generated from template file:
 * npm-packages-helper/templates/common/maintenance/scripts/cmake-format-liquid.mjs
 *
 * This file is part of the µOS++ project (https://micro-os-plus.github.io/).
 * Copyright (c) 2026 Liviu Ionescu. All rights reserved.
 *
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose is hereby granted, under the terms of the MIT license.
 *
 * If a copy of the license was not distributed with this file, it can be
 * obtained from https://opensource.org/licenses/mit.
 */

// ----------------------------------------------------------------------------

// pip3 install --user cmakelang pyyaml

import { execFileSync, spawnSync } from 'child_process'
import path from 'path'
import { parseArgs } from 'util'
import { globSync } from 'glob'

// Usage: node cmake-format-liquid.mjs [--skip] [--ignore <glob>]... [<glob>...]
//
// --ignore <glob>  Exclude files matching the glob; may be repeated.
//                  Added to the default ignore list.
// --skip           Do nothing and exit successfully.
// <glob>...        Files to format; when present, replaces the default list.

const commandLine = [
  'node',
  path.relative(process.cwd(), process.argv[1]),
  ...process.argv.slice(2),
].join(' ')

// ----------------------------------------------------------------------------

const main = () => {
  const usage =
    'Usage: node cmake-format.mjs [--skip] [--ignore <glob>]... [<glob>...]'

  let parsed
  try {
    parsed = parseArgs({
      options: {
        ignore: { type: 'string', multiple: true },
        skip: { type: 'boolean' },
      },
      allowPositionals: true,
    })
  } catch (err) {
    console.error(`Error: ${err.message}`)
    console.error(usage)
    return 1
  }
  const { values, positionals } = parsed

  if (values.skip) {
    console.log('Skipped by configuration, no files to process.')
    console.log(`\n'${commandLine}' done`)
    return 0
  }

  const pyUserBase = execFileSync('python3', ['-m', 'site', '--user-base'], {
    encoding: 'utf8',
  }).trim()
  const cmakeFormatPath = path.join(pyUserBase, 'bin', 'cmake-format')

  const version = execFileSync(cmakeFormatPath, ['--version'], {
    encoding: 'utf8',
  }).trim()
  console.log(`cmake-format ${version}`)

  const defaultPatterns = ['**/CMakeLists.txt', '**/*.cmake']

  const patterns = positionals.length ? positionals : defaultPatterns

  const defaultIgnore = [
    '**/build/**',
    '**/xpacks/**',
    '**/node_modules/**',
    // Project specific ignores, like the following, should be added to
    // `cmakeFormatIgnore` in config/top-templates.json.
    // '**/benchmarks-frameworks/**',
    // '**/stm32cubemx/**',
    // '**/CMSIS/**',
    // '**/Device/**',
  ]

  const ignore = [...defaultIgnore, ...(values.ignore ?? [])]

  console.log()
  console.log(`patterns: ${patterns.join(' ')}`)
  console.log(`ignore: ${ignore.join(' ')}`)

  const files = globSync(patterns, { ignore })

  // Without files, cmake-format would try to read from stdin.
  if (files.length === 0) {
    console.error('No files matched the patterns, nothing to format.')
    return 1
  }

  const args = [
    '--config-file',
    'maintenance/config/.cmake-format.py',
    '--in-place',
    ...files,
  ]

  console.log()
  console.log(`[${cmakeFormatPath} ${args.join(' ')}]`)

  const result = spawnSync(cmakeFormatPath, args, { stdio: 'inherit' })

  if (result.error) {
    console.error(
      `Error: cannot run ${cmakeFormatPath}: ${result.error.message}`
    )
    return 2
  }

  if (result.status !== 0) {
    return result.status ?? 1
  }

  console.log(`\n'${commandLine}' done`)
  return 0
}

// ----------------------------------------------------------------------------

try {
  process.exitCode = main()
} catch (err) {
  console.error(err.stderr?.trim() || err.message || err)
  process.exitCode = 2
}

// ----------------------------------------------------------------------------
