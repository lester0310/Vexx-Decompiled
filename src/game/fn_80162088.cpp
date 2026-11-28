// Vexx (GJXP51) - Span Area 1: fn_80162088
// Address: 0x80162088 - 0x80162398 (size 0x310)
// Symbol: fn_80162088 (fn_80162088)

class CActor {};

class CGame {
public:
    void NarrateLink(CActor* actor, const char* fmt, ...);
};

extern CGame* _g_JinxedGame;

extern "C" {
    void fn_801E855C(void* name, void* arg2);
    void* fn_801E84C0(void* name, void* arg2);
    void fn_801E86C4(void* timer, float dur);
    void fn_801E7E7C(void* timer, float dur);
    void fn_801E86CC(void* timer, int active);
    void fn_80043B9C(void* game, void* snd, int pct, int a, int b, int c, int d);

    void CVexxCountdownLinkEvent_StartTimer(void* self, void* arg2, CActor* actor);

    void fn_80162088(void* self, CActor* actor, void* arg2);
}

extern "C" void fn_80162088(void* self, CActor* actor, void* arg2) {
    char* event = (char*)self;
    CGame* game = _g_JinxedGame;

    if (*(int*)arg2 == 2) {
        int flags = *(int*)(event + 48);
        if ((flags & 16) != 0) {
            game->NarrateLink(actor, "Vexx countdown: cancel all");
            fn_801E855C(0, arg2);
        } else if ((flags & 8) != 0) {
            const char* name = *(const char**)(event + 60);
            game->NarrateLink(actor, "Vexx countdown: cancel '%s'", name);
            const void* p = (*(int*)(name - 8) != 0) ? name : 0;
            fn_801E855C((void*)p, arg2);
        }
    }

    int flags = *(int*)(event + 48);
    const char* timerName = *(const char**)(event + 60);
    float timerDur = *(float*)(event + 56);

    if ((flags & 1) != 0) {
        game->NarrateLink(actor, "Vexx countdown: start '%s' %fs", timerName, timerDur);
        fn_801E855C((void*)timerName, arg2);
        CVexxCountdownLinkEvent_StartTimer(self, arg2, actor);
    }

    if ((flags & 2) != 0) {
        game->NarrateLink(actor, "Vexx countdown: restart '%s' %fs", timerName, timerDur);
        void* timer = fn_801E84C0((void*)timerName, arg2);
        if (timer == 0) {
            CVexxCountdownLinkEvent_StartTimer(self, arg2, actor);
        } else {
            float dur = timerDur;
            if (dur == 0.0f) {
                dur = *(float*)((char*)timer + 656);
            }
            fn_801E86C4(timer, dur);
            if (*(float*)((char*)timer + 676) != 0.0f) {
                fn_801E7E7C(timer, dur);
            } else {
                fn_801E7E7C(timer, 0.0f);
            }
        }
    }

    if ((flags & 4) != 0) {
        game->NarrateLink(actor, "Vexx countdown: add '%s' %fs", timerName, timerDur);
        void* timer = fn_801E84C0((void*)timerName, arg2);
        if (timer != 0) {
            float newDur = *(float*)((char*)timer + 660) + timerDur;
            float maxDur = *(float*)((char*)timer + 656);
            if (maxDur != 0.0f && newDur > maxDur) {
                newDur = maxDur;
            }
            fn_801E7E7C(timer, newDur);
        }
    }

    if ((flags & 32) != 0) {
        void* timer = fn_801E84C0((void*)timerName, arg2);
        if (timer != 0) {
            fn_801E86CC(timer, 1);
        }
    }

    if ((flags & 64) != 0) {
        void* timer = fn_801E84C0((void*)timerName, arg2);
        if (timer != 0) {
            fn_801E86CC(timer, 0);
        }
    }

    if ((flags & 128) != 0) {
        void* timer = fn_801E84C0((void*)timerName, arg2);
        if (timer != 0) {
            void* snd = *(void**)(event + 72);
            if (snd == 0) {
                char* p524 = *(char**)((char*)actor + 524);
                if (p524 != 0) {
                    snd = *(void**)(p524 + 24);
                }
            }
            int pct = (int)(*(float*)((char*)timer + 660) * 100.0f);
            if (snd != 0) {
                fn_80043B9C(game, snd, pct, 0, 0, 1, 0);
            }
        }
    }
}
