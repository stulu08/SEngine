# 005: The file watcher compares with the disk instead of replaying events

| | |
|---|---|
| Status | Accepted |
| Date | 2026-12-19 |
| Scope | `FileWatcher` and `AssetsManager` of the engine, the editor |

## Context

Files changed outside of the editor were not noticed. A changed texture kept its
old content until the next start. A file renamed in the Explorer left its meta
file behind, so it got a new id and every reference to it was lost. Scripts were
only compiled at startup.

## Options

1. Polling the asset folder with `std::filesystem::last_write_time`.
2. Operating system notifications (`ReadDirectoryChangesW` on Windows),
   replaying every event on the registry as it arrives.
3. Operating system notifications, but deciding from the files on disk once
   nothing changed for a moment.

## Decision

Option 3. `FileWatcher` in `Stulu/Resources` collects the events on a background
thread, the Windows implementation lives in `Platform/Windows`. `Poll` returns
them after 300 ms without new events. `AssetsManager::ApplyFileEvents` checks
every affected path against the disk and the registry:

- A file whose meta file is registered under another path that is gone was moved,
  its path is updated.
- A renamed file gets its old meta file, if it has none yet. A file that appears
  while a file of the same name and with a meta file disappears was moved
  without its meta file and gets it as well. An existing meta file is never
  overwritten.
- A file copied together with its meta file gets a new id.
- A registered file that is gone is removed after all moves, its meta file is
  deleted.
- A file with a new write time is loaded again in place through
  `SharedAssetData::Reload`, so handles stay valid. Models only log a warning,
  loading registers their meshes and materials a second time.

The editor owns the watcher for the asset folder. It reports changes of the open
scene instead of loading them, and compiles the scripts in the background when a
`.cs` file changed. The new assembly is loaded when compiling succeeded and no
scene is running, see [006](006-scripts-reload-in-a-new-app-domain.md).

## Rationale

- Programs save through temporary files and renames. Replaying such a sequence
  would move the meta file to the backup and delete the asset. The files on disk
  after the sequence show what really happened.
- Notifications cost nothing while nothing changes, polling would read the whole
  asset folder over and over.
- The write time tells changes apart from the editor's own saves and from moves,
  which keep it.

## Consequences

- Only Windows watches files. On other platforms `FileWatcher::Create` returns
  nullptr and changes are loaded on the next start.
- The asset browser no longer registers unknown files while it draws them, it
  would give a renamed file a new id before the watcher moves the meta file.
  New files appear once the watcher handled them.
- A file moved without its meta file keeps its id only if no other file of the
  same name disappeared in the same moment, otherwise it gets a new id.
- A changed file included by a shader does not reload the shader.
- The native assembly of a project is still only loaded at startup.
