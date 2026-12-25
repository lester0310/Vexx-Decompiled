struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_80279FAC;
extern const float lbl_80279FB0;
extern const float lbl_80279FB4;
extern const float lbl_80279FB8;
float x_1oversqrt__Ff(float);
float x_atan2__Fff(float, float);
float x_ModAngle2__Ff(float);
int JoystickIsActive__6CActorCFv(void*);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3*, void*);

static inline float ReadYaw(char* self) {
    Vec3 angles;
    if (*(int*)(self + 244)) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&angles, self + 248);
    } else {
        const Vec3* src = (const Vec3*)(self + 264);
        int x = *(int*)(self + 264);
        int y = *(int*)&src->y;
        int z = *(int*)&src->z;
        *(int*)&angles.x = x;
        *(int*)&angles.y = y;
        *(int*)&angles.z = z;
    }
    return angles.y;
}

static inline void CopyNormalizedDirection(Vec3* dst, char* parent) {
    Vec3* d = dst;
    const Vec3* src = (Vec3*)(parent + 648);
    int xx = *(int*)(parent + 648);
    int yy = *(int*)&src->y;
    int zz = *(int*)&src->z;
    *(int*)&dst->x = xx;
    *(int*)&d->y = yy;
    *(int*)&d->z = zz;
    float inv = 0.0f;
    float x = dst->x;
    float y = d->y;
    float z = d->z;
    d = 0;
    Vec3* normal = dst;
    float sq = x*x + y*y + z*z;
    float eps = lbl_80279FAC;
    if (sq >= eps) {
        inv = x_1oversqrt__Ff(sq);
        dst->x *= inv;
        float ny = normal->y * inv;
        float nz = normal->z * inv;
        normal->y = ny;
        normal->z = nz;
    } else {
        float scale = lbl_80279FB0;
        float sx = x * scale;
        float sy = y * scale;
        float sz = z * scale;
        float sq2 = sx*sx + sy*sy + sz*sz;
        if (sq2 >= eps) {
            inv = x_1oversqrt__Ff(sq2);
            dst->x = sx * inv;
            normal->y = sy * inv;
            normal->z = sz * inv;
        }
    }
}

void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(char* self) {
    char* parent = *(char**)(self + 648);
    int active = 1;
    if (!parent) active = 0;
    float target, yaw;
    if (active) {
        Vec3 dir;
        CopyNormalizedDirection(&dir, parent);
        Vec3* normal = &dir;
        target = x_atan2__Fff(dir.x, normal->z) + lbl_80279FB4;
        yaw = ReadYaw(self);
    } else {
        float zero = lbl_80279FB8;
        int idle = 0;
        if (*(float*)(self + 1444) == zero) idle = *(float*)(self + 1448) == zero;
        if (idle) return;
        int ok = 0;
        if (*(int*)(self + 552) && JoystickIsActive__6CActorCFv(self)) ok = 1;
        if (!ok) return;
        target = *(float*)(self + 1496);
        yaw = ReadYaw(self);
    }
    *(float*)(self + 1436) = target - yaw;
    *(float*)(self + 1436) = x_ModAngle2__Ff(*(float*)(self + 1436));
}
}
