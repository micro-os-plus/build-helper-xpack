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
      '[--skip-meson-for <glob>]... [--ignore <glob>]... ' +
      '<xcdl-file-or-pattern>...'
  )
  console.error()
  console.error('Options:')
  console.error('  --skip         do nothing and exit successfully')
  console.error('  --skip-meson   do not generate the meson.build files')
  console.error('  --skip-meson-for <glob>  do not generate the meson.build')
  console.error('                 files of the matching xcdl files; may be')
  console.error('                 repeated')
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
// The normalised paths of the xcdl files matching `--skip-meson-for`.
const skipMesonPaths = new Set()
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

// The categories of the compiler options, in the order in which they are
// passed to the compiler. The `linker` category goes to the link options,
// and the `remove` category (the options to remove, not to add) is not used
// by the generated files.
const compilerOptionCategories = [
  'target',
  'optimisations',
  'warnings',
  'debugging',
  'miscellaneous',
]
const linkerOptionCategory = 'linker'
const ignoredOptionCategories = ['remove']

// The types of the artefacts that can be requested in `cdlArtefacts`, and
// the component properties that the templates read them from.
const artefactProperties = {
  staticLibrary: 'staticArtefact',
  objectFiles: 'objectsArtefact',
}

// The last segment of a dependency on an artefact of another component (like
// `micro-os-plus.micro-test-plus.static-library`), by convention the id of
// the artefact.
const artefactDependencySuffixes = ['static-library', 'objects-library']

// Checks that a value is an array of strings.
const checkStringArray = (value, what) => {
  if (
    !Array.isArray(value) ||
    !value.every((item) => typeof item === 'string')
  ) {
    throw new ExpectedError(`${what} must be an array of strings...`)
  }
}

// Flattens the compiler options of a component to a list of compile options
// and a list of link options. The options are a map of categories, each with
// an array of strings; the deprecated plain array of compile options is
// still accepted, with a warning.
const flattenCompilerOptions = (options, what) => {
  if (options === undefined) {
    return { compileOptions: [], linkOptions: [] }
  }

  if (Array.isArray(options)) {
    checkStringArray(options, what)
    console.warn(
      `warning: ${what} uses the deprecated array syntax; ` +
        'use a map of categories (like `"warnings": [ ... ]`)...'
    )
    return { compileOptions: [...options], linkOptions: [] }
  }

  if (typeof options !== 'object' || options === null) {
    throw new ExpectedError(
      `${what} must be an array of strings, or a map of categories...`
    )
  }

  // An unknown category, for example a misspelt one, would be silently
  // ignored by the templates.
  for (const [category, categoryOptions] of Object.entries(options)) {
    if (
      !compilerOptionCategories.includes(category) &&
      category !== linkerOptionCategory &&
      !ignoredOptionCategories.includes(category)
    ) {
      throw new ExpectedError(
        `unknown category '${category}' in ${what}; expected one of ` +
          [
            ...compilerOptionCategories,
            linkerOptionCategory,
            ...ignoredOptionCategories,
          ].join(', ') +
          '...'
      )
    }
    checkStringArray(categoryOptions, `the '${category}' category of ${what}`)
  }

  const compileOptions = []
  for (const category of compilerOptionCategories) {
    compileOptions.push(...(options[category] ?? []))
  }
  return {
    compileOptions,
    linkOptions: [...(options[linkerOptionCategory] ?? [])],
  }
}

// Returns the linker scripts of a component as paths usable in CMake files.
// The relative paths are relative to the folder of the xcdl file, and must
// exist; those which are absolute, or start with a CMake variable, are kept.
const resolveLinkerScripts = (scripts, xcdlFolderPath, what) => {
  if (scripts === undefined) {
    return []
  }
  checkStringArray(scripts, what)
  return scripts.map((script) => {
    if (script.startsWith('${') || path.isAbsolute(script)) {
      return script
    }
    if (!fs.existsSync(path.join(xcdlFolderPath, script))) {
      throw new ExpectedError(`missing linker script '${script}' in ${what}...`)
    }
    return `\${CMAKE_CURRENT_SOURCE_DIR}/${script}`
  })
}

