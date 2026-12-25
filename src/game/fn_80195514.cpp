struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_802A7A3C;
extern const float lbl_8027CDA0;

void SetStepping__13CPlayerObjectFiff(void*, int, float, float);
void AddPhysics__6CActorFv(void*);
Vec3 BackwardInWorld__6CActorCFv(const void*);
void SetVelocityOverride__13CPlayerObjectFRC7vector3fi(void*, const Vec3&, int, float);

void WallKnockbackSetup__13CPlayerObjectFR6CActor(char* p) {
    float a = lbl_802A7A3C;
    SetStepping__13CPlayerObjectFiff(p, 1, a, a);
    if (*(void**)(p + 0x114) == 0)
        AddPhysics__6CActorFv(p);
    float* phys = (float*)(*(char**)(p + 0x114) + 0x1C);
    float z = lbl_8027CDA0;
    phys[2] = z;
    phys[1] = z;
    phys[0] = z;
    Vec3 scaled;
    Vec3 back = BackwardInWorld__6CActorCFv(p);
    float factor = *(float*)(p + 0x448);
    scaled.x = back.x * factor;
    scaled.y = back.y * factor;
    scaled.z = back.z * factor;
    SetVelocityOverride__13CPlayerObjectFRC7vector3fi(p, scaled, 1, *(float*)(p + 0x44C));
}
}
