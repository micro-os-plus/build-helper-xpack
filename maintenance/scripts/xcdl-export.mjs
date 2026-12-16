/*
 * DO NOT EDIT! Automatically generated from template file:
 * npm-packages-helper/templates/common/maintenance/scripts/xcdl-export-liquid.mjs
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

import fs from 'fs'
import path from 'path'
import { fileURLToPath } from 'url'
import { parseArgs } from 'util'
import { globSync } from 'glob'
import { Liquid } from 'liquidjs'
import json5 from 'json5'

// ----------------------------------------------------------------------------

const scriptPath = fileURLToPath(import.meta.url)
const scriptFolderPath = path.dirname(scriptPath)
const scriptName = path.basename(scriptPath)

// An error caused by the input, not by the script; the exit status is 1.
class ExpectedError extends Error {}

// The templates are in the `templates` folder next to this script.
const templatesFolderPath = path.resolve(scriptFolderPath, 'templates')

// The package of an xcdl file is described by the nearest `package.json`,
// walking up from the folder of the xcdl file.
const findPackageJsonPath = (xcdlJsoncPath) => {
  let current = path.dirname(path.resolve(xcdlJsoncPath))
  for (;;) {
    const candidate = path.join(current, 'package.json')
    if (fs.existsSync(candidate)) {
      return candidate
    }
    const parent = path.dirname(current)
    if (parent === current) {
      throw new ExpectedError(
        `missing mandatory package.json above ${xcdlJsoncPath}...`
      )
    }
    current = parent
  }
}

// ----------------------------------------------------------------------------

const showUsage = () => {
  console.error()
  console.error(
    `Usage: ${scriptName} [--skip] [--skip-meson] [--quiet] ` +
      '[--ignore <glob>]... ' +
      '<xcdl-file-or-pattern>...'
  )
  console.error()
  console.error('Options:')
  console.error('  --skip         do nothing and exit successfully')
  console.error('  --skip-meson   do not generate the meson.build files')
  console.error('  --quiet        do not display the Liquid context')
  console.error('  --ignore <glob>  exclude the matching files, added to the')
  console.error('                 default ignores; may be repeated')
  console.error()
  console.error('The options can be given in any position, also after the')
  console.error('patterns; `--` ends the options.')
  console.error()
  console.error('The patterns are expanded by this script, like')
  console.error('`sources/**/xcdl-*.jsonc`; quote them, since the Windows')
  console.error('command processor does not expand patterns, and a POSIX')
  console.error('shell expands `**` to a single folder level.')
  console.error('The generated files are created in the folder of each')
  console.error('xcdl file.')
}

// Set by main(), from the command line.
let skipMeson = false
let quiet = false

// ----------------------------------------------------------------------------

// Linearises the nested `cdlComponents` and sorts them topologically, in
// place.
const processComponents = (xcdlJson, xcdlJsoncPath) => {
  if (!Array.isArray(xcdlJson.cdlComponents)) {
    throw new ExpectedError(
      `missing or invalid cdlComponents in '${xcdlJsoncPath}'...`
    )
  }

  // Linearise the hierarchy: walk recursively through nested
  // cdlComponents, prepending the parent id to each child id
  // (separated by '.'), and collect all components into a flat array.
  const flattenComponents = (components, parentId) => {
    const result = []
    for (const component of components) {
      const qualifiedId = parentId
        ? `${parentId}.${component.id}`
        : component.id
      // Separately extract the options, and no longer put it back.
      const {
        cdlComponents: children,
        cdlOptions: options,
        ...rest
      } = component
      if (Array.isArray(children) && children.length > 0) {
        const childIds = children.map((child) => `${qualifiedId}.${child.id}`)
        const deps = Array.isArray(rest.dependencies)
          ? [...rest.dependencies, ...childIds]
          : childIds
        result.push({ ...rest, id: qualifiedId, dependencies: deps })
        result.push(...flattenComponents(children, qualifiedId))
      } else {
        result.push({ ...rest, id: qualifiedId })
      }
    }
    return result
  }
  xcdlJson.cdlComponents = flattenComponents(xcdlJson.cdlComponents, null)

  // Topologically sort cdlComponents so that components referenced in
  // another component's `dependencies` appear before that component.

  // The topological sort uses Kahn's algorithm:
  // It builds an in-degree map and a successors map from each component's
  // dependencies (filtered to only IDs that exist within cdlComponents).
  // Components with no intra-list dependencies are enqueued first, then
  // successors are unlocked as their prerequisites are emitted.
  // If a cycle is detected (sorted.length !== components.length), the
  // script exits with an error.

  const components = xcdlJson.cdlComponents

  // Set of all component IDs in the list, used to filter dependencies
  // to only those that refer to other components within the same list.
  const known = new Set(components.map((c) => c.id))

  // Map from component ID to the number of intra-list prerequisites
  // that have not yet been emitted (initially 0 for every component).
  const inDegree = new Map(components.map((c) => [c.id, 0]))

  // Map from component ID to the list of component IDs that depend on
  // it, i.e., the components that become unblocked once it is emitted.
  const successors = new Map(components.map((c) => [c.id, []]))

  // Populate inDegree and successors by examining each component's
  // dependencies. Only intra-list dependencies (those present in
  // `known`) are considered; external references are ignored.
  for (const component of components) {
    for (const depId of component.dependencies ?? []) {
      if (known.has(depId)) {
        // depId must appear before component
        successors.get(depId).push(component.id)
        inDegree.set(component.id, inDegree.get(component.id) + 1)
      }
    }
  }

  // Reverse lookup from ID to the full component object, needed when
  // building the sorted output array during the BFS traversal below.
  const idToComponent = new Map(components.map((c) => [c.id, c]))

  // Seed the queue with every component that has no intra-list
  // prerequisites, then collect the final sorted sequence.
  const queue = [...inDegree.entries()]
    .filter(([, deg]) => deg === 0)
    .map(([id]) => id)

  // Breadth-First Search (BFS) pass of Kahn's algorithm.
  // BFS explores the graph level by level using a FIFO queue: all
  // nodes whose prerequisites are already satisfied are processed
  // before unlocking the next wave of dependents. In each iteration,
  // the front node is removed from the queue and appended to `sorted`
  // (emitted). Its in-degree contribution is then subtracted from
  // every successor; any successor whose in-degree reaches zero has
  // had all its prerequisites emitted and is safe to enqueue next.
  const sorted = []
  while (queue.length > 0) {
    const id = queue.shift()
    sorted.push(idToComponent.get(id))
    for (const successorId of successors.get(id)) {
      const newDeg = inDegree.get(successorId) - 1
      inDegree.set(successorId, newDeg)
      if (newDeg === 0) {
        queue.push(successorId)
      }
    }
  }

  if (sorted.length !== components.length) {
    throw new ExpectedError('Circular dependency detected in cdlComponents!')
  }

  xcdlJson.cdlComponents = sorted
}

// ----------------------------------------------------------------------------

const liquidEngine = new Liquid({
  strictFilters: true,
  strictVariables: true,
  lenientIf: true,
})

const liquidSubstitute = (fromFilePath, toFilePath, context) => {
  const fromRelativeFilePath = path.relative(process.cwd(), fromFilePath)
  const toRelativeFilePath = path.relative(process.cwd(), toFilePath)
  console.log(`liquidjs ${fromRelativeFilePath} -> ${toRelativeFilePath}`)
  const templateContent = fs.readFileSync(fromFilePath, 'utf8')
  const renderedResult = liquidEngine.parseAndRenderSync(
    templateContent,
    context
  )
  fs.writeFileSync(toFilePath, renderedResult)
}

// ----------------------------------------------------------------------------

// Generates the CMakeLists.txt and meson.build files in the folder of an
// xcdl file.
const generateFiles = (xcdlJsoncPath) => {
  // Kept relative to the current folder, as the templates write it in the
  // generated comments.
  const outputFolderPath = path.dirname(xcdlJsoncPath)

  console.log()
  console.log(`Processing '${xcdlJsoncPath}'...`)

  const xcdlJson = json5.parse(fs.readFileSync(xcdlJsoncPath, 'utf8'))
  processComponents(xcdlJson, xcdlJsoncPath)

  const packageJsonPath = findPackageJsonPath(xcdlJsoncPath)
  console.log(`Parsing ${path.relative(process.cwd(), packageJsonPath)}...`)
  const packageJson = JSON.parse(fs.readFileSync(packageJsonPath, 'utf8'))

  // `libraryFilePath` is used by the templates of the libraries,
  // `jsonFilePath` and `outputFolderPath` by those of the tests;
  // `currentYear` is used by the copyright lines.
  const context = {
    libraryFilePath: xcdlJsoncPath,
    jsonFilePath: xcdlJsoncPath,
    outputFolderPath,
    package: packageJson,
    xcdl: xcdlJson,
    // The tests have an `xcdl-test.jsonc` file, the packages an
    // `xcdl-package.jsonc` file; the templates differ in a few places.
    isTest: path.basename(xcdlJsoncPath).startsWith('xcdl-test'),
    isPackage: path.basename(xcdlJsoncPath).startsWith('xcdl-package'),
    currentYear: new Date().getFullYear(),
  }

  if (!quiet) {
    console.log()
    console.log('Liquid "context":')
    console.log(JSON.stringify(context, null, 2))
  }

  console.log()
  console.log('generating files...')
  console.log()

  liquidSubstitute(
    path.resolve(templatesFolderPath, 'CMakeLists-liquid.txt'),
    path.resolve(outputFolderPath, 'CMakeLists.txt'),
    context
  )

  if (skipMeson) {
    console.log('skipping meson.build (--skip-meson)')
  } else {
    liquidSubstitute(
      path.resolve(templatesFolderPath, 'meson-liquid.build'),
      path.resolve(outputFolderPath, 'meson.build'),
      context
    )
  }
}

const commandLine = [
  'node',
  path.relative(process.cwd(), process.argv[1]),
  ...process.argv.slice(2),
].join(' ')

// ----------------------------------------------------------------------------

const main = () => {
  let parsedArgs
  try {
    parsedArgs = parseArgs({
      options: {
        'skip-meson': { type: 'boolean' },
        quiet: { type: 'boolean' },
        ignore: { type: 'string', multiple: true },
        skip: { type: 'boolean' },
      },
      allowPositionals: true,
    })
  } catch (error) {
    console.error(error.message)
    showUsage()
    return 1
  }

  if (parsedArgs.values.skip) {
    console.log('Skipped by configuration, no files to process.')
    console.log()
    console.log(`'${commandLine}' done`)
    return 0
  }

  skipMeson = parsedArgs.values['skip-meson'] ?? false
  quiet = parsedArgs.values.quiet ?? false
  const ignoreGlobs = parsedArgs.values.ignore ?? []

  const defaultIgnore = [
    '**/node_modules/**',
    '**/xpacks/**',
    '**/build/**',
    // Project specific ignores, like the following, should be added to
    // `xcdlExportIgnore` in config/top-templates.json.
    // '**/benchmarks-frameworks/**',
    // '**/stm32cubemx/**',
    // '**/CMSIS/**',
    // '**/Device/**',
  ]

  const ignore = [...defaultIgnore, ...ignoreGlobs]
  const positionalArgs = parsedArgs.positionals

  if (positionalArgs.length < 1) {
    console.error('Missing mandatory <xcdl-file-or-pattern> argument')
    showUsage()
    return 1
  }

  console.log()
  console.log(`patterns: ${positionalArgs.join(' ')}`)
  console.log(`ignore: ${ignore.join(' ')}`)

  // --------------------------------------------------------------------------

  // Expand the arguments that are glob patterns; the plain paths are kept
  // as they are.
  const xcdlJsoncPaths = []
  for (const arg of positionalArgs) {
    if (/[*?[{]/.test(arg)) {
      const matches = globSync(arg, {
        posix: true,
        ignore,
      }).sort()
      if (matches.length === 0) {
        console.error(`no files match '${arg}'...`)
        return 1
      }
      xcdlJsoncPaths.push(...matches)
    } else {
      if (!fs.existsSync(arg)) {
        console.error(`missing mandatory ${arg}...`)
        showUsage()
        return 1
      }
      xcdlJsoncPaths.push(arg)
    }
  }

  for (const xcdlJsoncPath of xcdlJsoncPaths) {
    generateFiles(xcdlJsoncPath)
  }

  console.log()
  console.log(`'${commandLine}' done`)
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
