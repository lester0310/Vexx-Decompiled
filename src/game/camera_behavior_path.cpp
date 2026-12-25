// Vexx (GJXP51) - CCameraPathBehavior: a camera on a path
// Range: 0x8011852C - 0x80118D9C (2160 bytes, 13 functions). Built with -mps-float.
//
// Owns .rodata 0x8026DA1C-0x8026DA48, so the constants of those functions must stay literals.
#include "game/path_followers.hpp"

struct FollowSpeed {
    int word0;
    float m_nearest;  // 4
    float m_near;     // 8
    float m_far;      // 12
};

extern "C" {
extern const TypeInfo lbl_802A6450;
extern const void* const __vt__19CCameraPathBehavior[]; // virtual functions
extern const char MemberProperties__19CCameraPathBehavior[];        // properties
extern const float lbl_8026DA70;         // 0.0
extern FollowSpeed lbl_8030A0DC;
extern char lbl_80309C0C[];              // CDebugI
void PrintToScreen(void* debug, const char* format, float x, float y, ...) __asm__("fn_print_to_screen");
int HandleMessage__15CCameraBehaviorFP6CActoriPCvPCv(void* self, int, int property, const void* value);
void TurnOff__15CCameraBehaviorFv(void* self);
}

enum { BEHAVIOR_PATH, BEHAVIOR_MOVE, BEHAVIOR_FOLLOW_ACTOR };

class CCameraPathBehavior : public CCameraBehavior {
public:
    int m_behavior;             // 720
    CBasePath* m_path;          // 724
    float m_time;               // 728
};

