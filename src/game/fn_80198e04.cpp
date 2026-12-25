// Vexx (GJXP51)
struct Vec3 {
    int x, y, z;
};

extern "C" {
extern Vec3 lbl_8031E410;
extern const float lbl_8027CF80;

void ClimbDownExit__13CPlayerObjectFR6CActor(void* object) {
    char* bytes = (char*)object;
    *(int*)(bytes + 0xFBC) = 0;
    *(Vec3*)(bytes + 0x37E0) = lbl_8031E410;
    *(float*)(bytes + 0x894) = lbl_8027CF80;
}
}
