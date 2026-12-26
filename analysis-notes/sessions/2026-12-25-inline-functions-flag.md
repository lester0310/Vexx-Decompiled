# Was the game built with `-finline-functions`? (2026-12-25)

Follow-up of the [join trial](2026-12-25-join-trial-sliph.md). All tests used scratch copies. No source file and no flag changed.

## Answer

**Very probably yes, for most of the game. But we do not need the flag, and turning it on would do harm.**

With this flag the compiler writes the functions of a file in two groups: first the ones that are too large to expand inline, then the small ones. Each group keeps the order of the source.

## Evidence

1. **Order in retail.** The PS2 build gives the source order. For each original file with 8 or more functions known by name (148 files), I looked for the best split into two groups that each follow the PS2 order.
   97 files fit two groups (95% or more) but not one, 15 fit one group, the others fit less well, often because their borders in `source_files.tsv` mix several files. `Actor` fits completely with 307 functions, of which 61% follow
   a single order. A random order gives 0.58 for 12 functions, 0.33 for 50 and 0.15 for 300.
2. **Source in PS2 order.** A script put the functions of 40 files in PS2 order and compiled them. Functions out of retail's order: 179 without the flag, 81 with it. Files in exact retail order: 0 without, 6 with
   (`actor_mode`, `ambient_volume_manager`, `enemies_predator_path`, `hot_points`, `particle_container`, `random_pick_anim_link`). `Sliph` is one more, done by hand with all 93 functions.
   A function without a PS2 name stayed next to the one before it.
3. **Our sources as they are.** Of 107 units that hold one whole file, 54 compile to the same code in the same order with the flag.

Limits: some of the names come from a matcher that also looks at the order, so the first test is not fully independent. The other 47 files of test 1 and the 81 functions of test 2 are not explained one by one. Likely causes are a function that was
longer in the original (removed debug code counts for the limit), or that was defined in its class.

## Why we do not turn it on

- In 53 of the 107 units the order or the code changes, so they would no longer match.
- It improves no unfinished function. The score of each one is the same or worse in all six units that have them.
- Our files already have the retail order, which gives the same result without the flag.

## What it is good for

- **Borders of files:** a file is a group of large functions, then its static initializer (if any), then a group of small functions. The next large function starts a new file.
- **Order in a port:** the PS2 order is the order of the source. Retail's order is only a product of the compiler.
- **A hint for a function:** a small function in the first group was probably longer in the original.
