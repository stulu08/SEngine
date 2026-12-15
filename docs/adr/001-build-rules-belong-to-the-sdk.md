# 001: Build rules of projects belong to the SDK

| | |
|---|---|
| Status | Accepted |
| Date | 2026-12-15 |
| Scope | `Engine/Stulu/Content/SDK`, `Engine/Editor`, `Projects` |

## Context

Every project carried its own copy of the Premake rules for the managed
assembly, the native assembly and the game executable. Each change of the SDK
layout broke all existing projects. The steps that assembled the finished game
after a build were part of these copies, and had to be disabled when the layout
changed.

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
only includes it. The editor runs `SDK/Premake/premake5.exe`. It picks the Premake action and MSBuild
from the same vswhere result, and prefers stable releases over previews.

The entry point of a game stays in the project, in `Runtime/`. It is code that
games are meant to change. The engine only provides its start values through
`RuntimeSettings::Load`: the layout of the data folder and the project settings.

Building the `Runtime` project assembles the finished game in `Build/`. Build
Game in the editor runs the same build, there is no second implementation.

## Rationale

- An engine update changes the rules for all projects at once.
- The line runs between rules, which depend on the SDK, and code, which belongs to
  the game.
- The result is the same from the editor and from Visual Studio, where the game
  can be started and debugged directly.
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
  `Config/*.lua`. Their entry point should take its paths from
  `RuntimeSettings::Load`.
