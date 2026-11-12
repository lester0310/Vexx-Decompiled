// NONMATCHING: 136/140 instructions (+16 bytes)
// BLOCKER: register-matrix
// NOTES: fn_80198a50 | FAIL size 136/140 bytes (34/35 insns) | class 4 / 3 — constant address held in `r29` (extra save

struct Vec3 {
    int x, y, z;
};

extern "C" {
extern Vec3 lbl_8031E410;
extern float lbl_802A7A28;

void fn_80198A50(char* self) {
    *(int*)(self + 0xFBC) = 0;
    *(Vec3*)(self + 0x37E0) = lbl_8031E410;

    char* limb = *(char**)(self + 0xA4);
    char** table = *(char***)(limb + 0x0C);
    char* obj = table[2];
    char* vtbl = *(char**)(obj + 0x34);
    short offset = *(short*)(vtbl + 0x10);
    typedef void (*Func)(void*, float);
    Func fn = *(Func*)(vtbl + 0x14);
    fn(obj + offset, lbl_802A7A28);

    *(float*)(self + 0x894) = lbl_802A7A28;
}
}
