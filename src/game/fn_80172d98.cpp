// MATCHING

#include "game/player.hpp"

extern "C" {
extern void* _g_JinxedGame;
extern const float lbl_8027A3E0;
extern const float lbl_8027A3E4;

void SetHistoryItem__5CGameFUiiiiiP6CLevel(void*, int, int, int, int, int, int);
void* __rf__17safe_ptrCFv(void*);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);

}

void CPlayerObject::SumoGrabAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->unknown2800 == 0) {
        return;
    }

    self->UpdateInhibitorBreakValue(time, 0);

    float f13 = self->m_inhibitorBreakValue;
    float f12 = self->m_parameters.fBreakValue;
    float f0 = lbl_8027A3E0 - (f13 / f12);
    int val = (int)(f0 * lbl_8027A3E4);

    void* safe_ptr = reinterpret_cast<char*>(self) + 0xAE4;
    int item = self->unknown2804;
    SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, item, val, 0, 0, 1, 0);

    if (self->m_inhibitorBreakValue > self->m_parameters.fBreakValue || *(void**)((char*)safe_ptr + 8) == 0) {
        SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, self->unknown2804, -10, 0, 0, 1, 0);

        bool hasPtr = *(void**)((char*)safe_ptr + 8) != 0;
        if (hasPtr) {
            void* actor = __rf__17safe_ptrCFv(reinterpret_cast<char*>(self) + 0xAE4);
            char* vtable = *(char**)((char*)actor + 0x260);
            short offset = *(short*)(vtable + 0x1B0);
            typedef void (*VFunc)(void*, void*, int, int, int);
            VFunc vfunc = *(VFunc*)(vtable + 0x1B4);
            vfunc((char*)actor + offset, self, 8, 0, 0);
            link__t8safe_ptr1Z6CActorP6CActor(reinterpret_cast<char*>(self) + 0xAE4, 0);
        }

        typedef void (*VFunc)(void*, int);
        self->SetMode(0x55);
    }
}
