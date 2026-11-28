// Vexx (GJXP51) - Span Area 1: fn_80179a58
// Address: 0x80179A58 - 0x80179CA8 (size 0x250)
// Symbol: fn_80179A58

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A620; // 0.0f
extern const float lbl_8027A624; // 1e-07f
extern const float lbl_8027A628; // 1e+06f
extern const float lbl_8027A62C; // 0.5f
extern const float lbl_8027A630; // 3.14159f

void fn_802516EC(vector3* out);
float x_1oversqrt__Ff(float);
float x_atan2__Fff(float, float);

static inline void NormalizePtr(vector3* v) {
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (lenSq > lbl_8027A624) {
        float inv = x_1oversqrt__Ff(lenSq);
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    } else {
        float sx = v->x * lbl_8027A628;
        float sy = v->y * lbl_8027A628;
        float sz = v->z * lbl_8027A628;
        float lenSq2 = sx * sx + sy * sy + sz * sz;
        if (lenSq2 > lbl_8027A624) {
            float inv = x_1oversqrt__Ff(lenSq2);
            v->x = sx * inv;
            v->y = sy * inv;
            v->z = sz * inv;
        }
    }
}

float fn_80179A58(char* self, const vector3& targetPos) {
    vector3 inVec = *(vector3*)(self + 2584);
    vector3 normal;
    fn_802516EC(&normal);

    vector3* pReflect = &inVec;
    vector3* pNormal = &normal;

    float dot = pReflect->x * pNormal->x + pReflect->y * pNormal->y + pReflect->z * pNormal->z;

    vector3 proj;
    proj.x = pNormal->x * dot;
    proj.y = pNormal->y * dot;
    proj.z = pNormal->z * dot;

    pReflect->x -= proj.x + proj.x;
    pReflect->y -= proj.y + proj.y;
    pReflect->z -= proj.z + proj.z;

    NormalizePtr(pReflect);

    pNormal->x = pReflect->x;
    pNormal->y = pReflect->y;
    pNormal->z = pReflect->z;

    vector3 delta;
    delta.x = (pNormal->x - targetPos.x) * lbl_8027A62C;
    delta.y = (pNormal->y - targetPos.y) * lbl_8027A62C;
    delta.z = (pNormal->z - targetPos.z) * lbl_8027A62C;

    vector3 finalPos;
    finalPos.x = targetPos.x + delta.x;
    finalPos.y = targetPos.y + delta.y;
    finalPos.z = targetPos.z + delta.z;

    return x_atan2__Fff(finalPos.x, finalPos.z) + lbl_8027A630;
}
}
