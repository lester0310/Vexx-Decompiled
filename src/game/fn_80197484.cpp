// Vexx (GJXP51) - Span Area 1: HandleMessage__13CPlayerObjectFP6CActoriPCvPCv
// Address: 0x80197484 - 0x80197548 (size 0xC4)
// Symbol: HandleMessage__13CPlayerObjectFP6CActoriPCvPCv (HandleMessage__13CPlayerObjectFP6CActoriPCvPCv)

extern "C" {
void ContactWithInhibitor__13CPlayerObjectFP6CActor(void*);
void __ct__17safe_ptr_6CActor_FP6CActor(void*, void*);
void remove__Q25x_std66list_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___FRC17safe_ptr_6CActor_(void*, void*);
void __dt_t8safe_ptr1Z6CActor(void*, int);
// `short` (rather than `void`) is required to reproduce the retail scheduling;
// the value is ignored. Resolved by the existing
// `PROVIDE (__dt_t8safe_ptr1Z6CActor = 0x802257C0)` alias for the destructor call.
short link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
extern void* _g_JinxedGame;
void SetHistoryItem__5CGameFUiiiiiP6CLevel(void*, int, int, int, int, int, int);
void HandleMessage__6CActorFP6CActoriPCvPCv(void*);
}

extern "C" int HandleMessage__13CPlayerObjectFP6CActoriPCvPCv(char* self, void* arg2, int arg3) {
    switch (arg3) {
    case 5:
        ContactWithInhibitor__13CPlayerObjectFP6CActor(self);
        break;
    case 7: {
        char tmp[16];
        __ct__17safe_ptr_6CActor_FP6CActor(tmp, arg2);
        remove__Q25x_std66list_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___FRC17safe_ptr_6CActor_(self + 0xAC4, tmp);
        __dt_t8safe_ptr1Z6CActor(tmp, 2);
        break;
    }
    case 9: {
        char* p = self + 0xAE4;
        link__t8safe_ptr1Z6CActorP6CActor(p, 0);
        void* game = _g_JinxedGame;
        int x = *(int*)(self + 0xAF4);
        *(int*)(self + 0xAF0) = 1;
        SetHistoryItem__5CGameFUiiiiiP6CLevel(game, x, -10, 0, 0, 1, 0);
        break;
    }
    default:
        HandleMessage__6CActorFP6CActoriPCvPCv(self);
        break;
    }
    return 0;
}
