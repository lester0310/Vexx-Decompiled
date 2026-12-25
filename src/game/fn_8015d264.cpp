extern "C" {

extern const float lbl_802755A0;
extern void* _g_Game;

void SetAlpha__13CScreenSpriteFf(void* self, float t);
int ScreenWidth__5CGameCFv(void*);
int ScreenHeight__5CGameCFv(void*);
float x_cos__Ff(float);
void Render__13CScreenSpriteFv(void* self);

static inline float CosLerp(float a, float b, float t) {
    float c = x_cos__Ff(t * 3.14159265f);
    float f = (1.0f - c) * 0.5f;
    return f * (b - a) + a;
}

void Render__14CLetterBoxBarsFv(char* self) {
    int state = *(int*)(self + 80);
    if (state == 3) {
        return;
    }

    if (*(float*)(self + 92) == 0.0f) {
        return;
    }

    float t;
    if (state == 0) {
        t = *(float*)(self + 84) / *(float*)(self + 88);
    } else if (state == 1) {
        t = 1.0f - (*(float*)(self + 84) / *(float*)(self + 88));
    } else {
        t = 1.0f;
    }

    SetAlpha__13CScreenSpriteFf(self, t);

    float screenW = (float)ScreenWidth__5CGameCFv(_g_Game);
    float screenH = (float)ScreenHeight__5CGameCFv(_g_Game);

    float pos = CosLerp(0.0f, 0.21f, t);
    {
        char* vt = *(char**)(self + 76);
        (*(void (**)(void*, float, float))(vt + 52))(self + *(short*)(vt + 48), (screenW + 1.0f) / *(float*)(self + 92), (screenH * 0.21f) / *(float*)(self + 96));
    }
    {
        char* vt = *(char**)(self + 76);
        (*(void (**)(void*, float, float))(vt + 44))(self + *(short*)(vt + 40), 0.0f, pos - 0.21f);
    }
    Render__13CScreenSpriteFv(self);

    float pos2 = CosLerp(0.0f, 0.26f, t);
    {
        char* vt = *(char**)(self + 76);
        (*(void (**)(void*, float, float))(vt + 52))(self + *(short*)(vt + 48), (screenW + 1.0f) / *(float*)(self + 92), (screenH * 0.26f) / *(float*)(self + 96));
    }
    {
        char* vt = *(char**)(self + 76);
        (*(void (**)(void*, float, float))(vt + 44))(self + *(short*)(vt + 40), 0.0f, lbl_802755A0 - pos2);
    }
    Render__13CScreenSpriteFv(self);
}
}
