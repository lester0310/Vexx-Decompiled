struct Vec3 {
    float x, y, z;
    inline void Zero(float f) {
        z = f;
        y = f;
        x = f;
    }
};

extern "C" {
extern const float lbl_8027CD5C;
extern const float lbl_8027CD60;

void AddPhysics__6CActorFv(void*);
void SetPosition__6CActorFRC7vector3(void*, const Vec3*);

void PoleClimbOnSetup__13CPlayerObjectFR6CActor(char* p) {
    char* other = *(char**)(p + 0xA90);
    *(Vec3*)(p + 0x3880) = *(Vec3*)(other + 0x48);

    if (*(void**)(p + 0x114) == 0)
        AddPhysics__6CActorFv(p);
    float zero = lbl_8027CD5C;
    ((Vec3*)(*(char**)(p + 0x114) + 0x1C))->Zero(zero);
    ((Vec3*)(p + 0x11C))->Zero(zero);

    Vec3 pos = *(Vec3*)(p + 0x48);
    pos.y -= lbl_8027CD60;
    SetPosition__6CActorFRC7vector3(p, &pos);
}
}
