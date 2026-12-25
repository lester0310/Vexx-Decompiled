struct Vec3 {
    float x, y, z;
    inline Vec3& operator*=(float s) {
        float sx = x * s;
        float sy = y * s;
        float sz = z * s;
        x = sx;
        y = sy;
        z = sz;
        return *this;
    }
};

extern "C" {
extern const float lbl_8027C2C4; // 1.1f
extern const float lbl_8027C2C8; // 0.0f

int GetRelativeHandPositionForAnim__12CPlayerClimbFR7vector326ePlayerCurrentlyMovingHand(void* sub, Vec3* out, int idx);
int IsClimbingHandStarted__12CPlayerClimbF26ePlayerCurrentlyMovingHand(void* sub, int idx);
void GetClimbingHandPosition__12CPlayerClimbF26ePlayerCurrentlyMovingHand(Vec3* out, void* sub, int idx);
float x_sqrt__Ff(float x);
void LedgeShimmyCommonAdvance__13CPlayerObjectFR7vector3(void* self, const Vec3* vec);

void LedgeShimmyLeftAdvance__13CPlayerObjectFR6CActorf(char* self) {
    struct {
        Vec3 v8;  // 8(r1)
        int pad0;
        Vec3 v24; // 24(r1)
        int pad1;
        Vec3 v40; // 40(r1)
        int pad2;
        Vec3 v56; // 56(r1)
        int pad3[2];
    } loc;

    float zero = lbl_8027C2C8;
    // &1.1f taken here moves its lis out of the scale block for sched1;
    // local-alloc re-inserts it, so x outranks y (x f0, y f13, z f0).
    const float* pscale = &lbl_8027C2C4;
    Vec3* pv8 = &loc.v8;
    void* sub = self + 0xF68;
    pv8->x = zero;
    pv8->y = zero;
    // The idx0 -> r5 copy (deleted by reload) keeps sub's live length at
    // 20 so pv8 still outranks it in global-alloc (pv8 r31, sub r30).
    int idx0 = *(int*)(self + 0xA64);
    pv8->z = zero;

    if (GetRelativeHandPositionForAnim__12CPlayerClimbFR7vector326ePlayerCurrentlyMovingHand(sub, pv8, idx0) != 0 &&
        IsClimbingHandStarted__12CPlayerClimbF26ePlayerCurrentlyMovingHand(sub, *(int*)(self + 0xA64)) != 0) {
        float scale = *pscale;
        loc.v8.x *= scale;
        pv8->y *= scale;
        pv8->z *= scale;

        GetClimbingHandPosition__12CPlayerClimbF26ePlayerCurrentlyMovingHand(&loc.v24, sub, *(int*)(self + 0xA64));
        loc.v40 = *(const Vec3*)(self + 0x48);
        loc.v24.y = zero;
        loc.v40.y = zero;

        loc.v56.x = loc.v24.x - loc.v40.x;
        loc.v56.y = zero;
        loc.v56.z = loc.v24.z - loc.v40.z;

        float dist = x_sqrt__Ff(loc.v56.x * loc.v56.x + zero + loc.v56.z * loc.v56.z);

        float val;
        if (*(int*)(self + 0xA64) == 0) {
            val = -loc.v8.x - dist;
            if (val < zero)
                val = zero;
            val = -val;
        } else {
            val = loc.v8.x - dist;
            if (val > zero)
                val = zero;
        }
        loc.v8.x = val;
        pv8->y = zero;
        pv8->z = zero;
    }

    LedgeShimmyCommonAdvance__13CPlayerObjectFR7vector3(self, &loc.v8);
}
}
