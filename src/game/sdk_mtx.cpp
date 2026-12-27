// Vexx (GJXP51) - Dolphin SDK: 3x4 matrices
// Range: 0x8002FE4C - 0x8003016C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/sdk_math.hpp"
#include "game/sdk_leftover_data.hpp"

extern "C" {
float tanf(float); // tanf

// Constants, shared with functions that the linker removed
extern const float lbl_80320A30;        // 1
extern const float lbl_80320A34;        // 0
extern const float lbl_80320A40;        // -1
extern const float lbl_80320A44;        // 0.5
extern const float lbl_80320A48;        // pi / 180

// 0x8002FE4C
// Name from the official library, identified by use; not in the PS2 symbols.
void __GXSetRange() {}

static float unit01[2] = {0.0f, 1.0f};

// 0x8002FE50: identity
// Name from the official library, identified by use; not in the PS2 symbols.
void PSMTXIdentity(register float matrix[3][4]) {
    register float zero = lbl_80320A34;
    register float one = lbl_80320A30;
    register float oneZero;
    register float zeroOne;
    // ASM EXCEPTION (docs/asm-exceptions.md): paired singles
    asm {
        psq_st zero, 0x8(matrix), 0, 0
        ps_merge01 zeroOne, zero, one
        psq_st zero, 0x18(matrix), 0, 0
        ps_merge10 oneZero, one, zero
        psq_st zero, 0x20(matrix), 0, 0
        psq_st zeroOne, 0x10(matrix), 0, 0
        psq_st oneZero, 0x0(matrix), 0, 0
        psq_st oneZero, 0x28(matrix), 0, 0
    }
}

// ASM EXCEPTION (docs/asm-exceptions.md): copies a matrix with paired singles
// Name from the official library, identified by use; not in the PS2 symbols.
asm void PSMTXCopy(const float source[3][4], float target[3][4]) {
    nofralloc
    psq_l f0, 0x0(r3), 0, 0
    psq_st f0, 0x0(r4), 0, 0
    psq_l f1, 0x8(r3), 0, 0
    psq_st f1, 0x8(r4), 0, 0
    psq_l f2, 0x10(r3), 0, 0
    psq_st f2, 0x10(r4), 0, 0
    psq_l f3, 0x18(r3), 0, 0
    psq_st f3, 0x18(r4), 0, 0
    psq_l f4, 0x20(r3), 0, 0
    psq_st f4, 0x20(r4), 0, 0
    psq_l f5, 0x28(r3), 0, 0
    psq_st f5, 0x28(r4), 0, 0
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): multiplies matrices with paired singles
// Name from the official library, identified by use; not in the PS2 symbols.
asm void PSMTXConcat(const float a[3][4], const float b[3][4], float target[3][4]) {
    nofralloc
    stwu r1, -0x40(r1)
    psq_l f0, 0x0(r3), 0, 0
    stfd f14, 0x8(r1)
    psq_l f6, 0x0(r4), 0, 0
    lis r6, unit01@ha
    psq_l f7, 0x8(r4), 0, 0
    stfd f15, 0x10(r1)
    addi r6, r6, unit01@l
    stfd f31, 0x28(r1)
    psq_l f8, 0x10(r4), 0, 0
    ps_muls0 f12, f6, f0
    psq_l f2, 0x10(r3), 0, 0
    ps_muls0 f13, f7, f0
    psq_l f31, 0x0(r6), 0, 0
    ps_muls0 f14, f6, f2
    psq_l f9, 0x18(r4), 0, 0
    ps_muls0 f15, f7, f2
    psq_l f1, 0x8(r3), 0, 0
    ps_madds1 f12, f8, f0, f12
    psq_l f3, 0x18(r3), 0, 0
    ps_madds1 f14, f8, f2, f14
    psq_l f10, 0x20(r4), 0, 0
    ps_madds1 f13, f9, f0, f13
    psq_l f11, 0x28(r4), 0, 0
    ps_madds1 f15, f9, f2, f15
    psq_l f4, 0x20(r3), 0, 0
    psq_l f5, 0x28(r3), 0, 0
    ps_madds0 f12, f10, f1, f12
    ps_madds0 f13, f11, f1, f13
    ps_madds0 f14, f10, f3, f14
    ps_madds0 f15, f11, f3, f15
    psq_st f12, 0x0(r5), 0, 0
    ps_muls0 f2, f6, f4
    ps_madds1 f13, f31, f1, f13
    ps_muls0 f0, f7, f4
    psq_st f14, 0x10(r5), 0, 0
    ps_madds1 f15, f31, f3, f15
    psq_st f13, 0x8(r5), 0, 0
    ps_madds1 f2, f8, f4, f2
    ps_madds1 f0, f9, f4, f0
    ps_madds0 f2, f10, f5, f2
    lfd f14, 0x8(r1)
    psq_st f15, 0x18(r5), 0, 0
    ps_madds0 f0, f11, f5, f0
    psq_st f2, 0x20(r5), 0, 0
    ps_madds1 f0, f31, f5, f0
    lfd f15, 0x10(r1)
    psq_st f0, 0x28(r5), 0, 0
    lfd f31, 0x28(r1)
    addi r1, r1, 0x40
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): inverts a matrix with paired singles
// Name from the official library, identified by use; not in the PS2 symbols.
asm unsigned long PSMTXInvXpose(const float source[3][4], float target[3][4]) {
    nofralloc
    psq_l f0, 0x0(r3), 1, 0
    psq_l f1, 0x4(r3), 0, 0
    psq_l f2, 0x10(r3), 1, 0
    ps_merge10 f6, f1, f0
    psq_l f3, 0x14(r3), 0, 0
    psq_l f4, 0x20(r3), 1, 0
    ps_merge10 f7, f3, f2
    psq_l f5, 0x24(r3), 0, 0
    ps_mul f11, f3, f6
    ps_merge10 f8, f5, f4
    ps_mul f13, f5, f7
    ps_msub f11, f1, f7, f11
    ps_mul f12, f1, f8
    ps_msub f13, f3, f8, f13
    ps_msub f12, f5, f6, f12
    ps_mul f10, f3, f4
    ps_mul f9, f0, f5
    ps_mul f8, f1, f2
    ps_msub f10, f2, f5, f10
    ps_msub f9, f1, f4, f9
    ps_msub f8, f0, f3, f8
    ps_mul f7, f0, f13
    ps_sub f1, f1, f1
    ps_madd f7, f2, f12, f7
    ps_madd f7, f4, f11, f7
    ps_cmpo0 cr0, f7, f1
    bne at_8002FFF0
    li r3, 0x0
    blr
at_8002FFF0:
    fres f0, f7
    psq_st f1, 0xc(r4), 1, 0
    ps_add f6, f0, f0
    ps_mul f5, f0, f0
    psq_st f1, 0x1c(r4), 1, 0
    ps_nmsub f0, f7, f5, f6
    psq_st f1, 0x2c(r4), 1, 0
    ps_muls0 f13, f13, f0
    ps_muls0 f12, f12, f0
    ps_muls0 f11, f11, f0
    psq_st f13, 0x0(r4), 0, 0
    psq_st f12, 0x10(r4), 0, 0
    ps_muls0 f10, f10, f0
    ps_muls0 f9, f9, f0
    psq_st f11, 0x20(r4), 0, 0
    psq_st f10, 0x8(r4), 1, 0
    ps_muls0 f8, f8, f0
    li r3, 0x1
    psq_st f9, 0x18(r4), 1, 0
    psq_st f8, 0x28(r4), 1, 0
    blr
}

// 0x80030044: translation
// Name from the official library, identified by use; not in the PS2 symbols.
void PSMTXTrans(register float matrix[3][4], register float x, register float y, register float z) {
    register float zero = lbl_80320A34;
    register float one = lbl_80320A30;
    // ASM EXCEPTION (docs/asm-exceptions.md): paired singles
    asm {
        stfs x, 0xc(matrix)
        stfs y, 0x1c(matrix)
        psq_st zero, 0x4(matrix), 0, 0
        psq_st zero, 0x20(matrix), 0, 0
        stfs zero, 0x10(matrix)
        stfs one, 0x14(matrix)
        stfs zero, 0x18(matrix)
        stfs one, 0x28(matrix)
        stfs z, 0x2c(matrix)
        stfs one, 0x0(matrix)
    }
}

// 0x80030078: scale
// Name from the official library, identified by use; not in the PS2 symbols.
void PSMTXScale(register float matrix[3][4], register float x, register float y, register float z) {
    register float zero = lbl_80320A34;
    // ASM EXCEPTION (docs/asm-exceptions.md): paired singles
    asm {
        stfs x, 0x0(matrix)
        psq_st zero, 0x4(matrix), 0, 0
        psq_st zero, 0xc(matrix), 0, 0
        stfs y, 0x14(matrix)
        psq_st zero, 0x18(matrix), 0, 0
        psq_st zero, 0x20(matrix), 0, 0
        stfs z, 0x28(matrix)
        stfs zero, 0x2c(matrix)
    }
}

// 0x800300A0: projection for a light's texture
// Name from the official library, identified by use; not in the PS2 symbols.
void C_MTXLightPerspective(float matrix[3][4], float fieldOfView, float aspect, float scaleS, float scaleT, float offsetS, float offsetT) {
    float angle;
    float cotangent;
    angle = lbl_80320A44 * fieldOfView;
    angle = lbl_80320A48 * angle;
    cotangent = lbl_80320A30 / tanf(angle);
    matrix[0][0] = scaleS * (cotangent / aspect);
    matrix[0][1] = lbl_80320A34;
    matrix[0][2] = -offsetS;
    matrix[0][3] = lbl_80320A34;
    matrix[1][0] = lbl_80320A34;
    matrix[1][1] = cotangent * scaleT;
    matrix[1][2] = -offsetT;
    matrix[1][3] = lbl_80320A34;
    matrix[2][0] = lbl_80320A34;
    matrix[2][1] = lbl_80320A34;
    matrix[2][2] = lbl_80320A40;
    matrix[2][3] = lbl_80320A34;
}
}

// The constants that several functions of the file read
SDK_CONSTANT float lbl_80320A30 = 1.0f;
SDK_CONSTANT float lbl_80320A34 = 0.0f;
SDK_CONSTANT float lbl_80320A38 = 2.0f;   // INFERRED: nothing reads this one and the next
SDK_CONSTANT float lbl_80320A3C = -2.0f;
SDK_CONSTANT float lbl_80320A40 = -1.0f;
SDK_CONSTANT float lbl_80320A44 = 0.5f;
SDK_CONSTANT float lbl_80320A48 = 0.017453292f;  // pi / 180
