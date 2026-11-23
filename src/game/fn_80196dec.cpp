// MATCHING: 35/35 instructions (140 B). Exact match.
// Lever:
// 1. Vector local alias preservation via pointer binding `vector3* d = &delta; *d = *(vector3*)(other + 0x48);`
// 2. Modifying fields through pointer `d->...` prevents GCC's early tree/RTL optimization from
//    collapsing stack offset addresses into virtual_stack_vars_rtx. This maintains alias dependency
//    between store `*(d)` and `delta.x`, preventing premature Haifa scheduler hoisting of loads,
//    flushing CSE memory equivalence on store through r9, and reproducing retail's `lfs f1, 8(r1)` reload.

struct vector3 {
    float x;
    float y;
    float z;
};

extern "C" {
extern const float lbl_8027CEA0;
float x_atan2__Fff(float, float);
float x_ModAngle__Ff(float);

float fn_80196DEC(char* self, char* other) {
    vector3 delta;
    vector3* d = &delta;
    *d = *(vector3*)(other + 0x48);
    vector3* base = (vector3*)(self + 0x48);

    d->x -= base->x;
    d->y -= base->y;
    d->z -= base->z;

    return x_ModAngle__Ff(x_atan2__Fff(d->x, d->z) + lbl_8027CEA0);
}
}
