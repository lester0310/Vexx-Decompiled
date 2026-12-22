---
unit: game/fn_80250488
symbol: fn_80250488
status: open
score: 268/296 bytes
updated: 2026-12-21
levers: []
---

# fn_80250488

## Summary

Out-of-line copy of `x_std::vector<T>::erase(T*)` for a 40-byte item. Split from `engine_bucket_allocator_bridge` so
that the other 59 functions could be promoted.

## Attempts

- 2026-12-21: the shared template in `x_vector.hpp` matches this member for 4-, 8- and 16-byte items but not here.
  Retail copies both pointers for the block move, computes the next `to` and `from` from those copies before the
  move, and assigns them after it, so both stay in separate registers. Result: 268/296 bytes.
  About 1,200 copy-loop forms were scored (post-increment, helper functions, one-field iterators, tail recursion,
  items with their own `operator=`, end pointers). Best is 0.865 similarity with `nextTo` and `nextFrom` locals:
  the size is right, but `from` and `count` get r7/r6 instead of r0/r7. That form was not kept because it does not
  match the smaller items.
- 2026-12-22: Solved by the parameter order of copyItems(to, from, count) in x_vector.hpp, found on the 52-byte copy fn_80231024. Result: matched, 1/1.
