// Vexx (GJXP51) - Span Area 1: fn_8015c890
// Address: 0x8015C890 - 0x8015CB8C (size 0x2FC)
// Symbol: fn_8015C890 (fn_8015C890)

class CGame {
public:
    int ScreenWidth() const;
    int ScreenHeight() const;
};

extern CGame* _g_Game;

extern "C" {
    int x_strlen__FPCc(const char* s);
    void fn_800B2334(void* fontObj, void* charData, void* renderParams);

    void fn_8015C890(void* self, const char* str, void* color, float scaleX, float scaleY, float posX, float posY, float alpha);
}

extern "C" void fn_8015C890(void* self, const char* str, void* color, float scaleX, float scaleY, float posX, float posY, float alpha) {
    char* game = (char*)_g_Game;
    void* fontObj = *(void**)(*(char**)(*(char**)(game + 164) + 4) + 4);

    int len = x_strlen__FPCc(str);
    float scrW = (float)_g_Game->ScreenWidth();
    float scrH = (float)_g_Game->ScreenHeight();

    scaleX = (scaleX * scrW) / 640.0f;
    scaleY = (scaleY * scrH) / 480.0f;

    float glyphW = *(float*)((char*)self + 128) * scaleX * 0.7f;
    float startX = posX * scrW + ((float)len - 2.0f) * glyphW * 0.5f;
    float startY = posY * scrH;

    float shadowOffX = scaleX + scaleX;
    float shadowOffY = scaleY + scaleY;

    char renderParams[64];
    *(int*)(renderParams + 0) = 37;
    *(float*)(renderParams + 20) = scaleX;
    *(float*)(renderParams + 24) = scaleY;
    *(void**)(renderParams + 48) = color;

    *(int*)(renderParams + 0) |= 4;
    *(int*)(renderParams + 0) |= 32;

    unsigned char a = (unsigned char)(alpha * 255.99f);

    for (int pass = 1; pass <= 2; ++pass) {
        float currX = startX;
        if (pass == 1) {
            unsigned char colBlack[4] = { 0, 0, 0, 255 };
            *(unsigned int*)(renderParams + 16) = *(unsigned int*)colBlack;
            *(int*)(renderParams + 56) = 0;
            *(int*)(renderParams + 0) |= 1;
            *(int*)(renderParams + 0) &= ~0x40;
        } else {
            unsigned char colWhite[4] = { 255, 255, 255, 255 };
            *(unsigned int*)(renderParams + 16) = *(unsigned int*)colWhite;
            unsigned char colShadow[4] = { (unsigned char)-6, (unsigned char)-56, 10, 255 };
            *(unsigned int*)(renderParams + 52) = *(unsigned int*)colShadow;
            *(int*)(renderParams + 56) = 1;
            *(int*)(renderParams + 0) |= 1;
            *(int*)(renderParams + 0) |= 64;
        }

        renderParams[27] = a;
        renderParams[63] = a;

        short charData = 0;
        for (const char* p = str + len - 1; p >= str; --p) {
            char c = *p;
            if (c != ' ') {
                charData = (short)((unsigned char)c << 8);
                *(float*)(renderParams + 4) = currX;
                *(float*)(renderParams + 8) = startY;
                if (pass == 1) {
                    *(float*)(renderParams + 4) = currX + shadowOffX;
                    *(float*)(renderParams + 8) = startY + shadowOffY;
                }
                fn_800B2334(fontObj, &charData, renderParams);
            }
            currX -= glyphW;
        }
    }
}
