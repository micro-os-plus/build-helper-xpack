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

import { execFileSync } from 'child_process'
import { globSync } from 'glob'
import { parseArgs } from 'util'

// Usage: node clang-format-liquid.mjs [--skip] [--ignore <glob>]... [<glob>...]
//
// --ignore <glob>  Exclude files matching the glob; may be repeated.
//                  Added to the default ignore list.
// --skip           Do nothing and exit successfully.
// <glob>...        Files to format; when present, replaces the default list.

const { values, positionals } = parseArgs({
  options: {
    ignore: { type: 'string', multiple: true },
    skip: { type: 'boolean' },
  },
  allowPositionals: true,
})

if (values.skip) {
  console.log('Skipped by configuration, no files to process.')
  process.exit(0)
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
  process.exit(1)
}

const args = [
  '--style=file:maintenance/config/.clang-format',
  '-i',
  '--verbose',
  ...files,
]

console.log()
console.log(`[clang-format ${args.join(' ')}]`)

execFileSync('clang-format', args, { stdio: 'inherit' })

// ----------------------------------------------------------------------------
