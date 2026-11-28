// Vexx (GJXP51) - Span Area 1: fn_8015fd14
// Address: 0x8015FD14 - 0x80160020 (size 0x30C)
// Symbol: fn_8015FD14 (fn_8015FD14)

class CGame {
public:
    void LogWarning(const char* fmt, ...);
};

extern CGame* _g_JinxedGame;

extern "C" {
    int CLinkConditional_IsTrue(void* self, void* actor);
    int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const void* a, const void* b);
    extern void* lbl_802A7D00;

    int fn_8015FD14(void* self, void* actor);
}

static inline void* CastToVexx(void* actor) {
    if (actor == 0) return 0;
    char* r9 = *(char**)((char*)actor + 608);
    short offset = *(short*)(r9 + 8);
    typedef void* (*Func)(void*);
    Func fn = *(Func*)(r9 + 12);
    void* info = fn((char*)actor + offset);
    if (info == &lbl_802A7D00) return actor;
    if (info != 0 && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(&lbl_802A7D00, *(void**)info)) {
        return actor;
    }
    return 0;
}

extern "C" int fn_8015FD14(void* self, void* actor) {
    if (!CLinkConditional_IsTrue(self, actor)) {
        return 0;
    }

    char* cond = (char*)self;
    int type = *(int*)(cond + 0);
    float val = 0.0f;

    if (type == 6) {
        char* vexx = (char*)CastToVexx(actor);
        if (vexx != 0) {
            val = (float)*(int*)(vexx + 1144);
        }
    } else if (type == 7) {
        _g_JinxedGame->LogWarning("Link conditional on zone no longer supported");
        val = 0.0f;
    } else if (type == 5) {
        char* vexx = (char*)CastToVexx(actor);
        if (vexx != 0) {
            val = (float)*(int*)(vexx + 1140);
        }
    }

    int op = *(int*)(cond + 32);
    float ref = *(float*)(cond + 36);
    float ref2 = *(float*)(cond + 40);

    switch (op) {
    case 0:
        return (val != 0.0f);
    case 1:
        return (val == 0.0f);
    case 2:
        return (val == ref);
    case 3:
        return (val != ref);
    case 4:
        return (val < ref);
    case 5:
        return (val <= ref);
    case 6:
        return (val > ref);
    case 7:
        return (val >= ref);
    case 8:
        return (val >= ref && val <= ref2);
    case 9:
        return !(val >= ref && val <= ref2);
    default:
        return 0;
    }
}
