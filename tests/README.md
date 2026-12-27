# Tests

Python unit tests for the project's tools. Run from the repository root:

```bash
python3 -m unittest discover -s tests
```

- `test_verify_unit.py`: branch-relocation cases for `tools/verify_unit.py`.
- `test_codewarrior_units.py`: symbols and padding of units that CodeWarrior builds (`tools/verify_unit.py`).
- `test_asm_exceptions.py`: only the recorded assembly is let through (`tools/asmcheck.py`).
- `test_symfix_rounds.py`: two spellings of one function in an object (`tools/symfix.py`).
- `test_symfix_vtable.py`, `test_symfix_rodata.py`, `test_symfix_stripped.py`, `test_symfix_branches.py`: method tables, constants that belong to another file, removed copies, and jump distances (`tools/symfix.py`).
- `test_pair_methods.py`: retail symbols for the methods of shared classes (`tools/names/pair_methods.py`), and a compile without an object is an error (`tools/wibo`).
- `test_run_compiler.py`: a frozen compiler is stopped and started again (`tools/run_compiler.py`).
- `test_dashboard_history.py`: snapshots of the History tab (`tools/dashboard_history.py`).
- `test_readme_images.py`: pictures of README.md (`tools/readme_images.py`).
- `test_tracked_files.py`: no links and no local-only folders in Git.
- `test_data_progress.py`: data figures of the dashboard.
- `test_naming_progress.py`: naming figures of the dashboard (`tools/naming_progress.py`).
- `test_readme_progress.py`: badges and progress table of README.md (`tools/readme_progress.py`).
- `test_rename_files.py`, `test_range_check.py`, `test_read_ps2_symbols.py`: file renames, retail values of constants, and the symbols of the PS2 build.
- `test_names.py`: spelling conversion, renaming, name checks and the comments of inferred names in `tools/names/`.

The former native host tests (`*_host.cpp`) and their `native/build.py`
harness stopped building in November 2026 and were retired.
