# StaticMeshBase

## Attempts

- 2026-12-26: on the real class of `static_mesh.hpp` 3/3 exact (`m_resource` is set in the body of the constructor) and its table (0x802D2C08) agrees. Put back: the compiler also makes the shared copy of the implicit destructor (32 bytes), which retail has at 0x8025660C.
  A destructor that is written out stores the table and makes `~CStaticMesh` 12 bytes too long. See [`2026-12-26-method-tables-and-link-order.md`](../../sessions/2026-12-26-method-tables-and-link-order.md).
