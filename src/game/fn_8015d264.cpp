// Vexx (GJXP51) - Span Area 1: fn_8015d264
// Address: 0x8015D264 - 0x8015D49C (size 0x238)
// Symbol: fn_8015D264

extern "C" {
extern const float lbl_80275580; // 0.0f
extern const float lbl_80275584; // 1.0f
extern const double lbl_80275588; // 0x4330000080000000
extern const float lbl_80275590; // 0.21f
extern const float lbl_80275594; // 3.14159f
extern const float lbl_80275598; // 0.5f
extern const float lbl_8027559C; // 0.26f
extern const float lbl_802755A0; // 1.01f
extern void* _g_Game;

void fn_80130308(void* self, float t);
int ScreenWidth__5CGameCFv(void*);
int ScreenHeight__5CGameCFv(void*);
float x_cos__Ff(float);
void fn_8013011C(void* self);

void fn_8015D264(char* self) {
    int state = *(int*)(self + 80);
    if (state == 3) {
        return;
    }

    if (*(float*)(self + 92) == lbl_80275580) {
        return;
    }

    float t;
    if (state == 0) {
        t = *(float*)(self + 84) / *(float*)(self + 88);
    } else if (state == 1) {
        t = lbl_80275584 - (*(float*)(self + 84) / *(float*)(self + 88));
    } else {
        t = lbl_80275584;
    }

    fn_80130308(self, t);

    float screenW = (float)ScreenWidth__5CGameCFv(_g_Game);
    float screenH = (float)ScreenHeight__5CGameCFv(_g_Game);

    float f26 = t * lbl_80275594;
    float cos1 = x_cos__Ff(f26);

    char* vtbl = *(char**)(self + 76);
    short adj1 = *(short*)(vtbl + 48);
    void (*setSize)(void*, float, float) = *(void (**)(void*, float, float))(vtbl + 52);

    float f30 = ((lbl_80275584 - cos1) * lbl_80275598) * lbl_80275590 + lbl_80275580;
    setSize(self + adj1, (screenW + lbl_80275584) / *(float*)(self + 92), (screenH * lbl_80275590) / *(float*)(self + 96));

    short adj2 = *(short*)(vtbl + 40);
    void (*setPos)(void*, float, float) = *(void (**)(void*, float, float))(vtbl + 44);
    setPos(self + adj2, lbl_80275580, f30 - lbl_80275590);

    fn_8013011C(self);

    float cos2 = x_cos__Ff(f26);
    float f28 = ((lbl_80275584 - cos2) * lbl_80275598) * lbl_8027559C + lbl_80275580;
    setSize(self + adj1, (screenW + lbl_80275584) / *(float*)(self + 92), (screenH * lbl_8027559C) / *(float*)(self + 96));

    setPos(self + adj2, lbl_80275580, lbl_802755A0 - f28);

    fn_8013011C(self);
}
}
