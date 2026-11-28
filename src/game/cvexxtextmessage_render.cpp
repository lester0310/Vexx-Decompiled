// Vexx (GJXP51) - Span Area 1: cvexxtextmessage_render
// Address: 0x801A20C0 - 0x801A2724 (size 0x664)
// Symbol: CVexxTextMessage::Render (Render)

class CVexxTextMessage;

extern "C" {
extern void* lbl_8032085C;
extern void* lbl_80320858;
extern void* lbl_80320864;
extern void* lbl_80320860;
extern void* lbl_80320854;
extern void* lbl_80320850;
extern void* lbl_8031FDE0[];
extern void* lbl_8031FDE8;
extern void* _g_Game;
extern void* _g_JinxedGame;

extern const double lbl_8027DEC0; // 4.5036e+15
extern const float lbl_8027DEC8; // 0.75f
extern const float lbl_8027DECC; // 0.2f
extern const float lbl_8027DED0; // 0.4f
extern const float lbl_8027DED4; // 3.75f
extern const float lbl_8027DED8; // 38.4f
extern const float lbl_8027DEDC; // 0.0f
extern const float lbl_8027DEE0; // -4.0f
extern const float lbl_8027DEE4; // 1.0f
extern const float lbl_8027DEE8; // 0.5f
extern const float lbl_8027DEEC; // 0.9f
extern const float lbl_8027DEF0; // 360.0f
extern const float lbl_8027DEF4; // 36.0f

void ENG_GetResolution__FRiRi(int& w, int& h);
int fn_80082E80(int);
void* fn_802454E8(void*);
void __ct__4viewFv(void*);
void* ENG_GetActiveView__Fv(void);
void SetViewport__4viewiiii(void*, int, int, int, int);
void fn_80005388(void*);
void fn_80011F2C(int);
void fn_8012F884(void*, int, int, int, float, float, float, float, float);
void fn_8001166C(void*, int);
void fn_800B27B8(void*, void*, void*, int, int, int, int, void*);
int ScreenWidth__5CGame(void*);
int ScreenHeight__5CGame(void*);

void Render__16CVexxTextMessageFv(char* self) {
    int r24 = *(int*)&lbl_8032085C;
    int r25 = *(int*)&lbl_80320858;
    int r22 = *(int*)&lbl_80320864;
    int r23 = *(int*)&lbl_80320860;

    int resW, resH;
    ENG_GetResolution__FRiRi(resW, resH);

    float f25 = *(float*)(self + 628);
    float f26 = *(float*)(self + 632);

    int r17 = 0;
    int r18 = 0;

    int totalChars = *(int*)(self + 648);
    for (int i = 0; i < totalChars; ++i) {
        signed char c = *(signed char*)(*(char**)(self + 700) + i);
        float charX = (float)r17 + f25;
        float charY = (float)r18 + f26 - *(float*)(self + 708);

        if (c == 7) {
            continue;
        }

        if (c == 10) {
            r17 = 0;
            r18 += (int)*(float*)(self + 668);
            continue;
        }

        int fontIdx = *(int*)&lbl_80320854;
        float scale = lbl_8027DEC8;
        int r27_flag = 1;
        int r20_flag = 1;

        if ((c & ~0xF) != -16) {
            if (charY < f26 - *(float*)(self + 668)) {
                r27_flag = 0;
            } else {
                float f12 = *(float*)(self + 696);
                float f10 = *(float*)(*(char**)(self + 692) + i * 4);
                float f13 = f10 + lbl_8027DECC;
                if (f13 > f12) {
                    r20_flag = 0;
                    fontIdx = *(int*)&lbl_80320850;
                } else if (f13 + lbl_8027DED0 > f12) {
                    float diff = f12 - f10 - lbl_8027DECC;
                    if (diff < lbl_8027DECC) {
                        scale = (lbl_8027DECC - diff) * lbl_8027DED4;
                        fontIdx = *(int*)&lbl_80320850;
                    } else {
                        scale = (diff - lbl_8027DECC) * lbl_8027DED4;
                    }
                }
            }
        }

        float charWidth;
        int cVal;
        if ((c & ~0xF) == -16) {
            cVal = c;
            charWidth = lbl_8027DED8;
        } else {
            cVal = fn_80082E80(c);
            void* game = *(void**)_g_Game;
            void* fontMgr = *(void**)((char*)game + 164);
            void* font;
            if (fontIdx == 0) {
                font = fn_802454E8(fontMgr);
            } else {
                font = *(void**)(*(char**)((char*)fontMgr + 4) + fontIdx * 4);
            }
            if ((unsigned int)cVal < *(unsigned int*)((char*)font + 8)) {
                charWidth = *(float*)(*(char**)((char*)font + 16) + cVal * 8);
            } else {
                charWidth = lbl_8027DEDC;
            }
        }

        r17 += (int)(charWidth * lbl_8027DEC8);

        if (r27_flag == 0) {
            continue;
        }

        if ((c & ~0xF) == -16) {
            int iconIdx = c + 15;
            if (iconIdx <= 11) {
                void* icon = lbl_8031FDE0[iconIdx];
                int vpW = r22 - r24;
                int vpH = r23 - r25;

                char viewMem[432];
                __ct__4viewFv(viewMem);
                void* activeView = ENG_GetActiveView__Fv();
                for (int b = 0; b < 432; b += 24) {
                    *(int*)(viewMem + b + 0) = *(int*)((char*)activeView + b + 0);
                    *(int*)(viewMem + b + 4) = *(int*)((char*)activeView + b + 4);
                    *(int*)(viewMem + b + 8) = *(int*)((char*)activeView + b + 8);
                    *(int*)(viewMem + b + 12) = *(int*)((char*)activeView + b + 12);
                    *(int*)(viewMem + b + 16) = *(int*)((char*)activeView + b + 16);
                    *(int*)(viewMem + b + 20) = *(int*)((char*)activeView + b + 20);
                }

                if (r24 != 0 || r25 != 0 || r22 != 0 || r23 != 0) {
                    SetViewport__4viewiiii(viewMem, r24, r25, r22, r23);
                    fn_80005388(viewMem);
                    fn_80011F2C(0x05353333);
                } else {
                    fn_80011F2C(0x05553333);
                }

                float f1 = (charX - (float)r24) / (float)vpW;
                float f2 = (charY + lbl_8027DEE0 - (float)r25) / (float)vpH;
                fn_8012F884(icon, 0, 0, 1, f1, f2, lbl_8027DEE4, lbl_8027DEE4, lbl_8027DEE4);

                SetViewport__4viewiiii(viewMem, 0, 0, resW, resH);
                fn_80005388(viewMem);
                fn_8001166C(viewMem, 2);
            }
        } else {
            void* game = *(void**)_g_Game;
            void* fontMgr = *(void**)((char*)game + 164);
            void* font;
            if (fontIdx == 0) {
                font = fn_802454E8(fontMgr);
            } else {
                font = *(void**)(*(char**)((char*)fontMgr + 4) + fontIdx * 4);
            }

            float finalScale = scale * charWidth;
            if (finalScale < lbl_8027DEE4) {
                unsigned short charCode;
                if (r20_flag != 0) {
                    charCode = (c & 0xFF) << 8;
                } else {
                    charCode = (cVal & 0xFF) << 8;
                }
                float fX = charX + (charWidth * lbl_8027DEC8 - finalScale) * lbl_8027DEE8;
                int colorVal = *(int*)(self + 720);
                fn_800B27B8(font, &charCode, &colorVal, r24, r25, r22, r23, self + 724);
            }
        }
    }

    if (*(int*)(self + 684) != 0 ||
        (*(int*)(self + 648) == *(int*)(self + 644) &&
         (*(int*)(self + 728) == 0 || *(float*)(self + 716) <= lbl_8027DEDC) &&
         *(int*)(self + 748) == 0))
    {
        if (((int)(*(float*)(self + 688) * 2.0f) & 1) != 0) {
            void* jinxed = *(void**)_g_JinxedGame;
            void* icon = *(void**)&lbl_8031FDE8;
            int screenW = ScreenWidth__5CGame(jinxed);
            int screenH = ScreenHeight__5CGame(jinxed);
            float fX = (f25 + lbl_8027DEF0) / (float)screenW;
            float fY = (f26 + lbl_8027DEF4) / (float)screenH;
            fn_80011F2C(0x05553333);
            fn_8012F884(icon, 3, 0, 0, fX, fY, lbl_8027DEE4, lbl_8027DEE4, lbl_8027DEE4);
        }
    }
}
}
