// Vexx (GJXP51) - Span Area 1: fn_80194f38
// Address: 0x80194F38 - 0x8019501C (size 0xE4)
// Symbol: CrouchedSkidAdvance__13CPlayerObjectFR6CActorf (CrouchedSkidAdvance__13CPlayerObjectFR6CActorf)

extern "C" {
extern const float m_ZeroVector__6CActor[3];
extern const float lbl_8027CD8C;
extern const float lbl_8027CD90;

void CrouchedIdleAdvance__13CPlayerObjectFR6CActorf(void* self);
int CanStandFromCrouch__13CPlayerObjectFv(void* self);
void AddPhysics__6CActorFv(void* self);
int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void* self, int index);
void PlayAnyModeAnimationFrom__6CActorFi(void* self, int value);

void CrouchedSkidAdvance__13CPlayerObjectFR6CActorf(void* self) {
    char* p = static_cast<char*>(self);
    CrouchedIdleAdvance__13CPlayerObjectFR6CActorf(self);
    if (CanStandFromCrouch__13CPlayerObjectFv(self) == 0) {
        if (*reinterpret_cast<void**>(p + 0x114) == 0) {
            AddPhysics__6CActorFv(self);
        }
        char* physics = *reinterpret_cast<char**>(p + 0x114);
        float c = lbl_8027CD8C;
        float* a = reinterpret_cast<float*>(physics + 0x1C);
        a[2] = c;
        a[1] = c;
        a[0] = c;
    }

    void* physics = *reinterpret_cast<void**>(p + 0x114);
    const float* velocity = physics != 0
        ? reinterpret_cast<const float*>(static_cast<char*>(physics) + 0x1C)
        : m_ZeroVector__6CActor;
    float lengthSquared = velocity[0] * velocity[0]
        + velocity[1] * velocity[1]
        + velocity[2] * velocity[2];
    if (lengthSquared < lbl_8027CD90) {
        if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(p + 0x530, 7) != 0) {
            if (*reinterpret_cast<int*>(p + 0xA3C) != 0x18) {
                PlayAnyModeAnimationFrom__6CActorFi(self, 0x18);
                *reinterpret_cast<int*>(p + 0xA3C) = 0x18;
            }
        }
    }
}
}
