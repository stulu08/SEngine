# 002: Native assemblies export a module

| | |
|---|---|
| Status | Accepted |
| Date | 2026-12-15 |
| Scope | `Engine/Stulu/src/Stulu/Core`, native code of projects |

## Context

Projects could contain C++ code, but nothing ever loaded the resulting
`NativeAssembly.dll`. The template intended to register its module from
`DllMain`, which runs under the Windows loader lock and before the engine has
finished its own setup.

## Options

1. Register the module in `DllMain` or through a static object.
2. Link the native assembly into the game and the editor.
3. Load the library at startup and create the module through an exported
   function.

## Decision

Option 3. A native assembly exports `StuluCreateModule`, usually through
`ST_EXPORT_MODULE(MyModule)`. `Application` loads the library from
`ApplicationInfo::AppNativeAssembly` after the base modules and owns the module
like every other layer.

The editor loads a copy from `Compiler/Loaded`. The library stays loaded until
the process ends.

## Rationale

- Engine code never runs under the loader lock, and the order of initialisation
  is defined.
- Editor and game use the same path, and neither has to be linked per project.
- The copy keeps the original writable, so a project can be rebuilt while the
  editor is running.
- Components, layers and their type information live in the library. Unloading it
  earlier would leave dangling pointers in the engine's registries.

## Consequences

- There is one module per native assembly.
- Changed native code is used after a restart of the editor, there is no hot
  reload.
- Engine and native assembly have to be built with the same toolset and
  configuration, because C++ types cross the boundary.
