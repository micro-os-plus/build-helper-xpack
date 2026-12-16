/*
 * DO NOT EDIT! Automatically generated from template file:
 * npm-packages-helper/templates/common/maintenance/scripts/reorder-package-json-liquid.mjs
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
import { execFileSync } from 'child_process'
import path from 'path'
import { parseArgs } from 'util'

// Usage: node reorder-package-json.mjs [--check] [--all] [<file>...]
//
// Reorders the top level and the `xpack` properties of package.json files
// to the recommended order. The files are not reformatted: the text of
// each property (including its inner formatting), the separators, the
// indentation, and the line endings are preserved; only the properties
// move. Paths are relative to the current folder, which is normally the
// root of the project.
//
// --check    Do not write; exit with status 1 if a file is not in order.
// --all      Process all the package.json files tracked by Git in the
//            current folder, except those in `node_modules`, `xpacks`,
//            `build`, `builds`, and `website` folders.
// <file>...  The files to process; defaults to `package.json`.

const commandLine = [
  'node',
  path.relative(process.cwd(), process.argv[1]),
  ...process.argv.slice(2),
].join(' ')

// ----------------------------------------------------------------------------

const topFirst = [
  'name',
  'version',
  'description',
  'keywords',
  'license',
  'author',
  'contributors',
  'repository',
  'homepage',
  'homepagePreview',
  'bugs',
  '$dependenciesUrls',
  'dependencies',
  'devDependencies',
  'scripts',
  'xpack',
]

const topLast = ['engines']

const xpackFirst = [
  'minimumXpmRequired',
  '$dependenciesUrls',
  'dependencies',
  'devDependencies',
  'properties',
  'actions',
  'buildConfigurations',
]

const ignoredFolders = ['node_modules', 'xpacks', 'build', 'builds', 'website']

// ----------------------------------------------------------------------------

// Splits the object whose `{` is at `start` (in valid JSON text) into its
// members. Returns the offset after the `{`, the members (key, source text,
// and offset in the text), and the offset of the closing `}`.
const splitObject = (text, start) => {
  const members = []
  let depth = 0
  let memberStart = -1
  let memberEnd = -1
  let key
  let i = start + 1

  const skipString = () => {
    // On entry, text[i] is the opening quote.
    const from = i
    i++
    while (text[i] !== '"') {
      i += text[i] === '\\' ? 2 : 1
    }
    i++
    return text.slice(from, i)
  }

  const closeMember = () => {
    if (memberStart >= 0) {
      members.push({
        key,
        offset: memberStart,
        text: text.slice(memberStart, memberEnd),
      })
      memberStart = -1
    }
  }

  while (i < text.length) {
    const ch = text[i]
    if (ch === '"') {
      const quoted = skipString()
      if (depth === 0 && memberStart < 0) {
        memberStart = i - quoted.length
        key = JSON.parse(quoted)
      }
      memberEnd = i
    } else if (ch === '{' || ch === '[') {
      depth++
      i++
      memberEnd = i
    } else if (ch === '}' || ch === ']') {
      if (depth === 0) {
        closeMember()
        return { first: start + 1, members, close: i }
      }
      depth--
      i++
      memberEnd = i
    } else if (ch === ',' && depth === 0) {
      closeMember()
      i++
    } else {
      if (!/\s/.test(ch)) {
        memberEnd = i + 1
      }
      i++
    }
  }
  throw new Error('Unterminated object')
}

// Returns the text of the object at `start`, with the members moved: the
// known ones first, in the given order; the unknown ones next, in their
// original order; then the ones that must stay last. The separator between
// the first two members is used between all.
const reorderObjectText = (text, start, first, last, transform) => {
  const { first: open, members, close } = splitObject(text, start)
  const known = [...first, ...last]
  const unknown = members.filter((member) => !known.includes(member.key))
  const find = (key) => members.find((member) => member.key === key)

  const ordered = [
    ...first.map(find),
    ...unknown,
    ...last.map(find),
  ].filter(Boolean)

  const pieces = ordered.map((member) =>
    transform ? transform(member) : member.text
  )

  const prefix = text.slice(open, members[0]?.offset ?? close)
  const last0 = members[members.length - 1]
  const suffix = text.slice(last0 ? last0.offset + last0.text.length : open, close)
  const separator =
    members.length > 1
      ? text.slice(members[0].offset + members[0].text.length, members[1].offset)
      : ','

  return {
    text: '{' + prefix + pieces.join(separator) + suffix + '}',
    end: close + 1,
    unknown: unknown.map((member) => member.key),
  }
}

// Returns the reordered text, and the unknown properties.
const reorderPackageJson = (text) => {
  const start = text.indexOf('{')
  const unknown = []

  const transform = (member) => {
    if (member.key !== 'xpack') {
      return member.text
    }
    const braceOffset = member.text.indexOf('{', member.text.indexOf(':'))
    if (braceOffset < 0) {
      return member.text
    }
    const inner = reorderObjectText(member.text, braceOffset, xpackFirst, [])
    unknown.push(...inner.unknown.map((key) => `xpack.${key}`))
    return (
      member.text.slice(0, braceOffset) +
      inner.text +
      member.text.slice(inner.end)
    )
  }

  const top = reorderObjectText(text, start, topFirst, topLast, transform)
  unknown.unshift(...top.unknown)

  return {
    text: text.slice(0, start) + top.text + text.slice(top.end),
    unknown,
  }
}

// ----------------------------------------------------------------------------

const listAllFiles = () => {
  const output = execFileSync('git', ['ls-files', '*package.json'], {
    encoding: 'utf8',
  })
  return output
    .split('\n')
    .filter((file) => file.length > 0)
    .filter((file) => path.basename(file) === 'package.json')
    .filter(
      (file) =>
        !file.split('/').some((segment) => ignoredFolders.includes(segment))
    )
}

// ----------------------------------------------------------------------------

const main = () => {
  const usage =
    'Usage: node reorder-package-json.mjs [--check] [--all] [<file>...]'

  let parsed
  try {
    parsed = parseArgs({
      options: {
        check: { type: 'boolean' },
        all: { type: 'boolean' },
      },
      allowPositionals: true,
    })
  } catch (err) {
    console.error(`Error: ${err.message}`)
    console.error(usage)
    return 1
  }
  const { values, positionals } = parsed

  if (values.all && positionals.length > 0) {
    console.error('Error: --all cannot be used with file arguments')
    console.error(usage)
    return 1
  }

  let files = positionals
  if (values.all) {
    files = listAllFiles()
  } else if (files.length === 0) {
    files = ['package.json']
  }

  let status = 0

  for (const file of files) {
    const text = readFileSync(file, 'utf8')
    // Fail early, with the position, if the file is not valid JSON.
    JSON.parse(text)

    const { text: output, unknown } = reorderPackageJson(text)

    // Safety net: only the order may change.
    const sortKeys = (value) =>
      JSON.stringify(value, (k, v) =>
        v && typeof v === 'object' && !Array.isArray(v)
          ? Object.fromEntries(Object.entries(v).sort(([a], [b]) => a < b ? -1 : 1))
          : v
      )
    if (sortKeys(JSON.parse(output)) !== sortKeys(JSON.parse(text))) {
      throw new Error(`${file}: the content would change, not written`)
    }

    if (unknown.length > 0) {
      console.log(`${file}: unknown properties: ${unknown.join(', ')}`)
    }

    if (output === text) {
      console.log(`${file}: in order`)
    } else if (values.check) {
      console.error(`${file}: not in order`)
      status = 1
    } else {
      const mode = statSync(file).mode
      chmodSync(file, mode | constants.S_IWUSR)
      writeFileSync(file, output)
      chmodSync(file, mode)
      console.log(`${file}: reordered`)
    }
  }

  console.log(`\n'${commandLine}' done`)
  return status
}

// ----------------------------------------------------------------------------

try {
  process.exitCode = main()
} catch (err) {
  console.error(err.stderr?.trim() || err.message || err)
  process.exitCode = 2
}

// ----------------------------------------------------------------------------
