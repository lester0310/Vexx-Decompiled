// Vexx (GJXP51) - Span Area 1: fn_801aaf68
// Address: 0x801AAF68 - 0x801AB1A0 (size 0x238)
// Symbol: UpdatePosition__4CSunFv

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
void GetCurrentCameraPosition__9CBackdropFR7vector3(void*, vector3*);
void SetScale__6CActorFfff(void*, float, float, float);
void SetPosition__6CActorFRC7vector3(void*, const vector3&);

void UpdatePosition__4CSunFv(char* self) {
    vector3 pos;
    vector3* dirPtr = (vector3*)(self + 644);
    float lenSq = dirPtr->x * dirPtr->x + dirPtr->y * dirPtr->y + dirPtr->z * dirPtr->z;
    float len = x_sqrt__Ff(lenSq);

    vector3* n = &pos;
    // Keep the rotation calculation in a separate scheduling region.
    do {
        if (len != lbl_80280D38) {
            const float* eps = &lbl_80280D3C;
            int wx = *(volatile int*)&dirPtr->x;
            int wz = *(volatile int*)&dirPtr->z;
            int wy = *(volatile int*)&dirPtr->y;
            *(int*)&pos.x = wx;
            *(int*)&n->y = wy;
            *(int*)&n->z = wz;
            float inv = 0.0f;
            float normSq = pos.x * pos.x + n->y * n->y + n->z * n->z;
            if (normSq >= *eps) {
                inv = x_1oversqrt__Ff(normSq);
                pos.x *= inv;
                float y = n->y * inv;
                float z = n->z * inv;
                n->y = y;
                n->z = z;
            } else {
                float scale = lbl_80280D40;
                float fx = pos.x * scale;
                float fy = n->y * scale;
                float fz = n->z * scale;
                float scSq = fx * fx + fy * fy + fz * fz;
                if (scSq >= *eps) {
                    inv = x_1oversqrt__Ff(scSq);
                    pos.x = fx * inv;
                    n->y = fy * inv;
                    n->z = fz * inv;
                }
            }

            float horizSq = pos.x * pos.x + n->z * n->z;
            float horiz = x_sqrt__Ff(horizSq);
            float pitch = -x_atan2__Fff(n->y, horiz);
            float yaw = x_atan2__Fff(pos.x, n->z);

            SetRotations__6CActorFfff(self, pitch - lbl_80280D44, yaw, lbl_80280D38);
        }
    } while (0);
    GetCurrentCameraPosition__9CBackdropFR7vector3(self, &pos);

    vector3* dir2 = (vector3*)(self + 644);
    float lSq = dir2->x * dir2->x + dir2->y * dir2->y + dir2->z * dir2->z;
    float l = x_sqrt__Ff(lSq);
    if (l < lbl_80280D48) {
        l = lbl_80280D48;
    }

    float scale2 = lbl_80280D4C / l;
    float s = scale2 + scale2;
    SetScale__6CActorFfff(self, s, s, s);

    vector3 delta;
    float dx = *(volatile float*)&dir2->x;
    float dz = *(volatile float*)&dir2->z;
    float dy = dir2->y;
    float px = *(volatile float*)&pos.x;
    delta.x = dx * scale2;
    delta.y = dy * scale2;
    delta.z = dz * scale2;
    pos.x = px + delta.x;
    n->y += delta.y;
    n->z += delta.z;

    SetPosition__6CActorFRC7vector3(self, *n);
}
}
