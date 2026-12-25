// Vexx (GJXP51) - fn_80175bfc
// Address: 0x80175BFC - 0x80176224 (size 0x628)
// Symbol: HandleDamage__13CPlayerObjectFR11CDamageInfoi (PS2: CPlayerObject::HandleDamage(CDamageInfo&, int))

extern "C" {
extern const float lbl_8027A4D0; // 0.0f
extern const double lbl_8027A4D8;
extern const float lbl_8027A4E0; // 0.99999f
extern const float lbl_8027A4E4; // 1e+06f
extern const char lbl_8027A4C0[]; // "podl"
extern int lbl_802A7A00;
extern void* _g_JinxedGame;
extern char lbl_802A7D00;

int IsOnWaterSurface__13CPlayerObjectCFv(void*);
char* x_strstr__FPCcT0(const char*, const char*);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);
float* fn_800D231C(void*);
int HistoryItemValue__5CGameFUi(void*, void*);
void HandleDamage__6CActorFR11CDamageInfoi(void*, void*, int);
int FollowBehavior__13CJinxedCameraCFv(void*);
void DropCarriedActor__13CPlayerObjectFv(void*);
void SetSuggestedDeathMode__13CPlayerObjectF13eMascotAIMode(void*, int);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const void*, const void*);
void BounceThisAndPlayer__9CCreatureFR6CActor(void*, void*);
void SetHealthInHistory__13CPlayerObjecti(void*, int);
}

struct CDamageInfo {
    float amount;
    int type;
    char* source;
};

static inline float GetHealth(char* self) {
    char* h = *(char**)(self + 512);
    return (h != 0) ? *(float*)(h + 4) : lbl_8027A4D0;
}

static inline int IsDead(char* self) {
    char* h = *(char**)(self + 512);
    return (h == 0) || (*(float*)(h + 4) <= lbl_8027A4D0);
}

static inline int GetMoveState(char* self) {
    int* p = *(int**)(self + 324);
    return (p != 0) ? *p : 0;
}

static inline void SetAnimState(char* self, int st) {
    char* vt = *(char**)(self + 608);
    typedef void (*Fn)(char*, int);
    ((Fn)*(void**)(vt + 612))(self + *(short*)(vt + 608), st);
}

static inline char* DynamicCastPlayer(char* actor) {
    char* target;
    if (actor != 0) {
        typedef const void* (*InfoFn)(void*);
        char* vt = *(char**)(actor + 608);
        const void* info = ((InfoFn)*(void**)(vt + 12))(actor + *(short*)(vt + 8));
        const void* tt = &lbl_802A7D00;
        int ok = (tt == info) ||
            (info != 0 && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(tt, *(const void* const*)info) != 0);
        if (ok == 0) target = 0; else target = actor;
    } else {
        target = 0;
    }
    return target;
}

