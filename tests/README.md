# Tests

Python unit tests for the project's tools. Run from the repository root:

```bash
python3 -m unittest discover -s tests
```

- `test_verify_unit.py`: branch-relocation cases for `tools/verify_unit.py`.
- `test_symfix_rounds.py`: two spellings of one function in an object (`tools/symfix.py`).
- `test_pair_methods.py`: retail symbols for the methods of shared classes (`tools/names/pair_methods.py`), and a compile without an object is an error (`tools/wibo`).
- `test_run_compiler.py`: a frozen compiler is stopped and started again (`tools/run_compiler.py`).
- `test_dashboard_history.py`: snapshots of the History tab (`tools/dashboard_history.py`).
- `test_readme_images.py`: pictures of README.md (`tools/readme_images.py`).
- `test_tracked_files.py`: no links and no local-only folders in Git.
- `test_data_progress.py`: data figures of the dashboard.
- `test_naming_progress.py`: naming figures of the dashboard (`tools/naming_progress.py`).
- `test_names.py`: spelling conversion, renaming, name checks and the comments of inferred names in `tools/names/`.

The former native host tests (`*_host.cpp`) and their `native/build.py`
harness stopped building in November 2026 and were retired.
