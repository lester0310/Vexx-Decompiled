// Vexx (GJXP51) - Span Area 1: fn_80198ee8
// Address: 0x80198EE8
// Symbol: fn_80198EE8

struct Vec3 {
    int x, y, z;
};

extern "C" {
extern Vec3 lbl_8031E410;

void fn_80198EE8(void* object) {
    char* bytes = (char*)object;
    *(int*)(bytes + 0xFBC) = 0;
    *(Vec3*)(bytes + 0x37E0) = lbl_8031E410;
}
}
