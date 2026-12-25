struct Vec3 {
    float x, y, z;
    inline void Zero(float f) {
        z = f;
        y = f;
        x = f;
    }
};

extern "C" {
extern const Vec3 lbl_8031E428;
extern const float lbl_8027CF70;
void AddPhysics__6CActorFv(void*);
int GetClimbHandPosSlotFromMode__12CPlayerClimbF13eMascotAIMode(void*, int);
}

extern "C" void ClimbIdleSetup__13CPlayerObjectFR6CActor(void* player)
{
    char* p = (char*)player;
    char* base = p + 0xF68;
    *(Vec3*)(p + 0x37E0) = lbl_8031E428;
    *(int*)(base + 0x54) = 1;

    if (*(void**)(p + 0x114) == 0)
        AddPhysics__6CActorFv(p);
    float zero = lbl_8027CF70;
    ((Vec3*)(*(char**)(p + 0x114) + 0x1C))->Zero(zero);
    ((Vec3*)(p + 0x11C))->Zero(zero);
    *(int*)(p + 0xA64) = 2;
    *(int*)(base + 0x25EC) = GetClimbHandPosSlotFromMode__12CPlayerClimbF13eMascotAIMode(base, 46);
}
