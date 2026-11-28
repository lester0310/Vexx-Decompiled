// Vexx (GJXP51) - Span Area 1: fn_8017124c
// Address: 0x8017124C - 0x801715CC (size 0x380)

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
float fn_80196D00(void*);
float fn_80196D34(void*);
float x_sqrt__Ff(float);
int Move__6CActorFRC7vector3P18CCollisionSubspacei(void*, const vector3*, void*, int);
void __ct__10quaternionFRC7radian3(quaternion*, const radian3*);
float x_atan2__Fff(float, float);
void BuildAngles__15CSchizoRotationFRC10quaternion(vector3*, const quaternion*);

int fn_8017124C(void* self) {
    vector3 diff;
    void* r4 = *(void**)((char*)self + 2704);
    vector3 pos4 = *(vector3*)((char*)r4 + 72);

    pos4.y = fn_80196D00(r4);
    pos4.y += fn_80196D34(self);

    diff.x = pos4.x - *(float*)((char*)self + 72);
    diff.y = pos4.y - *(float*)((char*)self + 76);
    diff.z = pos4.z - *(float*)((char*)self + 80);

    float distSq = diff.y * diff.y + diff.x * diff.x + diff.z * diff.z;
    if (x_sqrt__Ff(distSq) != 0.0f) {
        if (Move__6CActorFRC7vector3P18CCollisionSubspacei(self, &diff, 0, 0) == 0) {
            return 0;
        }
    }

    void* actor4 = *(void**)((char*)self + 2704);
    quaternion q;
    if (*(int*)((char*)actor4 + 244) != 0) {
        q = *(quaternion*)((char*)actor4 + 248);
    } else {
        radian3 rad;
        rad.x = *(float*)((char*)actor4 + 264);
        rad.y = *(float*)((char*)actor4 + 268);
        rad.z = *(float*)((char*)actor4 + 272);
        __ct__10quaternionFRC7radian3(&q, &rad);
    }

    vector3 localZ;
    localZ.x = 0.0f;
    localZ.y = 0.0f;
    localZ.z = 1.0f;

    vector3 t;
    t.x = q.y * localZ.z - q.z * localZ.y;
    t.y = q.z * localZ.x - q.x * localZ.z;
    t.z = q.x * localZ.y - q.y * localZ.x;

    float two_w = q.w + q.w;

    vector3 q_vec;
    q_vec.x = q.x;
    q_vec.y = q.y;
    q_vec.z = q.z;

    vector3 t_copy = t;

    vector3 cross2;
    cross2.x = q_vec.y * t_copy.z - q_vec.z * t_copy.y;
    cross2.y = q_vec.z * t_copy.x - q_vec.x * t_copy.z;
    cross2.z = q_vec.x * t_copy.y - q_vec.y * t_copy.x;

    vector3 scaled_t;
    scaled_t.x = t_copy.x * two_w;
    scaled_t.y = t_copy.y * two_w;
    scaled_t.z = t_copy.z * two_w;

    vector3 term2;
    term2.x = localZ.x + cross2.x;
    term2.y = localZ.y + cross2.y;
    term2.z = localZ.z + cross2.z;

    vector3 term2_plus_cross2;
    term2_plus_cross2.x = term2.x + cross2.x;
    term2_plus_cross2.y = term2.y + cross2.y;
    term2_plus_cross2.z = term2.z + cross2.z;

    vector3 forward;
    forward.x = term2_plus_cross2.x + scaled_t.x;
    forward.y = term2_plus_cross2.y + scaled_t.y;
    forward.z = term2_plus_cross2.z + scaled_t.z;

    volatile float pad[6];
    (void)pad;

    float angle = x_atan2__Fff(forward.x, forward.z);

    vector3 selfAngles;
    if (*(int*)((char*)self + 244) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&selfAngles, (const quaternion*)((char*)self + 248));
    } else {
        selfAngles.x = *(float*)((char*)self + 264);
        selfAngles.y = *(float*)((char*)self + 268);
        selfAngles.z = *(float*)((char*)self + 272);
    }

    if (angle != selfAngles.y + *(float*)((char*)self + 2748)) {
        *(char*)((char*)self + 50) |= 2;
        if (*(int*)((char*)self + 244) != 0) {
            *(int*)((char*)self + 244) = 0;
            BuildAngles__15CSchizoRotationFRC10quaternion((vector3*)((char*)self + 264), (const quaternion*)((char*)self + 248));
        }
        *(float*)((char*)self + 268) = angle - *(float*)((char*)self + 2748);
    }

    return 1;
}
}
