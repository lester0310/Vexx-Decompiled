struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A118;
extern const float lbl_8027A11C;

void AddPhysics__6CActorFv(void*);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* out, const void* quat);
float x_ModAngle2__Ff(float);
void* fn_80182754(void*);

void fn_8016CFD8(char* self) {
    if (*(void**)(self + 0x114) == 0)
        AddPhysics__6CActorFv(self);

    float* phys = *(float**)(self + 0x114);
    float zero = lbl_8027A118;
    phys[8] = zero;
    phys[9] = zero;
    phys[7] = zero;

    *(float*)(self + 0xD5C) = zero;
    *(float*)(self + 0x59C) = zero;

    Vec3 rot;
    if (*(int*)(self + 0xF4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 0xF8);
    } else {
        rot = *(Vec3*)(self + 0x108);
    }

    *(float*)(self + 0xD58) = rot.y;
    *(int*)(self + 0xD80) = 0;
    *(int*)(self + 0xD78) = 0;
    *(float*)(self + 0xE30) = x_ModAngle2__Ff(lbl_8027A11C);

    char* actor = (char*)fn_80182754(self);
    if (actor != 0) {
        *(Vec3*)(self + 0xD60) = *(Vec3*)(actor + 0x48);
        rot = *(Vec3*)(actor + 0x54C);
        *(Vec3*)(self + 0xD6C) = rot;
    }
}
}
