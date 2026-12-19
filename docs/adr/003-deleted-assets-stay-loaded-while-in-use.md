# 003: Deleted assets stay loaded while they are in use

| | |
|---|---|
| Status | Accepted |
| Date | 2026-12-16 |
| Scope | `AssetsManager`, asset browser of the editor |

## Context

`AssetHandle` stores a raw pointer to the `SharedAssetData` that the
`AssetsManager` owns. Scenes, materials, models, previews and C# objects keep
such handles. Removing an asset from the registry destroyed the data, so the
next access through any remaining handle used freed memory. Nothing called
`RemoveAsset` yet, deleting files in the asset browser is the first user.

## Options

1. Refuse to delete an asset that is in use.
2. Invalidate all handles when an asset is deleted.
3. Delete the files, and keep the data while handles exist.

## Decision

Option 3. `RemoveAsset` destroys the data only when the reference count is zero.
Otherwise the asset stays registered as a memory asset until the application
closes: its path is replaced by `MemoryAssetPath`, and an additional reference
keeps it from being unloaded.

The asset browser deletes files permanently, after a confirmation. It deletes
before the next frame is drawn, because the current one still uses the textures
of the previews.

## Rationale

- The reference count does not tell who uses an asset. A refused deletion could
  not name the reason, and models always hold a reference to themselves.
- Handles do not know each other. Invalidating them would need a registry of all
  handles, or an indirection on every access.
- Without the old path, a new file with the same name gets its own asset instead
  of the deleted one.

## Consequences

- An open scene looks unchanged after one of its assets was deleted. The asset is
  missing the next time the project is opened.
- References in saved scenes and materials are not cleaned up, they resolve to an
  invalid asset.
- Code that resolves ids has to handle missing assets. A skybox with a missing
  texture is loaded as an empty cube map.
