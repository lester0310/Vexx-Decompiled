struct Vec3 {
    float x, y, z;
    inline void Zero(float f) {
        z = f;
        y = f;
        x = f;
    }
};

extern "C" {
extern const float lbl_8027A118;
extern const float lbl_8027A11C;

void AddPhysics__6CActorFv(void*);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* out, const void* quat);
float x_ModAngle2__Ff(float);
void* GetBlendedCamera__13CPlayerObjectFv(void*);

void FirstPersonWaterSetup__13CPlayerObjectFR6CActor(char* self) {
    if (*(void**)(self + 0x114) == 0)
        AddPhysics__6CActorFv(self);

    float zero = lbl_8027A118;
    ((Vec3*)(*(char**)(self + 0x114) + 0x1C))->Zero(zero);

    *(float*)(self + 0x59C) = zero;
    *(float*)(self + 0xD5C) = zero;

    Vec3 rot;
    if (*(int*)(self + 0xF4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 0xF8);
    } else {
        const int* src = (const int*)(self + 0x108);
        int x = src[0];
        int y = src[1];
        int z = src[2];
        *(int*)&rot.x = x;
        *(int*)&rot.y = y;
        *(int*)&rot.z = z;
    }

    *(float*)(self + 0xD58) = rot.y;
    *(int*)(self + 0xD78) = 0;
    *(int*)(self + 0xD80) = 0;
    *(float*)(self + 0xE30) = x_ModAngle2__Ff(lbl_8027A11C);

    char* actor = (char*)GetBlendedCamera__13CPlayerObjectFv(self);
    if (actor != 0) {
        *(Vec3*)(self + 0xD60) = *(Vec3*)(actor + 0x48);
        const int* src2 = (const int*)(actor + 0x54C);
        int x = src2[0];
        int y = src2[1];
        int z = src2[2];
        *(int*)&rot.x = x;
        *(int*)&rot.y = y;
        *(int*)&rot.z = z;
        *(Vec3*)(self + 0xD6C) = rot;
    }
}
}
