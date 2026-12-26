# static_mesh_resource

## Attempts

- 2026-12-26: `CStaticMesh` and `CStaticMeshResource` are real classes on the shared `CMesh` and `CMeshResource` (`static_mesh.hpp`), 31/31, own method tables (0x802D1BD0, 0x802D1D58). `CStaticMeshBase` has no destructor of its own: with a declared one the destructor of `CStaticMesh` would call it, but retail calls the one of `CMesh`.
