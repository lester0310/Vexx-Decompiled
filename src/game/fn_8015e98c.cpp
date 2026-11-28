// Vexx (GJXP51) - Span Area 1: fn_8015e98c
// Address: 0x8015E98C - 0x8015EC44 (size 0x2B8)
// Symbol: fn_8015E98C (fn_8015E98C)

struct TextRenderParams {
    int id; // 8
    float x; // 12
    float y; // 16
    char pad[4]; // 20
    int color; // 24
    float scaleX; // 28
    float scaleY; // 32
    char pad2[20]; // 36
    int outlineColor; // 52
    int outlineFlag; // 56
    void* viewData; // 60
};

extern "C" {
extern void* _g_Game;

int x_strlen__FPCc(const char*);
int ScreenWidth__5CGameCFv(void*);
int ScreenHeight__5CGameCFv(void*);
void fn_800B2334(void*, const char*, TextRenderParams*);

void fn_8015E98C(char* self, const char* str, void* viewData, float scaleX, float scaleY, float posX, float posY, float alpha) {
    char* game = *(char**)_g_Game;
    char* fontMgr = *(char**)(*(char**)(*(char**)(game + 164) + 4) + 4);

    int len = x_strlen__FPCc(str);
    float screenW = (float)ScreenWidth__5CGameCFv(_g_Game);
    float screenH = (float)ScreenHeight__5CGameCFv(_g_Game);

    scaleX = scaleX * screenW / 640.0f;
    scaleY = scaleY * screenH / 480.0f;

    float fontW = *(float*)(self + 148);
    float spacing = fontW * scaleX * 0.7f;

    float startX = posX * screenW;
    float startY = posY * screenH;

    TextRenderParams params;
    params.id = 37 | 4 | 32;
    params.viewData = viewData;
    params.scaleX = scaleX;
    params.scaleY = scaleY;

    float shadowOffX = scaleX + scaleX;
    float shadowOffY = scaleY + scaleY;

    unsigned char aByte = (unsigned char)(alpha * 255.99f);

    for (int pass = 1; pass <= 2; ++pass) {
        char colorBytes[4];
        if (pass == 1) {
            colorBytes[3] = (char)0xFF;
            colorBytes[0] = 0;
            colorBytes[1] = 0;
            colorBytes[2] = 0;
            params.outlineFlag = 0;
            params.id = (params.id | 1) & ~4;
        } else {
            colorBytes[3] = (char)0xFF;
            colorBytes[0] = (char)0xFF;
            colorBytes[1] = (char)0xFF;
            colorBytes[2] = (char)0xFF;

            char outlineBytes[4];
            outlineBytes[3] = (char)0xFF;
            outlineBytes[0] = (char)-56;
            outlineBytes[1] = (char)-56;
            outlineBytes[2] = 100;
            params.outlineColor = *(int*)outlineBytes;
            params.outlineFlag = 1;
            params.id |= 1 | 64;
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
