// Vexx (GJXP51) - Span Area 1: fn_80198c60
// Address: 0x80198C60 - 0x80198CCC (size 0x6C)
// Symbol: LedgeHangSetup__13CPlayerObjectFR6CActor (LedgeHangSetup__13CPlayerObjectFR6CActor)



struct Vec3 {
    float x, y, z;
};

extern Vec3 lbl_8031E41C;

extern "C" {
void fn_800D1EE8(void* self, unsigned int flags);
void PlayAnyModeAnimationFrom__6CActorFi(void* self, int arg);

void LedgeHangSetup__13CPlayerObjectFR6CActor(void* self) {
    *(Vec3*)((char*)self + 0x37E0) = lbl_8031E41C;
    fn_800D1EE8(self, *(unsigned int*)((char*)self + 0x40) & ~0x1CU);
    *(int*)((char*)self + 0xFBC) = 1;
    PlayAnyModeAnimationFrom__6CActorFi(self, 0x32);
}
}
