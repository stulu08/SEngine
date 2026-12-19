# 004: Asset creators are registered like inspectors

| | |
|---|---|
| Status | Accepted |
| Date | 2026-12-19 |
| Scope | Asset browser of the editor, `Editor` namespace of ScriptCore |

## Context

The Create menu of the asset browser listed a fixed set of assets: folder,
material, scene and C# script. A project could not add its own entries, for
example a data file in its own format. Asset types themselves are C++ classes
registered with `AssetsManager::RegisterType`, C# has no way to define one.

## Options

1. Keep the fixed list in the asset browser.
2. A C++ interface only, projects would need a native assembly for a menu entry.
3. A C++ interface, and C# classes found through an attribute, like the
   inspectors with `InspectorRendererAttribute`.

## Decision

Option 3. `AssetCreator` is the C++ interface with a name, an extension and
`Create(path)`. `NativeAssetCreator` wraps a function, folder, material and scene
use it. `ManagedAssetCreator` wraps a C# class that derives from
`Editor.AssetCreator` and has `[AssetCreator(name, extension)]`. The asset browser
loads these classes from ScriptCore and from the project assembly when it is
created. The C# script entry is such a class in ScriptCore.

A creator only writes the file. The asset browser registers it with the
`AssetsManager`, which picks the asset type by the extension.

## Rationale

- Inspectors already work this way, projects and contributors know the pattern.
- C# is the language of game projects, a native assembly for a menu entry would
  be out of proportion.
- A C# method cannot return a value through the current Mono wrapper without
  unboxing. A creator counts as failed when it throws or the file is missing
  afterwards, which needs no return value.

## Consequences

- `Editor.AssetCreator` and `Editor.AssetCreatorAttribute` are public API of
  ScriptCore and need to stay compatible.
- A file of a project creator is a misc file, unless its extension belongs to an
  asset type of the engine. Own asset types from C# are a separate phase in the
  roadmap.
- Project creators appear after the editor started, because scripts are
  compiled at startup.
