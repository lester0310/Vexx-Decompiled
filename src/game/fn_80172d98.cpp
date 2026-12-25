// MATCHING

extern "C" {
extern void* _g_JinxedGame;
extern const float lbl_8027A3E0;
extern const float lbl_8027A3E4;

void UpdateInhibitorBreakValue__13CPlayerObjectFfi(void*, int);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(void*, int, int, int, int, int, int);
void* __rf__17safe_ptrCFv(void*);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);

void SumoGrabAdvance__13CPlayerObjectFR6CActorf(char* self) {
    if (*(int*)(self + 0xAF0) == 0) {
        return;
    }

    UpdateInhibitorBreakValue__13CPlayerObjectFfi(self, 0);

    float f13 = *(float*)(self + 0xAE0);
    float f12 = *(float*)(self + 0x510);
    float f0 = lbl_8027A3E0 - (f13 / f12);
    int val = (int)(f0 * lbl_8027A3E4);

    void* safe_ptr = self + 0xAE4;
    int item = *(int*)(self + 0xAF4);
    SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, item, val, 0, 0, 1, 0);

    if (*(float*)(self + 0xAE0) > *(float*)(self + 0x510) || *(void**)((char*)safe_ptr + 8) == 0) {
        SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, *(int*)(self + 0xAF4), -10, 0, 0, 1, 0);

        bool hasPtr = *(void**)((char*)safe_ptr + 8) != 0;
        if (hasPtr) {
            void* actor = __rf__17safe_ptrCFv(safe_ptr);
            char* vtable = *(char**)((char*)actor + 0x260);
            short offset = *(short*)(vtable + 0x1B0);
            typedef void (*VFunc)(void*, void*, int, int, int);
            VFunc vfunc = *(VFunc*)(vtable + 0x1B4);
            vfunc((char*)actor + offset, self, 8, 0, 0);
            link__t8safe_ptr1Z6CActorP6CActor(safe_ptr, 0);
        }

        char* vtable = *(char**)(self + 0x260);
        short offset = *(short*)(vtable + 0x260);
        typedef void (*VFunc)(void*, int);
        VFunc vfunc = *(VFunc*)(vtable + 0x264);
        vfunc(self + offset, 0x55);
    }
}
}
