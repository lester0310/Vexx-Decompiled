// Vexx (GJXP51) - Span Area 1: fn_80198eb4
// Address: 0x80198EB4 - 0x80198EDC (size 0x28)
// Symbol: fn_80198EB4 (fn_80198EB4)

struct Vec3 {
    int x, y, z;
};

extern "C" {
extern Vec3 lbl_8031E410;
void fn_80198EB4(void *object) {
    *(Vec3 *)((char *)object + 0x37E0) = lbl_8031E410;
}
}
