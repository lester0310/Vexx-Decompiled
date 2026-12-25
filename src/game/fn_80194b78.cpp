struct Vec3 {
    float x, y, z;
    inline Vec3() {}
    inline Vec3(float ix, float iy, float iz) : x(ix), y(iy), z(iz) {}
};

extern "C" {
extern const float lbl_8027CD74;
extern const float lbl_8027CD78;
extern const float lbl_8027CD7C;

void TurnPlayerByRadians__13CPlayerObjectFf(void*, float);
void AddPhysics__6CActorFv(void*);
Vec3 WorldDirection__6CActorCFRC7vector3(const void*, const Vec3&);

void PoleClimbLeapSetup__13CPlayerObjectFR6CActor(char* p) {
    TurnPlayerByRadians__13CPlayerObjectFf(p, lbl_8027CD74);
    Vec3 local(lbl_8027CD78, *(float*)(p + 0x414), -*(float*)(p + 0x418));
    if (*(void**)(p + 0x114) == 0)
        AddPhysics__6CActorFv(p);
    Vec3* target = (Vec3*)(*(char**)(p + 0x114) + 0x1C);
    *target = WorldDirection__6CActorCFRC7vector3(p, local);
    *(int*)(p + 0xA6C) = 15;
    *(float*)(p + 0xA94) = lbl_8027CD7C;
}
}
