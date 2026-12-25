// Vexx (GJXP51) - CCameraVectorBehavior: a camera at a fixed offset from what it looks at
// Range: 0x8011A498 - 0x8011A958 (1216 bytes, 10 functions). Built with -mps-float.
//
// Owns .rodata 0x8026DCC0-0x8026DCD0, so the name and the constants of Update() must stay literals. After them retail has a
// string that no function here reads, so the later constants are external.
#include "game/camera_behaviors.hpp"

class CCameraVectorBehavior : public CCameraBehavior {
public:
    vector3 CalculateCurrentPosition(float dt) const __asm__("CalculateCurrentPosition__21CCameraVectorBehaviorCFf");

    void SetOffset(vector3 offset) { m_offset = offset; }

    vector3 m_offset; // 720
};

extern "C" {
extern const TypeInfo lbl_802A6468;
extern const void* const __vt__21CCameraVectorBehavior[];  // virtual functions
extern const char MemberProperties__21CCameraVectorBehavior[];         // properties
extern const float lbl_8026DCF8;          // 0.0
extern const float lbl_8026DCFC;          // -5.0
extern const float lbl_8026DD08;          // 0.0
extern const float lbl_8026DD0C;          // -1.0

static inline vector3 Backward() { return vector3(lbl_8026DD08, lbl_8026DD08, lbl_8026DD0C); }

// The position of the focus actor, or else the point that the camera looks at, plus the offset.
vector3 CalculateCurrentPosition(const CCameraVectorBehavior* self, float) {
    vector3 position = self->m_position;
    if (self->Camera()) {
        CBlendedCamera* camera = self->ThirdPersonCamera();
        if (camera) {
            if (camera->m_focusActor)
                position = static_cast<CActor*>(camera->m_focusActor)->Position();
            else
                position = camera->LookAtPosition();
        } else {
            position = self->Camera()->LookAtPosition();
        }
        position += self->m_offset;
    }
    return position;
}

void CCameraVectorBehavior_Update(CCameraVectorBehavior* self, float dt) {
    self->Update(dt);
    if (self->Weight() > 0.0f) {
        float rest = 1.0f - self->Weight();
        self->SetPosition(self->CalculateCurrentPosition(dt));
        if (self->Camera()) {
            self->Camera()->AddPosition(self->Position(), self->Weight(), 2, 1, "Vector");
            self->Camera()->BlendPosition(1, rest);
            if (!self->m_collidesWhileActive && !self->Slot100())
                self->Camera()->m_flags |= 4;
        }
    }
}

const TypeInfo* fn_8011A768() { return &lbl_802A6468; }

void fn_8011A774(CCameraVectorBehavior* self, int flags) {
    SetVirtualFunctions(self, __vt__15CCameraBehavior);
    __dt__6CActorFv(self, flags);
}

void* __ct__21CCameraVectorBehaviorFPCcPCcPCc(CCameraVectorBehavior* self, const char* a, const char* b, const char* c);

void* Make__21CCameraVectorBehaviorFPCcPCcPCc(const char* a, const char* b, const char* c) {
    return __ct__21CCameraVectorBehaviorFPCcPCcPCc(static_cast<CCameraVectorBehavior*>(__nw__FUi(736)), a, b, c);
}

int fn_8011A7EC() { return 1; }

void Initialize__21CCameraVectorBehaviorFv(CCameraVectorBehavior* self);

void* __ct__21CCameraVectorBehaviorFPCcPCcPCc(CCameraVectorBehavior* self, const char* a, const char* b, const char* c) {
    __ct__15CCameraBehaviorFPCcPCcPCc(self, a, b, c);
    SetVirtualFunctions(self, __vt__21CCameraVectorBehavior);
    Initialize__21CCameraVectorBehaviorFv(self);
    return self;
}

void Initialize__21CCameraVectorBehaviorFv(CCameraVectorBehavior* self) {
    self->m_offset.Set(lbl_8026DCF8, lbl_8026DCF8, lbl_8026DCFC);
    self->m_preventsUserControl = 1;
}

void Setup__21CCameraVectorBehaviorFv(CCameraVectorBehavior* self) {
    self->Setup();
    vector3 backward = Backward();
    self->SetOffset(self->WorldDirection(backward));
    if (!self->m_affectsTarget)
        self->m_flags |= 1;
}

int ParseProperty__21CCameraVectorBehaviorFR15CTextFileParser(CCameraVectorBehavior* self, CTextFileParser* parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__21CCameraVectorBehavior))
        found = 1;
    else if (ParseProperty__15CCameraBehaviorFR15CTextFileParser(self, parser))
        found = 1;
    return found;
}
}
