// Vexx (GJXP51) - Dolphin SDK: 3x4 matrices
// Range: 0x8002FE4C - 0x8003016C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.


extern "C" {
float fn_8003CDE0(float); // tanf

// 0x8002FE4C
void fn_8002FE4C() {}

// CodeWarrior drops the peephole pass after an assembly function (see the unit notes)
#pragma peephole off
// 0x800300A0: projection for a light's texture
void fn_800300A0(float matrix[3][4], float fieldOfView, float aspect, float scaleS, float scaleT, float offsetS, float offsetT) {
    float angle;
    float cotangent;
    angle = 0.5f * fieldOfView;
    angle = 0.017453293f * angle;
    cotangent = 1.0f / fn_8003CDE0(angle);
    matrix[0][0] = scaleS * (cotangent / aspect);
    matrix[0][1] = 0.0f;
    matrix[0][2] = -offsetS;
    matrix[0][3] = 0.0f;
    matrix[1][0] = 0.0f;
    matrix[1][1] = cotangent * scaleT;
    matrix[1][2] = -offsetT;
    matrix[1][3] = 0.0f;
    matrix[2][0] = 0.0f;
    matrix[2][1] = 0.0f;
    matrix[2][2] = -1.0f;
    matrix[2][3] = 0.0f;
}
}
