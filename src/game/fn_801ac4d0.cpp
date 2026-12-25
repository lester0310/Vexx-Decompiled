// MATCHING: 44/44 instructions (176 B)
// Retail stack frame is 48 bytes with layout:
//   8(r1): color
//  16(r1): vec[3]
//  32(r1): c[4]
//  40(r1): saved registers (stmw r30)
// Represented via struct FrameData containing color, vec, c and explicit alignment padding.

extern "C" {
extern void* _g_JinxedGame;
extern const float lbl_80280FF0;
extern const float lbl_80280FF4;

void Render__14CBlendedCameraFv(void*);
void DRAW_SetL2W__FPC7matrix4PC7matrix4(void*, int);
void fn_80124704(void*, void*, float, float);

void Render__13CJinxedCameraFv(void* selfv) {
    char* self = (char*)selfv;
    Render__14CBlendedCameraFv(self);
    int v = *(int*)(self + 0x430);
    if (v == 0) {
        DRAW_SetL2W__FPC7matrix4PC7matrix4(0, 0);
        char* game = (char*)_g_JinxedGame;
        if (*(int*)(game + 0x118) != 0) {
            struct FrameData {
                unsigned int color;
                unsigned int pad1;
                unsigned int vec[3];
                unsigned int pad2;
                char c[4];
            } fd;
            char* cptr = fd.c;
            cptr[3] = -1;
            fd.c[0] = -1;
            cptr[1] = 0;
            cptr[2] = 0;
            fd.color = *(unsigned int*)fd.c;
            char* p = self + 0x54c;
            fd.vec[0] = *(unsigned int*)(p);
            fd.vec[1] = *(unsigned int*)(p + 4);
            fd.vec[2] = *(unsigned int*)(p + 8);
            fn_80124704(fd.vec, &fd.color, lbl_80280FF0, lbl_80280FF4);
        }
    }
}
}
