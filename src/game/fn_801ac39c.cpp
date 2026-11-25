struct vector3 {
    float x, y, z;
};

extern "C" {
void* fn_801ACA04(void*);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void*);
vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const void* quat);
void fn_80215458(void*, int, float);

static inline vector3 GetRotations(const char* actor) {
    if (*(const int*)(actor + 0xF4) != 0)
        return BuildAngles__15CSchizoRotationFRC10quaternion(actor + 0xF8);
    return *(const vector3*)(actor + 0x108);
}

void fn_801AC39C(char* self) {
    if (fn_801ACA04(self) == 0)
        return;

    if (__opP6CActor__Ct8safe_ptr1Z6CActor(self + 0x6F8) == 0)
        return;

    int cond = (*(int*)(self + 0x6B8) <= 0 || (*(unsigned int*)(self + 0x5C4) & 0x20) != 0);
    if (cond == 0)
        return;

    void* obj = fn_801ACA04(self);
    char* actor = (char*)__opP6CActor__Ct8safe_ptr1Z6CActor(self + 0x6F8);
    fn_80215458(obj, 1, GetRotations(actor).y);
}
}
