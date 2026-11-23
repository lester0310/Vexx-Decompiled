extern "C" {
extern const float lbl_8027CF3C;

struct Vec3 {
    float x, y, z;
};

void fn_800D09F8(void*, Vec3*);

void fn_801983F4(char* self, Vec3* in_vec) {
    Vec3 vec = *in_vec;
    if (*(int*)(self + 0xd20) != 0 || *(int*)(self + 0x94c) != 0) {
        vec.x = lbl_8027CF3C;
        vec.z = lbl_8027CF3C;
    }
    fn_800D09F8(self, &vec);
}
}
