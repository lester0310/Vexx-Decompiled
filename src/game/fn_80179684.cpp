
struct Vec3 {
    float x, y, z;
};

struct SweepProbe {
    char pad0[44];
    char hitData[52];
    int hitFlag;
    char pad1[48];
    Vec3 origin;
    char pad2[16];
};

extern "C" {
extern const float lbl_8027A604; // 0.0f
extern const float lbl_8027A608; // 1.0f
extern const float lbl_8027A60C; // 0.1f
extern const float lbl_802A7A28; // 0.3f
extern const Vec3 lbl_8031E3C0;

int fn_80188234(void* self, float arg);
void WorldDirection__6CActorCFRC7vector3(Vec3* out, const void* self, const Vec3* in);
void fn_80216924(void* probe, void* level, int mask, const Vec3* ax, const Vec3* ay, const Vec3* az, float r);
int fn_8021671C(void* probe, float x, float y, float z);
int fn_80175754(void* self, int flag, void* hitData, float arg);

int fn_80179684(char* self) {
    if (fn_80188234(self, lbl_8027A604) != 0)
        return 0;

    Vec3 start;
    Vec3 dirOut;
    Vec3 axisX;
    SweepProbe probe;
    Vec3 axisY;
    Vec3 axisZ;

    const Vec3* pos = (const Vec3*)(self + 0x48);
    start.z = pos->z + lbl_8031E3C0.z;
    start.y = pos->y + lbl_8031E3C0.y;
    start.x = pos->x + lbl_8031E3C0.x;

    float zero = lbl_8027A604;
    float d = lbl_802A7A28;
    axisX.x = zero;
    axisX.y = zero;
    axisX.z = -(d + d);
    WorldDirection__6CActorCFRC7vector3(&dirOut, self, &axisX);

    float one = lbl_8027A608;
    axisX.x = one;
    axisX.y = zero;
    axisX.z = zero;
    axisY.x = zero;
    axisY.y = one;
    axisY.z = zero;
    axisZ.x = zero;
    axisZ.y = zero;
    axisZ.z = one;
    fn_80216924(&probe, *(void**)(self + 0x58), 3, &axisX, &axisY, &axisZ, lbl_8027A60C);

    probe.origin = start;
    if (fn_8021671C(&probe, dirOut.x, dirOut.y, dirOut.z) != 0) {
        float d2 = lbl_802A7A28;
        dirOut.y = d2 + d2;
        if (fn_8021671C(&probe, dirOut.x, dirOut.y, dirOut.z) != 0)
            return 0;
    }

    return fn_80175754(self, probe.hitFlag, probe.hitData, zero);
}
}
