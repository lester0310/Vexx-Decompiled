struct Vec3 {
    int x, y, z;
};

extern "C" {
extern Vec3 lbl_8031E428;
void CommonClimbSetup__13CPlayerObjectFv(void* self);
int GetClimbHandPosSlotFromMode__12CPlayerClimbF13eMascotAIMode(void*, int);
void ClimbRightSetup__13CPlayerObjectFR6CActor(char* self);
}

void ClimbRightSetup__13CPlayerObjectFR6CActor(char* self) {
    *(Vec3*)(self + 0x37E0) = lbl_8031E428;
    CommonClimbSetup__13CPlayerObjectFv(self);
    char* sub = self + 0xF68;
    *(int*)(sub + 0x25EC) = GetClimbHandPosSlotFromMode__12CPlayerClimbF13eMascotAIMode(sub, 0x2D);
}
