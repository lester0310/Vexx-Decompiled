struct Vec3 {
    float x, y, z;
    inline Vec3(float ix, float iy, float iz) : x(ix), y(iy), z(iz) {}
};

extern "C" {
extern const float lbl_8027CF7C;
extern const float lbl_802A7AA8;
extern const Vec3 lbl_8031E434;
void AddPhysics__6CActorFv(void*);
}

static inline void SetVelocity(char* p, const Vec3& v)
{
    if (*(void**)(p + 0x114) == 0)
        AddPhysics__6CActorFv(p);
    *(Vec3*)(*(char**)(p + 0x114) + 0x1C) = v;
}

extern "C" void ClimbDownSetup__13CPlayerObjectFR6CActor(void* player)
{
    char* p = (char*)player;
    SetVelocity(p, Vec3(lbl_8027CF7C, lbl_802A7AA8, lbl_8027CF7C));
    *(int*)(p + 0x37F8) = 0;
    char* base = p + 0xF68;
    *(int*)(base + 0x54) = 0;
    *(Vec3*)(p + 0x37E0) = lbl_8031E434;
}
