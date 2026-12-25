// Vexx (GJXP51) - Span Area 1: HandleMessage__13CPlayerObjectFP6CActoriPCvPCv
// Address: 0x80197484 - 0x80197548 (size 0xC4)
// Symbol: HandleMessage__13CPlayerObjectFP6CActoriPCvPCv (HandleMessage__13CPlayerObjectFP6CActoriPCvPCv)

#include "game/player.hpp"

extern "C" {
void __ct__17safe_ptr_6CActor_FP6CActor(void*, void*);
void remove__Q25x_std66list_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___FRC17safe_ptr_6CActor_(void*, void*);
void destroy_safe_actor_pointer(void*, int) __asm__("_._t8safe_ptr1Z6CActor");
// `short` (rather than `void`) is required to reproduce the retail scheduling;
// the value is ignored.
short link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
extern void* _g_JinxedGame;
void SetHistoryItem__5CGameFUiiiiiP6CLevel(void*, int, int, int, int, int, int);
}

int CPlayerObject::HandleMessage(CActor* arg2, int arg3, const void* first, const void* second) {
    switch (arg3) {
    case 5:
        ContactWithInhibitor(arg2);
        break;
    case 7: {
        char tmp[16];
        __ct__17safe_ptr_6CActor_FP6CActor(tmp, arg2);
        remove__Q25x_std66list_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___FRC17safe_ptr_6CActor_(m_inhibitors, tmp);
        destroy_safe_actor_pointer(tmp, 2);
        break;
    }
    case 9: {
        ActorRef* p = &unknown2788;
        link__t8safe_ptr1Z6CActorP6CActor(p, 0);
        void* game = _g_JinxedGame;
        int x = unknown2804;
        unknown2800 = 1;
        SetHistoryItem__5CGameFUiiiiiP6CLevel(game, x, -10, 0, 0, 1, 0);
        break;
    }
    default:
        CActor::HandleMessage(arg2, arg3, first, second);
        break;
    }
    return 0;
}
