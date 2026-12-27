// Vexx (GJXP51) - Dolphin SDK: 4x4 matrices
// Range: 0x8003016C - 0x80030204
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/sdk_math.hpp"
#include "game/sdk_leftover_data.hpp"

extern "C" {
// 0x8003016C: orthographic projection
// Name from the official library, identified by use; not in the PS2 symbols.
void C_MTXOrtho(float matrix[4][4], float top, float bottom, float left, float right, float nearest, float farthest) {
    float scale;
    scale = 1.0f / (right - left);
    matrix[0][0] = 2.0f * scale;
    matrix[0][1] = 0.0f;
    matrix[0][2] = 0.0f;
    matrix[0][3] = scale * -(right + left);
    scale = 1.0f / (top - bottom);
    matrix[1][0] = 0.0f;
    matrix[1][1] = 2.0f * scale;
    matrix[1][2] = 0.0f;
    matrix[1][3] = scale * -(top + bottom);
    matrix[2][0] = 0.0f;
    matrix[2][1] = 0.0f;
    scale = 1.0f / (farthest - nearest);
    matrix[2][2] = -1.0f * scale;
    matrix[2][3] = -farthest * scale;
    matrix[3][0] = 0.0f;
    matrix[3][1] = 0.0f;
    matrix[3][2] = 0.0f;
    matrix[3][3] = 1.0f;
}
}

// INFERRED: nothing reads these. The original linker removed the functions that used them, but not the data.
SDK_CONSTANT float lbl_80320A80 = 0.5f;
SDK_CONSTANT float lbl_80320A84 = 0.017453292f;
SDK_CONSTANT double lbl_80320A88 = 0.5;
SDK_CONSTANT double lbl_80320A90 = 3.0;
SDK_CONSTANT double lbl_80320A98 = 0.5;
SDK_CONSTANT double lbl_80320AA0 = 3.0;
SDK_CONSTANT double lbl_80320AA8 = 0.0;
SDK_CONSTANT double lbl_80320AB0 = 0.5;
SDK_CONSTANT double lbl_80320AB8 = 3.0;
SDK_CONSTANT float lbl_80320AC0 = 1.0f;
SDK_CONSTANT float lbl_80320AC4 = 0.5f;
SDK_CONSTANT float lbl_80320AC8 = 3.0f;
SDK_CONSTANT float lbl_80320ACC = 2.0f;
SDK_CONSTANT unsigned int lbl_80320AD0[2] = {0x2ABE003D, 0x003D003D};  // meaning unknown
