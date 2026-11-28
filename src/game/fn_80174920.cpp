// Vexx (GJXP51) - Span Area 1: fn_80174920
// Address: 0x80174920 - 0x80174BB0 (size 0x290)
// Symbol: fn_80174920

struct vector3 {
    float x, y, z;
};

struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

extern "C" {
extern const float lbl_8027A454; // 1.5708f
extern const float lbl_8027A458; // 0.0f
extern const float lbl_802A7A78; // 0.1f

void* Refresh__6CActorCFv(void*);
void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion&);
float x_atan2__Fff(float, float);
void SetRotations__6CActorFRC7radian3(void*, const radian3&);

void fn_80174920(char* self) {
    char* target2 = *(char**)(self + 14340 + 4);
    if ((unsigned char)target2[50]) {
        char* vtbl = *(char**)(target2 + 608);
        char* desc = vtbl + 776;
        char* adjusted = target2 + *(short*)desc;
        void* parent = *(void**)(target2 + 124);
        void* refreshed = parent ? Refresh__6CActorCFv(parent) : 0;
        (*(void (**)(void*, void*))(desc + 4))(adjusted, refreshed);
        target2[50] = 0;
    }

    float* m2 = (float*)(target2 + 328);
    vector3 v1 = *(vector3*)(self + 14340 + 24);
    vector3 p1;
    p1.x = m2[0] * v1.x + m2[4] * v1.y + m2[8] * v1.z + m2[12];
    p1.y = m2[1] * v1.x + m2[5] * v1.y + m2[9] * v1.z + m2[13];
    p1.z = m2[2] * v1.x + m2[6] * v1.y + m2[10] * v1.z + m2[14];

    char* target1 = *(char**)(self + 14340);
    if ((unsigned char)target1[50]) {
        char* vtbl = *(char**)(target1 + 608);
        char* desc = vtbl + 776;
        char* adjusted = target1 + *(short*)desc;
        void* parent = *(void**)(target1 + 124);
        void* refreshed = parent ? Refresh__6CActorCFv(parent) : 0;
        (*(void (**)(void*, void*))(desc + 4))(adjusted, refreshed);
        target1[50] = 0;
    }

    float* m1 = (float*)(target1 + 328);
    vector3 v0 = *(vector3*)(self + 14340 + 12);
    vector3 p2;
    p2.x = m1[0] * v0.x + m1[4] * v0.y + m1[8] * v0.z + m1[12];
    p2.y = m1[1] * v0.x + m1[5] * v0.y + m1[9] * v0.z + m1[13];
    p2.z = m1[2] * v0.x + m1[6] * v0.y + m1[10] * v0.z + m1[14];

    float dx = p1.x - p2.x;
    float dy = p1.y - p2.y;
    float dz = p1.z - p2.z;

    float distSq = dx * dx + dy * dy + dz * dz;
    float angle;
    if (distSq < lbl_802A7A78 * lbl_802A7A78) {
        radian3 rot;
        if (*(int*)(self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, *(quaternion*)(self + 248));
        } else {
            rot = *(radian3*)(self + 264);
        }
        angle = rot.y;
    } else {
        angle = x_atan2__Fff(dx, dz);
    }

    radian3 newRot;
    newRot.x = lbl_8027A458;
    newRot.y = angle - lbl_8027A454;
    newRot.z = lbl_8027A458;
    SetRotations__6CActorFRC7radian3(self, newRot);
}
}
