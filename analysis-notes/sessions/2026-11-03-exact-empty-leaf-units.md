# Exact empty leaf functions

Promoted 73 standalone four-byte `void` leaf functions from `NonMatching` to
`Matching`. Each source body is empty, each current ProDG object contains one
`blr` with no relocations, and all four bytes match its retail DOL address.

- Manifest: `exact-empty-leaf-units-2026-11-03.json`
- Verify: `python3 analysis-notes/runs/evidence-data/verify-empty-leaf-units.py`

This is byte-match progress for already reconstructed no-op functions; it does
not imply semantic recovery of the larger enclosing gameplay systems. The
container still blocks a fresh full link through `wibo` (`Bad system call`).