// Adds to each component the properties computed for the templates, and
// validates the properties they are computed from. The original properties
// are kept, since the templates may still use them.
//
// - `publicOptions`, `privateOptions`: the flattened compile options;
// - `publicLinkerOptions`, `privateLinkerOptions`: the link options;
// - `publicLinkerScriptPaths`: the linker scripts listed in
//   `publicLinkerScripts`, in the order in which they are passed to the
//   linker;
// - `hasSources`: whether there are source files to compile;
// - `staticArtefact`, `objectsArtefact`: the artefacts requested in
//   `cdlArtefacts`, or null; the `components` of an artefact are those
//   listed in its `dependencies`, by default the component itself; the
//   sources of each, and those of its own dependencies, are compiled into
//   the artefact;
// - `hasArtefactSources`: whether there may be source files to compile into
//   the artefacts, either of the component, or of the dependencies;
// - `publicDependencies`: the names of the public interface libraries of the
//   dependencies; for a dependency on an artefact, the public interface
//   library of the component that defines it.
const prepareComponents = (xcdlJson, xcdlJsoncPath) => {
  for (const component of xcdlJson.cdlComponents) {
    const where = `component '${component.id}' in '${xcdlJsoncPath}'`

    const publicOptions = flattenCompilerOptions(
      component.publicCompilerOptions,
      `publicCompilerOptions of ${where}`
    )
    const privateOptions = flattenCompilerOptions(
      component.privateCompilerOptions,
      `privateCompilerOptions of ${where}`
    )
    component.publicOptions = publicOptions.compileOptions
    component.privateOptions = privateOptions.compileOptions
    component.publicLinkerOptions = publicOptions.linkOptions
    component.privateLinkerOptions = privateOptions.linkOptions
    component.publicLinkerScriptPaths = resolveLinkerScripts(
      component.publicLinkerScripts,
      path.dirname(xcdlJsoncPath),
      `publicLinkerScripts of ${where}`
    )

    if (component.sourceFiles !== undefined) {
      checkStringArray(component.sourceFiles, `sourceFiles of ${where}`)
    }
    component.hasSources = (component.sourceFiles ?? []).length > 0

    component.staticArtefact = null
    component.objectsArtefact = null
    const artefacts = component.cdlArtefacts ?? []
    if (!Array.isArray(artefacts)) {
      throw new ExpectedError(`cdlArtefacts of ${where} must be an array...`)
    }
    for (const artefact of artefacts) {
      if (typeof artefact?.id !== 'string' || artefact.id.length === 0) {
        throw new ExpectedError(`missing artefact id in ${where}...`)
      }
      const property = artefactProperties[artefact.type]
      if (property === undefined) {
        throw new ExpectedError(
          `unknown type '${artefact.type}' of artefact '${artefact.id}' ` +
            `in ${where}; expected one of ` +
            `${Object.keys(artefactProperties).join(', ')}...`
        )
      }
      if (component[property] !== null) {
        throw new ExpectedError(
          `more than one artefact of type '${artefact.type}' in ${where}...`
        )
      }
      if (artefact.type === 'staticLibrary' && !artefact.fileName) {
        throw new ExpectedError(
          `missing fileName of artefact '${artefact.id}' in ${where}...`
        )
      }
      if (artefact.dependencies !== undefined) {
        checkStringArray(
          artefact.dependencies,
          `dependencies of artefact '${artefact.id}' in ${where}`
        )
      }
      artefact.components = [
        ...new Set(artefact.dependencies ?? [component.id]),
      ]
      if (!artefact.components.includes(component.id)) {
        throw new ExpectedError(
          `the dependencies of artefact '${artefact.id}' must include the ` +
            `component itself in ${where}...`
        )
      }
      component[property] = artefact
    }

    if (component.dependencies !== undefined) {
      checkStringArray(component.dependencies, `dependencies of ${where}`)
    }
    component.hasArtefactSources =
      component.hasSources ||
      (component.dependencies ?? []).length > 0 ||
      artefacts.some((artefact) => artefact.components.length > 1)
    const publicDependencies = (component.dependencies ?? []).map(
      (dependency) => {
        const segments = dependency.split('.')
        if (
          segments.length > 1 &&
          artefactDependencySuffixes.includes(segments.at(-1))
        ) {
          segments.pop()
        }
        return `${segments.join('-')}-public-interface`
      }
    )
    component.publicDependencies = [...new Set(publicDependencies)]
  }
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

  // The generated files are read-only, since they must not be edited by hand.
  // The existing file cannot be overwritten, so write a new one and replace it.
  const newFilePath = `${toFilePath}.new`
  fs.rmSync(newFilePath, { force: true })
  fs.writeFileSync(newFilePath, renderedResult)
  const { S_IWUSR, S_IWGRP, S_IWOTH } = fs.constants
  const mode = fs.statSync(newFilePath).mode
  fs.chmodSync(newFilePath, mode & ~(S_IWUSR | S_IWGRP | S_IWOTH))
  fs.rmSync(toFilePath, { force: true })
  fs.renameSync(newFilePath, toFilePath)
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
  prepareComponents(xcdlJson, xcdlJsoncPath)

  const packageJsonPath = findPackageJsonPath(xcdlJsoncPath)
  console.log(`Parsing ${path.relative(process.cwd(), packageJsonPath)}...`)
  const packageJson = JSON.parse(fs.readFileSync(packageJsonPath, 'utf8'))

  // `libraryFilePath` and `jsonFilePath` are the path of the xcdl file,
  // `outputFolderPath` is used by the templates of the libraries and tests
  // that are not packages; `currentYear` is used by the copyright lines.
  const context = {
    libraryFilePath: xcdlJsoncPath,
    jsonFilePath: xcdlJsoncPath,
    outputFolderPath,
    package: packageJson,
    xcdl: xcdlJson,
    // A package (an `xcdl-package.*` file) is installed by xpm, and added
    // from its `xpacks` folder; any other xcdl file (like `xcdl-library.*`)
    // describes a library or a test of the project, added from its own
    // folder. The templates differ in a few places.
    isPackage: path.basename(xcdlJsoncPath).startsWith('xcdl-package.'),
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

  const hasLinkerScripts = xcdlJson.cdlComponents.some(
    (component) => component.publicLinkerScriptPaths.length > 0
  )
  if (
    hasLinkerScripts &&
    !skipMeson &&
    !skipMesonPaths.has(path.normalize(xcdlJsoncPath))
  ) {
    console.warn(
      `warning: publicLinkerScripts of '${xcdlJsoncPath}' are not added ` +
        'to meson.build...'
    )
  }

  if (skipMeson) {
    console.log('skipping meson.build (--skip-meson)')
  } else if (skipMesonPaths.has(path.normalize(xcdlJsoncPath))) {
    console.log('skipping meson.build (--skip-meson-for)')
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
        'skip-meson-for': { type: 'string', multiple: true },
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

  // A pattern without matches is an error, as for the arguments, since the
  // meson.build files would be silently generated.
  for (const glob of parsedArgs.values['skip-meson-for'] ?? []) {
    const matches = globSync(glob, { posix: true, ignore })
    if (matches.length === 0) {
      console.error(`no files match '${glob}' (--skip-meson-for)...`)
      return 1
    }
    for (const match of matches) {
      skipMesonPaths.add(path.normalize(match))
    }
  }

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
