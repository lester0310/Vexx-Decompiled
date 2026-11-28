// Vexx (GJXP51) - Span Area 1: fn_8015c108
// Address: 0x8015C108 - 0x8015C384 (size 0x27C)
// Symbol: fn_8015C108

struct TextRenderParams {
    int id; // 8
    float x; // 12
    float y; // 16
    char pad[8]; // 20
    int color; // 24
    float scaleX; // 28
    float scaleY; // 32
    char pad2[20]; // 36
    void* viewData; // 56
};

extern "C" {
extern const double lbl_80275368;
extern const float lbl_80275370; // 640.0f
extern const float lbl_80275374; // 480.0f
extern const float lbl_80275378; // 0.7f
extern const float lbl_8027537C; // 2.0f
extern const float lbl_80275380; // 0.5f
extern const float lbl_80275384; // 255.99f
extern void* _g_Game;

int x_strlen__FPCc(const char*);
int ScreenWidth__5CGameCFv(void*);
int ScreenHeight__5CGameCFv(void*);
void fn_800B2334(void*, const char*, TextRenderParams*);

void fn_8015C108(char* self, const char* str, void* viewData, float scaleX, float scaleY, float posX, float posY, float alpha) {
    char* game = *(char**)_g_Game;
    char* fontMgr = *(char**)(*(char**)(*(char**)(game + 164) + 4) + 4);

    int len = x_strlen__FPCc(str);
    float screenW = (float)ScreenWidth__5CGameCFv(_g_Game);
    float screenH = (float)ScreenHeight__5CGameCFv(_g_Game);

    scaleX = scaleX * screenW / lbl_80275370;
    scaleY = scaleY * screenH / lbl_80275374;

    float fontW = *(float*)(self + 120);
    float spacing = fontW * scaleX * lbl_80275378;
    float offset = ((float)len - lbl_8027537C) * spacing * lbl_80275380;

    float startX = posX * screenW + offset;
    float startY = posY * screenH;

    TextRenderParams params;
    params.id = 37;
    params.viewData = viewData;
    params.scaleX = scaleX;
    params.scaleY = scaleY;

    float shadowOffX = scaleX + scaleX;
    float shadowOffY = scaleY + scaleY;

    unsigned char aByte = (unsigned char)(alpha * lbl_80275384);

    for (int pass = 1; pass <= 2; ++pass) {
        char colorBytes[4];
        if (pass == 1) {
            colorBytes[3] = (char)0xFF;
            colorBytes[0] = 0;
            colorBytes[1] = 0;
            colorBytes[2] = 0;
        } else {
            colorBytes[3] = (char)0xFF;
            colorBytes[0] = (char)0xFF;
            colorBytes[1] = (char)0xFF;
            colorBytes[2] = (char)0xFF;
        }
        colorBytes[3] = aByte;

        params.color = *(int*)colorBytes;

        float curX = startX;
        for (int i = len - 1; i >= 0; --i) {
            char ch = str[i];
            char charStr[2];
            charStr[0] = ch;
            charStr[1] = '\0';

            if (ch != ' ') {
                params.x = curX;
                params.y = startY;
                if (pass == 1) {
                    params.x += shadowOffX;
                    params.y += shadowOffY;
                }
                fn_800B2334(fontMgr, charStr, &params);
            }
            curX -= spacing;
        }
    }
}
}