extern "C" void HandleDamage__13CPlayerObjectFR11CDamageInfoi(char* self, CDamageInfo* info, int arg2) {
    float amount = info->amount;
    if (amount > lbl_8027A4D0) {
        if (amount != (float)(int)amount) {
            amount = (float)(int)(amount + lbl_8027A4E0);
        }
    }

    int anim;
    int knock;
    float tmp;

    switch (info->type) {
    case 0:
        anim = 0;
        if (IsOnWaterSurface__13CPlayerObjectCFv(self) != 0) {
            anim = 119;
        }
        knock = 0;
        break;
    case 1:
        anim = 121;
        knock = 1;
        break;
    case 2:
        anim = 121;
        amount = lbl_8027A4E4;
        knock = 1;
        break;
    case 3:
        anim = 120;
        knock = 0;
        break;
    case 4:
        anim = 119;
        knock = 0;
        break;
    case 5:
        anim = 122;
        knock = 1;
        break;
    case 6:
        anim = 123;
        knock = 0;
        break;
    case 8:
        anim = 124;
        knock = 1;
        break;
    case 9:
        anim = 124;
        knock = 1;
        break;
    case 10:
        anim = 130;
        knock = 0;
        if (x_strstr__FPCcT0(*(const char**)(*(char**)(self + 88) + 44), lbl_8027A4C0) != 0) {
            knock = 1;
        }
        break;
    case 7:
        anim = 0;
        knock = 0;
        break;
    default:
        anim = 0;
        knock = 0;
        break;
    }

    if (knock != 0) {
        RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 8192);
        float zero = lbl_8027A4D0;
        fn_800D231C(self)[6] = zero;
        *(float*)(self + 2100) = zero;
    }

    int ignore = 0;
    if (knock == 0) {
        unsigned int flags = *(unsigned int*)(self + 64);
        if (((flags ^ 8192) & 8192) == 0 ||
            *(float*)(self + 2100) > lbl_8027A4D0 ||
            (flags & 0x40000) == 0 ||
            *(unsigned char*)(self + 46) == 0 ||
            lbl_802A7A00 != 0 ||
            HistoryItemValue__5CGameFUi(_g_JinxedGame, *(void**)(self + 1464)) != 0 ||
            *(int*)(self + 2220) == 2 ||
            GetMoveState(self) == 27)
        {
            ignore = 1;
        } else {
            // Shared function-scope `tmp` (assigned again below) keeps the
            // retail if/else arm shape: `fmr` in the else arm, zero reloaded at the join.
            char* h = *(char**)(self + 512);
            float sh;
            if (h != 0) {
                tmp = *(float*)(h + 24);
                sh = tmp;
            } else {
                sh = lbl_8027A4D0;
            }
            if (sh > lbl_8027A4D0) {
                ignore = 1;
            }
        }
    }

    if ((*(int*)(*(char**)(self + 88) + 76) & 1) != 0) {
        ignore = 1;
    }

    if (IsDead(self)) {
        ignore = 1;
    }

    if (amount < lbl_8027A4D0) {
        HandleDamage__6CActorFR11CDamageInfoi(self, info, arg2);
    } else if (ignore == 0) {
        int handled = 0;
        tmp = lbl_8027A4D0;
        fn_800D231C(self)[6] = tmp;
        if ((FollowBehavior__13CJinxedCameraCFv(*(void**)(self + 88)) & 16) != 0) {
            char* cam = *(char**)(*(char**)(self + 88) + 940);
            char* vt = *(char**)(cam + 608);
            typedef void (*Fn)(char*, char*, int, char*, float);
            ((Fn)*(void**)(vt + 828))(cam + *(short*)(vt + 824), self, info->type, info->source, amount);
            amount = lbl_8027A4D0;
            handled = 1;
        }

        int b = (*(int*)(self + 3376) != 0);
        if (b || GetMoveState(self) == 7) {
            DropCarriedActor__13CPlayerObjectFv(self);
            SetAnimState(self, 1);
        }

        if (handled == 0) {
            *(int*)(self + 632) = handled;
            *(int*)(self + 636) = handled;
            *(int*)(self + 640) = handled;
            SetSuggestedDeathMode__13CPlayerObjectF13eMascotAIMode(self, anim);
            info->amount = amount;
            HandleDamage__6CActorFR11CDamageInfoi(self, info, arg2);
            SetSuggestedDeathMode__13CPlayerObjectF13eMascotAIMode(self, 0);

            if (!IsDead(self)) {
                switch (info->type) {
                case 6:
                case 7:
                    if (info->source != self) {
                        SetAnimState(self, 0);
                        SetAnimState(self, 111);
                    }
                    break;
                case 10:
                    SetAnimState(self, 0);
                    SetAnimState(self, 130);
                    break;
                }
            }

            if (!IsDead(self) && info->type == 0) {
                char* src = info->source;
                if (src != 0) {
                    char* p = DynamicCastPlayer(src);
                    if (p != 0) {
                        BounceThisAndPlayer__9CCreatureFR6CActor(p, self);
                    }
                }
            }
        }
    }

    if (!IsDead(self)) {
        SetHealthInHistory__13CPlayerObjecti(self, (int)GetHealth(self));
    }
}
