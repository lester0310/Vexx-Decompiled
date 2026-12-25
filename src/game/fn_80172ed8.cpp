#include "game/player.hpp"

extern "C" {
extern void* _g_JinxedGame;
extern const float lbl_8027A3E8; // 1.0f
extern const float lbl_8027A3EC; // 100.0f

void SetHistoryItem__5CGameFUiiiiiP6CLevel(void* game, int id, int val, int a, int b, int c, int d);
void* __rf__17safe_ptrCFv(void* sp);
void link__t8safe_ptr1Z6CActorP6CActor(void* sp, void* actor);

static inline int HasSafePtr(const char* sp) {
    int v = 1;
    if (*(const void* const*)(sp + 8) == 0)
        v = 0;
    return v;
}

}

void CPlayerObject::DangleAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->unknown2800 == 0)
        return;

    self->UpdateInhibitorBreakValue(time, 0);
    int pct = (int)((lbl_8027A3E8 - (self->m_inhibitorBreakValue / self->m_parameters.fBreakValue)) * lbl_8027A3EC);
    SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, self->unknown2804, pct, 0, 0, 1, 0);

    if (self->m_inhibitorBreakValue > self->m_parameters.fBreakValueToBeginShakeMode) {
        if (self->m_animationMode != 55) {
            self->PlayAnyModeAnimationFrom(55);
            self->m_animationMode = 55;
        }
    } else {
        if (self->m_animationMode != 54) {
            self->PlayAnyModeAnimationFrom(54);
            self->m_animationMode = 54;
        }
    }

    char* sp = reinterpret_cast<char*>(self) + 0xAE4;
    if (self->m_inhibitorBreakValue > self->m_parameters.fBreakValue || *(void**)(sp + 8) == 0) {
        SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, self->unknown2804, -10, 0, 0, 1, 0);
        if (HasSafePtr(reinterpret_cast<char*>(self) + 0xAE4)) {
            char* target = (char*)__rf__17safe_ptrCFv(reinterpret_cast<char*>(self) + 0xAE4);
            typedef void (*VFn5)(void*, void*, int, int, int);
            char* vt = *(char**)(target + 0x260);
            ((VFn5)*(void**)(vt + 0x1B4))(target + *(short*)(vt + 0x1B0), self, 8, 0, 0);
            link__t8safe_ptr1Z6CActorP6CActor(reinterpret_cast<char*>(self) + 0xAE4, 0);
        }
        self->SetMode(98);
    }
}
