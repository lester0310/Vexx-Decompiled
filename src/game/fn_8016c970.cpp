struct Vec3 {
    float x, y, z;
    inline void Zero(float f) {
        z = f;
        y = f;
        x = f;
    }
};

extern "C" {
extern float lbl_8027A0E8;
extern const float lbl_8027A0EC;
extern const float lbl_802A7A3C;

void AddPhysics__6CActorFv(void* self);
void fn_80196F8C(void* self, int flag, float a, float b);
Vec3 BuildAngles__15CSchizoRotationFRC10quaternion(const void* quat);
float x_ModAngle2__Ff(float angle);
void* fn_80182754(void* self);

void fn_8016C970(char* self) {
    if (*(void**)(self + 0x114) == 0)
        AddPhysics__6CActorFv(self);

    float zero = lbl_8027A0E8;
    ((Vec3*)(*(char**)(self + 0x114) + 0x1C))->Zero(zero);

    float a = lbl_802A7A3C;
    fn_80196F8C(self, 1, a, a);

    *(float*)(self + 0x59C) = zero;

    Vec3 rot;
    volatile char pad[12];
    if (*(int*)(self + 0xF4) != 0) {
        rot = BuildAngles__15CSchizoRotationFRC10quaternion(self + 0xF8);
    } else {
        rot = *(const Vec3*)(self + 0x108);
    }

    float yaw = rot.y;
    *(float*)(self + 0xD5C) = lbl_8027A0E8;
    *(int*)(self + 0xD80) = 0;
    *(float*)(self + 0xD54) = yaw;
    *(float*)(self + 0xD58) = yaw;
    *(int*)(self + 0xD78) = 0;
    *(float*)(self + 0xE30) = x_ModAngle2__Ff(lbl_8027A0EC);

    char* actor = (char*)fn_80182754(self);
    if (actor != 0) {
        *(Vec3*)(self + 0xD60) = *(const Vec3*)(actor + 0x48);
        rot = *(const Vec3*)(actor + 0x54C);
        *(Vec3*)(self + 0xD6C) = rot;
    }
}
}
