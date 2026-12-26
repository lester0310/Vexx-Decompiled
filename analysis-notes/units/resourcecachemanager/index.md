---
unit: resource_cache_manager
status: matched
score: 20/20
updated: 2026-12-24
---

# resource_cache_manager

`CResourceCacheManager` (0x800ABF2C-0x800ACF5C): keeps textures, meshes and animations that nobody uses in memory until the space is needed.
The range also has the two searches in the resource table (`fn_800ACD94` by name, `fn_800ACE48` for a free entry) and the removal of the
texture manager (`fn_800ACEA4`). "Mesh" for the manager at `lbl_802A6280`, the counters in `MainMemory` and the field names are guesses.
Compiled with `-mps-float`. Constants that the linker kept from stripped functions (0x802667AC on) are not owned.

## Attempts

- 2026-12-24: 20/20 from nothing. New levers are in the playbook: hash read through a reference, vector emptied in the function itself, count in the
  loop condition. The three loops of the flush share one variable.

The source file was `resource_cache_manager.cpp` until 2026-12-26; it is `ResourceCacheManager.cpp` now.
