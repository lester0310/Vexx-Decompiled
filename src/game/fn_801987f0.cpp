// Vexx (GJXP51)
struct Vec3 {
    int x, y, z;
};

extern "C" {
extern Vec3 lbl_8031E410;
void ClimbExit__13CPlayerObjectFR6CActor(void* self);

void ClimbIdleExit__13CPlayerObjectFR6CActor(char* self) {
    *(Vec3*)(self + 0x37E0) = lbl_8031E410;
    ClimbExit__13CPlayerObjectFR6CActor(self);
}
}
