// Vexx (GJXP51) - Dolphin SDK: matrix by vector products
// Range: 0x8021929C - 0x80219344
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.
struct Vec3 {
    float x, y, z;
};

extern "C" {
// 0x8021929C: rotates and moves a point
// ASM EXCEPTION (docs/asm-exceptions.md): paired singles
// Name from the official library, identified by use; not in the PS2 symbols.
asm void PSMTXMultVec(const float matrix[3][4], const Vec3* from, Vec3* to) {
    nofralloc
    psq_l   f0,0(r4),0,0
    psq_l   f2,0(r3),0,0
    psq_l   f1,8(r4),1,0
    ps_mul  f4,f2,f0
    psq_l   f3,8(r3),0,0
    ps_madd f5,f3,f1,f4
    psq_l   f8,16(r3),0,0
    ps_sum0 f6,f5,f6,f5
    psq_l   f9,24(r3),0,0
    ps_mul  f10,f8,f0
    psq_st  f6,0(r5),1,0
    ps_madd f11,f9,f1,f10
    psq_l   f2,32(r3),0,0
    ps_sum0 f12,f11,f12,f11
    psq_l   f3,40(r3),0,0
    ps_mul  f4,f2,f0
    psq_st  f12,4(r5),1,0
    ps_madd f5,f3,f1,f4
    ps_sum0 f6,f5,f6,f5
    psq_st  f6,8(r5),1,0
    blr
}

// 0x802192F0: rotates a direction, without the translation
// ASM EXCEPTION (docs/asm-exceptions.md): paired singles
// Name from the official library, identified by use; not in the PS2 symbols.
asm void PSMTXMultVecSR(const float matrix[3][4], const Vec3* from, Vec3* to) {
    nofralloc
    psq_l   f0,0(r3),0,0
    psq_l   f6,0(r4),0,0
    psq_l   f2,16(r3),0,0
    ps_mul  f8,f0,f6
    psq_l   f4,32(r3),0,0
    ps_mul  f10,f2,f6
    psq_l   f7,8(r4),1,0
    ps_mul  f12,f4,f6
    psq_l   f3,24(r3),0,0
    ps_sum0 f8,f8,f8,f8
    psq_l   f5,40(r3),0,0
    ps_sum0 f10,f10,f10,f10
    psq_l   f1,8(r3),0,0
    ps_sum0 f12,f12,f12,f12
    ps_madd f9,f1,f7,f8
    psq_st  f9,0(r5),1,0
    ps_madd f11,f3,f7,f10
    psq_st  f11,4(r5),1,0
    ps_madd f13,f5,f7,f12
    psq_st  f13,8(r5),1,0
    blr
}
}
