extern "C" {
extern void* _g_JinxedGame;
extern const float lbl_8027A3E8; // 1.0f
extern const float lbl_8027A3EC; // 100.0f

void UpdateInhibitorBreakValue__13CPlayerObjectFfi(void* self, int arg);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(void* game, int id, int val, int a, int b, int c, int d);
void PlayAnyModeAnimationFrom__6CActorFi(void* self, int anim);
void* __rf__17safe_ptrCFv(void* sp);
void link__t8safe_ptr1Z6CActorP6CActor(void* sp, void* actor);

static inline int HasSafePtr(const char* sp) {
    int v = 1;
    if (*(const void* const*)(sp + 8) == 0)
        v = 0;
    return v;
}

void DangleAdvance__13CPlayerObjectFR6CActorf(char* self) {
    if (*(int*)(self + 0xAF0) == 0)
        return;

    UpdateInhibitorBreakValue__13CPlayerObjectFfi(self, 0);
    int pct = (int)((lbl_8027A3E8 - (*(float*)(self + 0xAE0) / *(float*)(self + 0x510))) * lbl_8027A3EC);
    SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, *(int*)(self + 0xAF4), pct, 0, 0, 1, 0);

    if (*(float*)(self + 0xAE0) > *(float*)(self + 0x520)) {
        if (*(int*)(self + 0xA3C) != 55) {
            PlayAnyModeAnimationFrom__6CActorFi(self, 55);
            *(int*)(self + 0xA3C) = 55;
        }
    } else {
        if (*(int*)(self + 0xA3C) != 54) {
            PlayAnyModeAnimationFrom__6CActorFi(self, 54);
            *(int*)(self + 0xA3C) = 54;
        }
    }

    char* sp = self + 0xAE4;
    if (*(float*)(self + 0xAE0) > *(float*)(self + 0x510) || *(void**)(sp + 8) == 0) {
        SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, *(int*)(self + 0xAF4), -10, 0, 0, 1, 0);
        if (HasSafePtr(sp)) {
            char* target = (char*)__rf__17safe_ptrCFv(sp);
            typedef void (*VFn5)(void*, void*, int, int, int);
            char* vt = *(char**)(target + 0x260);
            ((VFn5)*(void**)(vt + 0x1B4))(target + *(short*)(vt + 0x1B0), self, 8, 0, 0);
            link__t8safe_ptr1Z6CActorP6CActor(sp, 0);
        }
        typedef void (*VFn)(void*, int);
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 98);
    }
}
}
