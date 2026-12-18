# Compiler-version sweep — 2026-11-11

## Hypothesis

The residual frame-size / register-matrix / bool-idiom / constant-pool /
redundant-`mr` differences are backend behaviour that might change between
ProDG releases. Five releases are installed: 3.5, 3.5b140, 3.7, 3.8.1, 3.9.3.

## Method

Isolated worktree. `config.linker_version` (which defaults every object's
`toolchain_version`) was switched per release, `configure.py` regenerated, the
test objects deleted, and each rebuilt from the same source. Matched counts
were read with `verify_unit --all`.

Representative units, one per class:

| Class | Unit |
| --- | --- |
| frame | `fn_8016f20c`, `player_spin_cutoff` |
| register matrix | `fn_801a3a8c`, `text_iterator_format` |
| bool | `fn_80189048`, `fn_8016e194` |
| constant pool | `fn_8015d128` |
| mixed / large | `platform_gc_dvd_subsystem_suite` |

## Result: no difference

| Unit | 3.5 | 3.5b140 | 3.7 | 3.8.1 | 3.9.3 |
| --- | ---: | ---: | ---: | ---: | ---: |
| `fn_8016f20c` | 78/77 | 78/77 | 78/77 | 78/77 | 78/77 |
| `player_spin_cutoff` | 16/76 | 16/76 | 16/76 | 16/76 | 16/76 |
| `fn_801a3a8c` | 78/76 | 78/76 | 78/76 | 78/76 | 78/76 |
| `text_iterator_format` | 41/77 | 41/77 | 41/77 | 41/77 | 41/77 |
| `fn_80189048` | 81/82 | 81/82 | 81/82 | 81/82 | 81/82 |
| `fn_8016e194` | 72/77 | 72/77 | 72/77 | 72/77 | 72/77 |
| `fn_8015d128` | 77/79 | 77/79 | 77/79 | 77/79 | 77/79 |
| `platform_gc_dvd_subsystem_suite` | 785/909 | 785/909 | 785/909 | 785/909 | 785/909 |

3.5 does emit different object bytes for `fn_8016f20c` (different md5), but the
matched instruction count is unchanged: the difference is not in the
matching-relevant code.

3.8.1 and 3.9.3 are byte-identical for these units.

## Conclusion

The residual classes are invariant across ProDG 3.5–3.9.3. Compiler version is
not the lever. The hypothesis is closed; no toolchain switch will unlock the
101-unit registry (24,908 B) through source recompilation.
