/*
 * DO NOT EDIT! Automatically generated from template file:
 * npm-packages-helper/templates/common/maintenance/scripts/update-changelog-liquid.mjs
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

// Update CHANGELOG.md with the commits more recent than the most recent
// commit already listed in the file; if the file lists no commit yet, with
// the whole history.
//
// The commits are those of the development branch (`xpack-development` or
// `development`), regardless of the branch that is checked out; if there is
// no such branch, those of the current branch.
//
// Usage: node maintenance/scripts/update-changelog.mjs [--dry-run] [file]
//
// The file is expected to contain sections like:
//
//   ## 2024-10-30
//
//   - af09113 package.json update
//   - 4286082 logger.ts: update typedoc metadata
//
// in reverse chronological order. The items are written with `-`; the
// items written with `*` by the earlier versions are also recognised,
// and are kept as they are.
//
// Raw lines in the 'git log' format ('2024-10-30 * af09113 subject'),
// placed before the first section header, are also converted.
//
// If the file does not exist, it is reported as missing and nothing is
// done; this is not an error, so that a loop over several projects can
// continue.

import { execFileSync } from 'child_process'
import { existsSync, readFileSync, writeFileSync } from 'fs'
import path from 'path'
import { fileURLToPath } from 'url'

const rootFolder = path.resolve(
  path.dirname(fileURLToPath(import.meta.url)),
  '..',
  '..'
)

const commandLine = [
  'node',
  path.relative(process.cwd(), process.argv[1]),
  ...process.argv.slice(2),
].join(' ')

// ----------------------------------------------------------------------------

// The names of the development branch, in the order of preference.
const developmentBranches = ['xpack-development', 'development']

// Returns the first development branch that exists, or `HEAD`.
const findRevision = () => {
  const branches = execFileSync(
    'git',
    ['for-each-ref', '--format=%(refname:short)', 'refs/heads/'],
    { cwd: rootFolder, encoding: 'utf8' }
  ).split('\n')
  return developmentBranches.find((name) => branches.includes(name)) ?? 'HEAD'
}

// ----------------------------------------------------------------------------

const main = () => {
  const args = process.argv.slice(2)
  const dryRun = args.includes('--dry-run')
  const fileArgs = args.filter((arg) => !arg.startsWith('--'))
  const changelogPath = path.resolve(rootFolder, fileArgs[0] ?? 'CHANGELOG.md')

  // With --dry-run, stdout carries the file content, so the status
  // messages go to stderr.
  const report = dryRun ? console.error : console.log

  if (!existsSync(changelogPath)) {
    report('Missing CHANGELOG, nothing to update.')
    report(`\n'${commandLine}' done`)
    return 0
  }

  const rawRegex = /^(\d{4}-\d{2}-\d{2}) \* (.*)$/
  const commitRegex = /^(?:\d{4}-\d{2}-\d{2} )?[*-] ([0-9a-f]{7,40}) /

  const lines = readFileSync(changelogPath, 'utf8').split('\n')

  // A new file may have only the introductory text, with no section yet.
  const headerIndex = lines.findIndex((line) => line.startsWith('## '))
  const firstHeader = headerIndex === -1 ? lines.length : headerIndex

  // Split the text before the first header into the preamble and the
  // raw lines (if any).
  const preamble = []
  const fileRawLines = []
  for (const line of lines.slice(0, firstHeader)) {
    if (rawRegex.test(line)) {
      fileRawLines.push(line)
    } else if (fileRawLines.length === 0) {
      preamble.push(line)
    }
    // Blank lines between raw groups are dropped.
  }
  while (preamble.length > 0 && preamble[preamble.length - 1] === '') {
    preamble.pop()
  }

  const sections = lines.slice(firstHeader)

  // Most recent commit: the first line with a commit id, either raw or
  // in the final syntax.
  let lastId
  for (const line of [...fileRawLines, ...sections]) {
    const match = commitRegex.exec(line)
    if (match !== null) {
      lastId = match[1]
      break
    }
  }
  const revision = findRevision()
  const gitOutput = execFileSync(
    'git',
    [
      'log',
      '--pretty=%cd * %h %s',
      '--date=short',
      lastId === undefined ? revision : `${lastId}..${revision}`,
      '--',
    ],
    { cwd: rootFolder, encoding: 'utf8', maxBuffer: 64 * 1024 * 1024 }
  )

  const gitRawLines = gitOutput.split('\n').filter((line) => line !== '')

  // Newest first: the git lines, then the raw lines already in the file.
  const rawLines = [...gitRawLines, ...fileRawLines]

  if (rawLines.length === 0) {
    report(`CHANGELOG is up to date (last commit ${lastId ?? 'none'}).`)
    report(`\n'${commandLine}' done`)
    return 0
  }

  // Group consecutive lines with the same date.
  /** @type {Array<{ date: string, items: string[] }>} */
  const groups = []
  for (const line of rawLines) {
    const match = rawRegex.exec(line)
    if (match === null) {
      continue
    }
    const [, date, rest] = match
    const last = groups.at(-1)
    if (last?.date === date) {
      last.items.push(`- ${rest}`)
    } else {
      groups.push({ date, items: [`- ${rest}`] })
    }
  }

  // If the oldest group has the same date as the first existing section,
  // add its items to that section instead of duplicating the header.
  let sectionsOut = sections
  const oldest = groups[groups.length - 1]
  if (sections[0] === `## ${oldest.date}`) {
    groups.pop()
    const rest = sections.slice(1)
    sectionsOut = [
      sections[0],
      '',
      ...oldest.items,
      ...(rest[0] === '' ? rest.slice(1) : rest),
    ]
  }

  const result = preamble.length > 0 ? [...preamble, ''] : []
  for (const group of groups) {
    result.push(`## ${group.date}`, '', ...group.items, '')
  }
  result.push(...sectionsOut)

  if (dryRun) {
    console.log(result.join('\n'))
  } else {
    writeFileSync(changelogPath, result.join('\n'))
  }
  report(
    `${String(gitRawLines.length)} new commit(s) on ${revision}` +
      `${lastId === undefined ? '' : ` after ${lastId}`}, ` +
      `${String(fileRawLines.length)} raw line(s) converted.`
  )
  report(`\n'${commandLine}' done`)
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
