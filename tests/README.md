# Tests

Python unit tests for the project's tools. Run from the repository root:

```bash
python3 -m unittest discover -s tests
```

- `test_verify_unit.py`: branch-relocation cases for `tools/verify_unit.py`.

The former native host tests (`*_host.cpp`) and their `native/build.py`
harness stopped building in November 2026 and were moved to
`archived/host-harness/`.
