struct Vec3 {
    float x, y, z;
};

extern "C" {
void* fn_801ACA04(void*);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void*);
Vec3 BuildAngles__15CSchizoRotationFRC10quaternion(const void*);
void fn_80215458(void*, int, float);

void fn_801AC39C(char* self) {
    if (fn_801ACA04(self) == 0)
        return;

    void* sp = self + 0x6F8;
    if (__opP6CActor__Ct8safe_ptr1Z6CActor(sp) == 0)
        return;

    int cond = (*(int*)(self + 0x6B8) <= 0 || (*(unsigned int*)(self + 0x5C4) & 0x20) != 0);
    if (cond == 0)
        return;

    void* obj = fn_801ACA04(self);
    char* actor = (char*)__opP6CActor__Ct8safe_ptr1Z6CActor(sp);

    Vec3 angles;
    if (*(int*)(actor + 0xF4) != 0) {
        angles = BuildAngles__15CSchizoRotationFRC10quaternion(actor + 0xF8);
    } else {
        angles = *(Vec3*)(actor + 0x108);
    }
    fn_80215458(obj, 1, angles.y);
}
}
