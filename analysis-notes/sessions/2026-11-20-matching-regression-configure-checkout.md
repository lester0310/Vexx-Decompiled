# Matching-count regression: uncommitted `configure.py` promotions discarded by `git checkout`

**Date:** 2026-11-20 (CST) / 2026-11-21 UTC
**Symptom:** The dashboard's **Configured Matching units** card fell from **1,399 → 1,236**.
**Status:** Root-caused and recovered. `configure.py` is back to **1,399 Matching**; retail DOL SHA-1 is OK.

---

## 1. Root cause

`Object(Matching, ...)` flags live only in the working tree between promotions and
the next commit. Several agents run `git checkout <file>` to "revert exploratory
edits"; when the path is `configure.py`, that silently discards **every uncommitted
promotion in the shared worktree**, not just the exploratory edit. `NonMatching`
units still link the retail object, so the DOL SHA-1 gate keeps passing and the loss
is invisible until the dashboard is regenerated.

This has now happened twice in one day:

| # | UTC time | Local (CST) | Session | Command |
|---|---|---|---|---|
| 1 | 2026-11-20 16:38:09Z | 10:38 | Gemini `d4e87215` | `git checkout config/GJXP51/splits.txt configure.py` |
| 2 | 2026-11-21 02:43:17Z | 20:43 | Gemini `879c6829` | `git checkout configure.py` |

The second checkout is the one that produced the 1,399 → 1,236 drop.

### Evidence

* `d4e87215` transcript, `2026-11-21T02:23:10Z`:
  `Total Matching: 1399 / Total Non-Matching: 537`.
* `879c6829` transcript, `2026-11-21T02:43:17Z`:
  ```python
  subprocess.run(["git", "checkout", "configure.py"])
  ```
  Output: `Updated 1 path from the index`.
* `879c6829`, `2026-11-21T02:45:08Z`: `Matching: 1229, NonMatching: 709`
  (exactly `HEAD` `501fa31`).
* After the checkout other agents re-promoted 9 units
  (`fn_80196dec`, `fn_80198f18`, `fn_801ac4d0`, `fn_801a9d58`, `fn_801a9de4`,
  `fn_801a9e70`, `fn_801a9efc`, `fn_801aa060`, `fn_801aa0ec`) → 1,238, which is the
  state that produced the 1,236 dashboard reading.

`HEAD` has never contained 1,399: it has **1,229 Matching / 709 NonMatching**.
The entire difference was uncommitted work.

---

## 2. Recovery

The lost set was reconstructed from the promotion commands and the verified-unit
list saved during the same session (`/tmp/verified_ok.json`, 140 units), plus the
later individual promotions:

| Source | Units |
|---|---:|
| 100%-fuzzy audit + `verify_unit` + `asmcheck` (`verified_ok.json`) | 140 |
| Six-unit `.rodata` cluster (`17:01Z`) | 6 |
| Nine-unit promotions (`17:38Z`) | 9 |
| `fn_801a77a8`, `fn_801a87bc` | 2 |
| `fn_801a7a48`, `fn_801a8544`, `fn_801a02d0` | 3 |
| `fn_8017fd6c`, `fn_8019ed20`, `fn_80198a50` | 3 |
| `fn_801a5484`, `fn_80161d70`, `fn_8015d128`, `fn_801abf44` | 4 |
| `fn_80198f18`, `fn_801ac4d0`, `fn_80196dec` | 3 |
| **Union (deduplicated)** | **171** |

Of the 171, 9 were already re-promoted after the checkout, leaving **162** to
restore. The reconstructed union projected exactly **1,399 Matching**, i.e. it
reproduces the pre-checkout state.

**One candidate was rejected:** `fn_801b3d4c` (promoted at 02:36Z, just before the
checkout) fails under the stock compiler — `verify_unit` reports
`FAIL fn_801B3D4C 30/34 first@0048`. It only matched with the experimental
`3.9.3-v1.79-off` front end. It was left `NonMatching`.

The complete restored list is in
[`matching-regression-2026-11-20-recovered-units.txt`](../runs/evidence-data/matching-regression-2026-11-20-recovered-units.txt).

### Gates after restoration

* `python3 configure.py` → **1,399 Matching / 537 NonMatching**.
* Forced a fresh compile of all 161 restored units (deleted
  `build/GJXP51/src/game/<unit>.o`, rebuilt) — no stale-object shortcuts.
* `tools/verify_unit.py ... --all` → **161/161 OK**.
* `tools/asmcheck.py` → **161/161 with 0 asm instructions**.
* `ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1` →
  **`build/GJXP51/main.dol: OK`** (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
* `report.json`: `complete_units` **1,236 → 1,397**,
  `complete_code` **148,348 → 174,484 bytes**.

### Why the dashboard says 1,397, not 1,399

Two entries in `configure.py` (`fn_801a6924`, `fn_801a9998`) were merged into
`fn_801a68c0.cpp` and `fn_801a9934.cpp` in the uncommitted `splits.txt` work
(17:48Z). They are still `Matching` in `configure.py` but no longer exist as
separate dashboard/report units, so the card reads 1,397 of 1,934 units. No
matched code is missing.

---

## 3. Prevention

**Do not run `git checkout`, `git restore`, `git reset`, or `git stash` on
`configure.py` or `config/GJXP51/splits.txt` while work is uncommitted.** They
carry the authoritative promotion set and the split definitions, and both are
shared mutable state in this repository.

Recommended workflow:

1. After the full promotion gate passes (verify + asmcheck + DOL SHA + report),
   **commit immediately**. A promotion is not durable until it is committed.
2. To undo an exploratory edit, restore only the affected hunks
   (`git diff` / `git restore -p`) or edit the file back by hand — never the
   whole file.
3. Before copying an old `configure.py` over the current one, diff the
   `Object(Matching, ...)` lines and re-verify anything being demoted.

A matching-count drop in the dashboard should be treated as data loss, not as a
display bug: compare `grep -c 'Object(Matching' configure.py` with the last known
count before regenerating the report.
