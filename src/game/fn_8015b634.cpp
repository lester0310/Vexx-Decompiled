// Vexx (GJXP51) - Span Area 1: fn_8015b634
// Address: 0x8015B634 - 0x8015BC3C (size 0x608)
// Symbol: fn_8015B634 (fn_8015B634)

extern "C" {
extern void* _g_JinxedGame;

extern const float lbl_802752B8; // 3.14159f
extern const float lbl_802752BC; // 1.0f
extern const float lbl_802752C0; // 0.5f
extern const float lbl_802752C4; // 0.79f
extern const float lbl_802752C8; // 0.0f
extern const float lbl_802752CC; // 0.25f
extern const float lbl_802752D0; // 0.45f
extern const float lbl_802752D4; // 8.0f
extern const float lbl_802752D8; // 0.9f
extern const float lbl_802752DC; // 0.0711f
extern const float lbl_802752E0; // 0.0948f
extern const float lbl_802752E4; // -6.28319f
extern const float lbl_802752E8; // 0.98f
extern const float lbl_802752EC; // 0.96f
extern const float lbl_802752F0; // 1.2f
extern const float lbl_802752F4; // 0.6f
extern const float lbl_802752F8; // 0.75f
extern const float lbl_802752FC; // 0.8f

extern const char lbl_802752B4[]; // "%i"

float x_cos__Ff(float);
float x_sin__Ff(float);
void fn_80130224(void*, float);
const int& fn_8022F1F8(const int&, const int&);
void fn_80130310(void*, void*);
int fn_80154B88(void*);
void* Player__11CJinxedGameCFv(void*);
int LivesLeft__13CPlayerObject(void*);
int x_sprintf__FPcPCce(char*, const char*, ...);
void fn_8015C108(char*, const char*, void*, float, float, float, float, float);

void fn_8015B634(char* self) {
    if (*(int*)(self + 764) == 0) {
        return;
    }

    float cos1 = x_cos__Ff(*(float*)(self + 768) * lbl_802752B8);
    float t1 = (lbl_802752BC - cos1) * lbl_802752C0;
    float posX = t1 * (*(float*)(self + 740) - *(float*)(self + 732)) + *(float*)(self + 732) + *(float*)(self + 144);

    float cos2 = x_cos__Ff(*(float*)(self + 768) * lbl_802752B8);
    float t2 = (lbl_802752BC - cos2) * lbl_802752C0;
    float posY = t2 * (*(float*)(self + 744) - *(float*)(self + 736)) + *(float*)(self + 736) + *(float*)(self + 148);

    char* node76 = *(char**)(self + 76);
    void (*fn0)(char*, float, float) = *(void (**)(char*, float, float))(node76 + 44);
    short adj0 = *(short*)(node76 + 40);
    fn0(self + adj0, posX, posY);

    fn_80130224(self, lbl_802752BC);

    int maxCount = 6;
    int curVal = (int)*(float*)(self + 96);
    int limit = fn_8022F1F8(curVal, maxCount);

    for (int i = 0; i < limit; ++i) {
        char* subNode = *(char**)(self + 152);
        char* subNode76 = *(char**)(subNode + 76);
        void (*subFn0)(char*, float, float) = *(void (**)(char*, float, float))(subNode76 + 44);
        short subAdj0 = *(short*)(subNode76 + 40);

        float itemX = posX + *(float*)(self + 156 + i * 12 + 4);
        float itemY = posY + *(float*)(self + 156 + i * 12 + 8);
        subFn0(subNode + subAdj0, itemX, itemY);

        char* subNode2 = *(char**)(self + 152);
        char* subNode76_2 = *(char**)(subNode2 + 76);
        void (*subFn1)(char*, float, float) = *(void (**)(char*, float, float))(subNode76_2 + 52);
        short subAdj1 = *(short*)(subNode76_2 + 48);
        float scale = *(float*)(self + 156 + i * 12) * lbl_802752C4;
        subFn1(subNode2 + subAdj1, scale, scale);

        unsigned char color[4];
        color[0] = 0xFF;
        color[1] = ((i + 1) * 255) / 6;
        color[2] = 0;
        color[3] = 0xFF;
        unsigned int colorVal = *(unsigned int*)color;
        fn_80130310(self + 152, &colorVal);

        float alpha = lbl_802752BC;
        if (*(float*)(self + 96) == lbl_802752BC && i != 0) {
            alpha = *(float*)(self + 88);
        }
        fn_80130224(*(void**)(self + 152), alpha);
    }

    if (*(float*)(self + 108) > lbl_802752C8 && fn_80154B88(_g_JinxedGame) == 0) {
        void* player = Player__11CJinxedGameCFv(_g_JinxedGame);
        int lives = player != 0 ? LivesLeft__13CPlayerObject(player) : 0;

        float c1 = x_cos__Ff(*(float*)(self + 104) * lbl_802752B8);
        float f22 = (lbl_802752BC - c1) * lbl_802752C0 * (*(float*)(self + 772) + posX - lbl_802752CC) + lbl_802752CC;

        float c2 = x_cos__Ff(*(float*)(self + 104) * lbl_802752B8);
        float f27 = (lbl_802752BC - c2) * lbl_802752C0 * (*(float*)(self + 776) + posY - lbl_802752D0) + lbl_802752D0;

        float c3 = x_cos__Ff(*(float*)(self + 104) * lbl_802752B8);
        float f31 = (lbl_802752BC - c3) * lbl_802752C0 * (lbl_802752D8 - lbl_802752D4) + lbl_802752D4;

        float c4 = x_cos__Ff(*(float*)(self + 104) * lbl_802752B8);
        float alpha = (lbl_802752BC - c4) * lbl_802752C0 * lbl_802752C8 + lbl_802752C8;
        alpha *= *(float*)(self + 108);

        if (alpha > lbl_802752C8) {
            char buf[16];
            x_sprintf__FPcPCce(buf, lbl_802752B4, lives);
            fn_8015C108(self, buf, *(void**)_g_JinxedGame, f31, f31, f22, f27, alpha);
        }
    } else {
        *(float*)(self + 108) = lbl_802752C8;
    }

    if (*(int*)(self + 728) != 0 && *(int*)(self + 112) != 0) {
        float f31 = *(float*)(self + 136) * lbl_802752E4;
        float cosF = x_cos__Ff(f31);
        float f20 = cosF * lbl_802752DC;
        float sinF = x_sin__Ff(f31);
        float f25 = posX + f20;
        float f22 = sinF * lbl_802752E0;
        float f27 = lbl_802752BC;
        float f13 = *(float*)(self + 116);
        float f21 = lbl_802752E8;
        float f26 = posY + f22;

        if (f13 < lbl_802752BC) {
            float cosA = x_cos__Ff(f13 * lbl_802752B8);
            f25 += (lbl_802752BC - cosA) * lbl_802752C0 * lbl_802752C8 + lbl_802752C8;

            float cosB = x_cos__Ff(*(float*)(self + 116) * lbl_802752B8);
            f26 += (lbl_802752BC - cosB) * lbl_802752C0 * lbl_802752C8 + lbl_802752C8;

            float cosC = x_cos__Ff(*(float*)(self + 116) * lbl_802752B8);
            f27 = (lbl_802752BC - cosC) * lbl_802752C0 * (lbl_802752BC - lbl_802752D4) + lbl_802752D4;

            float cosD = x_cos__Ff(*(float*)(self + 116) * lbl_802752B8);
            f21 = (lbl_802752BC - cosD) * lbl_802752C0 * lbl_802752E8 + lbl_802752C8;
        }

        *(float*)(self + 712) = f20;
        *(float*)(self + 716) = f22;

        char* node728 = *(char**)(self + 728);
        char* node728_76 = *(char**)(node728 + 76);
        void (*fn0_728)(char*, float, float) = *(void (**)(char*, float, float))(node728_76 + 44);
        short adj0_728 = *(short*)(node728_76 + 40);
        fn0_728(node728 + adj0_728, f25, f26);

        char* node728_b = *(char**)(self + 728);
        char* node728_b_76 = *(char**)(node728_b + 76);
        void (*fn1_728)(char*, float, float) = *(void (**)(char*, float, float))(node728_b_76 + 52);
        short adj1_728 = *(short*)(node728_b_76 + 48);
        fn1_728(node728_b + adj1_728, f27 * lbl_802752EC, f27 * lbl_802752F0);

        fn_80130224(*(void**)(self + 728), f21);

        int count = *(int*)(self + 708);
        for (int i = 0; i < count; ++i) {
            char* pItem = self + 228 + i * 32;
            char* n = *(char**)(self + 728);
            char* n76 = *(char**)(n + 76);
            void (*itemFn0)(char*, float, float) = *(void (**)(char*, float, float))(n76 + 44);
            short itemAdj0 = *(short*)(n76 + 40);
            itemFn0(n + itemAdj0, posX + *(float*)(pItem + 0), posY + *(float*)(pItem + 4));

            char* n2 = *(char**)(self + 728);
            char* n2_76 = *(char**)(n2 + 76);
            void (*itemFn1)(char*, float, float) = *(void (**)(char*, float, float))(n2_76 + 52);
            short itemAdj1 = *(short*)(n2_76 + 48);
            float scaleItem = *(float*)(pItem + 8);
            itemFn1(n2 + itemAdj1, scaleItem * lbl_802752F4, scaleItem * lbl_802752F8 * lbl_802752FC);

            fn_80130224(*(void**)(self + 728), *(float*)(pItem + 24) * lbl_802752E8);
        }

        *(int*)(self + 720) = 1;
    }
}
}
