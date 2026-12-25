// Vexx (GJXP51) - Span Area 1: fn_80198bd8
// Address: 0x80198BD8 - 0x80198C60 (size 0x88)
// Symbol: LedgeShimmyRightSetup__13CPlayerObjectFR6CActor (LedgeShimmyRightSetup__13CPlayerObjectFR6CActor)

struct Vec3 {
    int x, y, z;
};

extern "C" {
extern Vec3 lbl_8031E41C;
int GetClimbHandPosSlotFromMode__12CPlayerClimbF13eMascotAIMode(void*, int);
void x_memset__FPvii(void*, int, int);
void fn_800D1EE8(void*, unsigned int);

void LedgeShimmyRightSetup__13CPlayerObjectFR6CActor(char* self) {
    *(Vec3*)(self + 0x37E0) = lbl_8031E41C;
    char* sub = self + 0xF68;
    *(int*)(sub + 0x25EC) = GetClimbHandPosSlotFromMode__12CPlayerClimbF13eMascotAIMode(sub, 0x2D);
    x_memset__FPvii(self + 0x9A8, 0, 0xC);
    unsigned int flags = *(unsigned int*)(self + 0x40);
    fn_800D1EE8(self, flags & ~0x1C);
    *(int*)(sub + 0x54) = 1;
}
}
