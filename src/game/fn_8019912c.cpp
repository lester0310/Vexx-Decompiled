
struct Vec3 {
    float x, y, z;
    inline void Zero(float f) {
        z = f;
        y = f;
        x = f;
    }
};

extern "C" {
extern const Vec3 lbl_8031E440;
extern const float lbl_8027CF94;
void AddPhysics__6CActorFv(void*);
int GetClimbHandPosSlotFromMode__12CPlayerClimbF13eMascotAIMode(void*, int);

void MonkeyBarForwardExit__13CPlayerObjectFR6CActor(void* player) {
    char* p = (char*)player;
    char* base = p + 0xF68;
    *(Vec3*)(p + 0x37E0) = lbl_8031E440;
    *(int*)(base + 0x54) = 1;

    if (*(void**)(p + 0x114) == 0)
        AddPhysics__6CActorFv(p);
    float zero = lbl_8027CF94;
    ((Vec3*)(*(char**)(p + 0x114) + 0x1C))->Zero(zero);
    ((Vec3*)(p + 0x11C))->Zero(zero);
    *(int*)(p + 0xA64) = 2;
    int res = GetClimbHandPosSlotFromMode__12CPlayerClimbF13eMascotAIMode(base, 52);
    *(int*)(base + 0x25EC) = res;
*(int*)(base + 0x58) = 1;
*(int*)(p + 0xBDC) = 0;
}
}
