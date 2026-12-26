# PredefinedLinkCauses

- **Source:** `src/game/PredefinedLinkCauses.cpp`. INFERRED: the file name, from the classes.
- **Range:** 0x8005B6F0-0x8005F2A0, 116 functions; `.rodata` 0x8025C6C8-0x8025CEF0
- **Status:** Matching, 116/116

## Attempts

- 2026-12-25: joined from `predefined_link_causes` and `link_event_parameters`. No exception.
  - The 27 property tables are in the source now, made from the retail bytes (`analysis-notes/runs/joins-tools/tables.py`). They give the short names of the fields in the level files.
  - Strings that only tables use are literals; GCC keeps one copy of equal texts, as in retail ("C" stands in nine tables). Strings that code reads keep their label.
  - The tables are at the end of the file. The declarations in the shared headers are arrays now.
  - "A" of `CSoundLinkCause` needs a name too: as a literal it comes after "SC", and only the check of main.dol shows it (every function is exact in both cases).
