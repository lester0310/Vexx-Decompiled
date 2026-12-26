# Assembly request for `fn_800F5454` (Anim::CSkeleton::Evaluate)

Kind: one inline helper with 50 assembly instructions, used three times (150 of 1749 instructions). Status: **approved by delegated decision on 2026-12-24** and applied: 27 of 27 functions exact.

## 1. Levers tested

| Matrix product | Instructions different |
|---|---|
| `__builtin_ps_*`, as committed | 367 of 1749 (all other parts of the function are the same source) |
| assembly below | 0 of 1749, and 27 of 27 functions of the unit exact |
| assembly with `r0` in the clobber list | 10 (other registers for two values) |
| assembly with a compiler-chosen register for the zero, in the same or in its own block | 167 / 86 |

Evidence that the original was assembly: the same 50 instructions in the same order on f0-f13 in three places, `mtgqr 7,r0` (the compiler has no such output)
and `psq_l`/`psq_st` with GQR 7, while the builtins use GQR 0. The compiler never repeats a register choice like that in three surroundings.

## 2. Earlier approvals

`x_sqrt__Ff`, `x_asin__Ff` and `x_1oversqrt__Ff` (`docs/asm-exceptions.md`): paired-single blocks with fixed registers in a shared inline helper of game code. This case is the same kind, only longer.
Unlike them, it also writes a special register (GQR 7).

## 3. Meaning and port

`Evaluate` builds the matrices of all bones each frame. The helper computes `out = a * b` for two bone matrices (parent and child, then the inverse bind matrix). Nothing in it is a guess.
A port replaces it with the C++ `multiply` that is committed now, which computes the same product.
The block does not name `r0` and memory as changed, because only this gives the retail code. That is safe here only as far as the exact output shows it.

## Source

Replace `FloatPair` and `multiply` in `src/game/skeleton.cpp` with this, and add 150 for `fn_800F5454` in `tools/asmcheck.py` and `docs/asm-exceptions.md`.
SN's assembler stops without a message at `mtgqr 7,0`, so the block uses the same instruction as `mtspr 919,0`.

```cpp
inline void multiply(Matrix16& out, const Matrix16& a, const Matrix16& b) {
    const Matrix16* pb = &b;
    __asm__ __volatile__(
        "li 0,0\n"
        "mtspr 919,0\n"
        "psq_l 4,0(%0),0,7\n"
        "psq_l 5,8(%0),1,7\n"
        "psq_l 6,0(%1),0,7\n"
        "psq_l 7,8(%1),1,7\n"
        "ps_muls0 0,6,4\n"
        "psq_l 8,16(%1),0,7\n"
        "ps_muls0 1,7,4\n"
        "psq_l 9,24(%1),1,7\n"
        "ps_madds1 0,8,4,0\n"
        "psq_l 10,32(%1),0,7\n"
        "ps_madds1 1,9,4,1\n"
        "psq_l 11,40(%1),1,7\n"
        "ps_madds0 0,10,5,0\n"
        "psq_l 12,16(%0),0,7\n"
        "ps_madds0 1,11,5,1\n"
        "psq_st 0,0(%2),0,7\n"
        "ps_muls0 2,6,12\n"
        "psq_st 1,8(%2),1,7\n"
        "ps_muls0 3,7,12\n"
        "psq_l 13,24(%0),1,7\n"
        "ps_madds1 2,8,12,2\n"
        "psq_l 4,32(%0),0,7\n"
        "ps_madds1 3,9,12,3\n"
        "psq_l 5,40(%0),1,7\n"
        "ps_madds0 2,10,13,2\n"
        "ps_muls0 0,6,4\n"
        "psq_st 2,16(%2),0,7\n"
        "ps_madds0 3,11,13,3\n"
        "ps_muls0 1,7,4\n"
        "psq_st 3,24(%2),1,7\n"
        "ps_madds1 0,8,4,0\n"
        "ps_madds1 1,9,4,1\n"
        "psq_l 2,48(%1),0,7\n"
        "ps_madds0 0,10,5,0\n"
        "psq_l 12,48(%0),0,7\n"
        "ps_madds0 1,11,5,1\n"
        "psq_l 3,56(%1),1,7\n"
        "ps_madds0 2,6,12,2\n"
        "psq_l 13,56(%0),1,7\n"
        "ps_madds0 3,7,12,3\n"
        "ps_madds1 2,8,12,2\n"
        "psq_st 0,32(%2),0,7\n"
        "ps_madds1 3,9,12,3\n"
        "ps_madds0 2,10,13,2\n"
        "psq_st 1,40(%2),1,7\n"
        "psq_st 2,48(%2),0,7\n"
        "ps_madds0 3,11,13,3\n"
        "psq_st 3,56(%2),1,7"
        : : "b"(pb), "b"(&a), "b"(&out) : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "fr12", "fr13");
}
```
