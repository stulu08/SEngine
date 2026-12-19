# 006: Scripts reload in a new app domain

| | |
|---|---|
| Status | Accepted |
| Date | 2026-12-19 |
| Scope | `AssemblyManager`, `ScriptAssembly`, `MonoObjectInstance`, the editor |

## Context

The editor compiles the scripts when a `.cs` file changed ([005](005-the-file-watcher-compares-with-the-disk.md)).
`AssemblyManager::Reload` loaded the new assembly into the running app domain.
Mono keeps assemblies by name per domain, so from the second reload on it
returned the assembly loaded first and the editor ran old code.

## Options

1. Load every build under a new assembly name into the same domain.
2. Unload the app domain and load both assemblies into a new one.
3. Restart the editor after compiling.

## Decision

Option 2. `AssemblyManager::Reload`

1. stops tracking the managed asset handles,
2. backs up the field values of every object and frees its handle,
3. unloads the app domain and creates a new one,
4. loads the script core and the project assembly,
5. creates every object again from its class name and restores its fields,
6. releases the asset references the old domain held.

Field values are copied into native buffers. Assets are kept by id and game
objects by entity, so the backup does not depend on the domain. A script whose
class is gone keeps its backup and has no object until the class exists again.

The editor drops its managed inspectors and asset creators before the reload and
creates them afterwards.

## Rationale

- Option 1 grows the memory with every reload, Mono can not unload a single
  assembly.
- Option 3 loses the editor state and takes seconds instead of under one.
- A new domain also drops all static fields of the scripts, so a reload behaves
  like a start.

## Consequences

- Every Mono handle (class, method, field, object, type) taken before a reload
  is invalid afterwards. Code holding one has to take it again after
  `AssemblyManager::Reload`, the editor does so in `MainLayer::ReloadScripts`.
- Native code must never switch the current domain while managed code runs.
  `AssetHandle::CleanUpAssets` attached the thread to the root domain on every
  call. Scripts were then compiled into the root domain, which outlives the
  reload, and called freed code afterwards.
- `onAwake` runs again for every script after a reload.
- Static fields of scripts start with their initial values after a reload.
