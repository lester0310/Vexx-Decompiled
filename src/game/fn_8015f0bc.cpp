struct Vec3 {
    float x, y, z;
};

extern "C" {
extern void* _g_JinxedGame;
extern const char lbl_802759B4[];
extern const float lbl_802759D4;
extern const float lbl_802759D8;
extern const float lbl_802759DC;
extern const float lbl_802759E0;

void LogWarning__5CGameFPCce(void* game, const char* fmt, ...);
float x_1oversqrt__Ff(float x);
void fn_800D2FEC(void* actor, float a, float b, float c);
void Setup__6CActorFv(void* actor);

void fn_8015F0BC(char* self) {
    volatile char pad[16];

    Vec3* pDir = (Vec3*)(self + 728);
    float y = pDir->y;
    float x = pDir->x;
    float z = pDir->z;

    float sq = y * y + x * x + z * z;
    if (sq < lbl_802759D4) {
        LogWarning__5CGameFPCce(_g_JinxedGame, lbl_802759B4);
    } else {
        if (sq <= lbl_802759D8) {
            float inv = x_1oversqrt__Ff(sq);
            pDir->x = x * inv;
            pDir->y = y * inv;
            pDir->z = z * inv;
        } else {
            float scale = lbl_802759DC;
            float sy = y * scale;
            float sx = x * scale;
            float sz = z * scale;
            float ssq = sy * sy + sx * sx + sz * sz;
            if (ssq <= lbl_802759D8) {
                float sinv = x_1oversqrt__Ff(ssq);
                pDir->x = sx * sinv;
                pDir->y = sy * sinv;
                pDir->z = sz * sinv;
            }
        }
    }

    Vec3* pOut = (Vec3*)(self + 740);
    *pOut = *pDir;

    float f12 = lbl_802759E0;
    pOut->x *= f12;
    pOut->y *= f12;
    pOut->z *= f12;

    float f1 = lbl_802759DC;
    fn_800D2FEC(self, f1, f1, f1);
    Setup__6CActorFv(self);
}
}
