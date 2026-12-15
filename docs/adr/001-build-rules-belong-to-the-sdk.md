# 001: Build rules of projects belong to the SDK

| | |
|---|---|
| Status | Accepted |
| Date | 2026-12-15 |
| Scope | `Engine/Stulu/Content/SDK`, `Engine/Editor`, `Projects` |

## Context

Every project carried its own copy of the Premake rules for the managed
assembly, the native assembly and the game executable, plus a copy of the game's
entry point. Each change of the SDK layout broke all existing projects.

The editor generated the project files through an embedded Premake fork that was
linked as a static library. The fork only knew Visual Studio 2022, so on a newer
installation native code could not be built, while the engine itself was already
generated with the regular Premake.

## Options

1. Keep the copies and document how to update a project.
2. Keep the rules in the SDK, and update the embedded fork to a current Premake.
3. Keep the rules in the SDK, and ship the same `premake5.exe` that builds the
   engine.

## Decision

Option 3. `SDK/Project.lua` contains all rules, the `premake5.lua` of a project
only includes it. The entry point of games is `SDK/Runtime/Runtime.cpp`. The
editor runs `SDK/Premake/premake5.exe`. It picks the Premake action and MSBuild
from the same vswhere result, and prefers stable releases over previews.

## Rationale

- An engine update changes the rules for all projects at once.
- There is one Premake version for the engine and the projects, and no fork to
  maintain.
- Action and MSBuild can not belong to different Visual Studio versions.

## Consequences

- A project only builds with an installed engine, `--InstallDir` is mandatory.
- Project specific settings go after the include in the project's `premake5.lua`.
- The native assembly is only generated when the project contains C++ sources.
- An installation only contains the libraries of its own configuration. Projects
  and games are therefore always built in the configuration of the editor.
- Existing projects have to replace their `premake5.lua` and delete
  `Config/*.lua` and `Runtime/`.
