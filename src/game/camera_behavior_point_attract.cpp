// Vexx (GJXP51) - CCameraPointAttractBehavior: a point that attracts the camera or its view
// Range: 0x80118D9C - 0x80119140 (932 bytes, 9 functions). Built with -mps-float.
//
// Owns .rodata 0x8026DAF0-0x8026DB00, so the name and the constants of Update() must stay literals.
#include "game/camera_behaviors.hpp"

class CCameraPointAttractBehavior : public CCameraBehavior {
};

extern "C" {
extern const TypeInfo lbl_802A6458;
extern const void* const __vt__27CCameraPointAttractBehavior[]; // virtual functions

void Update__27CCameraPointAttractBehaviorFf(CCameraPointAttractBehavior* self, float dt) {
    self->Update(dt);
    if (self->Camera() && self->Weight() > 0.0f) {
        float rest = 1.0f - self->Weight();
        if (self->m_affectsTarget) {
            self->Camera()->AddLookAt(self->Position(), self->Weight(), self->m_hasCinematicPriority ? 3 : 2, 1, "Point");
            self->Camera()->BlendLookAt(1, rest);
            if (self->m_hasCinematicPriority)
                self->Camera()->BlendLookAt(2, rest);
            if (self->HasSuggestedPosition()) {
                self->SuggestPosition(self->SuggestedPosition(), self->m_hasCinematicPriority ? 3 : 2, 1, "Point");
                self->Camera()->BlendPosition(1, rest);
                if (self->m_hasCinematicPriority)
                    self->Camera()->BlendPosition(2, rest);
            }
        } else {
            self->SuggestPosition(self->CopyOfPosition(), self->m_hasCinematicPriority ? 4 : 3, 1, "Point");
            if (self->m_hasCinematicPriority)
                self->Camera()->BlendPosition(3, rest);
            self->Camera()->BlendPosition(2, rest);
            self->Camera()->BlendPosition(1, rest);
        }
        if (!self->m_collidesWhileActive && !self->Slot100())
            self->Camera()->m_flags |= 4;
    }
}

const TypeInfo* fn_80119024() { return &lbl_802A6458; }

void fn_80119030(CCameraPointAttractBehavior* self, int flags) {
    SetVirtualFunctions(self, __vt__15CCameraBehavior);
    __dt__6CActorFv(self, flags);
}

void* CCameraPointAttractBehavior_ct(CCameraPointAttractBehavior* self, const char* a, const char* b, const char* c);

void* Make__27CCameraPointAttractBehaviorFPCcPCcPCc(const char* a, const char* b, const char* c) {
    return CCameraPointAttractBehavior_ct(static_cast<CCameraPointAttractBehavior*>(__nw__FUi(720)), a, b, c);
}

int fn_801190A8() { return 1; }

void CCameraPointAttractBehavior_Initialize(CCameraPointAttractBehavior* self);

void* CCameraPointAttractBehavior_ct(CCameraPointAttractBehavior* self, const char* a, const char* b, const char* c) {
    __ct__15CCameraBehaviorFPCcPCcPCc(self, a, b, c);
    SetVirtualFunctions(self, __vt__27CCameraPointAttractBehavior);
    CCameraPointAttractBehavior_Initialize(self);
    return self;
}

void CCameraPointAttractBehavior_Initialize(CCameraPointAttractBehavior* self) { self->m_preventsUserControl = 1; }

void Setup__27CCameraPointAttractBehaviorFv(CCameraPointAttractBehavior* self) { self->Setup(); }

void TurnOn__27CCameraPointAttractBehaviorFv(CCameraPointAttractBehavior* self) { self->Activate(); }
}
