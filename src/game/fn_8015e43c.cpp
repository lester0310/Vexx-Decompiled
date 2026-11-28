extern "C" {
extern void* _g_Game;

extern const float lbl_802757D4;
extern const float lbl_802757D8;
extern const float lbl_802757DC;
extern const float lbl_802757E0;
extern const float lbl_802757E4;
extern const float lbl_802757E8;
extern const float lbl_802757EC;
extern const float lbl_802757F0;
extern const double lbl_802757F8;
extern const float lbl_80275800;
extern const float lbl_80275804;
extern const float lbl_80275808;
extern const float lbl_8027580C;
extern const float lbl_80275810;
extern const float lbl_80275814;
extern const float lbl_80275818;
extern const float lbl_8027581C;
extern const float lbl_80275820;
extern const float lbl_80275824;
extern const float lbl_80275828;
extern const float lbl_8027582C;
extern const float lbl_80275830;
extern const float lbl_80275834;
extern const float lbl_80275838;
extern const float lbl_8027583C;
extern const float lbl_80275840;
extern const float lbl_80275844;

extern const char lbl_802757CC[];
extern const char lbl_802757D0[];

int FollowBehavior__13CJinxedCameraCFv(void*);
float x_cos__Ff(float);
float x_sin__Ff(float);
const int& fn_8022F1F8(const int&, const int&);
void fn_80130224(void*, float);
int x_sprintf__FPcPCce(char*, const char*, ...);
void fn_8015E98C(char*, const char*, void*, float, float, float, float, float);

void fn_8015E43C(char* self) {
    void* game = *(void**)_g_Game;
    int isFollow = 0;
    if (game != 0) {
        void* cam = *(void**)game;
        if (cam != 0 && (FollowBehavior__13CJinxedCameraCFv(cam) & 1)) {
            isFollow = 1;
        }
    }
    if (!isFollow) return;
    if (*(int*)(self + 112) == 0) return;

    float f116 = *(float*)(self + 116);
    float cos1 = x_cos__Ff(f116 * lbl_802757D4);
    float t1 = (lbl_802757D8 - cos1) * lbl_802757DC;
    float posX = t1 * (*(float*)(self + 88) - *(float*)(self + 80)) + *(float*)(self + 80);

    float cos2 = x_cos__Ff(f116 * lbl_802757D4);
    float t2 = (lbl_802757D8 - cos2) * lbl_802757DC;
    float posY = t2 * (*(float*)(self + 92) - *(float*)(self + 84)) + *(float*)(self + 84);

    int maxCount = 6;
    int curMaxVal = *(int*)(self + 144) / 100;
    int limit = fn_8022F1F8(curMaxVal, maxCount);

    float f124 = *(float*)(self + 124);
    float alphaFactor = lbl_802757D8;
    if (f124 > lbl_802757E0) {
        float f0 = x_cos__Ff((f124 / lbl_802757E4) * lbl_802757E8);
        float f13 = f0 * lbl_802757EC + lbl_802757F0;
        if (f13 <= lbl_802757E0) {
            f13 = lbl_802757E0;
        } else if (f13 > lbl_802757D8) {
            f13 = lbl_802757D8;
        }
        alphaFactor = lbl_802757D8 * f13;
    }

    float curY = posY;
    for (int i = 0; i < limit; ++i) {
        char* node76 = *(char**)(self + 76);
        short adj0 = *(short*)(node76 + 40);
        void (*fn0)(char*, float, float) = *(void (**)(char*, float, float))(node76 + 44);
        float itemX = (float)i * lbl_80275800 + posX;
        fn0(self + adj0, itemX, curY);

        int diff = *(int*)(self + 140) - i * 100;
        int clampedVal;
        if (diff <= 0) {
            clampedVal = 0;
        } else if (diff >= 100) {
            clampedVal = 100;
        } else {
            clampedVal = diff;
        }

        float fillRatio = (float)clampedVal / lbl_80275804;
        float p152 = *(float*)(self + 152 + i * 4);
        float scaleVal = lbl_802757D8;
        if (p152 < lbl_802757D8) {
            scaleVal = p152 + x_sin__Ff(p152 * lbl_802757D4);
        }

        short adj1 = *(short*)(node76 + 48);
        void (*fn1)(char*, float, float) = *(void (**)(char*, float, float))(node76 + 52);
        fn1(self + adj1, scaleVal, scaleVal);
        fn_80130224(self, lbl_802757D8);

        if (clampedVal > 0) {
            char* subNode = *(char**)(self + 204);
            char* subNode76 = *(char**)(subNode + 76);
            void (*subFn1)(char*, float, float) = *(void (**)(char*, float, float))(subNode76 + 52);
            short subAdj1 = *(short*)(subNode76 + 48);
            subFn1(subNode + subAdj1, fillRatio * lbl_80275808 * scaleVal, scaleVal * lbl_8027580C);

            void (*subFn0)(char*, float, float) = *(void (**)(char*, float, float))(subNode76 + 44);
            short subAdj0 = *(short*)(subNode76 + 40);
            subFn0(subNode + subAdj0, itemX + lbl_80275810, curY + lbl_80275814);
            fn_80130224(subNode, alphaFactor);
        }

        curY += lbl_802757E0;
    }

    struct ItemPair { int count; float time; };
    ItemPair* it = (ItemPair*)(self + 176);
    ItemPair* endIt = it + *(int*)(self + 200);
    while (it != endIt) {
        float cosT1 = x_cos__Ff(it->time * lbl_802757D4);
        float scaleX = (lbl_802757D8 - cosT1) * lbl_802757DC * lbl_80275840 + lbl_80275818;

        float cosT2 = x_cos__Ff(it->time * lbl_802757D4);
        float scaleY = (lbl_802757D8 - cosT2) * lbl_802757DC * lbl_80275844 + lbl_80275820;

        float tVal = it->time;
        float alpha = lbl_802757D8 - tVal;
        float posXText = tVal * lbl_80275828 + lbl_8027582C;
        float posYText = tVal * lbl_80275830 + lbl_80275834;

        char buf[64];
        x_sprintf__FPcPCce(buf, lbl_802757CC, it->count);
        void* viewData = *(void**)*(void**)_g_Game;
        fn_8015E98C(self, buf, viewData, posXText, posYText, scaleX, scaleY, alpha);

        it++;
    }

    if (*(float*)(self + 136) > lbl_802757E0 && *(int*)(self + 132) > 0) {
        float f0 = *(float*)(self + 136);
        float alpha = lbl_802757E0;
        if (f0 <= lbl_802757E0) {
            alpha = lbl_802757E0;
        } else {
            alpha = f0;
            if (f0 > lbl_802757D8) {
                alpha = lbl_802757D8;
            }
        }
        char buf[64];
        x_sprintf__FPcPCce(buf, lbl_802757D0, *(int*)(self + 132));
        void* viewData = *(void**)*(void**)_g_Game;
        fn_8015E98C(self, buf, viewData, lbl_80275838, lbl_8027583C, lbl_8027581C, lbl_80275824, alpha);
    }
}
}
