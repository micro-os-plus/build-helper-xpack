/*
 * DO NOT EDIT! Automatically generated from template file:
 * npm-packages-helper/templates/common/maintenance/scripts/clang-format-liquid.mjs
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

import { spawnSync } from 'child_process'
import path from 'path'
import { parseArgs } from 'util'
import { globSync } from 'glob'

// Usage: node clang-format-liquid.mjs [--skip] [--ignore <glob>]... [<glob>...]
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
    'Usage: node clang-format.mjs [--skip] [--ignore <glob>]... [<glob>...]'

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

  const defaultIgnore = [
    '**/node_modules/**',
    '**/xpacks/**',
    '**/build/**',
    // Project specific ignores, like the following, should be added to
    // `clangFormatIgnore` in config/top-templates.json.
    // '**/benchmarks-frameworks/**',
    // '**/stm32cubemx/**',
    // '**/CMSIS/**',
    // '**/Device/**',
  ]

  const defaultPatterns = [
    '{include,src}/**/*.{cpp,c,h}',
    'tests/sources/**/{include,src}/**/*.{cpp,c,h}',
    'tests/platforms/*/{include,src}/**/*.{cpp,c,h}',
    'tests/platforms/*/device/{include,src}/**/*.{cpp,c,h}',
  ]

  const globOptions = {
    ignore: [...defaultIgnore, ...(values.ignore ?? [])],
  }

  const patterns = positionals.length ? positionals : defaultPatterns

  console.log()
  console.log(`patterns: ${patterns.join(' ')}`)
  console.log(`ignore: ${globOptions.ignore.join(' ')}`)

  const files = patterns.flatMap((pattern) => globSync(pattern, globOptions))

  // Without files, clang-format would try to read from stdin.
  if (files.length === 0) {
    console.error('No files matched the patterns, nothing to format.')
    return 1
  }

  const args = [
    '--style=file:maintenance/config/.clang-format',
    '-i',
    '--verbose',
    ...files,
  ]

  console.log()
  console.log(`[clang-format ${args.join(' ')}]`)

  const result = spawnSync('clang-format', args, { stdio: 'inherit' })

  if (result.error) {
    console.error(`Error: cannot run clang-format: ${result.error.message}`)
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
