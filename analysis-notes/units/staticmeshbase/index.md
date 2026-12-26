# StaticMeshBase

## Attempts

- 2026-12-26: on the real class of `static_mesh.hpp` 3/3 exact (`m_resource` is set in the body of the constructor) and its table (0x802D2C08) agrees. Put back: the compiler also makes the shared copy of the implicit destructor (32 bytes), which retail has at 0x8025660C.
  A destructor that is written out stores the table and makes `~CStaticMesh` 12 bytes too long. See [`2026-12-26-method-tables-and-link-order.md`](../../sessions/2026-12-26-method-tables-and-link-order.md).
- 2026-12-26: real class (`static_mesh_base.hpp`); the method table (0x802D2C08, 392 bytes) comes from our source. 3/3 exact, no exception. The class has no destructor of its own (`~CStaticMesh` calls the one of `CMesh`), and retail keeps the implicit one at 0x8025660C. Only `StaticMeshBase.cpp` declares it (`STATIC_MESH_BASE_SOURCE`): so the table refers to the retail copy, and the compiler does not write another one.
