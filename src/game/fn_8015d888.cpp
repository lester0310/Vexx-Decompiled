
extern "C" {
extern const float lbl_802756C0;
extern const float lbl_802756C4;
extern const float lbl_802756C8;
extern const float lbl_802756CC;
extern const float lbl_802756D0;
extern const float lbl_802756D4;
extern const float lbl_802756D8;
extern const float lbl_802756DC;
extern const char lbl_80275670[];
extern const char lbl_80275678[];
extern const char lbl_80275684[];
extern const char lbl_8027569C[];
extern const char lbl_802756B4[];
extern const float lbl_802756E0;
extern const double lbl_802756E8;
extern const float lbl_802756F0;
extern const float lbl_802756F4;
extern void* _g_Game;
extern void* _g_JinxedGame;
extern void* lbl_803038D8;

void fn_80005388(void*);
void fn_80006164();
void ENG_GetResolution__FRiRi(int&, int&);
float fn_800B2A1C(void*, const char*);
void fn_800B28A8(void*, const float*, const char*, int, int, int, int, void*, float, float, float, float);
void fn_80208C54(void*);
void fn_800AD6B4(void*, int, int);
void fn_800AD6B0(void*, int, int, int, int, int);
void fn_800B18C0(int, int);
void fn_80006174();
void fn_80005288();

struct Coord {
    float x, y;
};

void fn_8015D888(char* self) {
    float f13 = lbl_802756C0;
    float f7  = lbl_802756C4;
    float f12 = lbl_802756C8;
    float f10 = lbl_802756CC;
    float f11 = lbl_802756D0;
    float f_0 = lbl_802756D4;
    float f8  = lbl_802756D8;
    float f9  = lbl_802756DC;

    Coord coords[8];
    coords[0].x = f13; coords[0].y = f7;
    coords[1].x = f12; coords[1].y = f10;
    coords[2].x = f12; coords[2].y = f11;
    coords[3].x = f13; coords[3].y = f_0;
    coords[4].x = f8;  coords[4].y = f_0;
    coords[5].x = f9;  coords[5].y = f11;
    coords[6].x = f9;  coords[6].y = f10;
    coords[7].x = f8;  coords[7].y = f7;

    int* pCount = (int*)(self + 676);
    *pCount = *pCount + 1;

    char** actors = (char**)(self + 644);
    for (int i = 0; i < 8; i++) {
        int idx = *pCount + i;
        char* actor = actors[i];
        typedef void (*Callback)(void*, float, float);
        char* vt = *(char**)(actor + 76);
        short off = *(short*)(vt + 40);
        Callback cb = *(Callback*)(vt + 44);
        if (idx < 0) {
            cb(actor + off, coords[0].x, coords[0].y);
        } else {
            int w = idx & 7;
            cb(actor + off, coords[w].x, coords[w].y);
        }
    }

    fn_80005388(self + 680);

    char* game = *(char**)&_g_Game;
    char* p156 = *(char**)(game + 156);
    if (*(int*)(p156 + 28) == 0) {
        fn_80006164();
    }

    char str_chargement[16];
    char str_das[24];
    char str_caricamento[24];
    char str_cargando[16];
    char str_loading[16];

    for (int k = 0; k < 12; k++) str_chargement[k] = lbl_80275678[k];
    for (int k = 0; k < 24; k++) str_das[k] = lbl_80275684[k];
    for (int k = 0; k < 22; k++) str_caricamento[k] = lbl_8027569C[k];
    for (int k = 0; k < 10; k++) str_cargando[k] = lbl_802756B4[k];
    for (int k = 0; k < 8; k++) str_loading[k] = lbl_80275670[k];

    char* jgame = *(char**)&_g_JinxedGame;
    int lang = *(int*)(jgame + 216);
    const char* str;
    if (lang == 4) {
        str = str_das;
    } else if (lang > 4) {
        if (lang == 6) {
            str = str_cargando;
        } else if (lang == 7) {
            str = str_caricamento;
        } else {
            str = str_loading;
        }
    } else if (lang == 1) {
        str = str_loading;
    } else if (lang == 3) {
        str = str_chargement;
    } else {
        str = str_loading;
    }

    int resX, resY;
    ENG_GetResolution__FRiRi(resX, resY);

    char* fontObj = *(char**)(*(char**)(*(char**)(jgame + 164) + 4) + 4);
    float textW = fn_800B2A1C(fontObj, str);

    unsigned char color1[4] = { 0xff, 0xff, 0, 0xff };
    unsigned char color2[4] = { 0xff, 0, 0, 0xff };

    float f0 = lbl_802756E0;
    float posX = (float)resX - textW * f0;
    posX *= lbl_802756F0;
    float posY = (float)resY * lbl_802756F4;

    fn_800B28A8(fontObj, (const float*)coords, str, 0, 0, 0, 0, color2, posX, posY, f0, f0);

    fn_80208C54(self);

    void* r24 = &lbl_803038D8;
    fn_800AD6B4(r24, 1, 0);
    fn_800AD6B0(r24, 1, 0x1869f, 0x1869f, 0x1869f, 0x1869f);

    game = *(char**)&_g_Game;
    p156 = *(char**)(game + 156);
    if (*(int*)(p156 + 28) == 0) {
        fn_800B18C0(0, 1);
        fn_80006174();
        fn_80005288();
    }
}
}
