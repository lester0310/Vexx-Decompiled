---
unit: calculator
status: matched
score: 17/17
updated: 2026-12-24
---

# calculator

`CCalculator` (0x800ADB3C-0x800AF8E0): compiles expressions such as `m1 = max(x * 2, 0.5)` to steps of one or two bytes and evaluates them with a stack. A parser with one function per level
(assignment, and/or, comparison, sum, product, sign, value), and 11 memories. Class names and the names of `CompileCalculation`, `Calculate` and `ParseExpression` come from the PS2 release; the rest are guesses.
Compiled with `-mps-float`.

## Attempts

- 2026-12-24: 17/17 from nothing. What mattered: `InRange` with the limits as arguments; `string& append(...)`; the total size in a variable; a `case` for step 0 in `Calculate`.
