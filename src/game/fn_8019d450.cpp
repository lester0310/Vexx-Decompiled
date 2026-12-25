extern const char lbl_80273BF4[];
extern const int IdLookupTbl_1056[];

extern "C" {
extern void* _g_JinxedGame;
int FindHistoryItem__10CHistoriesCFPCcUs(void*, const char*, unsigned short);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(void*, int, int, int, int, int, int);
void Begin__6CActorFv(void*);
void SetState__13CStateMachineFPQ213CStateMachine6CState(void*, void*);
int JoystickIsActive__6CActorCFv(void*);
void* Joystick__6CActorFv(void*);
void* GetMiniGameAI__13CPlayerObjectCFv(void*);

void Begin__Q28MiniGame16CMiniGameRefereeFv(void* thisPtr) {
    char* self = (char*)thisPtr;
    void* game = _g_JinxedGame;
    int item = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)((char*)game + 0xB0), lbl_80273BF4, 0x80);
    SetHistoryItem__5CGameFUiiiiiP6CLevel(game, item, 1, 0, 0, 1, 0);

    Begin__6CActorFv(self);
    SetState__13CStateMachineFPQ213CStateMachine6CState(self, **(void***)(self + 0x278));

    int r27 = 0;
    while (r27 < *(int*)(self + 0x2A4)) {
        int* slots = (int*)(self + 0x2F4);
        const int* base = IdLookupTbl_1056;
        void* actor = *(void**)(self + 0x314 + r27 * 4);
        int r31 = 0;
        if (*(void**)((char*)actor + 0x228) != 0) {
            if (JoystickIsActive__6CActorCFv(actor) != 0) {
                r31 = 1;
            }
        }
        if (r31 != 0) {
            void* r3 = Joystick__6CActorFv(actor);
            int idx = *(int*)((char*)r3 + 4);
            int slot = *(int*)((char*)actor + 0x5BC) * 4;
            *(int*)((char*)slots + slot) = base[idx];
        }

        int flag = 1;
        if (*(int*)((char*)actor + 0x288) == 0) {
            flag = 0;
        }
        if (flag != 0) {
            void* cam = GetMiniGameAI__13CPlayerObjectCFv(actor);
            char* vtable = *(char**)((char*)cam + 0x260);
            short offset = *(short*)(vtable + 0x318);
            typedef void (*Func)(void*);
            Func func = *(Func*)(vtable + 0x31C);
            func((char*)cam + offset);
        }
        r27++;
    }

    int limit = *(int*)(self + 0x2AC) + 1;
    r27 = 0;
    if (limit > 0) {
        int* p = (int*)(self + 0x2F4);
        int off = 0;
        do {
            if (*p == -1) {
                *p = *(const int*)((const char*)IdLookupTbl_1056 + off);
            }
            r27++;
            p++;
            off += 4;
        } while (r27 < *(int*)(self + 0x2AC) + 1);
    }
}
}
