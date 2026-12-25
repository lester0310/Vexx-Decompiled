// Vexx (GJXP51) - Span Area 1: fn_8019a564
// Address: 0x8019A564 - 0x8019A6A0 (size 0x13C)
// Symbol: Update__Q28MiniGame17CJinxedMiniGameAIFf (Update__Q28MiniGame17CJinxedMiniGameAIFf)

extern "C" {
void Update__6CActorFf(void* self, float dt);
int AttemptToHandleButtonPress__13CPlayerObjectFi(void* a, void* b);
void SetState__13CStateMachineFPQ213CStateMachine6CState(void* self, void* arg);
void fn_80251C3C(void* list);

void Update__Q28MiniGame17CJinxedMiniGameAIFf(void* self, float dt) {
    char* p = static_cast<char*>(self);

    Update__6CActorFf(self, dt);

    if (*(void**)(p + 0x26C) != 0) {
        char* vt = *(char**)(p + 0x260);
        short adj = *(short*)(vt + 0x310);
        typedef int (*Fn0)(void*);
        Fn0 fn0 = *(Fn0*)(vt + 0x314);
        if (fn0(p + adj) != 0) {
            char* obj = *(char**)(p + 0x26C);
            char* vt2 = *(char**)obj;
            short adj2 = *(short*)(vt2 + 0x18);
            typedef void* (*Fn1)(void*, float, void*);
            Fn1 fn1 = *(Fn1*)(vt2 + 0x1C);
            void* r = fn1(obj + adj2, dt, self);
            if (r != 0) {
                SetState__13CStateMachineFPQ213CStateMachine6CState(self, r);
            }
        }
    }

    char* listBase = p + 0x2B0;
    char* begin = *(char**)(listBase + 4);
    char* end = *(char**)(listBase + 8);
    char* list = listBase;
    if (((unsigned int)(end - begin) >> 4) != 0) {
        *(float*)(begin + 8) += dt;
        listBase = 0; // Keep the saved list pointer separate from the initial loads.
    }

    char* end2 = *(char**)(list + 8);
    char* entry = *(char**)(list + 4);
    int active = 1;
    if (((unsigned int)(end2 - entry) >> 4) == 0)
        active = 0;
    do {} while (0); // Keep the flag materialized before the guard.
    if (active) {
        void* actor = *(void**)(p + 0x268);
        if (*(int*)(entry + 0xC) == 0) {
            if (AttemptToHandleButtonPress__13CPlayerObjectFi(actor, *(void**)entry) != 0) {
                *(int*)(*(char**)(list + 4) + 0xC) = 1;
            }
        }
        entry = *(char**)(list + 4);
        float limit = *(float*)(entry + 4);
        float elapsed = *(float*)(entry + 8);
        int expired = elapsed > limit;
        do {} while (0);
        if (expired) {
            fn_80251C3C(list);
        }
    }
}
}
