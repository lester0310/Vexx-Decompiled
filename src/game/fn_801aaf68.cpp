// Vexx (GJXP51) - Span Area 1: fn_801aaf68
// Address: 0x801AAF68 - 0x801AB1A0 (size 0x238)
// Symbol: fn_801AAF68

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_80280D38; // 0.0f
extern const float lbl_80280D3C; // 0.0f
extern const float lbl_80280D40;
extern const float lbl_80280D44;
extern const float lbl_80280D48;
extern const float lbl_80280D4C;

float x_sqrt__Ff(float);
float x_1oversqrt__Ff(float);
float x_atan2__Fff(float, float);
void SetRotations__6CActorFfff(void*, float, float, float);
void fn_80208AD0(void*, vector3*);
void fn_800D2FEC(void*, float, float, float);
void SetPosition__6CActorFRC7vector3(void*, const vector3&);

void fn_801AAF68(char* self) {
    vector3* dirPtr = (vector3*)(self + 644);
    float lenSq = dirPtr->x * dirPtr->x + dirPtr->y * dirPtr->y + dirPtr->z * dirPtr->z;
    float len = x_sqrt__Ff(lenSq);

    vector3 norm = *dirPtr;
    if (len != lbl_80280D38) {
        float normSq = norm.y * norm.y + norm.x * norm.x + norm.z * norm.z;
        if (normSq > lbl_80280D3C) {
            float invLen = x_1oversqrt__Ff(normSq);
            norm.x *= invLen;
            norm.y *= invLen;
            norm.z *= invLen;
        } else {
            float scale = lbl_80280D40;
            float fx = norm.x * scale;
            float fy = norm.y * scale;
            float fz = norm.z * scale;
            float scSq = fy * fy + fx * fx + fz * fz;
            if (scSq > lbl_80280D3C) {
                float invSc = x_1oversqrt__Ff(scSq);
                norm.x = fx * invSc;
                norm.y = fy * invSc;
                norm.z = fz * invSc;
            }
        }

        float horizSq = norm.z * norm.z + norm.x * norm.x;
        float horiz = x_sqrt__Ff(horizSq);
        float pitch = -x_atan2__Fff(norm.y, horiz);
        float yaw = x_atan2__Fff(norm.x, norm.z);

        SetRotations__6CActorFfff(self, pitch - lbl_80280D44, yaw, lbl_80280D38);
    }

    vector3 pos;
    fn_80208AD0(self, &pos);

    float lSq = dirPtr->x * dirPtr->x + dirPtr->y * dirPtr->y + dirPtr->z * dirPtr->z;
    float l = x_sqrt__Ff(lSq);
    if (l < lbl_80280D48) {
        l = lbl_80280D48;
    }

    float scale2 = lbl_80280D4C / l;
    float s = scale2 + scale2;
    fn_800D2FEC(self, s, s, s);

    pos.x += dirPtr->x * scale2;
    pos.y += dirPtr->y * scale2;
    pos.z += dirPtr->z * scale2;

    SetPosition__6CActorFRC7vector3(self, pos);
}
}