extern "C" {
void Setup__19CCameraPathBehaviorFv(CCameraPathBehavior* self) {
    self->Setup();
    if (self->CheckedPathFollower()) {
        self->m_path = self->CheckedPathFollower()->m_path;
        if (self->m_behavior == BEHAVIOR_PATH) {
            self->m_path->Unitize();
            self->Slot26(0);
        }
    }
    if (self->CheckedPathFollower())
        self->CheckedPathFollower()->Stop();
}

// Moves towards the focus of the camera: away from it when near, faster when far.
void CCameraPathBehavior_UpdateFOLLOW_ACTOR(CCameraPathBehavior* self, float) {
    vector3 velocity = self->Camera()->LookAtPosition();
    velocity -= self->Position();
    velocity.y = 0.0f;
    float speed = 0.0f;
    float distance = velocity.Length();
    const float backwards = -7.5f;
    const float fastest = 10.0f;
    if (distance < lbl_8030A0DC.m_nearest)
        speed = backwards;
    else if (distance < lbl_8030A0DC.m_near)
        ; // near enough: stay
    else if (distance < lbl_8030A0DC.m_far)
        speed = (distance - lbl_8030A0DC.m_near) / (lbl_8030A0DC.m_far - lbl_8030A0DC.m_near) * fastest;
    else
        speed = fastest;
    velocity.SetLength(speed);
    PrintToScreen(lbl_80309C0C, "Vel:%6.3f", 10.0f, 300.0f, speed);
    if (!self->m_physics)
        self->AddPhysics();
    self->m_physics->m_velocity = velocity;
}

void Update__19CCameraPathBehaviorFf(CCameraPathBehavior* self, float dt) {
    self->Update(dt);
    if (self->Weight() > 0.0f) {
        if (self->m_path) {
            switch (self->m_behavior) {
            case BEHAVIOR_PATH: {
                vector3 position;
                self->m_path->GetNextPosition(self->m_time, &position, 0, 0);
                self->SetPosition(position);
                break;
            }
            case BEHAVIOR_MOVE:
                if (self->PathFollower()->m_isAtEnd)
                    self->Slot67();
                break;
            case BEHAVIOR_FOLLOW_ACTOR:
                CCameraPathBehavior_UpdateFOLLOW_ACTOR(self, dt);
                break;
            }
        }
        float rest = 1.0f - self->Weight();
        if (self->Camera()) {
            if (self->m_affectsTarget) {
                self->Camera()->AddLookAt(self->Position(), self->Weight(), self->m_hasCinematicPriority ? 3 : 2, 1, "Path");
                self->Camera()->BlendLookAt(1, rest);
                if (self->m_hasCinematicPriority)
                    self->Camera()->BlendLookAt(2, rest);
                if (self->HasSuggestedPosition()) {
                    self->SuggestPosition(self->SuggestedPosition(), self->m_hasCinematicPriority ? 3 : 2, 1, "Path");
                    self->Camera()->BlendPosition(1, rest);
                    if (self->m_hasCinematicPriority)
                        self->Camera()->BlendPosition(2, rest);
                }
            } else {
                self->SuggestPosition(self->Position(), self->m_hasCinematicPriority ? 4 : 3, 1, "Path");
                if (self->m_hasCinematicPriority)
                    self->Camera()->BlendPosition(3, rest);
                self->Camera()->BlendPosition(2, rest);
                self->Camera()->BlendPosition(1, rest);
            }
            if (!self->m_collidesWhileActive && !self->Slot100())
                self->Camera()->m_flags |= 4;
        }
    }
}

const TypeInfo* fn_80118AE8() { return &lbl_802A6450; }

void fn_80118AF4(CCameraPathBehavior* self, int flags) {
    SetVirtualFunctions(self, __vt__15CCameraBehavior);
    __dt__6CActorFv(self, flags);
}

void* __ct__19CCameraPathBehaviorFPCcPCcPCc(CCameraPathBehavior* self, const char* a, const char* b, const char* c);

void* Make__19CCameraPathBehaviorFPCcPCcPCc(const char* a, const char* b, const char* c) {
    return __ct__19CCameraPathBehaviorFPCcPCcPCc(static_cast<CCameraPathBehavior*>(__nw__FUi(736)), a, b, c);
}

int fn_80118B6C() { return 1; }

void Initialize__19CCameraPathBehaviorFv(CCameraPathBehavior* self);

void* __ct__19CCameraPathBehaviorFPCcPCcPCc(CCameraPathBehavior* self, const char* a, const char* b, const char* c) {
    __ct__15CCameraBehaviorFPCcPCcPCc(self, a, b, c);
    SetVirtualFunctions(self, __vt__19CCameraPathBehavior);
    Initialize__19CCameraPathBehaviorFv(self);
    return self;
}

void Initialize__19CCameraPathBehaviorFv(CCameraPathBehavior* self) {
    self->m_time = lbl_8026DA70;
    self->m_path = 0;
    self->m_behavior = 0;
    self->m_preventsUserControl = 1;
}

int HandleMessage__19CCameraPathBehaviorFP6CActoriPCvPCv(CCameraPathBehavior* self, int kind, int property, const float* value) {
    if (property == 1)
        self->m_time = *value;
    else
        HandleMessage__15CCameraBehaviorFP6CActoriPCvPCv(self, kind, property, value);
    return 0;
}

int ParseProperty__19CCameraPathBehaviorFR15CTextFileParser(CCameraPathBehavior* self, CTextFileParser* parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__19CCameraPathBehavior))
        found = 1;
    else if (ParseProperty__15CCameraBehaviorFR15CTextFileParser(self, parser))
        found = 1;
    return found;
}

void TurnOn__19CCameraPathBehaviorFv(CCameraPathBehavior* self) {
    self->Activate();
    if (self->m_behavior == BEHAVIOR_MOVE)
        self->NestedPathFollower()->Resume();
    if (self->m_path && self->m_behavior == BEHAVIOR_MOVE)
        self->NestedPathFollower()->Reset();
}

void TurnOff__19CCameraPathBehaviorFv(CCameraPathBehavior* self) {
    if (self->CheckedPathFollower())
        self->NestedCheckedPathFollower()->Stop();
    TurnOff__15CCameraBehaviorFv(self);
}
}
