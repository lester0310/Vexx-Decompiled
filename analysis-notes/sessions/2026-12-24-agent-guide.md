# Guide for an agent that matches one area

You own the source files named in your task, in your own work tree. `AGENTS.md` is binding.

## Method (measured on `bosses_yabu_final_encounter`: 21 functions in about 15 minutes)

1. `python3 tools/match/check.py UNIT` lists the open functions as `name:instructions:different`.
2. `python3 tools/match/show.py UNIT F1 F2 ...` prints 10 to 25 retail functions at once, with symbols and float values.
3. Read the declarations of the file once. Extend its structs with the fields you need. Look at how a matched file writes the same class or call
   (`grep -n <symbol> src/game/*.cpp`), and at `analysis-notes/runs/ps2-gc-function-matches.tsv` for names.
4. Write **all** of them in one edit, compile once, then `check.py UNIT 20` shows the small differences. Fix them in batches, two or three rounds.
5. Leave a function after about 5 failed forms and take the next. Easy and small functions first, then medium, then large.
6. For a difference, search `analysis-notes/evidence/compiler-lever-playbook.md` with grep. Do not read it whole.

## Frequent causes

- Frame 8 bytes too small for each saved float register: the unit needs `extra_cflags=["-mps-float"]`.
- `crclr 4*cr1+eq` before a list helper: declare it `void f(T* out, ...)`, or returning a class that has a copy constructor.
- `lis` of a constant before a call and `lfs` after it: `const float limit = K;` before the call. A plain `float` does not do it.
- A class of one word at 8-byte steps on the stack: put both in one struct, or give the class no copy constructor.
- Nested `li rX,0 ... li rX,1` results: nested inline functions, one for each parent class.
- Values that are used again after a call come from inline functions with a reference or pointer parameter.
- Container code (`reserve`, `insert`, `erase`, list `remove`) is in `src/game/x_vector.hpp` and `src/game/x_list.hpp`.
- Names that are not C++ identifiers: use `sym_...` in the source and a `[sym, retail name]` pair for your object in `tools/sym_fixups.json`.

## Rules

- Pure C++98. No inline asm, register pins, empty asm constraints or stand-in code. No exception on your own: write the request in your report.
- Do not lose a function that is exact now. Do not change files of other areas. A shared `*_decls.hpp` may only grow, and prefer types in your own `.cpp`.
- In `configure.py`, `splits.txt` and `sym_fixups.json` change only the lines of your units. Never revert those files as a whole.
- Only compile single objects (`check.py`). Do not run a full build, `main.dol`, the report or the dashboard: the coordinator does that.
- `python3 tools/lint_fakes.py game/UNIT` must show 0 blocking before each commit.
- Commit on your branch after every 10 to 15 new functions, at the latest every 30 minutes. End the message with the line
  `Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>`. Never push, never touch `main`, never use `git stash`, `reset`, `checkout` or `restore`.
- Never search from `/` or the home folder. Keep tool output small: it is your context.
- At the end add a dated bullet to `analysis-notes/units/UNIT/index.md` (counts, open functions with what was tried), commit, and report in at most 15 lines:
  exact functions before and after for each unit, what is left, new levers, exception requests.

- For a near match before calls, run `python3 tools/search/flip_returns.py UNIT` (tries other declared return types of the called helpers).
- `check.py` also lists wrong branch targets. `python3 tools/match/constants.py UNIT` compares the values of the constants. Run both before each commit: a function is exact only when all three agree.
