# Notes migration (2026-12-17)

## Summary

Moved the legacy `analysis-notes` folders into the structure in
[`analysis-notes/README.md`](../README.md). Files were moved, not rewritten.
Unit-named notes went to `units/<unit>/`, session notes to `sessions/`, and
generated output to `runs/` (git-ignored). The playbook and blocked registry stayed in `evidence/`.

## Mapping (9,263 files)

| Old location | New location | Files |
|---|---|---|
| `evidence/fn_*` (unit-named notes) | `units/<unit>/YYYY-MM-DD-<topic>.md` | ~340 |
| `evidence/*.md` (other dated or topic notes) | `sessions/YYYY-MM-DD-<topic>.md` | ~400 |
| `evidence/<folder>/` (test folders) | `runs/sessions-evidence/<folder>/` | 224 |
| `evidence/*.s`, `*.json`, `*.py`, `*.txt` | `runs/evidence-data/` | 111 |
| root-level `*.md` | `sessions/` (date prefix kept or added) | ~140 |
| root-level data (`*.tsv`, `*.txt`) | `runs/root-data/` | 5 |
| `work/` | `runs/sessions-work/` | 1,773 |
| `bundles/` | `runs/sessions-bundles/` | 45 |
| `candidates/` | `runs/candidates/` | 5,515 |
| `agent-runs/` | `runs/agent-runs/` | 483 |
| `agent-candidates/` | `runs/agent-candidates/` | 377 |

Unit folder names are lowercase (`units/fn_80196f8c/`) to match `src/`.
The full old-to-new mapping is in `runs/migration-2026-12-17-manifest.json`.

## Reference updates

Path references in `.md`, `.py`, `.json`, `.js`, `.html` and `.txt` files were rewritten
to the new locations, including absolute paths under the repo root. Machine logs
(`graphify-out/`, `runs/`) were skipped. Remaining stale references are older
text that never resolved: `blocked-registry` without its extension, placeholder
paths like `evidence/.../target.s`, and a few links that pointed to files that
never existed.

## Open

- Per-unit `index.md` files have not been created yet. The migrated notes have no index.
- Dates for some `sessions/` names are inferred from the original file names, not from content.
