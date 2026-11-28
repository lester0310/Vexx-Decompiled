// Vexx (GJXP51) - Span Area 1: fn_8015d670
// Address: 0x8015D670 - 0x8015D888 (size 0x218)
// Symbol: fn_8015D670

extern "C" {
extern void* lbl_802B30B8;
extern const char lbl_80274218[];
extern const float lbl_80275648; // 1.3f
extern const double lbl_80275650;
extern const float lbl_80275658; // 0.111111f
extern const float lbl_8027565C; // 0.4f
extern const float lbl_80275660; // 0.45f
extern const float lbl_80275664; // 1.0f
extern const float lbl_80275668; // 0.5f
extern const float lbl_8027566C; // 10000.0f
extern const char lbl_80274260[];

void fn_80208E2C(void*, int);
void __ct__4viewFv(void*);
void fn_8015DDC8(void*);
void* __nw__FUi(unsigned int);
void fn_8012FF64(void*, int);
void fn_80130308(void*, float);
void AddSprite__4CHUDPv(void*, void*);
void ENG_GetResolution__FRiRi(int&, int&);
void SetZLimits__4viewff(void*, float, float);
void SetViewport__4viewiiii(void*, int, int, int, int);

void fn_8015D670(char* self) {
    fn_80208E2C(self, 0);

    *(void**)(self + 608) = &lbl_802B30B8;
    __ct__4viewFv(self + 680);
    fn_8015DDC8(self);

    for (int i = 0; i < 8; ++i) {
        char* spr = (char*)__nw__FUi(80);
        fn_8012FF64(spr, 1);
        *(void**)(self + 644 + i * 4) = spr;

        char* vtbl = *(char**)(spr + 76);
        short adj = *(short*)(vtbl + 32);
        void (*setTex)(void*, int, const char*) = *(void (**)(void*, int, const char*))(vtbl + 36);
        setTex(spr + adj, 0, lbl_80274218);

        *(int*)(spr + 16) = 0;

        char* vtbl2 = *(char**)(spr + 76);
        short adj2 = *(short*)(vtbl2 + 48);
        void (*setSize)(void*, float, float) = *(void (**)(void*, float, float))(vtbl2 + 52);
        setSize(spr + adj2, lbl_80275648, lbl_80275648);

        fn_80130308(spr, (float)(i + 1) * lbl_80275658);
        AddSprite__4CHUDPv(self, spr);
    }

    char* spr2 = (char*)__nw__FUi(80);
    fn_8012FF64(spr2, 1);
    *(void**)(self + 640) = spr2;

    char* vtbl = *(char**)(spr2 + 76);
    short adj = *(short*)(vtbl + 32);
    void (*setTex)(void*, int, const char*) = *(void (**)(void*, int, const char*))(vtbl + 36);
    setTex(spr2 + adj, 0, lbl_80274260);

    *(int*)(spr2 + 16) = 0;

    char* vtbl3 = *(char**)(spr2 + 76);
    short adj3 = *(short*)(vtbl3 + 40);
    void (*setPos)(void*, float, float) = *(void (**)(void*, float, float))(vtbl3 + 44);
    setPos(spr2 + adj3, lbl_8027565C, lbl_80275660);

    char* vtbl4 = *(char**)(spr2 + 76);
    short adj4 = *(short*)(vtbl4 + 48);
    void (*setSize)(void*, float, float) = *(void (**)(void*, float, float))(vtbl4 + 52);
    setSize(spr2 + adj4, lbl_80275664, lbl_80275664);

    AddSprite__4CHUDPv(self, spr2);

    int width = 0, height = 0;
    ENG_GetResolution__FRiRi(width, height);

    SetZLimits__4viewff(self + 680, lbl_80275668, lbl_8027566C);
    SetViewport__4viewiiii(self + 680, 0, 0, width, height);
}
}
