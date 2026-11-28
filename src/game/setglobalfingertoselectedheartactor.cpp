// Vexx (GJXP51) - Span Area 1: setglobalfingertoselectedheartactor
// Address: 0x80161888 - 0x80161C30 (size 0x3A8)

struct vector3 {
    float x, y, z;
};

extern "C" {
extern void* _g_JinxedGame;
void* fn_801564E4(void*);
void LogWarning__5CGameFPCce(void*, const char*, ...);
int HeartsInWorld__10CJinxedGameFi(void*, int);
int AbsoluteHeartNumber__10CJinxedGameFii(void*, int, int);
int x_sprintf__FPcPCce(char*, const char*, ...);
void* FirstActorByName__10CActorTreeCFPCc(void*, const char*);
void fn_80052204(void*, int);

extern const char lbl_80276470[];
extern const char lbl_802762DC[];
extern const char lbl_80276280[];
extern const char lbl_802764E4[];

void SetGlobalFingerToSelectedHeartActor(void* r3, void* r4, int r5) {
    void* r25 = r4;
    int r29 = r5;
    void* r30 = _g_JinxedGame;
    void* r11 = *(void**)((char*)r25 + 524);
    void* r31 = 0;
    if (r11 != 0) {
        r31 = *(void**)((char*)r11 + 68);
    }
    void* r26 = fn_801564E4(r30);
    if (r31 == 0) {
        LogWarning__5CGameFPCce(r30, lbl_80276470);
        return;
    }
    int* pVec = (int*)((char*)r31 + 4);
    int diff = pVec[2] - pVec[1];
    if ((diff >> 3) <= 2) {
        LogWarning__5CGameFPCce(r30, lbl_80276470);
        return;
    }
    if (r26 == 0) {
        return;
    }

    int* pCur = (int*)pVec[1];
    pCur++;
    int val = *pCur;
    int r27 = val + 1;
    if (val < 0) {
        do {
            val += 9;
        } while (val < 0);
        *pCur = val;
    }
    val = *pCur;
    if (val > 8) {
        do {
            val -= 9;
        } while (val > 8);
        *pCur = val;
    }

    int* pTarget = (int*)((char*)pVec[1] + 20);
    int hearts = HeartsInWorld__10CJinxedGameFi((void*)_g_JinxedGame, *pCur + 1);
    int tVal = *pTarget;
    if (tVal < 0) {
        do {
            tVal += hearts;
        } while (tVal < 0);
        *pTarget = tVal;
    }
    tVal = *pTarget;
    if (tVal >= hearts) {
        do {
            tVal -= hearts;
        } while (tVal >= hearts);
        *pTarget = tVal;
    }

    if (r29 == 1) {
        (*pTarget)--;
        val = *pCur;
        if (val < 0) {
            do {
                val += 9;
            } while (val < 0);
            *pCur = val;
        }
        val = *pCur;
        if (val > 8) {
            do {
                val -= 9;
            } while (val > 8);
            *pCur = val;
        }
        hearts = HeartsInWorld__10CJinxedGameFi((void*)_g_JinxedGame, *pCur + 1);
        tVal = *pTarget;
        if (tVal < 0) {
            do {
                tVal += hearts;
            } while (tVal < 0);
            *pTarget = tVal;
        }
        tVal = *pTarget;
        while (tVal >= hearts) {
            tVal -= hearts;
            *pTarget = tVal;
        }
    } else if (r29 > 1) {
        if (r29 == 2) {
            int total = HeartsInWorld__10CJinxedGameFi((void*)_g_JinxedGame, r27);
            int found = 0;
            for (int i = 1; i <= total; i++) {
                int absNum = AbsoluteHeartNumber__10CJinxedGameFii((void*)_g_JinxedGame, r27, i);
                int* arr = *(int**)((char*)r26 + 4);
                if (arr[(absNum - 1) * 2] == 0) {
                    *pTarget = i - 1;
                    found = 1;
                    break;
                }
            }
        }
    } else if (r29 == 0) {
        (*pTarget)++;
        val = *pCur;
        if (val < 0) {
            do {
                val += 9;
            } while (val < 0);
            *pCur = val;
        }
        val = *pCur;
        if (val > 8) {
            do {
                val -= 9;
            } while (val > 8);
            *pCur = val;
        }
        hearts = HeartsInWorld__10CJinxedGameFi((void*)_g_JinxedGame, *pCur + 1);
        tVal = *pTarget;
        if (tVal < 0) {
            do {
                tVal += hearts;
            } while (tVal < 0);
            *pTarget = tVal;
        }
        tVal = *pTarget;
        while (tVal >= hearts) {
            tVal -= hearts;
            *pTarget = tVal;
        }
    } else {
        *pTarget = 0;
    }

    int targetIdx = *pTarget;
    int success = 0;
    void* level = *(void**)((char*)r25 + 88);
    if (targetIdx + 1 > 0) {
        char nameBuf[24];
        x_sprintf__FPcPCce(nameBuf, lbl_802762DC, targetIdx + 1);
        void* tree = *(void**)((char*)level + 172);
        void* actor = FirstActorByName__10CActorTreeCFPCc(tree, nameBuf);
        if (actor == 0) {
            LogWarning__5CGameFPCce(_g_JinxedGame, lbl_80276280, nameBuf);
        } else {
            success = 1;
            fn_80052204(level, 1);
        }
    }

    if (success != 0) {
        char* vtbl = *(char**)((char*)r25 + 608);
        short offset = *(short*)(vtbl + 104);
        void* func = *(void**)(vtbl + 108);
        ((void (*)(void*, int, int, const char*))func)((char*)r25 + offset, 6, 0, lbl_802764E4);
    }
}
}
