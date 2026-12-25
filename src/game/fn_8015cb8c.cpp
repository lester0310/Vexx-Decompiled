extern "C" {
extern void** _g_Game;
extern const char lbl_80275480[];

float x_cos__Ff(float angle);
void DrawTexture__13CScreenSpriteFf(void* self, float arg);
int x_sprintf__FPcPCce(char* dst, const char* fmt, ...);
void fn_8015C890(void* self, const char* str, void* game, float sx, float sy, float x, float y, float alpha);

static inline float CosLerp(float a, float b, float t) {
    float c = x_cos__Ff(t * 3.14159265f);
    float f = (1.0f - c) * 0.5f;
    return f * (b - a) + a;
}

void fn_8015CB8C(char* self) {
    if (*(int*)(self + 0x74) == 0)
        return;

    float x = CosLerp(*(float*)(self + 0x54), *(float*)(self + 0x5C), *(float*)(self + 0x78));
    float y = CosLerp(*(float*)(self + 0x58), *(float*)(self + 0x60), *(float*)(self + 0x78));

    typedef void (*VFn2)(void*, float, float);
    char* vt = *(char**)(self + 0x4C);
    ((VFn2)*(void**)(vt + 0x2C))(self + *(short*)(vt + 0x28), x, y);

    DrawTexture__13CScreenSpriteFf(self, 1.0f);

    float alpha = 1.0f;
    float px = x, py = y;
    float t2 = *(float*)(self + 0x7C);
    float scaleX, scaleY;
    float zero = 0.0f;
    if (t2 < alpha) {
        px += CosLerp(0.04f, 0.01f, t2);
        py += CosLerp(0.04f, zero, *(float*)(self + 0x7C));
        scaleX = CosLerp(2.0f, 1.0f, *(float*)(self + 0x7C));
        scaleY = CosLerp(2.0f, 1.0f, *(float*)(self + 0x7C));
        alpha = *(float*)(self + 0x7C);
    } else {
        py += zero;
        scaleX = alpha;
        scaleY = alpha;
        px += 0.01f;
    }

    char buf[16];
    x_sprintf__FPcPCce(buf, lbl_80275480, *(int*)(self + 0x50));
    fn_8015C890(self, buf, *_g_Game, scaleX, scaleY, px, py, alpha);
}
}
