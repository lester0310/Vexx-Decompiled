// Vexx (GJXP51) - Span Area 1: fn_8016e2c8
// Address: 0x8016E2C8 - 0x8016E51C (size 0x254)
// Symbol: fn_8016E2C8

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A18C; // 0.5f
extern const float lbl_8027A190; // 0.7f

void* Refresh__6CActorCFv(void*);
void SetPosition__6CActorFRC7vector3(void*, const vector3&);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);

static inline void refreshFlagged(char* obj)
{
    if ((unsigned char)obj[50] != 0) {
        char* desc = *(char**)(obj + 608) + 776;
        char* adjusted = obj + *(short*)desc;
        void* parent = *(void**)(obj + 124);
        void* refreshed;
        if (parent != 0) {
            refreshed = Refresh__6CActorCFv(parent);
        } else {
            refreshed = 0;
        }
        (*(void (**)(char*, void*))(desc + 4))(adjusted, refreshed);
        obj[50] = 0;
    }
}

static inline void transformPoint(const float* m, float px, float py,
                                  float pz, float* out)
{
    float t0 = m[4] * py;
    float t1 = m[5] * py;
    float t2 = m[6] * py;
    float a0 = m[0] * px + t0;
    float a1 = m[1] * px + t1;
    float a2 = m[2] * px + t2;
    float b0 = m[8] * pz + a0;
    float b1 = m[9] * pz + a1;
    float b2 = m[10] * pz + a2;
    out[0] = b0 + m[12];
    out[1] = b1 + m[13];
    out[2] = b2 + m[14];
}

void fn_8016E2C8(char* self)
{
    char* objX = *(char**)(self + 14340);
    char* base = self + 14340;
    refreshFlagged(objX);

    float pa[3];
    transformPoint((float*)(objX + 328), *(float*)(base + 12),
                   *(float*)(base + 16), *(float*)(base + 20), pa);

    do { } while (0);
    char* base2 = self + 14340;
    char* objY = *(char**)(base2 + 4);
    refreshFlagged(objY);

    float pb[3];
    transformPoint((float*)(objY + 328), *(float*)(base2 + 24),
                   *(float*)(base2 + 28), *(float*)(base2 + 32), pb);

    float sum[3];
    sum[0] = pa[0] + pb[0];
    sum[1] = pa[1] + pb[1];
    sum[2] = pa[2] + pb[2];

    vector3 out;
    out.x = sum[0] * lbl_8027A18C;
    out.y = lbl_8027A190 - sum[1] * lbl_8027A18C;
    out.z = sum[2] * lbl_8027A18C;

    SetPosition__6CActorFRC7vector3(self, out);

    *(int*)(self + 0x44) |= 2;
    *(int*)(self + 0x40) &= ~0x20;
    RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x40000);
}
}
