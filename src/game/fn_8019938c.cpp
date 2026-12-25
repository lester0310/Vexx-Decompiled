extern "C" {
extern const float lbl_8027CFA0;
extern const float lbl_8027CFA4;
extern const float lbl_8027CFA8;

int FollowBehavior__13CJinxedCameraCFv(void*);

struct TargetCamera {
    char pad[0x58];
    void* m_behavior; // 0x58
    char pad2[0x114 - 0x5c];
    char* m_actor;    // 0x114
    char pad3[0x3844 - 0x118];
    int field_3844;   // 0x3844
    char pad4[0x384c - 0x3848];
    int field_384c;   // 0x384c
    char pad5[0x3878 - 0x3850];
    float field_3878; // 0x3878
};

void SlopeSlideExit__13CPlayerObjectFR6CActor(TargetCamera* self) {
    char* actor = self->m_actor;
    float f;
    if ((FollowBehavior__13CJinxedCameraCFv(self->m_behavior) & 0x10) != 0) {
        f = lbl_8027CFA0;
    } else {
        f = lbl_8027CFA4;
    }
    *(float*)(actor + 0x10) = f;
    self->field_384c = 0;
    self->field_3844 = 0;
    self->field_3878 = lbl_8027CFA8;
}
}
