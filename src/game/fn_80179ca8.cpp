// Vexx (GJXP51) - Span Area 1: fn_80179ca8
// Address: 0x80179CA8 - 0x8017A108 (size 0x460)
// Symbol: fn_80179CA8 (fn_80179CA8)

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
extern const float lbl_8027A634; // 0.0f
extern const float lbl_8027A638; // 1.0f
extern const float lbl_8027A63C; // 3.14159f

void fn_80179508(vector3*, void*);
float x_sqrt__Ff(float);
int Move__6CActorFRC7vector3P18CCollisionSubspacei(void*, const vector3*, void*, int);
void __ct__10quaternionFRC7radian3(quaternion*, const radian3*);
float x_atan2__Fff(float, float);
void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const void*);
void GetRotations__6CActorCFP7radian3(void*, radian3*);
float x_ModAngle__Ff(float);
void SetRotations__6CActorFRC7radian3(void*, const radian3*);
void SetPosition__6CActorFRC7vector3(void*, const vector3*);
float fn_80178FF0(void*, void*);

int fn_80179CA8(void* self) {
    vector3 pos;
    fn_80179508(&pos, self);

    vector3* selfPos = (vector3*)((char*)self + 72);
    pos.x -= selfPos->x;
    pos.y -= selfPos->y;
    pos.z -= selfPos->z;

    float distSq = pos.y * pos.y + pos.x * pos.x + pos.z * pos.z;
    if (x_sqrt__Ff(distSq) != lbl_8027A634) {
        if (Move__6CActorFRC7vector3P18CCollisionSubspacei(self, &pos, 0, 0) == 0) {
            return 0;
        }
    }

    void* actor4 = *(void**)((char*)self + 2704);
    quaternion q;
    if (*(int*)((char*)actor4 + 244) != 0) {
        q = *(quaternion*)((char*)actor4 + 248);
    } else {
        radian3 rad;
        rad.x = lbl_8027A634;
        rad.y = lbl_8027A634;
        rad.z = lbl_8027A638;
        __ct__10quaternionFRC7radian3(&q, (const radian3*)((char*)actor4 + 264));
    }

    vector3 localZ;
    localZ.x = lbl_8027A634;
    localZ.y = lbl_8027A634;
    localZ.z = lbl_8027A638;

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

    float angle = x_atan2__Fff(forward.x, forward.z);

    radian3 selfAngles;
    if (*(int*)((char*)self + 244) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&selfAngles, (char*)self + 248);
    } else {
        selfAngles = *(radian3*)((char*)self + 264);
    }

    if (angle != selfAngles.y + *(float*)((char*)self + 2748)) {
        *(char*)((char*)self + 50) |= 2;
        if (*(int*)((char*)self + 244) != 0) {
            *(int*)((char*)self + 244) = 0;
            radian3 rotTemp;
            BuildAngles__15CSchizoRotationFRC10quaternion(&rotTemp, (char*)self + 248);
            *(radian3*)((char*)self + 264) = rotTemp;
        }
        *(float*)((char*)self + 268) = angle - *(float*)((char*)self + 2748);

        vector3 newPos;
        fn_80179508(&newPos, self);

        vector3 diffPos;
        diffPos.x = newPos.x - *(float*)((char*)self + 72);
        diffPos.y = newPos.y - *(float*)((char*)self + 76);
        diffPos.z = newPos.z - *(float*)((char*)self + 80);

        if (Move__6CActorFRC7vector3P18CCollisionSubspacei(self, &diffPos, 0, 0) == 0) {
            radian3 actorRot;
            vector3 targetPos;
            GetRotations__6CActorCFP7radian3(self, &actorRot);
            void* target = *(void**)((char*)self + 2704);
            targetPos = *(vector3*)((char*)target + 72);

            targetPos.x -= *(float*)((char*)self + 72);
            targetPos.y -= *(float*)((char*)self + 76);
            targetPos.z -= *(float*)((char*)self + 80);

            float targetAngle = x_atan2__Fff(targetPos.x, targetPos.z) + lbl_8027A63C;
            actorRot.y = x_ModAngle__Ff(targetAngle);
            SetRotations__6CActorFRC7radian3(self, &actorRot);

            fn_80179508(&targetPos, self);
            SetPosition__6CActorFRC7vector3(self, &targetPos);
            *(float*)((char*)self + 2748) = fn_80178FF0(self, *(void**)((char*)self + 2704));
        }
    }

    return 1;
}

}
