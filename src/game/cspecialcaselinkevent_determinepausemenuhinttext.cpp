
// Vexx (GJXP51) - Span Area 1: cspecialcaselinkevent_determinepausemenuhinttext
// Address: 0x80160F5C - 0x80161414 (size 0x4B8)

class CActor;

extern "C" {
extern void* _g_JinxedGame;
extern void* lbl_802A633C;
extern const char lbl_802762E4[];
extern const char lbl_80276328[];
extern const char lbl_802762DC[];
extern const char lbl_802763D4[];
extern const char lbl_80276A64[];
extern const char lbl_80273DDC[];
extern const char lbl_80273DF8[];
extern const char lbl_80276388[];
extern const char lbl_80276390[];
extern const float lbl_802763DC;
extern const float lbl_802763E0;
extern const float lbl_802763E4;
extern const double lbl_802763E8;
extern const float lbl_802763F0;
extern const char lbl_80276398[];
extern const char lbl_80276280[];

int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(void*, void*);
void LogWarning__5CGameFPCce(void*, const char*, ...);
int HeartsInWorld__10CJinxedGameFi(int);
int AbsoluteHeartNumber__10CJinxedGameFii(int, int);
void* fn_800830D0(void*, const char*);
void fn_80082E68(void*, int);
void fn_80082E50(void*, int);
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const void*);
void FirstActorByName__10CActorTreeCFPCc(void*, void*, const char*);
int x_sprintf__FPcPCce(char*, const char*, ...);
int HeartWasPickedUp__10CJinxedGameFi(void*, int, int);
void fn_80161050(void*, const char*, const char*, int, int, float);
void fn_80052204(void*, int, void*);

static inline char* CastToA633C(char* actor) {
    if (actor != 0) {
        char* vt = *(char**)(actor + 608);
        short off = *(short*)(vt + 8);
        typedef void* (*InfoFn)(void*);
        InfoFn fn = *(InfoFn*)(vt + 12);
        void* info = fn(actor + off);
        void* r9 = &lbl_802A633C;
        if (info == r9) {
            return actor;
        }
        if (info != 0) {
            if (dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(r9, *(void**)info) != 0) {
                return actor;
            }
        }
    }
    return 0;
}

void DeterminePauseMenuHintText(char* self, char* a1, char* a2) {
    void* jinx = *(void**)&_g_JinxedGame;
    char* r27 = CastToA633C(a2);

    char* r4 = *(char**)(a1 + 524);
    int r4_val = 0;
    if (r4 != 0) {
        r4_val = *(int*)(r4 + 68);
    }

    if (r27 == 0) {
        LogWarning__5CGameFPCce(jinx, lbl_802762E4, r4_val, a1 + 104);
        return;
    }

    if (r4_val == 0) {
        LogWarning__5CGameFPCce(jinx, lbl_80276328, a1 + 104);
        return;
    }

    int* p_arr = (int*)(r4_val + 4);
    int* p_begin = *(int**)(p_arr + 1);
    int* p_end = *(int**)(p_arr + 2);
    int count = (int)(p_end - p_begin);
    if (count <= 2) {
        LogWarning__5CGameFPCce(jinx, lbl_80276328, a1 + 104);
        return;
    }

    int* r31 = p_begin;
    int* r26 = p_begin + 5;
    r31++;

    int val0 = *r31;
    while (val0 < 0) {
        val0 += 9;
    }
    while (val0 > 8) {
        val0 -= 9;
    }
    *r31 = val0;

    int heartsInWorld = HeartsInWorld__10CJinxedGameFi(*r31 + 1);
    int val1 = *r26;
    while (val1 < 0) {
        val1 += heartsInWorld;
    }
    while (val1 >= heartsInWorld) {
        val1 -= heartsInWorld;
    }
    *r26 = val1;

    int absHeart = AbsoluteHeartNumber__10CJinxedGameFii(*r31 + 1, *r26 + 1);
    char* r9 = (char*)&lbl_80276A64 + (absHeart << 2);
    unsigned char flag0 = *(unsigned char*)(r9);
    unsigned short r28 = *(unsigned short*)(r9 + 2);
    void* r11 = *(void**)((char*)jinx + 196);
    const char* str_name = (flag0 != 0) ? lbl_80273DDC : lbl_80273DF8;
    void* entry = fn_800830D0(r11, str_name);
    if (entry != 0) {
        char* str_obj = r27 + 684;
        fn_80082E68(str_obj, r28);
        fn_80082E50(str_obj, *(short*)entry);
    }

    char* ptr520 = *(char**)(r27 + 520);
    CActor* r30 = 0;
    if (ptr520 != 0) {
        r30 = __opP6CActor__Ct8safe_ptr1Z6CActor(ptr520 + 36);
    }

    char* casted_r30 = CastToA633C((char*)r30);
    if (casted_r30 != 0) {
        int v = *r31 + 25;
        fn_80082E68(casted_r30 + 684, (unsigned short)v);
    }

    int r28_world = *r31 + 1;
    char* level_r27 = *(char**)(a2 + 88);
    int heartsTotal = HeartsInWorld__10CJinxedGameFi(r28_world);

    void* actorTree = *(void**)(level_r27 + 172);
    void* actorPtr1 = 0;
    FirstActorByName__10CActorTreeCFPCc(&actorPtr1, actorTree, lbl_80276388);
    void* actorPtr2 = 0;
    FirstActorByName__10CActorTreeCFPCc(&actorPtr2, actorTree, lbl_80276390);

    float f30 = lbl_802763DC;
    float f31 = lbl_802763E0;
    if (actorPtr1 != 0 && actorPtr2 != 0) {
        if (heartsTotal > 1) {
            float pos1 = *(float*)((char*)actorPtr1 + 168);
            float pos2 = *(float*)((char*)actorPtr2 + 168);
            f30 = (pos2 - pos1) / lbl_802763E4;
            f31 = (pos2 - f30 * (float)(heartsTotal - 1)) * lbl_802763F0 + pos1;
        }
    } else {
        LogWarning__5CGameFPCce(jinx, lbl_80276398, a1 + 104);
    }

    char nameBuf[32];
    char hintBuf[32];
    for (int i = 1; i <= 10; i++) {
        x_sprintf__FPcPCce(nameBuf, lbl_802762DC, i);
        x_sprintf__FPcPCce(hintBuf, lbl_802763D4, i);
        int inWorld = (i <= heartsTotal);
        int pickedUp = 0;
        if (inWorld) {
            if (HeartWasPickedUp__10CJinxedGameFi(jinx, r28_world, i)) {
                pickedUp = 1;
            }
        }
        fn_80161050(r27, nameBuf, hintBuf, inWorld, pickedUp, f31);
        f31 += f30;
    }

    int v0 = *r26;
    if (v0 + 1 > 0) {
        x_sprintf__FPcPCce(nameBuf, lbl_802762DC, v0 + 1);
        void* foundActor = 0;
        FirstActorByName__10CActorTreeCFPCc(&foundActor, *(void**)(level_r27 + 172), nameBuf);
        if (foundActor == 0) {
            LogWarning__5CGameFPCce(jinx, lbl_80276280, nameBuf);
        } else {
            fn_80052204(r27, 1, foundActor);
        }
    }
}
}
