struct Vec3 {
    int x, y, z;
};

extern "C" {
extern Vec3 lbl_8031E410;
extern float lbl_802A7A28;
extern float lbl_8027CF74;

void ClimbExit__13CPlayerObjectFR6CActor(char* self) {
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

    *(float*)(self + 0x894) = lbl_8027CF74;
}
}
