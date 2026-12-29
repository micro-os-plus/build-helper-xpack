/*
 * DO NOT EDIT! Automatically generated from template file:
 * npm-packages-helper/templates/common/maintenance/scripts/jsonc-format-liquid.mjs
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

import { readFileSync, writeFileSync, statSync, chmodSync, constants } from 'fs'
import path from 'path'
import { parseArgs } from 'util'
import { globSync } from 'glob'
import { format, applyEdits } from 'jsonc-parser'

// Usage: node jsonc-format-liquid.mjs [--skip] [--ignore <glob>]... [<glob>...]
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
    'Usage: node jsonc-format.mjs [--skip] [--ignore <glob>]... [<glob>...]'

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
    '**/builds/**',
    '**/website/**',
    // Project specific ignores, like the following, should be added to
    // `jsoncFormatIgnore` in config/top-templates.json.
    // '**/benchmarks-frameworks/**',
    // '**/stm32cubemx/**',
    // '**/CMSIS/**',
    // '**/Device/**',
  ]

  // The `xcdl*.json` is included temporarily, until it'll be renamed as jsonc.
  const defaultPatterns = ['**/*.jsonc', '**/xcdl*.json']

  const patterns = positionals.length ? positionals : defaultPatterns

  const ignore = [...defaultIgnore, ...(values.ignore ?? [])]

  console.log()
  console.log(`patterns: ${patterns.join(' ')}`)
  console.log(`ignore: ${ignore.join(' ')}`)

  const files = globSync(patterns, { ignore })

  console.log()

  for (const file of files) {
    const mode = statSync(file).mode
    chmodSync(file, mode | constants.S_IWUSR)
    const text = readFileSync(file, 'utf8')
    const edits = format(text, undefined, {
      tabSize: 2,
      insertSpaces: true,
      insertFinalNewline: true,
    })
    const formatted = applyEdits(text, edits)
    writeFileSync(file, formatted)
    chmodSync(file, mode)

    console.log(file)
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
