struct Vec3 {
    float x, y, z;
};

extern "C" {
extern void* _g_JinxedGame;
extern const char lbl_802759B4[];
extern const float lbl_802759D4;
extern const float lbl_802759D8;
extern const float lbl_802759E0;

void LogWarning__5CGameFPCce(void* game, const char* fmt, ...);
float x_1oversqrt__Ff(float x);
void SetScale__6CActorFfff(void* actor, float a, float b, float c);
void Setup__6CActorFv(void* actor);

void Setup__12CAccentLightFv(char* self) {
    Vec3* pDir = (Vec3*)(self + 728);
    float x = *(float*)(self + 728);
    float y = pDir->y;
    float z = pDir->z;
    float sq = x * x + y * y + z * z;
    if (sq < lbl_802759D4) {
        LogWarning__5CGameFPCce(_g_JinxedGame, lbl_802759B4);
    } else {
        // Share the inverse across both paths to keep the retail FPR allocation.
        float inverseLength;
        if (sq >= lbl_802759D8) {
            inverseLength = x_1oversqrt__Ff(sq);
            *(float*)(self + 728) *= inverseLength;
            pDir->y *= inverseLength;
            pDir->z *= inverseLength;
        } else {
            float scale = 1000000.0f;
            float sx = x * scale;
            float sy = y * scale;
            float sz = z * scale;
            float ssq = sx * sx + sy * sy + sz * sz;
            if (ssq >= lbl_802759D8) {
                inverseLength = x_1oversqrt__Ff(ssq);
                *(float*)(self + 728) = sx * inverseLength;
                pDir->y = sy * inverseLength;
                pDir->z = sz * inverseLength;
            }
        }
    }

    Vec3* pOut = (Vec3*)(self + 740);
    const Vec3* in = (const Vec3*)(self + 728);
    int inx = *(const int*)(self + 728);
    int iny = ((const int*)in)[1];
    int inz = ((const int*)in)[2];
    *(int*)(self + 740) = inx;
    ((int*)pOut)[1] = iny;
    ((int*)pOut)[2] = inz;
    float factor = lbl_802759E0;
    *(float*)(self + 740) *= factor;
    pOut->y *= factor;
    pOut->z *= factor;
    // Passing the literal here retains the retail chain of argument copies.
    SetScale__6CActorFfff(self, 1000000.0f, 1000000.0f, 1000000.0f);
    Setup__6CActorFv(self);
}
}
