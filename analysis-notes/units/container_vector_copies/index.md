---
unit: container_vector_copies
status: matched
score: 34/34
updated: 2026-12-24
---

# container_vector_copies

Separate copies of `x_std::vector` members and a few algorithms, 0x80225804-0x802260E8. Uses the shared templates of `x_vector.hpp` and `x_list.hpp`.

## Attempts

- 2026-12-24: 34/34, promoted. 32/34 on the first draft. The lookup in the region list needs `++it` in the `for` header.
