struct Vec3 {
    float x, y, z;
};

extern "C" {
extern float lbl_8027A0E8;
extern const float lbl_8027A0EC;
extern float lbl_802A7A3C;

void AddPhysics__6CActorFv(void* self);
void SetStepping__13CPlayerObjectFiff(void* self, int flag, float a, float b);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* out, const void* quat);
float x_ModAngle2__Ff(float angle);
void* GetBlendedCamera__13CPlayerObjectFv(void* self);

void FirstPersonSetup__13CPlayerObjectFR6CActor(char* self) {
    if (*(void**)(self + 0x114) == 0)
        AddPhysics__6CActorFv(self);

    char* phys = *(char**)(self + 0x114);
    float zero = lbl_8027A0E8;
    Vec3* v = (Vec3*)(phys + 0x1C);
    float a = lbl_802A7A3C;
    v->z = zero;
    v->y = zero;
    v->x = zero;
    SetStepping__13CPlayerObjectFiff(self, 1, a, a);

    *(float*)(self + 0x59C) = zero;

    Vec3 rot;
    if (*(int*)(self + 0xF4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 0xF8);
    } else {
        const int* src = (const int*)(self + 0x108);
        int x = *(const int*)(self + 0x108);
        int y = src[1];
        int z = src[2];
        *(int*)&rot.x = x;
        *(int*)&rot.y = y;
        *(int*)&rot.z = z;
    }

    float yaw = rot.y;
    *(float*)(self + 0xD5C) = lbl_8027A0E8;
    *(float*)(self + 0xD58) = yaw;
    *(int*)(self + 0xD78) = 0;
    *(int*)(self + 0xD80) = 0;
    *(float*)(self + 0xD54) = yaw;
    *(float*)(self + 0xE30) = x_ModAngle2__Ff(lbl_8027A0EC);

    char* actor = (char*)GetBlendedCamera__13CPlayerObjectFv(self);
    if (actor != 0) {
        *(Vec3*)(self + 0xD60) = *(const Vec3*)(actor + 0x48);
        const int* src = (const int*)(actor + 0x54C);
        int y = src[1];
        int x = *(const int*)(actor + 0x54C);
        int z = src[2];
        *(int*)&rot.z = z;
        *(int*)&rot.y = y;
        *(int*)&rot.x = x;
        *(Vec3*)(self + 0xD6C) = rot;
    }
}
}
