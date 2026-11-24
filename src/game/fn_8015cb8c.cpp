extern "C" {
extern void** _g_Game;
extern const char lbl_80275480[];
extern const float lbl_80275484; // pi
extern const float lbl_80275488; // 1.0f
extern const float lbl_8027548C; // 0.5f
extern const float lbl_80275490; // 0.0f
extern const float lbl_80275494; // 0.04f
extern const float lbl_80275498; // 0.01f
extern const float lbl_8027549C; // 2.0f

float x_cos__Ff(float angle);
void fn_80130224(void* self, float arg);
int x_sprintf__FPcPCce(char* dst, const char* fmt, ...);
void fn_8015C890(void* self, const char* str, void* game, float sx, float sy, float x, float y, float alpha);

static inline float CosLerp(float a, float b, float t) {
    float c = x_cos__Ff(t * lbl_80275484);
    float f = (lbl_80275488 - c) * lbl_8027548C;
    return a + (b - a) * f;
}

void fn_8015CB8C(char* self) {
    if (*(int*)(self + 0x74) == 0)
        return;

    float x = CosLerp(*(float*)(self + 0x54), *(float*)(self + 0x5C), *(float*)(self + 0x78));
    float y = CosLerp(*(float*)(self + 0x58), *(float*)(self + 0x60), *(float*)(self + 0x78));

    typedef void (*VFn2)(void*, float, float);
    char* vt = *(char**)(self + 0x4C);
    ((VFn2)*(void**)(vt + 0x2C))(self + *(short*)(vt + 0x28), x, y);

    fn_80130224(self, lbl_80275488);

    float t2 = *(float*)(self + 0x7C);
    float scaleX, scaleY, alpha;
    if (t2 < lbl_80275488) {
        x += CosLerp(lbl_80275494, lbl_80275498, t2);
        y += CosLerp(lbl_80275494, lbl_80275490, *(float*)(self + 0x7C));
        scaleX = CosLerp(lbl_8027549C, lbl_80275488, *(float*)(self + 0x7C));
        scaleY = CosLerp(lbl_8027549C, lbl_80275488, *(float*)(self + 0x7C));
        alpha = *(float*)(self + 0x7C);
    } else {
        y += lbl_80275490;
        scaleX = lbl_80275488;
        scaleY = lbl_80275488;
        alpha = lbl_80275488;
        x += lbl_80275498;
    }

    char buf[80];
    x_sprintf__FPcPCce(buf, lbl_80275480, *(int*)(self + 0x50));
    fn_8015C890(self, buf, *_g_Game, scaleX, scaleY, x, y, alpha);
}
}
