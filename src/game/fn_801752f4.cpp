// Vexx (GJXP51) - Span Area 1: fn_801752f4
// Address: 0x801752F4 - 0x80175520 (size 0x22C)
// Symbol: fn_801752F4

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A48C; // 0.5f
extern const float lbl_8027A490; // 0.0f
extern const float lbl_8027A494; // scale
extern const vector3 lbl_80309FE8;

void Normal__12CWallClimberFR7vector3(void*, vector3&);
void Position__12CWallClimberFR7vector3(void*, vector3&);
float x_1oversqrt__Ff(float);

void fn_801752F4(char* self) {
    int idx = *(int*)(self + 0xA64);
    vector3 n1;
    void** climberArray = (void**)(self + 0x9B4);
    Normal__12CWallClimberFR7vector3(climberArray[idx], n1);

    int idx2;
    if (idx == 0) idx2 = 1;
    else if (idx == 1) idx2 = 0;
    else idx2 = 2;

    vector3 n2;
    Normal__12CWallClimberFR7vector3(climberArray[idx2], n2);

    vector3 n;
    n.x = (n1.x + n2.x) * lbl_8027A48C;
    n.y = (n1.y + n2.y) * lbl_8027A48C;
    n.z = (n1.z + n2.z) * lbl_8027A48C;

    // Cross product with lbl_80309FE8
    const vector3& ref = lbl_80309FE8;
    vector3 cross;
    cross.x = ref.y * n.z - ref.z * n.y;
    cross.y = ref.z * n.x - ref.x * n.z;
    cross.z = ref.x * n.y - ref.y * n.x;

    float lenSq = cross.y * cross.y + cross.x * cross.x + cross.z * cross.z;
    if (lenSq > lbl_8027A490) {
        float inv = x_1oversqrt__Ff(lenSq);
        cross.x *= inv;
        cross.y *= inv;
        cross.z *= inv;
    } else {
        float sc = lbl_8027A494;
        float fx = cross.x * sc;
        float fy = cross.y * sc;
        float fz = cross.z * sc;
        float scSq = fy * fy + fx * fx + fz * fz;
        if (scSq > lbl_8027A490) {
            float invSc = x_1oversqrt__Ff(scSq);
            cross.x = fx * invSc;
            cross.y = fy * invSc;
            cross.z = fz * invSc;
        }
    }

    vector3 pos1, pos2;
    Position__12CWallClimberFR7vector3(*(void**)(self + 0x9B4), pos1);
    Position__12CWallClimberFR7vector3(*(void**)(self + 0x9B8), pos2);

    vector3 pDiff;
    pDiff.x = pos1.x - pos2.x;
    pDiff.y = pos1.y - pos2.y;
    pDiff.z = pos1.z - pos2.z;

    float dot = cross.x * pDiff.x + cross.y * pDiff.y + cross.z * pDiff.z;
    *(float*)(self + 0xA14) = dot;
}
}
