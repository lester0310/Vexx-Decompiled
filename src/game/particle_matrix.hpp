#ifndef GAME_PARTICLE_MATRIX_HPP
#define GAME_PARTICLE_MATRIX_HPP
#include "game/particle_types.hpp"

typedef float ps_pair __attribute__((mode(PS)));
// The product of two matrices, written with paired singles. INFERRED: the names.
static inline const ps_pair* Pairs(const matrix4& m) { return reinterpret_cast<const ps_pair*>(&m); }
struct PsMatrix : matrix4 {
    PsMatrix() {}
    PsMatrix(ps_pair p0, ps_pair p1, ps_pair p2, ps_pair p3, ps_pair p4, ps_pair p5, ps_pair p6, ps_pair p7) {
        ps_pair* ps = reinterpret_cast<ps_pair*>(this);
        ps[0] = p0; ps[1] = p1; ps[2] = p2; ps[3] = p3; ps[4] = p4; ps[5] = p5; ps[6] = p6; ps[7] = p7;
    }
};
static inline PsMatrix Product(const matrix4& ma, const matrix4& mb) {
    const ps_pair* a = Pairs(ma); const ps_pair* b = Pairs(mb);
    return PsMatrix(
        __builtin_ps_madds0(a[4], b[1], __builtin_ps_madds1(a[2], b[0], __builtin_ps_muls0(a[0], b[0]))),
        __builtin_ps_madds0(a[5], b[1], __builtin_ps_madds1(a[3], b[0], __builtin_ps_muls0(a[1], b[0]))),
        __builtin_ps_madds0(a[4], b[3], __builtin_ps_madds1(a[2], b[2], __builtin_ps_muls0(a[0], b[2]))),
        __builtin_ps_madds0(a[5], b[3], __builtin_ps_madds1(a[3], b[2], __builtin_ps_muls0(a[1], b[2]))),
        __builtin_ps_madds0(a[4], b[5], __builtin_ps_madds1(a[2], b[4], __builtin_ps_muls0(a[0], b[4]))),
        __builtin_ps_madds0(a[5], b[5], __builtin_ps_madds1(a[3], b[4], __builtin_ps_muls0(a[1], b[4]))),
        __builtin_ps_madds0(a[4], b[7], __builtin_ps_madds1(a[2], b[6], __builtin_ps_madds0(a[0], b[6], a[6]))),
        __builtin_ps_madds0(a[5], b[7], __builtin_ps_madds1(a[3], b[6], __builtin_ps_madds0(a[1], b[6], a[7]))));
}

#endif
